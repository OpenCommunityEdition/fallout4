#pragma once
#include "bsaudio/bssoundhandle.h"
#include "bscore/bstarray.h"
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
    virtual const NiRTTI * GetRTTI() const;
    ShaderReferenceEffect(ReferenceEffectController & arController);
    ShaderReferenceEffect();
    virtual ~ShaderReferenceEffect();
    virtual bool Init();
    virtual bool Update(float afTimeDelta);
    virtual void UpdatePosition();
    virtual void Suspend();
    virtual void Resume();
    virtual void Update3D();
    TESEffectShader * GetEffectShader();
    BSEffectShaderData * QEffectShaderData() const;
    virtual void ClearTarget();
    float AnimateAlpha(float, float, float, float, float, float, float);
    float GetAlphaTimer();
    void SetAlphaTimer(float);
    virtual NiAVObject * Get3D() const;
    virtual NiAVObject * GetAttachRoot();
    virtual TEMP_EFFECT_TYPE GetType() const;
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    static void QueuedClear(const BSPackedTask & arTask);
    virtual bool IsInterfaceEffect() const;
    virtual void SetInterfaceEffect(bool abInterfaceEffect);
    bool IsFlagSet(ShaderReferenceEffect::Flag aeVal) const;
    void SetFlag(ShaderReferenceEffect::Flag aeVal, bool abVal);
    virtual void Push();
    virtual void Pop();
    virtual bool GetStackable() const;
    virtual bool GetStackableMatch(BSTempEffect * apMatch) const;
protected:
    virtual void DetachImpl();
private:
    void ClearTextureRequests();
    void RequestTexture(TESTexture * apTexture, NiPointer<NiTexture> * aspTexture, bool abSRGB);
    void RequestTextures();
    bool CheckTextures();
    void StartParticleShaders();
    bool QIsPushed() const;
    static void ClearEffectShaderData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget, BSEffectShaderData * apData, TESEffectShader * apShader, NiAVObject * apAttachRoot);
public:
    static const NiRTTI ms_RTTI;
private:
    BSMagicShaderParticles Particles;  // 0x48
    BSTArray<BSTTuple<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> >, NiPointer<NiTexture> *>, BSTArrayHeapAllocator> TextureRequestA;  // 0x68
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> AddOnObjects;  // 0x80
    BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> >, BSTArrayHeapAllocator> ModelHandlesA;  // 0x98
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> TargetArray;  // 0xb0
    BSSoundHandle hSoundHandle;  // 0xc8
    NiPointer<NiTexture> spTextureShaderTexture;  // 0xd0
    NiPointer<NiTexture> spTextureBlockOutTexture;  // 0xd8
    NiPointer<NiTexture> spTexturePaletteTexture;  // 0xe0
    TESBoundObject * pWornObject;  // 0xe8
    TESEffectShader * pEffectData;  // 0xf0
    BSEffectShaderData * pEffectShaderData;  // 0xf8
    NiPointer<NiAVObject> spLastRootNode;  // 0x100
    float fAlphaTimer;  // 0x108
    float fAddonAlpha;  // 0x10c
    float fAddonScale;  // 0x110
    float fEffectShaderAge;  // 0x114
    unsigned int uiFlags;  // 0x118
    unsigned int uiPushCount;  // 0x11c
};
