package com.capsulecraft

import android.content.Context
import android.opengl.GLSurfaceView
import android.os.Build
import android.os.VibrationEffect
import android.os.Vibrator
import android.os.VibratorManager
import android.view.MotionEvent
import javax.microedition.khronos.egl.EGLConfig
import javax.microedition.khronos.opengles.GL10

/** Dual touch sticks + GLES2 island scene. SIMULATED, external_actions_enabled=false.
 *  UNVERIFIED on device until NDK build. Erik Ivan Rivera, DBA D3M13N CAPSULECRAFT. */
class TouchStickSurfaceView(context: Context) : GLSurfaceView(context) {
    external fun nativeInitGL()
    external fun nativeResize(w: Int, h: Int)
    external fun nativeOnTouch(actionMasked: Int, pointerId: Int, x: Float, y: Float)
    external fun nativeRenderFrame()
    external fun nativeSetSettings(deadzone: Float, curve: Float, sensitivity: Float, floating: Boolean)

    init {
        setEGLContextClientVersion(2)
        setRenderer(object : Renderer {
            override fun onSurfaceCreated(gl: GL10?, config: EGLConfig?) = nativeInitGL()
            override fun onSurfaceChanged(gl: GL10?, w: Int, h: Int) = nativeResize(w, h)
            override fun onDrawFrame(gl: GL10?) = nativeRenderFrame()
        })
        renderMode = RENDERMODE_CONTINUOUSLY
    }

    override fun onTouchEvent(event: MotionEvent): Boolean {
        val masked = event.actionMasked
        when (masked) {
            MotionEvent.ACTION_MOVE -> for (i in 0 until event.pointerCount)
                nativeOnTouch(masked, event.getPointerId(i), event.getX(i), event.getY(i))
            MotionEvent.ACTION_CANCEL -> nativeOnTouch(masked, -1, 0f, 0f)
            else -> {
                val i = event.actionIndex
                nativeOnTouch(masked, event.getPointerId(i), event.getX(i), event.getY(i))
            }
        }
        return true
    }

    /** Called from native (any thread) via cached global ref + method ID. */
    fun vibrateHaptic(ms: Int) {
        try {
            val vibrator: Vibrator? = if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.S) {
                (context.getSystemService(Context.VIBRATOR_MANAGER_SERVICE) as? VibratorManager)?.defaultVibrator
            } else {
                @Suppress("DEPRECATION")
                context.getSystemService(Context.VIBRATOR_SERVICE) as? Vibrator
            }
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O) {
                vibrator?.vibrate(VibrationEffect.createOneShot(ms.toLong(), VibrationEffect.DEFAULT_AMPLITUDE))
            } else {
                @Suppress("DEPRECATION") vibrator?.vibrate(ms.toLong())
            }
        } catch (_: Exception) { /* haptics optional */ }
    }

    companion object { init { System.loadLibrary("touch_sticks") } }
}
