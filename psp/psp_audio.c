#include "psp_audio.h"
#include <pspaudio.h>
#include <pspaudiolib.h>
#include <math.h>
#include <stdint.h>
#include <stddef.h>
#ifdef PSP_VFPU_MATH
#include "psp_vfpu_math.h"
#define PSP_SINCOS vfpu_sincosf
#else
static void host_sincosf(float r, float *s, float *c){ *s = sinf(r); *c = cosf(r); }
#define PSP_SINCOS host_sincosf
#endif
#define SAMPLE_RATE 44100
static volatile float s_freq = 95.0f;   /* Hz */
static volatile float s_vol = 0.0f;     /* 0..1 */
static float s_phase = 0.0f;
static void audio_callback(void *buf, unsigned int length, void *userdata){
    (void)userdata;
    int16_t *out = (int16_t*)buf;
    float freq = s_freq, vol = s_vol;
    float amp = 4500.0f * vol;
    float step = 6.28318530718f * freq / (float)SAMPLE_RATE;
    for (unsigned int i = 0; i < length; i++){
        float s1, c1, s2, c2;
        PSP_SINCOS(s_phase, &s1, &c1);
        PSP_SINCOS(2.0f * s_phase, &s2, &c2);
        (void)c1; (void)c2;
        float wave = 0.6f * s1 + 0.4f * s2;   /* fundamental + harmonic */
        int16_t v = (int16_t)(wave * amp);
        out[i*2] = v; out[i*2+1] = v;          /* stereo */
        s_phase += step;
        if (s_phase > 6.28318530718f) s_phase -= 6.28318530718f;
    }
}
void PspAudio_Init(void){
    pspAudioInit();
    pspAudioSetChannelCallback(0, audio_callback, NULL);
}
void PspAudio_SetMovementPitch(float speed01){
    if (speed01 < 0.0f) speed01 = 0.0f;
    if (speed01 > 1.0f) speed01 = 1.0f;
    s_freq = 95.0f + 140.0f * speed01;
    s_vol = speed01 <= 0.001f ? 0.0f : 0.25f + 0.75f * speed01;
}
void PspAudio_Shutdown(void){ pspAudioEnd(); }
