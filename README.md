# Hatchet — a guitar suite for Schwung

Three modules for Ableton Move (stock Schwung and dAVEBOx), each in its own
folder with its own build, tests and history:

| Folder | Module | What it is |
|---|---|---|
| [`hatchet/`](hatchet/) | **Hatchet** (`sound_generator`) | a physically modeled six-string electric guitar, its strings derived from Punk Labs' OneTrick CHONK (GPL-3.0-or-later), with a control protocol Hatchet PLAYER drives |
| [`hatchet-player/`](hatchet-player/) | **Hatchet PLAYER** (`midi_fx`) | the guitarist: Shape and Pattern modes, genre styles and patterns, presets that set the whole rig |
| [`hatchet-amp/`](hatchet-amp/) | **Hatchet AMP** (`audio_fx`) | a light guitar amp and cabinet from Guitarix's tube, tone-stack and cabinet models, with Width and Room |

Chain: Hatchet PLAYER -> Hatchet -> Hatchet AMP.

## Install

From Schwung Manager (`move.local:7700`), install **Hatchet PLAYER**: it brings **Hatchet** and
**Hatchet AMP** with it. Then put Hatchet PLAYER in a slot's MIDI effect, Hatchet in its instrument
and Hatchet AMP in its audio effect, and load one of Hatchet PLAYER's presets. Each module's
README opens with a short user guide.

## Building from source

    cd hatchet && ./scripts/test.sh && ./scripts/build.sh && ./scripts/install.sh
    cd hatchet-player && ./scripts/test.sh && ./scripts/build.sh && ./scripts/install.sh
    cd hatchet-amp && ./scripts/test.sh && ./scripts/build.sh && ./scripts/install.sh

Presets: `hatchet/presets/gen_presets.py` writes Hatchet's own bank
(`hatchet/src/dsp/factory_bank.h`) and PLAYER's whole-chain bank
(`hatchet-player/src/dsp/presets.h`); rebuild both modules after it.

## Releasing

All three modules share one version. Set it in each `*/src/module.json`, commit,
and push a tag `vX.Y.Z`: `.github/workflows/release.yml` tests and builds the
three, attaches `<id>-module.tar.gz` for each, and points `release.json` at
them.

## Catalog

One repository, three catalog modules (the shape Schwung's catalog uses for
Smack and Maze). [`catalog-entries.json`](catalog-entries.json) holds the
three entries for the Schwung catalog. Hatchet PLAYER's names the other two in
`requires_modules`, so installing PLAYER from Schwung Manager installs Hatchet
and Hatchet AMP first; each can still be installed on its own.
`requires_modules` is read from the catalog only, not from this repository, so
it takes effect once those entries are in the catalog.

Hatchet PLAYER, Hatchet and Hatchet AMP were developed in three repositories
(`legsmechanical/schwung-hatchet`, `-player`, `-amp`); this one carries all
three histories.

GPL-3.0-or-later. Third-party code keeps its own terms; see each folder's
README (OneTrick CHONK, Guitarix).
