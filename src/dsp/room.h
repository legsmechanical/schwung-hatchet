/* room.h — Room: the space a miked cabinet is played in.
 *
 * A small room, deliberately cheap: the amp's sound, its lows taken out (a
 * room's low end is what makes a mix muddy, and a bass's or a guitar's bottom
 * belongs in the middle and dry), goes into one delay line, which gives
 *
 *   - early reflections: five taps per ear at different times (the walls,
 *     the floor, the ceiling), which is most of what "space" is to the ear;
 *   - a short tail: two damped feedback combs per ear and an all-pass to
 *     diffuse them, ~0.4 s to die away — a room, not a hall.
 *
 * Left and right are given different times, so it is stereo even on a mono
 * amp. Room 0-100 is how much of it there is (the dry sound is never touched);
 * at 0 it is out of the circuit, after its tail has faded. ~40 operations a
 * frame, ~45 KB.
 */
#ifndef AMP_ROOM_H
#define AMP_ROOM_H

#include <cmath>
#include <cstring>

#define ROOM_SR      44100.0f
#define ROOM_LEN     4096             /* frames, a power of two: the longest tap is 38 ms */
#define ROOM_COMB    1500
#define ROOM_AP      600
#define ROOM_HP_HZ   220.0f
#define ROOM_LP_HZ   6500.0f

typedef struct {
    float line[ROOM_LEN]; int w;
    float hp_x[2], hp_y[2];           /* two one-pole high-passes on the send */
    float lp;                          /* ... and a one-pole low-pass */
    float comb[4][ROOM_COMB]; int cw[4]; float cd[4];   /* comb lines, positions, their damping states */
    float ap[2][ROOM_AP]; int aw[2];
    float g;                           /* the wet gain, approached across a block */
    int   live;
} room_t;

/* L: 0,1  R: 2,3 */
static const int   ROOM_COMB_LEN[4] = {1117, 1277, 1189, 1361};
static const int   ROOM_AP_LEN[2]   = {556, 441};
static const float ROOM_TAP_MS[2][5] = {{4.3f, 9.7f, 14.1f, 21.3f, 28.9f}, {5.9f, 11.2f, 17.4f, 24.6f, 33.0f}};
static const float ROOM_TAP_G[5]     = {0.62f, 0.48f, 0.40f, 0.31f, 0.24f};
#define ROOM_PREDELAY_MS 12.0f
#define ROOM_FB          0.62f        /* ~0.4 s RT60 at these lengths */
#define ROOM_DAMP        0.35f        /* the tail darkens as it goes */

static inline void room_init(room_t *s) { memset(s, 0, sizeof *s); }

/* x: n mono frames, the dry amp; lr: 2n interleaved frames, which the room is ADDED to. */
static inline void room_process(room_t *s, float pct, const float *x, float *lr, int n) {
    const float g_to = pct <= 0.0f ? 0.0f : 0.55f * powf((pct > 100.0f ? 100.0f : pct) * 0.01f, 1.3f);
    if (g_to == 0.0f && s->g == 0.0f) {
        if (s->live) { room_init(s); }
        return;
    }
    if (!s->live) { room_init(s); s->live = 1; }
    const float hp_c = expf(-2.0f * 3.14159265f * ROOM_HP_HZ / ROOM_SR);
    const float lp_c = 1.0f - expf(-2.0f * 3.14159265f * ROOM_LP_HZ / ROOM_SR);
    int tap[2][5];
    for (int e = 0; e < 2; e++) for (int k = 0; k < 5; k++) tap[e][k] = (int)(ROOM_TAP_MS[e][k] * 0.001f * ROOM_SR);
    const int pre = (int)(ROOM_PREDELAY_MS * 0.001f * ROOM_SR);
    float g = s->g; const float g_inc = (g_to - g) / (float)n;
    const int M = ROOM_LEN - 1;
    for (int i = 0; i < n; i++) {
        /* the send: lows out, the very top softened */
        float v = x[i];
        for (int k = 0; k < 2; k++) { float y = hp_c * (s->hp_y[k] + v - s->hp_x[k]); s->hp_x[k] = v; s->hp_y[k] = y; v = y; }
        s->lp += lp_c * (v - s->lp);
        s->line[s->w] = s->lp + 1e-18f;            /* never denormal */
        const float in_tail = s->line[(s->w - pre) & M];
        for (int e = 0; e < 2; e++) {
            float er = 0.0f;
            for (int k = 0; k < 5; k++) er += ROOM_TAP_G[k] * s->line[(s->w - tap[e][k]) & M];
            float t = 0.0f;
            for (int c = 2 * e; c < 2 * e + 2; c++) {
                float *cl = s->comb[c]; const int L = ROOM_COMB_LEN[c];
                const float o = cl[s->cw[c]];
                s->cd[c] = o + ROOM_DAMP * (s->cd[c] - o);
                cl[s->cw[c]] = in_tail + ROOM_FB * s->cd[c];
                if (++s->cw[c] >= L) s->cw[c] = 0;
                t += o;
            }
            float *al = s->ap[e]; const int AL = ROOM_AP_LEN[e];
            const float b = al[s->aw[e]], o = b - 0.5f * t;   /* Schroeder all-pass, g 0.5 */
            al[s->aw[e]] = t + 0.5f * o; if (++s->aw[e] >= AL) s->aw[e] = 0;
            t = o;
            lr[2 * i + e] += g * (er + 0.45f * t);
        }
        s->w = (s->w + 1) & M;
        g += g_inc;
    }
    s->g = g_to;
}

#endif
