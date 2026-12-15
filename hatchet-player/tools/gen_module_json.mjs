/* Writes the plugin's own typed ui_hierarchy (build/params.json, from
 * tools/dump_params.cpp) into src/module.json, so the file the host reads and
 * the table the plugin serves cannot drift. Run by scripts/build.sh. */
import { readFileSync, writeFileSync } from "node:fs";
import { dirname, join } from "node:path";
import { fileURLToPath } from "node:url";
const repo = join(dirname(fileURLToPath(import.meta.url)), "..");
const uih = JSON.parse(readFileSync(join(repo, "build", "params.json"), "utf8"));
const path = join(repo, "src", "module.json");
const mod = JSON.parse(readFileSync(path, "utf8"));
mod.capabilities.ui_hierarchy = uih;
writeFileSync(path, JSON.stringify(mod, null, 2) + "\n");
console.log(`module.json: ui_hierarchy with ${uih.levels.root.params.length} params`);
