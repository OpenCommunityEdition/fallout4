#pragma once
#include "bsmain/iomanagerdef.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/formcomponents/bgspreloadable.h"
#include "shared/formcomponents/tesenchantableform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/tesimagespacemodifiableform.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/tesforms/objects/tesobject.h"

class BGSImpactData;
class BGSImpactDataSet;
class BGSProjectile;
class BGSSoundDescriptorForm;
class BGSTextureSet;
class NiAVObject;
class NiPoint3;
class QueuedFile;
class TBO_InstanceData;
class TESBoundObject;
class TESFile;
class TESObjectLIGH;
class TESObjectREFR;
struct BGSExplosionData;
template <class T> class BSAutoQueuedResourceCollection;
template <class T> class NiPointer;
namespace AnimationSystemUtils { class TESModelAndAnimationHandles; }
namespace BSStreamer { class ScrapStreamer; }

struct BGSExplosionData {
    BGSExplosionData();
    void Initialize();
    void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
    TESObjectLIGH * pLight;  // 0x0
    BGSSoundDescriptorForm * pSound1;  // 0x8
    BGSSoundDescriptorForm * pSound2;  // 0x10
    BGSImpactDataSet * pImpactDataSet;  // 0x18
    TESBoundObject * pImpactPlacedObject;  // 0x20
    BGSProjectile * pSpawnProjectile;  // 0x28
    NiPoint3 ProjectileVector;  // 0x30
    float fProjectileSpread;  // 0x3c
    unsigned int uiProjectileCount;  // 0x40
    float fForce;  // 0x44
    float fDamage;  // 0x48
    float fInnerRadius;  // 0x4c
    float fOuterRadius;  // 0x50
    float fImageSpaceRadius;  // 0x54
    float fVerticalOffsetMult;  // 0x58
    unsigned int uiFlags;  // 0x5c
    SOUND_LEVEL eSoundLevel;  // 0x60
    float fPlacedObjectFadeDelay;  // 0x64
    STAGGER_MAGNITUDE eStaggerMagnitude;  // 0x68
};

class BGSExplosion : public TESBoundObject, public TESFullName, public TESModel, public TESEnchantableForm, public BGSPreloadable, public TESImageSpaceModifiableForm {
public:
    enum KnockDownMode {
        KNOCKS_DOWN_ACTORS_NEVER,
        KNOCKS_DOWN_ACTORS_ALWAYS,
        KNOCKS_DOWN_ACTORS_FORMULA,
        KNOCKS_DOWN_ACTORS_NPC,
    };
    enum EXPLOSION_TYPE {
        EXPLOSION_NORMAL,
        EXPLOSION_CHAIN,
        EXPLOSION_TYPE_COUNT,
    };
    enum BGSExplosionFlags {
        UNUSED = 1,
        USE_WORLD_ORIENTATION,
        KNOCKS_DOWN_ACTORS_MASK = 12,
        IGNORE_LOS = 16,
        PUSH_EXPLODED_REF_ONLY = 32,
        IGNORE_ISSWAP = 64,
        CHAIN = 128,
        NO_VIBRATION = 256,
        PERMANENT_REF = 512,
        SKIP_UNDERWATER_TEST = 0x400,
    };
    BGSExplosion();
    virtual ~BGSExplosion();
    BGSExplosionData * GetData();
    virtual void InitializeData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    virtual void Clone3D(TESObjectREFR * apRequester, NiPointer<NiAVObject> & arsp3d, bool aDeepCopy);
    virtual void UnClone3D(TESObjectREFR * apRequester);
    float GetForce() const;
    float GetDamage() const;
    float GetVerticalOffsetMult() const;
    TESObjectLIGH * GetLight() const;
    BGSSoundDescriptorForm * GetSound1() const;
    BGSSoundDescriptorForm * GetSound2() const;
    float GetImageSpaceRadius() const;
    float GetInnerRadius() const;
    float GetOuterRadius() const;
    BGSImpactDataSet * GetImpactDataSet() const;
    SOUND_LEVEL GetSoundLevel() const;
    int GetSoundLevelValue() const;
    BGSProjectile * QSpawnProjectile() const;
    const NiPoint3 & QProjectileVector() const;
    float QProjectileSpread() const;
    unsigned int QProjectileCount() const;
    BGSExplosion::KnockDownMode GetKnockDownMode() const;
    float GetPlacedObjectFadeDelay() const;
    STAGGER_MAGNITUDE QStaggerValue() const;
    void SetForce(float afValue);
    void SetDamage(float afValue);
    void SetVerticalOffsetMult(float afValue);
    void SetLight(TESObjectLIGH * apObject);
    void SetSound1(BGSSoundDescriptorForm * apObject);
    void SetSound2(BGSSoundDescriptorForm * apObject);
    void SetInnerRadius(float afValue);
    void SetOuterRadius(float);
    void SetImageSpaceRadius(float afValue);
    void SetImpactDataSet(BGSImpactDataSet * apObject);
    void SetSoundLevel(int aiLevel);
    void SetSpawnProjectile(BGSProjectile * apProjectile);
    void SetProjectileVector(const NiPoint3 &);
    void SetProjectileSpread(float afSpread);
    void SetProjectileCount(unsigned int auiCount);
    void SetKnockDownMode(BGSExplosion::KnockDownMode);
    void SetStaggerValue(STAGGER_MAGNITUDE);
    bool IsFlagSet(BGSExplosion::BGSExplosionFlags aeFlag) const;
    void SetFlag(BGSExplosion::BGSExplosionFlags aeFlag, bool abValue);
    bool QSkipUnderwaterTest() const;
    BGSTextureSet * GetDecalTextureSet(unsigned int aehkMatType);
    BGSImpactData * GetImpactData(unsigned int aehkMatType);
    TESBoundObject * QImpactPlacedObject() const;
    void SetImpactPlacedObject(TESBoundObject * apObj);
    BGSExplosion::EXPLOSION_TYPE GetType() const;
    bool GetHandlesMagicFindTargets() const;
    void TestHavokLayer();
private:
    virtual void QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> &, IO_TASK_PRIORITY, QueuedFile *, const TBO_InstanceData *);
public:
    static const unsigned int uiTypeID;
private:
    BGSExplosionData Data;  // 0xd8
};
