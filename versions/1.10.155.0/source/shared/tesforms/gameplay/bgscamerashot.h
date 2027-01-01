#pragma once
#include "shared/ai/tescondition.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesimagespacemodifiableform.h"
#include "shared/formcomponents/tesmodel.h"

class BGSCameraShotContext;
class NiAVObject;
class NiPoint3;
class TESFile;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <int T, int U> class BSUntypedPointerHandle;

class BGSCameraShot : public TESForm, public TESModel, public TESImageSpaceModifiableForm {
public:
    enum CAM_ZOOM {
        CZ_DEFAULT,
        CZ_DISABLE,
        CZ_SHOT_LIST,
    };
    enum CAM_USER {
        CAM_NONE,
        CAM_VATS,
        CAM_DIALOGUE,
    };
    enum CAM_OBJECT {
        CO_ATTACKER,
        CO_PROJECTILE,
        CO_TARGET,
        CO_LEAD_ACTOR,
        CO_COUNT,
    };
    enum CAM_ACTION {
        CA_SHOOT,
        CA_FLY,
        CA_HIT,
        CA_ZOOM,
        CA_COUNT,
    };
    struct CAMERA_SHOT_DATA {
        BGSCameraShot::CAM_ACTION eCameraAction;
        BGSCameraShot::CAM_OBJECT eLocation;
        BGSCameraShot::CAM_OBJECT eTarget;
        unsigned int iFlags;
        float fPlayerTimeMult;
        float fTargetTimeMult;
        float fGlobalTimeMult;
        float fMaxTime;
        float fMinTime;
        float fTargetPercentBetweenActors;
        float fNearTargetDistance;
        float fLocationSpring;
        float fTargetSpring;
        float fRotationOffsetX;
        float fRotationOffsetY;
        float fRotationOffsetZ;
    };
    BGSCameraShot();
    virtual ~BGSCameraShot();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void InitItemImpl();
    virtual bool Load(TESFile *apFile);
    TESCondition *GetConditions() { return &Conditions; }
    float GetGlobalTimeMult() const { return Data.fGlobalTimeMult; }
    void SetGlobalTimeMult(float afVal) { Data.fGlobalTimeMult = afVal; }
    float GetPlayerTimeMult() const { return Data.fPlayerTimeMult; }
    void SetPlayerTimeMult(float afVal) { Data.fPlayerTimeMult = afVal; }
    float GetTargetTimeMult() const { return Data.fTargetTimeMult; }
    void SetTargetTimeMult(float afVal) { Data.fTargetTimeMult = afVal; }
    BGSCameraShot::CAM_OBJECT GetLocationObject() const { return Data.eLocation; }
    void SetLocationObject(BGSCameraShot::CAM_OBJECT aeVal) { Data.eLocation = aeVal; }
    BGSCameraShot::CAM_OBJECT GetTargetObject() const { return Data.eTarget; }
    void SetTargetObject(BGSCameraShot::CAM_OBJECT aeVal) { Data.eTarget = aeVal; }
    BGSCameraShot::CAM_ACTION GetCameraAction() const { return Data.eCameraAction; }
    void SetCameraAction(BGSCameraShot::CAM_ACTION aeVal) { Data.eCameraAction = aeVal; }
    bool GetPosFollowsTarget() const { return (Data.iFlags & 0x1) ? true : false; }
    void SetPosFollowsTarget(bool);
    bool GetRotFollowsTarget() const { return (Data.iFlags & 0x2) ? true : false; }
    void SetRotFollowsTarget(bool);
    bool GetFollowsBone() const { return (Data.iFlags & 0x4) ? false : true; }
    void SetFollowsBone(bool);
    bool GetIsFirstPersonCamera() const { return (Data.iFlags & 0x8) ? true : false; }
    void SetIsFirstPersonCamera(bool);
    bool GetNoTracer() const { return (Data.iFlags & 0x10) ? true : false; }
    void SetNoTracer(bool);
    bool GetStartAtTimeZero() const { return (Data.iFlags & 0x20) ? true : false; }
    void SetStartAtTimeZero(bool);
    bool GetKeepLocationSpring() const { return (Data.iFlags >> 6) & 1; }
    void SetKeepLocationSpring(bool);
    bool GetKeepTargetSpring() const { return (Data.iFlags >> 7) & 1; }
    void SetKeepTargetSpring(bool);
    float GetMaxTime() const { return Data.fMaxTime; }
    void SetMaxTime(float afNewMax) { Data.fMaxTime = afNewMax; }
    float GetMinTime() const { return Data.fMinTime; }
    void SetMinTime(float afNewMin) { Data.fMinTime = afNewMin; }
    float GetTargetPercentBetweenActors() const { return Data.fTargetPercentBetweenActors; }
    void SetTargetPercentBetweenActors(float afVal) { Data.fTargetPercentBetweenActors = afVal; }
    float QNearTargetDistance() const { return Data.fNearTargetDistance; }
    void SetNearTargetDistance(float afVal) { Data.fNearTargetDistance = afVal; }
    unsigned int QFlags() const { return Data.iFlags; }
    void SetFlags(unsigned int auiNewFlags) { Data.iFlags = auiNewFlags; }
    void InitCamera(TESObjectREFR *apAttackerRef, TESObjectREFR *apTargetRef, float afPlaybackTimer, BGSCameraShot::CAM_USER aeCamUser, float afTargetOffscreenBorder, float afTargetOffscreenSpring);
    bool IsInitialized() const;
    void FreeCamera();
    void SetCameraLocation(NiAVObject *apLocation);
    void SetCameraTarget(NiAVObject *apTarget);
    void SetCameraLocationRef(TESObjectREFR *apRef);
    void SetCameraTargetRef(TESObjectREFR *apRef);
    void Update(float afTime, NiPoint3 amidGroundPoint);
    NiPoint3 GetTargetPos();
    NiAVObject *GetLocationNode() const;
    NiAVObject *GetTargetNode() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAttackerRef() const;
    NiAVObject *GetImagespaceTarget() const;
    static const NiPoint3 &QCurrentCameraPos();
    static float QCurrentLocationSpring();
    static float QCurrentLocationPitchSpring();
    static float QCurrentTargetSpring();
    static const NiPoint3 &QLocationRadiusAdjustment();
    static const NiPoint3 &QRotationOffset();
    static void ResetContext();
    static void ResetPath();
    static void SetEnableFOVChange(bool abEnable);
    static const unsigned int uiTypeID = CAMS_ID;
protected:
    static BGSCameraShotContext &rContext;
    BGSCameraShot::CAMERA_SHOT_DATA Data;
    TESCondition Conditions;
};
