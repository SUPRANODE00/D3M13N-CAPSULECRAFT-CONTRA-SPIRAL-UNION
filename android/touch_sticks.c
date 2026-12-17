#include "touch_sticks.h"
#include <android/input.h>
#include <math.h>
#include <stddef.h>
static void stick_reset(VirtualStick *s){
    s->pointerId=-1; s->active=false;
    s->anchorX=s->anchorY=s->currentX=s->currentY=0;
    s->rawX=128; s->rawY=128; s->x=0; s->y=0;
}
void TouchCtrl_Init(DualTouchController *c, float screenW, float screenH){
    stick_reset(&c->left); stick_reset(&c->right);
    c->deadzone=0.16f; c->curve=2.0f; c->floatingOrigin=true;
    TouchCtrl_Resize(c,screenW,screenH);
}
void TouchCtrl_Resize(DualTouchController *c, float screenW, float screenH){
    c->screenW=screenW; c->screenH=screenH;
    c->maxRadiusPx=0.20f*screenH;
    if(c->maxRadiusPx<1.0f)c->maxRadiusPx=1.0f;
}
/* Same radial deadzone + curve math as psp/psp_input.c */
static void stick_filter(DualTouchController *c, VirtualStick *s){
    float nx=((float)s->rawX-128.0f)/128.0f;
    float ny=((float)s->rawY-128.0f)/128.0f;
    if(nx>1)nx=1;
    if(nx<-1)nx=-1;
    if(ny>1)ny=1;
    if(ny<-1)ny=-1;
    float dz=c->deadzone; if(dz<0)dz=0; if(dz>0.95f)dz=0.95f;
    float curve=c->curve<0.1f?0.1f:c->curve;
    float mag=sqrtf(nx*nx+ny*ny);
    if(mag<=dz){s->x=0;s->y=0;return;}
    float norm=((mag>1?1:mag)-dz)/(1.0f-dz);
    float curved=powf(norm,curve);
    s->x=nx/mag*curved; s->y=ny/mag*curved;
}
static void stick_update(DualTouchController *c, VirtualStick *s, float px, float py){
    s->currentX=px; s->currentY=py;
    float dx=(px-s->anchorX)/c->maxRadiusPx;
    float dy=(py-s->anchorY)/c->maxRadiusPx;
    float mag=sqrtf(dx*dx+dy*dy);
    if(mag>1.0f){dx/=mag;dy/=mag;}
    int rx=(int)(128.0f+dx*127.0f), ry=(int)(128.0f+dy*127.0f);
    s->rawX=(uint8_t)(rx<0?0:(rx>255?255:rx));
    s->rawY=(uint8_t)(ry<0?0:(ry>255?255:ry));
    stick_filter(c,s);
}
static VirtualStick *stick_for(DualTouchController *c, float px){
    return px < c->screenW*0.5f ? &c->left : &c->right; /* left half move, right half camera */
}
int TouchCtrl_HandleInput(DualTouchController *c, const AInputEvent *event){
    if(!c||!event) return 0;
    int32_t source=AInputEvent_getSource(event);
    if(source & AINPUT_SOURCE_JOYSTICK){
        /* Physical gamepad passthrough: AXIS_X/Y left, AXIS_Z/RZ right */
        float lx=AMotionEvent_getAxisValue(event,AMOTION_EVENT_AXIS_X,0);
        float ly=AMotionEvent_getAxisValue(event,AMOTION_EVENT_AXIS_Y,0);
        float rx=AMotionEvent_getAxisValue(event,AMOTION_EVENT_AXIS_Z,0);
        float ry=AMotionEvent_getAxisValue(event,AMOTION_EVENT_AXIS_RZ,0);
        VirtualStick *sticks[2]={&c->left,&c->right};
        float vals[2][2]={{lx,ly},{rx,ry}};
        for(int i=0;i<2;i++){
            int bx=(int)(128.0f+vals[i][0]*127.0f), by=(int)(128.0f+vals[i][1]*127.0f);
            sticks[i]->rawX=(uint8_t)(bx<0?0:(bx>255?255:bx));
            sticks[i]->rawY=(uint8_t)(by<0?0:(by>255?255:by));
            sticks[i]->active=true;
            stick_filter(c,sticks[i]);
        }
        return 1;
    }
    if(AInputEvent_getType(event)!=AINPUT_EVENT_TYPE_MOTION) return 0;
    int32_t action=AMotionEvent_getAction(event);
    int32_t masked=action & AMOTION_EVENT_ACTION_MASK;
    /* Bug-fix vs naive paste: ACTION_CANCEL has no meaningful pointer index;
       reset BOTH sticks instead of indexing a possibly-invalid pointer. */
    if(masked==AMOTION_EVENT_ACTION_CANCEL){
        stick_reset(&c->left); stick_reset(&c->right); return 1;
    }
    size_t count=AMotionEvent_getPointerCount(event);
    if(masked==AMOTION_EVENT_ACTION_DOWN||masked==AMOTION_EVENT_ACTION_POINTER_DOWN){
        int idx=(action & AMOTION_EVENT_ACTION_POINTER_INDEX_MASK)
                >> AMOTION_EVENT_ACTION_POINTER_INDEX_SHIFT;
        if(idx<0||(size_t)idx>=count) return 0;
        float px=AMotionEvent_getX(event,idx), py=AMotionEvent_getY(event,idx);
        VirtualStick *s=stick_for(c,px);
        if(s->active) return 0; /* half already claimed */
        s->pointerId=AMotionEvent_getPointerId(event,idx);
        s->active=true;
        s->anchorX=c->floatingOrigin?px:(px<c->screenW*0.5f?c->screenW*0.25f:c->screenW*0.75f);
        s->anchorY=c->floatingOrigin?py:c->screenH*0.75f;
        stick_update(c,s,px,py);
        return 1;
    }
    if(masked==AMOTION_EVENT_ACTION_MOVE){
        for(size_t i=0;i<count;i++){
            int32_t id=AMotionEvent_getPointerId(event,i);
            float px=AMotionEvent_getX(event,i), py=AMotionEvent_getY(event,i);
            if(c->left.active&&c->left.pointerId==id) stick_update(c,&c->left,px,py);
            if(c->right.active&&c->right.pointerId==id) stick_update(c,&c->right,px,py);
        }
        return 1;
    }
    if(masked==AMOTION_EVENT_ACTION_UP||masked==AMOTION_EVENT_ACTION_POINTER_UP){
        int idx=(action & AMOTION_EVENT_ACTION_POINTER_INDEX_MASK)
                >> AMOTION_EVENT_ACTION_POINTER_INDEX_SHIFT;
        if(idx<0||(size_t)idx>=count) return 0;
        int32_t id=AMotionEvent_getPointerId(event,idx);
        if(c->left.pointerId==id) stick_reset(&c->left);
        if(c->right.pointerId==id) stick_reset(&c->right);
        return 1;
    }
    return 0;
}
void TouchCtrl_Compute3DMove(const DualTouchController *c, float cameraYawRad,
                             float speed, float *outVelX, float *outVelZ){
    float forward=-c->left.y, strafe=c->left.x;
    float s=sinf(cameraYawRad), co=cosf(cameraYawRad); /* libm, VFPU equivalent */
    *outVelX=(forward*s+strafe*co)*speed;
    *outVelZ=(forward*co-strafe*s)*speed;
}
