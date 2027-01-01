#pragma once
#include "bsmain/bspointerhandle.h"
#include "shared/tempeffects/bstempeffect.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class NiAVObject;
class NiPoint3;
class NiRTTI;
class ReferenceEffect;
class ReferenceEffectController;
class TESObjectREFR;
template <class T> class BSSimpleList;
template <int T, int U> class BSUntypedPointerHandle;

class ReferenceEffect : public BSTempEffect {
public:
    virtual bool Init();
    virtual void Suspend();
    virtual void Resume();
    virtual void Update3D();
    virtual void ClearTarget();
    virtual void UpdateParentCell(NiAVObject * apRoot);
    virtual void UpdatePosition();
    virtual NiAVObject * GetAttachRoot();
    virtual bool GetAttached() const;
protected:
    virtual void DetachImpl();
public:
    virtual const NiRTTI * GetRTTI() const;
    ReferenceEffect(ReferenceEffectController & arController);
    ReferenceEffect();
    virtual ~ReferenceEffect();
    static void SetUpdating(bool abVal);
    static bool QUpdating();
    static void InstantiateHitEffects(ReferenceEffectController & arController, BSSimpleList<ReferenceEffect *> * apList);
    static void InitializeTransientHitEffect(ReferenceEffect * apEffect, float afTime, bool abInterfaceEffect);
    static bool InitializeBipedAnimHitEffect(ReferenceEffect * apEffect);
    virtual bool Update(float afTimeDelta);
    virtual void Detach();
    virtual bool GetManagerHandlesSaveLoad() const;
    ReferenceEffectController * QController() const;
    void SetController(ReferenceEffectController * apController);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QTarget() const;
    Actor * GetTargetActor();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QAimAtTarget() const;
    bool CheckAge() const;
    bool GetFinished() const;
    void SetFinished(bool abFinished);
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual TEMP_EFFECT_TYPE GetType() const;
    virtual bool GetClearWhenCellIsUnloaded() const;
    static void GetAimVectorEndpoint(TESObjectREFR * apReference, NiPoint3 & arEndPointOut);
protected:
    virtual void HandleDeferredDeleteImpl();
    void ClearController();
    void SetOwnController(bool abOwn);
    bool QOwnController() const;
public:
    static const NiRTTI ms_RTTI;
protected:
    static bool bUpdating;
    ReferenceEffectController * pController;  // 0x30
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x38
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAimAtTarget;  // 0x3c
    bool bFinished;  // 0x40
    bool bOwnController;  // 0x41
};
