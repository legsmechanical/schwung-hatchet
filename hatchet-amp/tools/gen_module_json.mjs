/* Writes the plugin's own parameter table and pages (build/params.json, from
 * tools/dump_params.cpp) into src/module.json, so the file the host reads and
 * the table the plugin serves cannot drift. Run by scripts/build.sh. */
import { readFileSync, writeFileSync } from "node:fs";
import { dirname, join } from "node:path";
import { fileURLToPath } from "node:url";
const repo = join(dirname(fileURLToPath(import.meta.url)), "..");
const t = JSON.parse(readFileSync(join(repo, "build", "params.json"), "utf8"));
const path = join(repo, "src", "module.json");
const mod = JSON.parse(readFileSync(path, "utf8"));
mod.capabilities.chain_params = t.chain_params;
mod.capabilities.ui_hierarchy = t.ui_hierarchy;
writeFileSync(path, JSON.stringify(mod, null, 2) + "\n");
console.log(`module.json: ${t.chain_params.length} params`);
