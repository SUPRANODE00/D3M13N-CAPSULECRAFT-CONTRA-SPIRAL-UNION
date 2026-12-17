#ifndef PSP_VFPU_MATH_H
#define PSP_VFPU_MATH_H
/* VFPU scalar math for PSP (Allegrex VFPU). Completed from Erik's truncated
   spec. Enable with -DPSP_VFPU_MATH; otherwise psp_input.c/main.c fall back
   to libm, so host tests compile anywhere.
   STATUS: UNVERIFIED — not yet built with pspdev Docker or run in PPSSPP,
   and NOT tested on real hardware. Verify before relying on it.
   By Erik Ivan Rivera, DBA D3M13N CAPSULECRAFT. MIT. */
#define VFPU_TWO_OVER_PI 0.63661977236758134308f /* quadrant scaling: rad * 2/pi */

static inline float vfpu_sqrtf(float x){
    float r;
    __asm__ volatile(
        "mtv %1, S000\n"
        "vsqrt.s S000, S000\n"
        "mfv %0, S000\n"
        : "=r"(r) : "r"(x));
    return r;
}
/* VFPU vsin.s takes quadrants (angle / (pi/2)), not radians. */
static inline float vfpu_sinf(float radians){
    float q = radians * VFPU_TWO_OVER_PI, r;
    __asm__ volatile(
        "mtv %1, S000\n"
        "vsin.s S000, S000\n"
        "mfv %0, S000\n"
        : "=r"(r) : "r"(q));
    return r;
}
static inline float vfpu_cosf(float radians){
    float q = radians * VFPU_TWO_OVER_PI, r;
    __asm__ volatile(
        "mtv %1, S000\n"
        "vcos.s S000, S000\n"
        "mfv %0, S000\n"
        : "=r"(r) : "r"(q));
    return r;
}

/* Combined sin+cos. VFPU has no single scalar sincos; issue vsin then vcos.
   UNVERIFIED like the rest of this header until pspdev/PPSSPP build. */
static inline void vfpu_sincosf(float radians, float *outSin, float *outCos){
    *outSin = vfpu_sinf(radians);
    *outCos = vfpu_cosf(radians);
}
static inline float vfpu_length2f(float x, float y){
    return vfpu_sqrtf(x*x + y*y);
}
#endif
