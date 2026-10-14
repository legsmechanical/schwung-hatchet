/* Prints the plugin's typed ui_hierarchy — scripts/build.sh puts it in module.json,
 * which is where the host reads a MIDI effect's parameters from. */
#include "../src/dsp/player.cpp"
int main() {
    g_disk = 1;                     /* module.json: the Pattern knob's full numbered range */
    midi_fx_api_v1_t *api = move_midi_fx_init(NULL);
    void *inst = api->create_instance(NULL, NULL);
    static char buf[65536];
    int n = api->get_param(inst, "ui_hierarchy", buf, sizeof buf);
    if (n <= 0 || n >= (int)sizeof buf) return 1;
    fwrite(buf, 1, n, stdout);
    return 0;
}
