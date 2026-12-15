/* Prints the wrapper's chain_params JSON — built on the workstation by
 * scripts/build.sh so module.json carries the same table the plugin serves. */
#include "../src/dsp/hatchet_plugin.cpp"
int main(int argc, char **argv) {
    plugin_api_v2_t *api = move_plugin_init_v2(NULL);
    void *inst = api->create_instance(NULL, NULL);
    static char buf[65536];
    int n = api->get_param(inst, argc > 1 ? argv[1] : "chain_params", buf, sizeof buf);
    if (n <= 0 || n >= (int)sizeof buf) return 1;
    fwrite(buf, 1, n, stdout);
    return 0;
}
