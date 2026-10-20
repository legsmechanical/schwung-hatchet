/*
 * Hatchet PLAYER — the Pattern + Groove cells, drawn as one.
 *
 * Pattern (code, "2B") and Groove (full name, "2B Reverse Gallop") choose the
 * same thing, so the two cells are one widget across both knobs: the code on
 * the left, the groove's name beside it on two lines in Movy's condensed 5x3
 * font -- the font Movy's own enum squares use for two lines -- because the
 * frame is 64x15 and the device font fits about seven characters a line.
 * The host still draws both labels; a host without module
 * widgets draws the two cells as plain enums.
 *
 * No reads here (the draw path has no getParam): values arrive as the module
 * reports them — the option NAME — or, from some callers, an index, which the
 * metadata's option list turns back into the name.
 */

/* Movy's condensed 5x3 font, the glyphs Hatchet's pattern names use: from
 * schwung-movy (src/font/glyphs5x3.ts, (c) 2026 megadake, MIT,
 * https://github.com/DimaDake/schwung-movy), as Schwung ports it in
 * shared/param_pages/font5x3.mjs. [advance, yOff, w, h, ...rows], bit0 = left.
 * A script loaded here cannot import, hence the copy. */
const G5 = {
    " ": [4,0,0,0],
    "&": [4,0,3,5,2,5,2,5,6],
    "-": [4,0,3,5,0,0,7,0,0],
    "0": [4,0,3,5,7,5,5,5,7],
    "1": [4,0,3,5,3,2,2,2,2],
    "2": [4,0,3,5,7,4,7,1,7],
    "3": [4,0,3,5,7,4,6,4,7],
    "4": [4,0,3,5,5,5,7,4,4],
    "5": [4,0,3,5,7,1,7,4,7],
    "6": [4,0,3,5,7,1,7,5,7],
    "7": [4,0,3,5,7,4,4,4,4],
    "8": [4,0,3,5,7,5,7,5,7],
    "9": [4,0,3,5,7,5,7,4,7],
    "A": [4,0,3,5,2,7,5,5,5],
    "B": [4,0,3,5,7,5,3,5,7],
    "C": [4,0,3,5,7,1,1,1,7],
    "D": [4,0,3,5,3,5,5,5,3],
    "E": [4,0,3,5,7,1,3,1,7],
    "F": [4,0,3,5,7,1,3,1,1],
    "G": [4,0,3,5,7,1,5,5,7],
    "H": [4,0,3,5,5,5,7,5,5],
    "I": [4,0,3,5,7,2,2,2,7],
    "J": [4,0,3,5,4,4,4,5,7],
    "K": [4,0,3,5,5,5,3,5,5],
    "L": [4,0,3,5,1,1,1,1,7],
    "M": [4,0,3,5,5,7,5,5,5],
    "N": [4,0,3,5,5,3,5,5,5],
    "O": [4,0,3,5,7,5,5,5,7],
    "P": [4,0,3,5,7,5,7,1,1],
    "Q": [4,0,3,5,3,5,5,7,2],
    "R": [4,0,3,5,7,5,3,5,5],
    "S": [4,0,3,5,6,1,2,4,3],
    "T": [4,0,3,5,7,2,2,2,2],
    "U": [4,0,3,5,5,5,5,5,7],
    "V": [4,0,3,5,5,5,5,5,2],
    "W": [4,0,3,5,5,5,5,7,7],
    "Y": [4,0,3,5,5,5,7,2,2],
    "Z": [4,0,3,5,7,4,2,1,7],
};
const ADV = 4;
function width5(s) { let w = 0; for (const ch of s) w += G5[ch] ? G5[ch][0] : ADV; return w; }
function print5(ctx, x, y, s, color) {
    for (const ch of s) {
        const g = G5[ch];
        if (g) {
            for (let row = 0; row < g[3]; row++) {
                const bits = g[4 + row];
                for (let col = 0; col < g[2]; col++) {
                    if (!(bits & (1 << col))) continue;
                    let end = col; while (end + 1 < g[2] && (bits & (1 << (end + 1)))) end++;
                    ctx.fillRect(x + col, y + g[1] + row, end - col + 1, 1, color);
                    col = end;
                }
            }
        }
        x += g ? g[0] : ADV;
    }
}

function shown(values, metaIndex, key) {
    if (!key || !values) return "";
    const raw = values[key];
    if (raw === undefined || raw === null) return "";
    const s = String(raw);
    const meta = metaIndex && metaIndex.getOrGuess ? metaIndex.getOrGuess(key) : null;
    const opts = meta && Array.isArray(meta.options) ? meta.options : null;
    if (opts && opts.indexOf(s) < 0 && /^\d+$/.test(s)) {
        const i = parseInt(s, 10);
        if (i >= 0 && i < opts.length) return String(opts[i]);
    }
    return s;
}

/* Wrap into at most two lines of `w` pixels. A hyphenated word may break
 * after its hyphen ("THUMB-" / "POP OCTAVES"). */
function wrap(text, w) {
    const toks = [];
    text.split(" ").filter(Boolean).forEach((word, i) =>
        word.split(/(?<=-)/).forEach((t, j) => toks.push({ t, sp: i > 0 && j === 0 })));
    const join = (a, tk) => (a ? a + (tk.sp ? " " : "") + tk.t : tk.t);
    let l1 = "";
    while (toks.length && (!l1 || width5(join(l1, toks[0])) <= w)) l1 = join(l1, toks.shift());
    let l2 = "";
    for (const tk of toks) l2 = join(l2, tk);
    return l2 ? [l1, l2.trim()] : [l1];
}

globalThis.canvas_overlay = {
    widgetKind: "custom:hatchetpattern",

    drawCell(ctx, { values, group, metaIndex }) {
        const roles = (group && group.roles) || {};
        let code = shown(values, metaIndex, roles.code);
        let name = shown(values, metaIndex, roles.name);
        /* "2B Reverse Gallop" -> "2B" + "Reverse Gallop". A name with no code
         * is the module's "---": Pattern is set to a code this style does not
         * have, which plays nothing -- drawn as an EMPTY box and dashes. */
        const m = /^([1-9][A-D]) (.*)$/.exec(name);
        const empty = !m && !!code;
        if (m) { code = m[1]; name = m[2]; }

        const w = ctx.width, h = ctx.height;
        if (w < 8 || h < 7) return;

        /* The code, in the device font, in a filled box: it is what the knob
         * under it turns. */
        let x = 0;
        if (code) {
            const bw = ctx.textWidth(code) + 4, bh = Math.min(h, 15);
            const by = Math.floor((h - bh) / 2);
            if (empty) {
                ctx.fillRect(0, by, bw, 1, 1); ctx.fillRect(0, by + bh - 1, bw, 1, 1);
                ctx.fillRect(0, by, 1, bh, 1); ctx.fillRect(bw - 1, by, 1, bh, 1);
            } else {
                ctx.fillRect(0, by, bw, bh, 1);
            }
            ctx.print(2, by + Math.floor((bh - 7) / 2), code, empty ? 1 : 0);
            x = bw + 3;
        }
        if (empty) {
            /* Dashes across the name's space: nothing plays here. */
            const y = Math.floor(h / 2);
            for (let dx = x; dx + 3 <= w; dx += 5) ctx.fillRect(dx, y, 3, 1, 1);
            return;
        }
        if (!name || x >= w) return;
        const rows = wrap(name.toUpperCase(), w - x);
        const lineH = 7, y0 = Math.floor((h - (rows.length * lineH - 2)) / 2);
        rows.forEach((r, i) => print5(ctx, x, y0 + i * lineH, r, 1));
    },
};
