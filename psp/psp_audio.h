#ifndef PSP_AUDIO_H
#define PSP_AUDIO_H
/* Multi-threaded VFPU audio synth (pspaudiolib channel 0 callback thread).
   Movement-driven pitch/volume. UNVERIFIED until pspdev Docker build +
   PPSSPP/hardware run. Erik Ivan Rivera, DBA D3M13N CAPSULECRAFT. MIT. */
void PspAudio_Init(void);
void PspAudio_SetMovementPitch(float speed01); /* 0..1 normalized speed */
void PspAudio_Shutdown(void);
#endif
