/* width.h — Width: a mono amp made stereo.
 *
 * Disperse, lifted from Stereoid (schwung-stereoid dsp/stereoid.c,
 * disperse_run; MIT, legsmechanical), fed a mono signal:
 *
 *     L = x + g * F(x)      R = x - g * F(x)
 *     F = AP5( delay_D( HP150(x) ) )
 *
 * so the mono sum is exactly the dry amp, and nothing under 150 Hz is
 * widened: the low end of a guitar stays in the middle. Width 0-100 is
 * Stereoid's WIDE 0-100 (its measured model's 0-200%): g reaches full at 50,
 * and the second half only lengthens the delay (3 ms -> 6 ms). Each ear is
 * trimmed by 1/sqrt(1 + g^2) (Stereoid's COMP Loud), so turning Width up does
 * not turn the amp up. Width 0 is a true bypass: both channels are the input.
 */
#ifndef HATCHET_AMP_WIDTH_H
#define HATCHET_AMP_WIDTH_H

#include <cmath>
#include <cstring>

#define WIDTH_SR       44100.0f
#define WIDTH_RING     2048           /* frames; the longest delay, 6 ms, is 265 */
#define WIDTH_HP_HZ    150.0f
#define WIDTH_MS_PER_W 0.0300f        /* the delay per percent of the measured 0-200% */
#define WIDTH_SLEW     0.25f          /* frames of delay per frame */

typedef struct {
    float ring[WIDTH_RING]; int w;
    float a1, a2, a3, k;              /* the 150 Hz SVF, Q = 1/sqrt(2) */
    float st[2][2];                   /* two sections: a 24 dB Linkwitz-Riley high-pass */
    float ap[5];
    float g, delay;
    int   live;
} width_t;

static const float WIDTH_AP[5] = {-0.999374f, -0.994100f, -0.967481f, -0.832310f, 0.816475f};

static inline void width_init(width_t *s) {
    memset(s, 0, sizeof *s);
    const float t = tanf(3.14159265f * WIDTH_HP_HZ / WIDTH_SR);
    s->k = 1.41421356f;
    s->a1 = 1.0f / (1.0f + t * (t + s->k));
    s->a2 = t * s->a1;
    s->a3 = t * s->a2;
}

static inline float width_hp(width_t *s, int sec, float v0) {
    float *st = s->st[sec];
    const float v3 = v0 - st[1];
    const float v1 = s->a1 * st[0] + s->a2 * v3;
    const float v2 = st[1] + s->a2 * st[0] + s->a3 * v3;
    st[0] = 2.0f * v1 - st[0];
    st[1] = 2.0f * v2 - st[1];
    return v0 - s->k * v1 - v2;
}

/* Catmull-Rom between frames: straight-line interpolation darkens the top. */
static inline float width_read(const float *r, int w, float delay) {
    const int Di = (int)delay; const float Df = delay - (float)Di;
    const int M = WIDTH_RING - 1;
    const float y0 = r[(w - Di) & M];
    if (Df == 0.0f) return y0;
    const float ym = Di > 0 ? r[(w - Di + 1) & M] : y0;
    const float y1 = r[(w - Di - 1) & M], y2 = r[(w - Di - 2) & M];
    const float c1 = 0.5f * (y1 - ym);
    const float c2 = ym - 2.5f * y0 + 2.0f * y1 - 0.5f * y2;
    const float c3 = 0.5f * (y2 - ym) + 1.5f * (y0 - y1);
    return ((c3 * Df + c2) * Df + c1) * Df + y0;
}

/* x: n mono frames in; lr: 2n interleaved frames out. */
static inline void width_process(width_t *s, float pct, const float *x, float *lr, int n) {
    if (pct <= 0.0f) {
        if (s->live) { float k = s->k, a1 = s->a1, a2 = s->a2, a3 = s->a3; memset(s, 0, sizeof *s); s->k = k; s->a1 = a1; s->a2 = a2; s->a3 = a3; }
        for (int i = 0; i < n; i++) lr[2 * i] = lr[2 * i + 1] = x[i];
        return;
    }
    const float W = 2.0f * (pct > 100.0f ? 100.0f : pct);
    const float g_to = W < 100.0f ? W * 0.01f : 1.0f;
    const float d_to = WIDTH_MS_PER_W * W * 0.001f * WIDTH_SR;
    if (!s->live) { s->g = g_to; s->delay = d_to; s->live = 1; }
    float g = s->g; const float g_inc = (g_to - g) / (float)n;
    for (int i = 0; i < n; i++) {
        const float d = d_to - s->delay;
        s->delay = d > WIDTH_SLEW ? s->delay + WIDTH_SLEW : (d < -WIDTH_SLEW ? s->delay - WIDTH_SLEW : d_to);
        s->ring[s->w] = width_hp(s, 1, width_hp(s, 0, x[i]));
        float y = width_read(s->ring, s->w, s->delay);
        for (int j = 0; j < 5; j++) { const float o = WIDTH_AP[j] * y + s->ap[j]; s->ap[j] = y - WIDTH_AP[j] * o; y = o; }
        const float trim = 1.0f / sqrtf(1.0f + g * g);
        lr[2 * i]     = (x[i] + g * y) * trim;
        lr[2 * i + 1] = (x[i] - g * y) * trim;
        s->w = (s->w + 1) & (WIDTH_RING - 1);
        g += g_inc;
    }
    s->g = g_to;
}

#endif
