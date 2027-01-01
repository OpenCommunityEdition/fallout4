#pragma once
#include "bsaudio/bssoundhandle.h"
#include "bscore/bsautolock.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/hknpuniquebodyidhitcollector.h"
#include "bsmain/bspointerhandle.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/tesobjectrefr.h"

class Actor;
class ActorCause;
class ActorValueInfo;
class BGSExplosion;
class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class BGSSaveFormBuffer;
class BGSSaveGameBuffer;
class BGSSoundDescriptorForm;
class BSPrecisionTimer;
class BSSoundHandle;
class BSTArrayHeapAllocator;
class EffectItem;
class Explosion;
class IExplosionFactory;
class MagicCaster;
class MagicItem;
class NiLight;
class NiNode;
class NonActorMagicCaster;
class TESObjectCELL;
class TESObjectREFR;
class bhkNPCollisionObject;
struct SpawnExplosionData;
template <class T, int U> class ConcreteExplosionFactory;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerGamebryoRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace BSModelDB { struct DBTraits; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }

struct SpawnExplosionData {
    SpawnExplosionData()
        : pExplosionBase(0), pCell(0), pOwnerRef(0), pExplodedRef(0), pSpawnRef(0), pSpell(0), pEffect(0), pCaster(0), fScale(1.0f) {}
    BGSExplosion * pExplosionBase;  // 0x0
    TESObjectCELL * pCell;  // 0x8
    TESObjectREFR * pOwnerRef;  // 0x10
    TESObjectREFR * pExplodedRef;  // 0x18
    TESObjectREFR * pSpawnRef;  // 0x20
    MagicItem * pSpell;  // 0x28
    EffectItem * pEffect;  // 0x30
    MagicCaster * pCaster;  // 0x38
    NiPoint3 Origin;  // 0x40
    NiMatrix3 Rotation;  // 0x50
    float fScale;  // 0x80
};

class IExplosionFactory {
public:
    virtual ~IExplosionFactory() {}
    virtual Explosion * Create(SpawnExplosionData &) = 0;
    IExplosionFactory() {}
    static IExplosionFactory * GetFactory(unsigned char aucType);
    static void RegisterFactory(unsigned char aucType, IExplosionFactory * apFactory);
    static void UnregisterFactory(unsigned char aucType);
};

template <class T, int U>
class ConcreteExplosionFactory : public IExplosionFactory {
    ConcreteExplosionFactory(const ConcreteExplosionFactory<T, U> &);

public:
    ConcreteExplosionFactory() { RegisterFactory(U, this); }
    virtual ~ConcreteExplosionFactory() { UnregisterFactory(U); }
    virtual Explosion *Create(SpawnExplosionData &arData) { return new T(arData); }

private:
    ConcreteExplosionFactory<T, U> & operator=(const ConcreteExplosionFactory<T, U> &);
};

class Explosion : public TESObjectREFR {
public:
    enum Flags {
        DECALS_PLACED = 1,
        TARGETS_FOUND,
        TARGETS_PROCESSED = 4,
        FORCES_APPLIED = 8,
        IGNORE_IS_SWAP = 16,
        UNDERWATER = 32,
        INITIALIZED = 64,
        NON_HOSTILE = 128,
        WATER_TEST_DONE = 256,
        SOUND_TEST_DONE = 512,
    };
    struct ExplodedLimb {
        ExplodedLimb(BGSBodyPartDefs::LIMB_ENUM aeLimb, const ActorValueInfo * apLimbCondition, float afDistance)
            : eLimb(aeLimb), pLimbCondition(apLimbCondition), fDistance(afDistance) {}
        BGSBodyPartDefs::LIMB_ENUM eLimb;  // 0x0
        const ActorValueInfo * pLimbCondition;  // 0x8
        float fDistance;  // 0x10
    };
    class ExplosionTarget {
    public:
        enum EXPLOSION_TARGET_FLAGS {
            ET_HITWEAKPOINT = 1,
            ET_MOBILE,
            ET_PROCESSED = 4,
            ET_PROCESSED_LIMBS = 8,
        };
        ExplosionTarget() : uiFlags(0), fHitFromExplosionSqrLen(FLT_MAX) {}
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QReference() const { return hRef; }
        bool QHitWeakPoint() const { return uiFlags & 1; }
        bool QMobile() const { return (uiFlags >> 1) & 1; }
        bool QProcessed() const { return (uiFlags >> 2) & 1; }
        bool QProcessedLimbs() const { return (uiFlags >> 3) & 1; }
        float QHitFromExplosionSqrLen() const { return fHitFromExplosionSqrLen; }

        void SetHitWeakPoint(bool abTF) {
            if (abTF)
                uiFlags |= 1;
            else
                uiFlags &= ~1;
        }

        void SetMobile(bool abTF) {
            if (abTF)
                uiFlags |= 2;
            else
                uiFlags &= ~2;
        }

        void SetProcessed(bool abTF) {
            if (abTF)
                uiFlags |= 4;
            else
                uiFlags &= ~4;
        }

        void SetProcessedLimbs(bool abTF) {
            if (abTF)
                uiFlags |= 8;
            else
                uiFlags &= ~8;
        }

        void SetHitFromExplosionSqrLen(float afHitFromExplosionSqrLen) { fHitFromExplosionSqrLen = afHitFromExplosionSqrLen; }
    protected:
        BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator> & QLimbArray() { return LimbArray; }
        void SetReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) { hRef = ahRef; }
    private:
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x0
        unsigned int uiFlags;  // 0x4
        float fHitFromExplosionSqrLen;  // 0x8
        BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator> LimbArray;  // 0x10
    };
    class Manager : public BSTSingletonSDM<Explosion::Manager, BSTSingletonSDMOpStaticBuffer> {
    public:
        struct TransientRefData {
            TransientRefData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, float afDelay)
                : hRef(ahRef), fDelay(afDelay) {}
            TransientRefData() : hRef(BSUntypedPointerHandle<>::hNull), fDelay(0.0f) {}
            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x0
            float fDelay;  // 0x4
        };
        Manager() {}
        ~Manager() {}
        void Add(Explosion * apExplosion);
        void Remove(Explosion * apExplosion);
        void RemoveAll();
        void AddTransientRef(TESObjectREFR & arRef, float afDelay);
        void Update(float afSecondsElapsed);
        void Update();
        void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer);
        void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
        void Revert();

        template <class T>
        void ForEach(T &functor) {
            BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> lock(ManagerLock);
            listData.ForEach(functor);
        }

    private:

        void RemoveAt(unsigned int auiIndex) {
            if (auiIndex < listData.QSize())
                RemoveAtChecked(auiIndex);
        }

        void RemoveAtChecked(unsigned int auiIndex);
    protected:
        BSSpinLock ManagerLock;  // 0x4
        BSTArray<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> listData;  // 0x10
        BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator> TransientRefA;  // 0x28
    };
    typedef BSTSmallArray<BSSoundHandle, 4> SoundHandleArray;
    virtual void Initialize();
    virtual void Update(float afDelta);
    virtual void FindTargets();
    Explosion(SpawnExplosionData & arData);
    Explosion();
    virtual ~Explosion();
    static Explosion * SpawnExplosion(SpawnExplosionData & arData);
    void Kill();
    void Init3D();
    virtual void InitHavok();
    void AttachDistant();
    void ProcessMovement(float);
    BGSExplosion * GetExplosionBase();
    virtual bool GetAllowPromoteToPersistent() const;
    virtual const Explosion * IsExplosion() const;
    virtual Explosion * IsExplosion();
    bool IsDistant() const;
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    float QAge() const { return fAge; }
    float QLifetime() const { return BSMAX(f3dLifetime, fAudioLifetime); }
    float QInnerRadius() const { return fInnerRadius; }
    float QOuterRadius() const { return fOuterRadius; }
    float QImageSpaceRadius() const { return fImageSpaceRadius; }
    float GetDamage();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QOwner() const { return hOwner; }
    Actor * GetOwnerActor() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QExplodedRef() const { return hExplodedRef; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QCreatedRef() const { return hCreatedRef; }
    BGSObjectInstanceT<TESObjectWEAP> QWeaponSource() const { return WeaponSource; }
    virtual ActorCause * GetActorCause() const;
    void SetAge(float);
    void SetImageSpaceRadius(float);
    void SetOwner(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwner) { hOwner = ahOwner; }
    void SetExplodedRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahObject) { hExplodedRef = ahObject; }
    void SetCreatedRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);
    void SetWeaponSource(const BGSObjectInstanceT<TESObjectWEAP> &arSource) { WeaponSource = arSource; }
    virtual void SetActorCause(ActorCause * apActorCause);
    Explosion::ExplosionTarget * AddTarget(TESObjectREFR * apTargetRef, bool abWeakPoint, bool abMobile, float afHitFromExplosionSqrLen);
    void ProcessTargets();
    void ApplyForces();
    void ApplyImpactDecals();
    static bool RunLOSPick(const Explosion *, const NiPoint3A &, TESObjectREFR *, const NiPoint3A &, const NiPoint3A &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);
    void PushActor(Actor * apTargetActor, float afExplosionPower);
    bool AddSound(const BGSSoundDescriptorForm & arSound);
    bool StartSounds();
    void StopSounds();
    void UpdateAudioLifetime();
    void AttachLight();
    void UpdateLight();
    void DetachLight();
    void SetNormal(const NiPoint3A &aNorm) { ClosestPointNormal = aNorm; }
    const BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator> * GetAffectedLimbArray(TESObjectREFR * apTarget);
    virtual MagicCaster * GetMagicCaster(MagicSystem::CastingSource);
    virtual void Release3DRelatedData();
    bool TestExplosionUnderWater();
    bool IsFlagSet(Explosion::Flags aeFlag) const { return (uiFlags & aeFlag) != 0; }

    void SetFlag(Explosion::Flags aeFlag, bool abValue) {
        if (abValue)
            uiFlags |= aeFlag;
        else
            uiFlags &= ~aeFlag;
    }

    virtual bool OnAddCellPerformQueueReference(TESObjectCELL &) const;
protected:
    bool GetExplosionArtReady();
    void PushBody(bhkNPCollisionObject * apColObj);
private:
    bool CheckInit3D();
    void AddLimbTarget(Explosion::ExplosionTarget & arTarget, const Explosion::ExplodedLimb & arLimb);
public:
    static BSPrecisionTimer DebrisTimer;
private:
    static const unsigned int uiMaxExpectedSounds;
    hknpClosestUniqueBodyIdHitCollector Collector;  // 0x110
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > hExplosionDBHandle;  // 0x520
    float fAge;  // 0x528
    float f3dLifetime;  // 0x52c
    float fAudioLifetime;  // 0x530
    float fBuildTime;  // 0x534
    float fInnerRadius;  // 0x538
    float fOuterRadius;  // 0x53c
    float fImageSpaceRadius;  // 0x540
    float fDamageMult;  // 0x544
    BSSimpleList<Explosion::ExplosionTarget *> TargetList;  // 0x548
    BSTSmallArray<BSSoundHandle, 4> SoundHandleA;  // 0x558
    NiPointer<NiLight> spLight;  // 0x588
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;  // 0x590
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hExplodedRef;  // 0x594
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCreatedRef;  // 0x598
    BSTSmartPointer<ActorCause, BSTSmartPointerGamebryoRefCount> spActorCause;  // 0x5a0
    NonActorMagicCaster * pCaster;  // 0x5a8
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;  // 0x5b0
    int iFrameCount;  // 0x5c0
    NiPoint3A ClosestPoint;  // 0x5d0
    NiPoint3A ClosestPointNormal;  // 0x5e0
    float fCalculatedDamage;  // 0x5f0
    float fScale;  // 0x5f4
    unsigned int uiFlags;  // 0x5f8
};
