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
    void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
    TESObjectLIGH *pLight;
    BGSSoundDescriptorForm *pSound1;
    BGSSoundDescriptorForm *pSound2;
    BGSImpactDataSet *pImpactDataSet;
    TESBoundObject *pImpactPlacedObject;
    BGSProjectile *pSpawnProjectile;
    NiPoint3 ProjectileVector;
    float fProjectileSpread;
    unsigned int uiProjectileCount;
    float fForce;
    float fDamage;
    float fInnerRadius;
    float fOuterRadius;
    float fImageSpaceRadius;
    float fVerticalOffsetMult;
    unsigned int uiFlags;
    SOUND_LEVEL eSoundLevel;
    float fPlacedObjectFadeDelay;
    STAGGER_MAGNITUDE eStaggerMagnitude;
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
    BGSExplosionData *GetData();
    virtual void InitializeData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    virtual void Clone3D(TESObjectREFR *apRequester, NiPointer<NiAVObject> &arsp3d, bool aDeepCopy);
    virtual void UnClone3D(TESObjectREFR *apRequester);
    float GetForce() const { return Data.fForce; }
    float GetDamage() const { return Data.fDamage; }
    float GetVerticalOffsetMult() const { return Data.fVerticalOffsetMult; }
    TESObjectLIGH *GetLight() const { return Data.pLight; }
    BGSSoundDescriptorForm *GetSound1() const { return Data.pSound1; }
    BGSSoundDescriptorForm *GetSound2() const { return Data.pSound2; }
    float GetImageSpaceRadius() const { return Data.fImageSpaceRadius; }
    float GetInnerRadius() const { return Data.fInnerRadius; }
    float GetOuterRadius() const { return Data.fOuterRadius; }
    BGSImpactDataSet *GetImpactDataSet() const { return Data.pImpactDataSet; }
    SOUND_LEVEL GetSoundLevel() const;
    int GetSoundLevelValue() const;
    BGSProjectile *QSpawnProjectile() const { return Data.pSpawnProjectile; }
    const NiPoint3 &QProjectileVector() const { return Data.ProjectileVector; }
    float QProjectileSpread() const { return Data.fProjectileSpread; }
    unsigned int QProjectileCount() const { return Data.uiProjectileCount; }
    BGSExplosion::KnockDownMode GetKnockDownMode() const { return static_cast<KnockDownMode>((Data.uiFlags >> 2) & 3); }
    float GetPlacedObjectFadeDelay() const { return Data.fPlacedObjectFadeDelay; }
    STAGGER_MAGNITUDE QStaggerValue() const { return Data.eStaggerMagnitude; }
    void SetForce(float afValue);
    void SetDamage(float afValue);
    void SetVerticalOffsetMult(float afValue);
    void SetLight(TESObjectLIGH *apObject);
    void SetSound1(BGSSoundDescriptorForm *apObject);
    void SetSound2(BGSSoundDescriptorForm *apObject);
    void SetInnerRadius(float afValue);
    void SetOuterRadius(float);
    void SetImageSpaceRadius(float afValue);
    void SetImpactDataSet(BGSImpactDataSet *apObject);
    void SetSoundLevel(int aiLevel);
    void SetSpawnProjectile(BGSProjectile *apProjectile);
    void SetProjectileVector(const NiPoint3 &);
    void SetProjectileSpread(float afSpread);
    void SetProjectileCount(unsigned int auiCount);
    void SetKnockDownMode(BGSExplosion::KnockDownMode);
    void SetStaggerValue(STAGGER_MAGNITUDE);
    bool IsFlagSet(BGSExplosion::BGSExplosionFlags aeFlag) const { return (Data.uiFlags & aeFlag) != 0; }
    void SetFlag(BGSExplosion::BGSExplosionFlags aeFlag, bool abValue);
    bool QSkipUnderwaterTest() const { return (Data.uiFlags & 0x400) ? true : false; }
    BGSTextureSet *GetDecalTextureSet(unsigned int aehkMatType);
    BGSImpactData *GetImpactData(unsigned int aehkMatType);
    TESBoundObject *QImpactPlacedObject() const { return Data.pImpactPlacedObject; }
    void SetImpactPlacedObject(TESBoundObject *apObj);
    BGSExplosion::EXPLOSION_TYPE GetType() const { return static_cast<EXPLOSION_TYPE>((Data.uiFlags >> 7) & 1); }
    bool GetHandlesMagicFindTargets() const { return (Data.uiFlags >> 7) & 1; }
    void TestHavokLayer();
private:
    virtual void QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> &, IO_TASK_PRIORITY, QueuedFile *, const TBO_InstanceData *);
public:
    static const unsigned int uiTypeID = EXPL_ID;
private:
    BGSExplosionData Data;
};
