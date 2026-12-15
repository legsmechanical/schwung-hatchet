/*
 * Hatchet UI for Schwung / Ableton Move
 *
 * Physically modeled six-string electric guitar. The root screen is the shared
 * sound-generator surface; the parameter tree is declared by the plugin's
 * ui_hierarchy and drawn by the Shadow UI.
 *
 * GPL-3.0-or-later (string model derived from OneTrick CHONK, Punk Labs LLC)
 */

import { createSoundGeneratorUI } from '/data/UserData/schwung/shared/sound_generator_ui.mjs';

const ui = createSoundGeneratorUI({
    moduleName: 'Hatchet',
    onOctaveChange: () => { host_module_set_param('all_notes_off', '1'); },
    showPolyphony: true,
    showOctave: true,
});

globalThis.init                  = ui.init;
globalThis.tick                  = ui.tick;
globalThis.onMidiMessageInternal = ui.onMidiMessageInternal;
globalThis.onMidiMessageExternal = ui.onMidiMessageExternal;
