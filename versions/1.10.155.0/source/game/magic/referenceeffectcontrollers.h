#pragma once
#include "bscore/bsassert.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\magic\\ReferenceEffectControllers.h"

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
    virtual const NiPoint3 &GetSourcePosition() const;
    virtual bool GetUseSourcePosition() const;
    virtual bool GetNoInitialFlare() const;
    virtual bool GetEffectPersists() const;
    virtual bool GetGoryVisuals() const;
    virtual void RemoveHitEffect(ReferenceEffect *);
    virtual TESObjectREFR *GetTargetReference() const = 0;
    virtual BGSArtObject *GetHitEffectArt() const = 0;
    virtual TESEffectShader *GetHitEffectShader() const = 0;
    virtual bool GetManagerHandlesSaveLoad() const = 0;
    virtual NiAVObject *GetAttachRoot() const;
    virtual float GetParticleAttachExtent();
    virtual bool GetUseParticleAttachExtent() const;
    virtual bool GetDoParticles() const;
    virtual bool GetParticlesUseLocalSpace() const;
    virtual bool GetUseRootWorldRotate() const;
    virtual bool GetIsRootActor() const;
    virtual bool GetClearWhenCellIsUnloaded() const;
    virtual bool EffectShouldFaceTarget() const;
    virtual TESObjectREFR *GetFacingTarget() const;
    virtual bool GetShaderUseParentCell() const;
    virtual bool EffectAttachesToCamera() const;
    virtual bool EffectRotatesWithCamera() const;
    virtual bool GetAllowTargetRoot() const;
    virtual bool IsReadyForAttach() const;
    virtual void SetWindPoint(const NiPoint3 &);
    virtual const NiPoint3 &GetWindPoint() const;
    virtual bool GetAllowNo3D() const;
#ifdef BETAVERSION
    virtual void GetTypeName(BSFixedString &arOut);
#endif
protected:
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
};

class OwnedController : public ReferenceEffectController {
public:
    OwnedController(TESObjectREFR *apTarget, BGSArtObject *apShader, TESObjectREFR *apFacingTarget, NiAVObject *apAttachRootOverride)
        : pShader(nullptr), pArt(apShader), spAttachRootOverride(apAttachRootOverride) {
        hFacingTarget = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apFacingTarget);
        SetTargetReference(apTarget);
        UpdateAttachRootOverride();
    }

    OwnedController(TESObjectREFR *apTarget, TESEffectShader *apShader, TESObjectREFR *apFacingTarget, NiAVObject *apAttachRootOverride)
        : pShader(apShader), pArt(nullptr), spAttachRootOverride(apAttachRootOverride) {
        hFacingTarget = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apFacingTarget);
        SetTargetReference(apTarget);
        UpdateAttachRootOverride();
    }

    OwnedController() : pShader(nullptr), pArt(nullptr), hFacingTarget(BSUntypedPointerHandle<21, 5>::hNull) {}
    virtual TESObjectREFR *GetTargetReference() const;
    virtual BGSArtObject *GetHitEffectArt() const;
    virtual TESEffectShader *GetHitEffectShader() const;
    virtual bool EffectShouldFaceTarget() const;
    virtual TESObjectREFR *GetFacingTarget() const;
    virtual bool GetManagerHandlesSaveLoad() const;
    virtual NiAVObject *GetAttachRoot() const;
#ifdef BETAVERSION
    virtual void GetTypeName(BSFixedString &arOut);
#endif
protected:
    virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    void SetAttachRootOverride(NiAVObject *apAttachRootOverride) { spAttachRootOverride = apAttachRootOverride; }
    void UpdateAttachRootOverride();
private:
    void SetTargetReference(TESObjectREFR *apTarget);
    TESEffectShader *pShader;
    BGSArtObject *pArt;
    NiPointer<NiAVObject> spAttachRootOverride;
    BSPointerHandle<TESObjectREFR> hTarget;
    BSPointerHandle<TESObjectREFR> hFacingTarget;
};

class OwnedCameraEffectController : public OwnedController {
public:
    OwnedCameraEffectController(TESEffectShader *apArt, bool abInheritRotation) : bInheritRotation(false) {
        BSASSERT(261, false, "Cannot create ShaderReferenceEffect that attaches to the camera.");
    }

    OwnedCameraEffectController(BGSArtObject *apArt, bool abInheritRotation);
    OwnedCameraEffectController() : bInheritRotation(false) {}
    virtual bool EffectAttachesToCamera() const;
    virtual bool EffectRotatesWithCamera() const;
    virtual bool GetClearWhenCellIsUnloaded() const;
#ifdef BETAVERSION
    virtual void GetTypeName(BSFixedString &arOut);
#endif
protected:
    virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
private:
    bool bInheritRotation;
};

class ActiveEffectReferenceEffectController : public ReferenceEffectController {
public:
    ActiveEffectReferenceEffectController() : pEffect(nullptr), WindPoint(NiPoint3::ZERO) {}
    virtual ~ActiveEffectReferenceEffectController();
    void SetTarget(TESObjectREFR *apTarget);
    void SetEffect(ActiveEffect *apEffect) { pEffect = apEffect; }
    virtual void HandleEvent(const BSFixedString &arEvent);
    virtual float GetElapsedTime() const;
    virtual float GetScale() const;
    virtual void SwitchAttachedRoot(NiNode *apFromNode, NiNode *apToNode);
    virtual const NiPoint3 &GetSourcePosition() const;
    virtual bool GetUseSourcePosition() const;
    virtual bool GetNoInitialFlare() const;
    virtual bool GetEffectPersists() const;
    virtual bool GetGoryVisuals() const;
    virtual void RemoveHitEffect(ReferenceEffect *apHitEffect);
    virtual TESObjectREFR *GetTargetReference() const;
    virtual BGSArtObject *GetHitEffectArt() const;
    virtual TESEffectShader *GetHitEffectShader() const;
    virtual bool GetManagerHandlesSaveLoad() const;
    virtual bool EffectShouldFaceTarget() const;
    virtual TESObjectREFR *GetFacingTarget() const;
    virtual void SetWindPoint(const NiPoint3 &aPoint);
    virtual const NiPoint3 &GetWindPoint() const;
    virtual bool GetAllowNo3D() const;
#ifdef BETAVERSION
    virtual void GetTypeName(BSFixedString &arOut);
#endif
protected:
    virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
private:
    ActiveEffect *pEffect;
    NiPoint3 WindPoint;
    BSPointerHandle<TESObjectREFR> hTarget;
};

class WeaponEnchantmentController : public ReferenceEffectController {
public:
    WeaponEnchantmentController(ActorMagicCaster *apCaster, Actor *apTarget, MagicItem &arSpell);
    virtual ~WeaponEnchantmentController();
    virtual TESObjectREFR *GetTargetReference() const;
    virtual BGSArtObject *GetHitEffectArt() const;
    virtual TESEffectShader *GetHitEffectShader() const;
    virtual bool GetManagerHandlesSaveLoad() const;
    virtual NiAVObject *GetAttachRoot() const;
    virtual float GetParticleAttachExtent();
    virtual bool GetUseParticleAttachExtent() const;
    virtual bool GetDoParticles() const;
    virtual bool GetParticlesUseLocalSpace() const;
    virtual bool GetUseRootWorldRotate() const;
    virtual bool GetIsRootActor() const;
    virtual bool GetShaderUseParentCell() const;
    virtual bool GetAllowTargetRoot() const;
    virtual bool IsReadyForAttach() const;
#ifdef BETAVERSION
    virtual void GetTypeName(BSFixedString &arOut);
#endif
private:
    void SetAttachRoot();
    ActorMagicCaster *pCaster;
    Actor *pTarget;
    TESEffectShader *pShader;
    BGSArtObject *pArt;
    NiAVObject *pAttachRoot;
    TESObjectWEAP *pLastWeapon;
    bool bFirstPerson;
};

class SkyEffectController : public ReferenceEffectController {
public:
    SkyEffectController() {}
    virtual ~SkyEffectController();
    virtual TESObjectREFR *GetTargetReference() const;
    virtual BGSArtObject *GetHitEffectArt() const;
    virtual TESEffectShader *GetHitEffectShader() const;
    virtual bool GetManagerHandlesSaveLoad() const;
    virtual bool EffectAttachesToCamera() const;
    virtual bool EffectRotatesWithCamera() const;
    virtual void RemoveHitEffect(ReferenceEffect *apHitEffect);
    virtual NiAVObject *GetAttachRoot() const;
#ifdef BETAVERSION
    virtual void GetTypeName(BSFixedString &arOut);
#endif
};
