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
        BGSCameraShot::CAM_ACTION eCameraAction;  // 0x0
        BGSCameraShot::CAM_OBJECT eLocation;  // 0x4
        BGSCameraShot::CAM_OBJECT eTarget;  // 0x8
        unsigned int iFlags;  // 0xc
        float fPlayerTimeMult;  // 0x10
        float fTargetTimeMult;  // 0x14
        float fGlobalTimeMult;  // 0x18
        float fMaxTime;  // 0x1c
        float fMinTime;  // 0x20
        float fTargetPercentBetweenActors;  // 0x24
        float fNearTargetDistance;  // 0x28
        float fLocationSpring;  // 0x2c
        float fTargetSpring;  // 0x30
        float fRotationOffsetX;  // 0x34
        float fRotationOffsetY;  // 0x38
        float fRotationOffsetZ;  // 0x3c
    };
    BGSCameraShot();
    virtual ~BGSCameraShot();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void InitItemImpl();
    virtual bool Load(TESFile * apFile);
    TESCondition * GetConditions();
    float GetGlobalTimeMult() const;
    void SetGlobalTimeMult(float afVal);
    float GetPlayerTimeMult() const;
    void SetPlayerTimeMult(float afVal);
    float GetTargetTimeMult() const;
    void SetTargetTimeMult(float afVal);
    BGSCameraShot::CAM_OBJECT GetLocationObject() const;
    void SetLocationObject(BGSCameraShot::CAM_OBJECT aeVal);
    BGSCameraShot::CAM_OBJECT GetTargetObject() const;
    void SetTargetObject(BGSCameraShot::CAM_OBJECT aeVal);
    BGSCameraShot::CAM_ACTION GetCameraAction() const;
    void SetCameraAction(BGSCameraShot::CAM_ACTION aeVal);
    bool GetPosFollowsTarget() const;
    void SetPosFollowsTarget(bool);
    bool GetRotFollowsTarget() const;
    void SetRotFollowsTarget(bool);
    bool GetFollowsBone() const;
    void SetFollowsBone(bool);
    bool GetIsFirstPersonCamera() const;
    void SetIsFirstPersonCamera(bool);
    bool GetNoTracer() const;
    void SetNoTracer(bool);
    bool GetStartAtTimeZero() const;
    void SetStartAtTimeZero(bool);
    bool GetKeepLocationSpring() const;
    void SetKeepLocationSpring(bool);
    bool GetKeepTargetSpring() const;
    void SetKeepTargetSpring(bool);
    float GetMaxTime() const;
    void SetMaxTime(float afNewMax);
    float GetMinTime() const;
    void SetMinTime(float afNewMin);
    float GetTargetPercentBetweenActors() const;
    void SetTargetPercentBetweenActors(float afVal);
    float QNearTargetDistance() const;
    void SetNearTargetDistance(float afVal);
    unsigned int QFlags() const;
    void SetFlags(unsigned int auiNewFlags);
    void InitCamera(TESObjectREFR * apAttackerRef, TESObjectREFR * apTargetRef, float afPlaybackTimer, BGSCameraShot::CAM_USER aeCamUser, float afTargetOffscreenBorder, float afTargetOffscreenSpring);
    bool IsInitialized() const;
    void FreeCamera();
    void SetCameraLocation(NiAVObject * apLocation);
    void SetCameraTarget(NiAVObject * apTarget);
    void SetCameraLocationRef(TESObjectREFR * apRef);
    void SetCameraTargetRef(TESObjectREFR * apRef);
    void Update(float afTime, NiPoint3 amidGroundPoint);
    NiPoint3 GetTargetPos();
    NiAVObject * GetLocationNode() const;
    NiAVObject * GetTargetNode() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAttackerRef() const;
    NiAVObject * GetImagespaceTarget() const;
    static const NiPoint3 & QCurrentCameraPos();
    static float QCurrentLocationSpring();
    static float QCurrentLocationPitchSpring();
    static float QCurrentTargetSpring();
    static const NiPoint3 & QLocationRadiusAdjustment();
    static const NiPoint3 & QRotationOffset();
    static void ResetContext();
    static void ResetPath();
    static void SetEnableFOVChange(bool abEnable);
    static const unsigned int uiTypeID;
protected:
    static BGSCameraShotContext & rContext;
    BGSCameraShot::CAMERA_SHOT_DATA Data;  // 0x60
    TESCondition Conditions;  // 0xa0
};
