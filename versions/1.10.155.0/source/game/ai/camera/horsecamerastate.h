#pragma once
#include "bsmain/bspointerhandle.h"
#include "game/ai/camera/thirdpersonstate.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class ButtonEvent;
class NiPoint2;
class TESCamera;
template <int T, int U> class BSUntypedPointerHandle;

class HorseCameraState : public ThirdPersonState {
public:
    HorseCameraState(TESCamera & arCamera, unsigned int auiID);
    virtual ~HorseCameraState() {}
    virtual void Begin();
    virtual void End();
    virtual bool GetFreeRotationMode() const;
    virtual void SetFreeRotationMode(bool, bool);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void ProcessWeaponDrawnChange(bool abDrawn);
    void SetMount(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahMount);
    void Init();
protected:
    virtual void HandleLookInput(const NiPoint2 & arInput);
    virtual void UpdateRotation();
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hMount;  // 0x138
    float fLastHorseHeading;  // 0x13c
    bool bAtMaxHorseAngle;  // 0x140
};
