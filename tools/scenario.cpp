/* Runs the player over a chord progression with a running transport and writes
 * the MIDI it sends, one event per line: "<frame> <status> <d1> <d2>". Feed the
 * file to HATCHET's tests/render_events to hear it.
 *   scenario out.txt "<pattern>" <bpm> <beats per chord> <chord> [<chord> ...]
 *   scenario out.txt "shape:<style>" <bpm> <beats per chord> <chord> ...
 *   chord = notes joined by commas, e.g. 40,47,52; append "~" to press it
 *   before letting go of the one before (legato), "." for a rest.
 *   Optional env: KEY=<key name> SCALE=<scale name> VEL=<velocity> */
#include "../src/dsp/player.cpp"
#include <vector>
#include <string>
static double g_beat = 0;
int main(int argc, char **argv) {
    if (argc < 6) { fprintf(stderr, "usage: see the comment at the top\n"); return 2; }
    static host_api_v1_t host; memset(&host, 0, sizeof host); host.sample_rate = 44100;
    host.get_beat_position = []() -> double { return g_beat; };
    midi_fx_api_v1_t *api = move_midi_fx_init(&host);
    void *inst = api->create_instance(NULL, NULL);
    std::string what = argv[2];
    if (what.rfind("shape:", 0) == 0) { api->set_param(inst, "mode", "Shape"); api->set_param(inst, "style", what.substr(6).c_str()); }
    else api->set_param(inst, "pattern", argv[2]);
    if (getenv("KEY")) api->set_param(inst, "key", getenv("KEY"));
    if (getenv("SCALE")) api->set_param(inst, "scale", getenv("SCALE"));
    int vel = getenv("VEL") ? atoi(getenv("VEL")) : 100;
    double bpm = atof(argv[3]), beats = atof(argv[4]);
    struct C { std::vector<int> n; bool legato; std::vector<int> vel; };
    std::vector<C> chords;
    for (int i = 5; i < argc; i++) { C c; std::string s = argv[i]; c.legato = !s.empty() && s.back() == '~'; if (c.legato) s.pop_back();
        size_t p = 0; while (p < s.size() && s != ".") { size_t q = s.find(',', p); if (q == std::string::npos) q = s.size();
            std::string t = s.substr(p, q - p); size_t at = t.find('@');   /* note@velocity */
            c.n.push_back(atoi(t.c_str())); c.vel.push_back(at == std::string::npos ? vel : atoi(t.c_str() + at + 1)); p = q + 1; }
        chords.push_back(c); }
    FILE *f = fopen(argv[1], "w");
    long frame = 0; uint8_t out[16][3]; int lens[16];
    auto put = [&](int n) { for (int i = 0; i < n; i++) fprintf(f, "%ld %d %d %d\n", frame, out[i][0], out[i][1], out[i][2]); };
    auto midi = [&](uint8_t s, int n, int v) { uint8_t in[3] = {s, (uint8_t)n, (uint8_t)v}; put(api->process_midi(inst, in, 3, out, lens, 16)); };
    double per_block = 128.0 / 44100.0 * bpm / 60.0, total = chords.size() * beats;
    size_t cur = (size_t)-1;
    for (g_beat = 0; g_beat < total + 2.0; g_beat += per_block, frame += 128) {
        size_t want = (size_t)(g_beat / beats);
        if (want != cur) {
            size_t prev = cur; cur = want;
            bool overlap = cur < chords.size() && chords[cur].legato;
            if (!overlap && prev < chords.size()) for (int n : chords[prev].n) midi(0x80, n, 0);
            if (cur < chords.size()) for (size_t k = 0; k < chords[cur].n.size(); k++) midi(0x90, chords[cur].n[k], chords[cur].vel[k]);
            if (overlap && prev < chords.size()) for (int n : chords[prev].n) midi(0x80, n, 0);
        }
        put(api->tick(inst, 128, 44100, out, lens, 16));
    }
    fclose(f);
    return 0;
}
