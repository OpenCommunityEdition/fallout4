#pragma once
#include "bsaudio/bssoundhandle.h"
#include "bscore/bstarray.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/magic/referenceeffect.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/bsmagicshaderparticles.h"
#include "shared/tempeffects/bstempeffect.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSEffectShaderData;
class BSTArrayHeapAllocator;
class BSTempEffect;
class NiAVObject;
class NiNode;
class NiRTTI;
class NiTexture;
class ReferenceEffectController;
class TESBoundObject;
class TESEffectShader;
class TESObjectREFR;
class TESTexture;
struct BSPackedTask;
template <class T, class U> class BSPointerHandle;
template <class T, class U> struct BSTTuple;
template <int T, int U> class BSUntypedPointerHandle;
namespace BSModelDB { struct DBTraits; }
namespace BSResource { template <class T, class U> class Entry; template <class T, class U> class RHandleType; template <class T> class EntryDB; }
namespace BSTextureDB { struct DBTraits; }

class ShaderReferenceEffect : public ReferenceEffect {
public:
    enum Flag {
        THIRD_PERSON,
        INTERFACE_EFFECT,
        RESTART,
        ALL_TEXTURES_AVAILABLE,
        PARTICLE_SHADERS_STARTED,
        SUSPENDED,
        DISALLOW_TARGET_ROOT,
    };
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    ShaderReferenceEffect(ReferenceEffectController &arController);
    ShaderReferenceEffect();
    virtual ~ShaderReferenceEffect();
    virtual bool Init();
    virtual bool Update(float afTimeDelta);
    virtual void UpdatePosition();
    virtual void Suspend();
    virtual void Resume();
    virtual void Update3D();
    TESEffectShader *GetEffectShader() { return pEffectData; }
    BSEffectShaderData *QEffectShaderData() const { return pEffectShaderData; }
    virtual void ClearTarget();
    float AnimateAlpha(float, float, float, float, float, float, float);
    float GetAlphaTimer();
    void SetAlphaTimer(float);
    virtual NiAVObject *Get3D() const;
    virtual NiAVObject *GetAttachRoot();
    virtual TEMP_EFFECT_TYPE GetType() const { return REFERENCE_EFFECT_SHADER; }
    virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    static void QueuedClear(const BSPackedTask &arTask);
    virtual bool IsInterfaceEffect() const { return IsFlagSet(INTERFACE_EFFECT); }
    virtual void SetInterfaceEffect(bool abInterfaceEffect) { SetFlag(INTERFACE_EFFECT, abInterfaceEffect); }
    bool IsFlagSet(ShaderReferenceEffect::Flag aeVal) const { return (uiFlags &(1 << aeVal)) != 0; }

    void SetFlag(ShaderReferenceEffect::Flag aeVal, bool abVal) {
        if (abVal)
            uiFlags |= 1 << aeVal;
        else
            uiFlags &= ~(1 << aeVal);
    }

    virtual void Push();
    virtual void Pop();
    virtual bool GetStackable() const;
    virtual bool GetStackableMatch(BSTempEffect *apMatch) const;
protected:
    virtual void DetachImpl();
private:
    void ClearTextureRequests();
    void RequestTexture(TESTexture *apTexture, NiPointer<NiTexture> *aspTexture, bool abSRGB);
    void RequestTextures();
    bool CheckTextures();
    void StartParticleShaders();
    bool QIsPushed() const { return uiPushCount != 0; }
    static void ClearEffectShaderData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget, BSEffectShaderData *apData,
                                      TESEffectShader *apShader, NiAVObject *apAttachRoot);
public:
    static const NiRTTI ms_RTTI;
private:
    BSMagicShaderParticles Particles;
    BSTArray<BSTTuple<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> >, NiPointer<NiTexture> *>, BSTArrayHeapAllocator> TextureRequestA;
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> AddOnObjects;
    BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> >, BSTArrayHeapAllocator> ModelHandlesA;
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> TargetArray;
    BSSoundHandle hSoundHandle;
    NiPointer<NiTexture> spTextureShaderTexture;
    NiPointer<NiTexture> spTextureBlockOutTexture;
    NiPointer<NiTexture> spTexturePaletteTexture;
    TESBoundObject *pWornObject;
    TESEffectShader *pEffectData;
    BSEffectShaderData *pEffectShaderData;
    NiPointer<NiAVObject> spLastRootNode;
    float fAlphaTimer;
    float fAddonAlpha;
    float fAddonScale;
    float fEffectShaderAge;
    unsigned int uiFlags;
    unsigned int uiPushCount;
};
