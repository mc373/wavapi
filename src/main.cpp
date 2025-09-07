#include <crow.h>
#include <piper.h>
#include "wav.hpp"
#include <sstream>
#include <vector>

int main(int argc, char* argv[]) {
    if (argc < 4) {
        std::cerr << "usage: ./piper-rest voice.onnx voice.json /path/to/espeak-ng-data\n";
        return 1;
    }
    const char* onnx  = argv[1];
    const char* json  = argv[2];
    const char* edata = argv[3];

    piper_synthesizer* synth = piper_create(onnx, json, edata);
    if (!synth) { std::cerr << "piper_create failed\n"; return 1; }

    crow::SimpleApp app;
    CROW_ROUTE(app, "/tts").methods("POST"_method)([=](const crow::request& req){
        auto body = crow::json::load(req.body);
        if (!body || !body.has("text"))
            return crow::response(400, "missing text");
        std::string text = body["text"].s();
        int speaker_id = body.has("speaker_id") ? (int)body["speaker_id"].i() : 0;

        piper_synthesize_options opts = piper_default_synthesize_options(synth);
        opts.speaker_id = speaker_id;

        piper_synthesize_start(synth, text.c_str(), &opts);

        std::vector<float> pcm;
        piper_audio_chunk chunk;
        while (piper_synthesize_next(synth, &chunk) != PIPER_DONE) {
            pcm.insert(pcm.end(), chunk.samples, chunk.samples + chunk.num_samples);
        }

        crow::response res;
        res.set_header("Content-Type", "audio/wav");
        res.body = pcm_float_to_wav(pcm);
        return res;
    });

    app.port(8080).multithreaded().run();
    piper_free(synth);
}