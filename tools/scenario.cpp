/* Runs the player over a chord progression with a running transport and writes
 * the MIDI it sends, one event per line: "<frame> <status> <d1> <d2>". Feed the
 * file to HATCHET's tests/render_events to hear it.
 *   scenario out.txt "<pattern>" <bpm> <bars per chord> <chord> [<chord> ...]
 *   chord = notes joined by commas, e.g. 40,47,52 */
#include "../src/dsp/player.cpp"
#include <vector>
#include <string>
static double g_beat = 0;
int main(int argc, char **argv) {
    static host_api_v1_t host; memset(&host, 0, sizeof host); host.sample_rate = 44100;
    host.get_beat_position = []() -> double { return g_beat; };
    midi_fx_api_v1_t *api = move_midi_fx_init(&host);
    void *inst = api->create_instance(NULL, NULL);
    api->set_param(inst, "pattern", argv[2]);
    double bpm = atof(argv[3]); int bars = atoi(argv[4]);
    std::vector<std::vector<int>> chords;
    for (int i = 5; i < argc; i++) { std::vector<int> c; std::string s = argv[i]; size_t p = 0;
        while (p < s.size()) { size_t q = s.find(',', p); if (q == std::string::npos) q = s.size(); c.push_back(atoi(s.substr(p, q - p).c_str())); p = q + 1; }
        chords.push_back(c); }
    FILE *f = fopen(argv[1], "w");
    long frame = 0; uint8_t out[16][3]; int lens[16];
    auto put = [&](int n) { for (int i = 0; i < n; i++) fprintf(f, "%ld %d %d %d\n", frame, out[i][0], out[i][1], out[i][2]); };
    auto midi = [&](uint8_t s, int n, int v) { uint8_t in[3] = {s, (uint8_t)n, (uint8_t)v}; put(api->process_midi(inst, in, 3, out, lens, 16)); };
    double per_block = 128.0 / 44100.0 * bpm / 60.0, total = chords.size() * bars * 4.0;
    size_t cur = (size_t)-1;
    for (g_beat = 0; g_beat < total + 2.0; g_beat += per_block, frame += 128) {
        size_t want = (size_t)(g_beat / (bars * 4.0));
        if (want != cur) {
            if (cur < chords.size()) for (int n : chords[cur]) midi(0x80, n, 0);
            cur = want;
            if (cur < chords.size()) for (int n : chords[cur]) midi(0x90, n, 100);
        }
        put(api->tick(inst, 128, 44100, out, lens, 16));
    }
    fclose(f);
    return 0;
}
