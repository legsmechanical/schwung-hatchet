/* Prints the plugin's own parameter table and pages, as one JSON object, for
 * tools/gen_module_json.mjs: the host builds a slot's param table from
 * module.json ON DISK, so it must match what the plugin serves. */
#include "../src/dsp/amp_plugin.cpp"
int main() {
    audio_fx_api_v2_t *api = move_audio_fx_init_v2(NULL);
    void *inst = api->create_instance(NULL, NULL);
    static char cp[16384], uih[16384];
    if (api->get_param(inst, "chain_params", cp, sizeof cp) <= 0) return 1;
    if (api->get_param(inst, "ui_hierarchy", uih, sizeof uih) <= 0) return 1;
    printf("{\"chain_params\":%s,\"ui_hierarchy\":%s}\n", cp, uih);
    return 0;
}
