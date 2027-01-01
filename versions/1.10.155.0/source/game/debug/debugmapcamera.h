#pragma once
#include "bscore/bstsingleton.h"
#include "bsdevices/bsinputevent.h"
#include "game/ai/camera/vatscamera.h"
#include "game/ai/camera/worldcamera.h"

class TESWeather;

class DebugMapCamera : public BSTSingletonSDM<DebugMapCamera, BSTSingletonSDMOpStaticBuffer> {
public:
    struct InputHandler : public BSInputEventSingleUser {
    private:
        InputHandler(const InputHandler &);
    public:
        InputHandler() : pCamera(0) {}
        virtual bool ShouldHandleEvent(const InputEvent *apEvent);
        virtual void HandleEvent(const ButtonEvent *apEvent);
        virtual void HandleEvent(const ThumbstickEvent *apEvent);
        virtual void HandleEvent(const MouseMoveEvent *apEvent);
        void SetCamera(WorldCamera *apCamera) { pCamera = apCamera; }
    private:
        const InputHandler &operator=(const InputHandler &);
        WorldCamera *pCamera;
    };
    DebugMapCamera();
    ~DebugMapCamera();
    void Activate();
    void Deactivate();
    bool QIsActive() const { return bIsActive; }
    void Update();
private:
    InputHandler Handler;
    WorldCamera Camera;
    TESWeather *pPreviousWeather;
    int iPreviousSkyMode;
    float fPreviousMapCameraMinHeight;
    bool bTreesCulled;
    bool bLODCulled;
    bool bFirstPersonCulled;
    bool bIsActive;
};
