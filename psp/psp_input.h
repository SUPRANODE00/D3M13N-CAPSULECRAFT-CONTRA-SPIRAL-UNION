#ifndef PSP_INPUT_H
#define PSP_INPUT_H
/* PSP analog-nub input: radial deadzone, response curve, camera-relative
   3D movement, virtual right-stick camera from face buttons (GTA LCS/VCS
   style). By Erik Ivan Rivera, DBA D3M13N CAPSULECRAFT. MIT. */
#include <pspctrl.h>
#include <stdint.h>
typedef struct {
    uint8_t rawX, rawY;          /* left nub 0..255, center ~128 (digital-only until analog mode set) */
    uint8_t rawRx, rawRy;        /* right-stick bytes: PSP Go+DS3 / Vita / RJOY_TOUCH mods only; 128=center/absent */
    float moveX, moveY;          /* normalized & curved -1..+1 */
    float camX, camY;            /* virtual right stick from face buttons -1..+1 */
    uint32_t held, pressed, released;
} PspInputState;
void PspInput_Init(void);
void PspInput_Update(PspInputState *state, float deadzone, float curveExponent);
void PspInput_Compute3DMove(const PspInputState *state, float cameraYawRad,
                            float speed, float *outVelX, float *outVelZ);
#endif
