"""Mirror tests for psp/psp_input.c math + psp.html constants. SIMULATED."""
import math, pathlib, unittest
ROOT = pathlib.Path(__file__).resolve().parents[1]

def filter_nub(raw_x, raw_y, deadzone=0.18, curve=2.2):
    nx = max(-1.0, min(1.0, (raw_x - 128) / 128))
    ny = max(-1.0, min(1.0, (raw_y - 128) / 128))
    deadzone = max(0.0, min(0.95, deadzone)); curve = max(0.1, curve)
    mag = math.hypot(nx, ny)
    if mag <= deadzone: return 0.0, 0.0
    norm = (min(mag, 1.0) - deadzone) / (1.0 - deadzone)
    curved = norm ** curve
    return nx / mag * curved, ny / mag * curved

def move(mx, my, yaw, speed=0.14):
    f, s = -my, mx
    return (f*math.sin(yaw)+s*math.cos(yaw))*speed, (f*math.cos(yaw)-s*math.sin(yaw))*speed

class TestPspInput(unittest.TestCase):
    def test_center_dead(self): self.assertEqual(filter_nub(128,128),(0.0,0.0))
    def test_inside_deadzone(self): self.assertEqual(filter_nub(140,128),(0.0,0.0))  # 0.094<0.18
    def test_full_right_curve_endpoint(self):
        x,y = filter_nub(255,128); self.assertAlmostEqual(x, ((127/128-0.18)/0.82)**2.2, places=6); self.assertEqual(y,0.0)
    def test_deadzone_rescale_midpoint_linear(self):
        # magnitude 0.59 = deadzone + 0.5*(1-deadzone) -> norm 0.5, curve 1
        x,_ = filter_nub(128+0.59*128,128,curve=1.0); self.assertAlmostEqual(x,0.5,places=6)
    def test_curve_softens_low_end(self):
        lin,_ = filter_nub(192,128,curve=1.0); cub,_ = filter_nub(192,128,curve=3.0)
        self.assertLess(cub, lin)
    def test_diagonal_no_cardinal_snap(self):
        x,y = filter_nub(255,255); self.assertAlmostEqual(x,y,places=9); self.assertLess(math.hypot(x,y),1.001)
    def test_deadzone_guard_no_div_zero(self):
        x,y = filter_nub(255,128,deadzone=1.0); self.assertTrue(math.isfinite(x))
    def test_forward_yaw0(self):
        vx,vz = move(0,-1,0); self.assertAlmostEqual(vx,0); self.assertAlmostEqual(vz,0.14)
    def test_strafe_yaw0(self):
        vx,vz = move(1,0,0); self.assertAlmostEqual(vx,0.14); self.assertAlmostEqual(vz,0)
    def test_forward_yaw90(self):
        vx,vz = move(0,-1,math.pi/2); self.assertAlmostEqual(vx,0.14); self.assertAlmostEqual(vz,0,places=9)
    def test_speed_magnitude_preserved_any_yaw(self):
        for yaw in (0,0.7,2.1,-1.3):
            vx,vz = move(0.6,-0.8,yaw); self.assertAlmostEqual(math.hypot(vx,vz),0.14,places=9)
    def test_face_button_cam_mapping_in_c(self):
        c = (ROOT/"psp/psp_input.c").read_text()
        for tok in ("PSP_CTRL_CIRCLE","PSP_CTRL_SQUARE","PSP_CTRL_CROSS","PSP_CTRL_TRIANGLE","camX","camY"):
            self.assertIn(tok,c)
    def test_main_scene_constants(self):
        c = (ROOT/"psp/main.c").read_text()
        for tok in ("0.18f,2.2f","0.045f","0.035f","0.08f","1.25f","0.35f","6.0f","0.14f","60.0f","atan2f(velX,velZ)"):
            self.assertIn(tok,c)
    def test_makefile(self):
        m = (ROOT/"psp/Makefile").read_text()
        self.assertIn("TARGET = psp_3d_vfpu_full",m); self.assertIn("-lpspvfpu",m); self.assertIn("-lpspaudiolib",m); self.assertIn("psp_audio.o",m)
    def test_rxry_and_vfpu(self):
        h=(ROOT/"psp/psp_input.h").read_text(); c=(ROOT/"psp/psp_input.c").read_text()
        v=(ROOT/"psp/psp_vfpu_math.h").read_text()
        for tok in ("rawRx","rawRy"): self.assertIn(tok,h); self.assertIn(tok,c)
        for tok in ("vfpu_sqrtf","vfpu_sinf","vfpu_cosf","vsqrt.s","vsin.s","vcos.s","0.63661977236758134308f","UNVERIFIED"):
            self.assertIn(tok,v)
        self.assertIn("PSP_VFPU_MATH",c)
    def test_island_scene_no_vehicles(self):
        h=(ROOT/"psp.html").read_text()
        for tok in ("floating island","ZENITH-01","EVIDENCE-07","1.778","nearestPortal","no teleport"):
            self.assertIn(tok,h)
        self.assertNotIn("CUBE_FACES",h)
    def test_audio_and_full_main(self):
        a=(ROOT/"psp/psp_audio.c").read_text(); m=(ROOT/"psp/main.c").read_text()
        v=(ROOT/"psp/psp_vfpu_math.h").read_text()
        for tok in ("pspAudioSetChannelCallback(0","95.0f + 140.0f","0.25f + 0.75f","4500.0f","pspAudioEnd"):
            self.assertIn(tok,a)
        for tok in ("vfpu_sincosf","vfpu_length2f"): self.assertIn(tok,v)
        for tok in ("PSP3DVfpuFull","swizzle_texture","sceKernelDcacheWritebackAll","draw_2d_stick_hud","sceRtcGetCurrentTick","pspvfpu_initcontext","FRAME_SIZE"):
            self.assertIn(tok,m)
    def test_android_touch_sticks(self):
        h=(ROOT/"android/touch_sticks.h").read_text(); c=(ROOT/"android/touch_sticks.c").read_text()
        r=(ROOT/"android/README.md").read_text(); b=(ROOT/"psp.html").read_text()
        for tok in ("DualTouchController","VirtualStick","floatingOrigin","rawX","pointerId"):
            self.assertIn(tok,h)
        for tok in ("AMOTION_EVENT_ACTION_CANCEL","AINPUT_SOURCE_JOYSTICK","AMOTION_EVENT_AXIS_RZ","0.16f","0.20f"):
            self.assertIn(tok,c)
        for tok in ("UNVERIFIED","libtouch_sticks.so","0.18","0.16"): self.assertIn(tok,r)
        for tok in ("touchSticks","floating-origin movement stick","drawTouchSticks"): self.assertIn(tok,b)
    def test_jni_gles_haptics(self):
        j=(ROOT/"android/jni_bridge.c").read_text(); t=(ROOT/"android/touch_sticks.c").read_text()
        k=(ROOT/"android/TouchStickSurfaceView.kt").read_text()
        m=(ROOT/"android/AndroidManifest.xml").read_text(); b=(ROOT/"psp.html").read_text()
        for tok in ("JNI_OnLoad","vibrateHaptic","mat4_multiply","nativeSetSettings","0.24f","0.014f","call_haptic(18)","call_haptic(10)"):
            self.assertIn(tok,j)
        for tok in ("TouchCtrl_ProcessRawTouch","TouchCtrl_BeginFrame","BTN_JUMP","pressedButtons"):
            self.assertIn(tok,t)
        for tok in ("VibratorManager","VibrationEffect"): self.assertIn(tok,k)
        for tok in ("VIBRATE","sensorLandscape","configChanges"): self.assertIn(tok,m)
        for tok in ("data-act","navigator.vibrate(18)","floatingOrigin","interactName"): self.assertIn(tok,b)
        self.assertTrue((ROOT/"android/CMakeLists.txt").exists())
        self.assertTrue((ROOT/"android/MainActivity.kt").exists())
    def test_hud_pills_packaging(self):
        h=(ROOT/"android/touch_hud_text.c").read_text(); j=(ROOT/"android/jni_bridge.c").read_text()
        m=(ROOT/"android/AndroidManifest.xml").read_text(); a=(ROOT/"android/MainActivity.kt").read_text()
        b=(ROOT/"psp.html").read_text(); cm=(ROOT/"android/CMakeLists.txt").read_text()
        for tok in ("TouchHud_RenderGLES","TouchHud_HandleSettingsTap","0.10f,0.16f,0.25f","0.15f,0.19f,0.24f"):
            self.assertIn(tok,h)
        for tok in ("TouchHud_InitGLES","call_haptic(14)","CLOCK_MONOTONIC"): self.assertIn(tok,j)
        self.assertIn("http://schemas.android.com/apk/res/android",m)
        self.assertIn("D3M13N Touch Sticks",m)
        self.assertIn("LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES",a)
        for tok in ("pillFloat","pillDz","pillRad","DZ_CYCLE"): self.assertIn(tok,b)
        self.assertIn("touch_hud_text.c",cm)
    def test_browser_mirror_constants(self):
        h = (ROOT/"psp.html").read_text()
        for tok in ("SIMULATED","external_actions_enabled=false","0.18","2.2","PITCH_MIN=0.08","PITCH_MAX=1.25","camX*0.045","camY*0.035"):
            self.assertIn(tok,h)

if __name__ == "__main__": unittest.main()
