#pragma once
#include "bsmain/bspointerhandle.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class ActiveEffect;
class Actor;
class ActorMagicCaster;
class BGSArtObject;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSFixedString;
class MagicItem;
class NiAVObject;
class NiNode;
class NiPoint3;
class ReferenceEffect;
class TESEffectShader;
class TESObjectREFR;
class TESObjectWEAP;
template <int T, int U> class BSUntypedPointerHandle;

class ReferenceEffectController {
public:
    virtual ~ReferenceEffectController();
    virtual void HandleEvent(const BSFixedString &);
    virtual float GetElapsedTime() const;
    virtual float GetScale() const;
    virtual void SwitchAttachedRoot(NiNode *, NiNode *);
    virtual const NiPoint3 & GetSourcePosition() const;
    virtual bool GetUseSourcePosition() const;
    virtual bool GetNoInitialFlare() const;
    virtual bool GetEffectPersists() const;
    virtual bool GetGoryVisuals() const;
    virtual void RemoveHitEffect(ReferenceEffect *);
    virtual TESObjectREFR * GetTargetReference() const = 0;
    virtual BGSArtObject * GetHitEffectArt() const = 0;
    virtual TESEffectShader * GetHitEffectShader() const = 0;
    virtual bool GetManagerHandlesSaveLoad() const = 0;
    virtual NiAVObject * GetAttachRoot() const;
    virtual float GetParticleAttachExtent();
    virtual bool GetUseParticleAttachExtent() const;
    virtual bool GetDoParticles() const;
    virtual bool GetParticlesUseLocalSpace() const;
    virtual bool GetUseRootWorldRotate() const;
    virtual bool GetIsRootActor() const;
    virtual bool GetClearWhenCellIsUnloaded() const;
    virtual bool EffectShouldFaceTarget() const;
    virtual TESObjectREFR * GetFacingTarget() const;
    virtual bool GetShaderUseParentCell() const;
    virtual bool EffectAttachesToCamera() const;
    virtual bool EffectRotatesWithCamera() const;
    virtual bool GetAllowTargetRoot() const;
    virtual bool IsReadyForAttach() const;
    virtual void SetWindPoint(const NiPoint3 &);
    virtual const NiPoint3 & GetWindPoint() const;
    virtual bool GetAllowNo3D() const;
protected:
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
};

class OwnedController : public ReferenceEffectController {
public:
    OwnedController(TESObjectREFR * apTarget, BGSArtObject * apShader, TESObjectREFR * apFacingTarget, NiAVObject * apAttachRootOverride);
    OwnedController(TESObjectREFR * apTarget, TESEffectShader * apShader, TESObjectREFR * apFacingTarget, NiAVObject * apAttachRootOverride);
    OwnedController();
    virtual TESObjectREFR * GetTargetReference() const;
    virtual BGSArtObject * GetHitEffectArt() const;
    virtual TESEffectShader * GetHitEffectShader() const;
    virtual bool EffectShouldFaceTarget() const;
    virtual TESObjectREFR * GetFacingTarget() const;
    virtual bool GetManagerHandlesSaveLoad() const;
    virtual NiAVObject * GetAttachRoot() const;
protected:
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    void SetAttachRootOverride(NiAVObject * apAttachRootOverride);
    void UpdateAttachRootOverride();
private:
    void SetTargetReference(TESObjectREFR * apTarget);
    TESEffectShader * pShader;  // 0x8
    BGSArtObject * pArt;  // 0x10
    NiPointer<NiAVObject> spAttachRootOverride;  // 0x18
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x20
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFacingTarget;  // 0x24
};

class OwnedCameraEffectController : public OwnedController {
public:
    OwnedCameraEffectController(TESEffectShader * apArt, bool abInheritRotation);
    OwnedCameraEffectController(BGSArtObject * apArt, bool abInheritRotation);
    OwnedCameraEffectController();
    virtual bool EffectAttachesToCamera() const;
    virtual bool EffectRotatesWithCamera() const;
    virtual bool GetClearWhenCellIsUnloaded() const;
protected:
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
private:
    bool bInheritRotation;  // 0x28
};

class ActiveEffectReferenceEffectController : public ReferenceEffectController {
public:
    ActiveEffectReferenceEffectController();
    virtual ~ActiveEffectReferenceEffectController();
    void SetTarget(TESObjectREFR * apTarget);
    void SetEffect(ActiveEffect * apEffect);
    virtual void HandleEvent(const BSFixedString & arEvent);
    virtual float GetElapsedTime() const;
    virtual float GetScale() const;
    virtual void SwitchAttachedRoot(NiNode * apFromNode, NiNode * apToNode);
    virtual const NiPoint3 & GetSourcePosition() const;
    virtual bool GetUseSourcePosition() const;
    virtual bool GetNoInitialFlare() const;
    virtual bool GetEffectPersists() const;
    virtual bool GetGoryVisuals() const;
    virtual void RemoveHitEffect(ReferenceEffect * apHitEffect);
    virtual TESObjectREFR * GetTargetReference() const;
    virtual BGSArtObject * GetHitEffectArt() const;
    virtual TESEffectShader * GetHitEffectShader() const;
    virtual bool GetManagerHandlesSaveLoad() const;
    virtual bool EffectShouldFaceTarget() const;
    virtual TESObjectREFR * GetFacingTarget() const;
    virtual void SetWindPoint(const NiPoint3 & aPoint);
    virtual const NiPoint3 & GetWindPoint() const;
    virtual bool GetAllowNo3D() const;
protected:
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
private:
    ActiveEffect * pEffect;  // 0x8
    NiPoint3 WindPoint;  // 0x10
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x1c
};

class WeaponEnchantmentController : public ReferenceEffectController {
public:
    WeaponEnchantmentController(ActorMagicCaster * apCaster, Actor * apTarget, MagicItem & arSpell);
    virtual ~WeaponEnchantmentController();
    virtual TESObjectREFR * GetTargetReference() const;
    virtual BGSArtObject * GetHitEffectArt() const;
    virtual TESEffectShader * GetHitEffectShader() const;
    virtual bool GetManagerHandlesSaveLoad() const;
    virtual NiAVObject * GetAttachRoot() const;
    virtual float GetParticleAttachExtent();
    virtual bool GetUseParticleAttachExtent() const;
    virtual bool GetDoParticles() const;
    virtual bool GetParticlesUseLocalSpace() const;
    virtual bool GetUseRootWorldRotate() const;
    virtual bool GetIsRootActor() const;
    virtual bool GetShaderUseParentCell() const;
    virtual bool GetAllowTargetRoot() const;
    virtual bool IsReadyForAttach() const;
private:
    void SetAttachRoot();
    ActorMagicCaster * pCaster;  // 0x8
    Actor * pTarget;  // 0x10
    TESEffectShader * pShader;  // 0x18
    BGSArtObject * pArt;  // 0x20
    NiAVObject * pAttachRoot;  // 0x28
    TESObjectWEAP * pLastWeapon;  // 0x30
    bool bFirstPerson;  // 0x38
};

class SkyEffectController : public ReferenceEffectController {
public:
    SkyEffectController();
    virtual ~SkyEffectController();
    virtual TESObjectREFR * GetTargetReference() const;
    virtual BGSArtObject * GetHitEffectArt() const;
    virtual TESEffectShader * GetHitEffectShader() const;
    virtual bool GetManagerHandlesSaveLoad() const;
    virtual bool EffectAttachesToCamera() const;
    virtual bool EffectRotatesWithCamera() const;
    virtual void RemoveHitEffect(ReferenceEffect * apHitEffect);
    virtual NiAVObject * GetAttachRoot() const;
};
