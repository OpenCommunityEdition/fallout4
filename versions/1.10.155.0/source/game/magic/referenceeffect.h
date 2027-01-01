#pragma once
#include "game/magic/referenceeffectcontrollers.h"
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
    virtual bool Init() { return false; }
    virtual void Suspend();
    virtual void Resume();
    virtual void Update3D();
    virtual void ClearTarget();
    virtual void UpdateParentCell(NiAVObject *apRoot);
    virtual void UpdatePosition() {}
    virtual NiAVObject *GetAttachRoot();
    virtual bool GetAttached() const;
protected:
    virtual void DetachImpl();
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    ReferenceEffect(ReferenceEffectController &arController);
    ReferenceEffect();
    virtual ~ReferenceEffect();
    static void SetUpdating(bool abVal) { bUpdating = abVal; }
    static bool QUpdating();

    template <class EffectForm, class HitEffect>
    static HitEffect *InstantiateTransientHitEffect(TESObjectREFR *apTarget, EffectForm *apForm, float afTime, TESObjectREFR *apFacingTarget,
                                                    bool abAttachToCamera, bool abInheritRotation, NiAVObject *apAttachRootOverride,
                                                    bool abInterfaceEffect) {
        OwnedController *pController = abAttachToCamera
                                           ? new OwnedCameraEffectController(apForm, abInheritRotation)
                                           : new OwnedController(apTarget, apForm, apFacingTarget, apAttachRootOverride);
        HitEffect *pEffect = new HitEffect(*pController);
        InitializeTransientHitEffect(pEffect, afTime, abInterfaceEffect);
        return pEffect;
    }

    template <class EffectForm, class HitEffect>
    static HitEffect *InstantiateBipedAnimHitEffect(TESObjectREFR *apTarget, EffectForm *apForm) {
        HitEffect *pEffect = new HitEffect(*new OwnedController(apTarget, apForm, nullptr, nullptr));
        if (!InitializeBipedAnimHitEffect(pEffect)) {
            delete pEffect;
            pEffect = nullptr;
        }
        return pEffect;
    }

    static void InstantiateHitEffects(ReferenceEffectController &arController, BSSimpleList<ReferenceEffect *> *apList);
    static void InitializeTransientHitEffect(ReferenceEffect *apEffect, float afTime, bool abInterfaceEffect);
    static bool InitializeBipedAnimHitEffect(ReferenceEffect *apEffect);
    virtual bool Update(float afTimeDelta);
    virtual void Detach();
    virtual bool GetManagerHandlesSaveLoad() const { return pController ? pController->GetManagerHandlesSaveLoad() : true; }
    ReferenceEffectController *QController() const { return pController; }
    void SetController(ReferenceEffectController *apController) { pController = apController; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QTarget() const;
    Actor *GetTargetActor();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QAimAtTarget() const;
    bool CheckAge() const;
    bool GetFinished() const;
    void SetFinished(bool abFinished) { bFinished = abFinished; }
    virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    virtual TEMP_EFFECT_TYPE GetType() const { return REFERENCE_EFFECT_DEFAULT; }
    virtual bool GetClearWhenCellIsUnloaded() const { return pController ? pController->GetClearWhenCellIsUnloaded() : true; }
    static void GetAimVectorEndpoint(TESObjectREFR *apReference, NiPoint3 &arEndPointOut);
protected:
    virtual void HandleDeferredDeleteImpl();
    void ClearController();
    void SetOwnController(bool abOwn) { bOwnController = abOwn; }
    bool QOwnController() const { return bOwnController; }
public:
    static const NiRTTI ms_RTTI;
protected:
    static bool bUpdating;
    ReferenceEffectController *pController;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAimAtTarget;
    bool bFinished;
    bool bOwnController;
};
