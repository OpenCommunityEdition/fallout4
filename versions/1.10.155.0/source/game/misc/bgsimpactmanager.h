#pragma once
#include <float.h>
#include "bsaudio/bssoundhandle.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstlist.h"
#include "bscore/bstsingleton.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class Actor;
class BGSImpactData;
class BGSImpactDataSet;
class BGSImpactManager;
class BGSMaterialType;
class BGSSoundDescriptorForm;
class BSFixedString;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiPoint3;
class NiPoint3A;
class TESForm;
class TESObjectREFR;
struct BGSCollisionSoundEvent;
struct BGSCombatImpactEvent;
struct BGSFootstepEvent;
struct BGSImpactManagerDebugDatum;
template <class T> class BSTEventSource;
template <class T> class BSTListHeapAllocator;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BGSImpactManager : public BSTEventSink<BGSFootstepEvent>, public BSTEventSink<BGSCombatImpactEvent>,
        public BSTEventSink<BGSCollisionSoundEvent>, public BSTSingletonSDM<BGSImpactManager, BSTSingletonSDMOpStaticBuffer> {
public:
    class SoundHandlePool {
    public:
        struct HandleEntry {
            HandleEntry() : uiTimestamp(0), fSqAudibleFactor(FLT_MAX) {}
            BSSoundHandle hSndHandle;
            unsigned __int64 uiTimestamp;
            float fSqAudibleFactor;
        };
        SoundHandlePool(unsigned int auiPoolSize);
        bool PlayInstance(BGSSoundDescriptorForm *apSoundForm, const NiPoint3 &arLocation, NiAVObject *apObjectToFollow);
    private:
        BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry> Entries;
    };
    struct ImpactSoundData {
    private:
        ImpactSoundData(const BGSImpactManager::ImpactSoundData &);
    public:
        ImpactSoundData(const BGSImpactData &arImpData, const NiPoint3 &arLoc, NiAVObject *apObjToFollow, bool abPlaySound1,
                        bool abPlaySound2, bool abLowPriority, BSSoundHandle *apSndHndl1, BSSoundHandle *apSndHndl2,
                        BGSImpactManager::SoundHandlePool *apPool)
            : rImpactData(arImpData), rLocation(arLoc), pObjectToFollow(apObjToFollow), pSoundHandle1(apSndHndl1),
              pSoundHandle2(apSndHndl2), bPlaySound1(abPlaySound1), bPlaySound2(abPlaySound2), bLowPriority(abLowPriority),
              pPool(apPool) {}

    private:
        BGSImpactManager::ImpactSoundData &operator=(const BGSImpactManager::ImpactSoundData &);
    public:
        const BGSImpactData &rImpactData;
        const NiPoint3 &rLocation;
        NiAVObject *pObjectToFollow;
        BSSoundHandle *pSoundHandle1;
        BSSoundHandle *pSoundHandle2;
        bool bPlaySound1;
        bool bPlaySound2;
        bool bLowPriority;
        BGSImpactManager::SoundHandlePool *pPool;
    };
    enum ISDD_LOG_LEVEL {
        ISDD_LOG_QUIET,
        ISDD_LOG_MEDIUM,
        ISDD_LOG_VERBOSE,
        ISDD_LOG_LEVEL_COUNT,
    };
    struct ImpactSoundDebugData {
        ImpactSoundDebugData(const TESForm *apInitiatingForm, const BGSMaterialType *apImpactedMat, const BGSImpactDataSet *apImpactDataSet,
                             BGSImpactManager::ISDD_LOG_LEVEL aeLogLevel)
#ifdef BETAVERSION
            : pInitiatingForm(apInitiatingForm), pImpactedMaterial(apImpactedMat), pImpactDataSet(apImpactDataSet), eLogLevel(aeLogLevel) {}

        const TESForm *pInitiatingForm;
        const BGSMaterialType *pImpactedMaterial;
        const BGSImpactDataSet *pImpactDataSet;
        ISDD_LOG_LEVEL eLogLevel;
#else
        {}
#endif
    };
    class IBGSImpactHarvester {
    public:
        virtual ~IBGSImpactHarvester() {}
        virtual BSContainer::ForEachResult operator()(const BGSImpactManagerDebugDatum &) = 0;
    };
    struct CollisionSoundHistoryItem {
        CollisionSoundHistoryItem(unsigned int aType1, unsigned int aType2, unsigned __int64 auiLastTime)
            : MType1(aType1), MType2(aType2), uiLastCollisionTime(auiLastTime) {}

        bool operator==(const BGSImpactManager::CollisionSoundHistoryItem &arOther) const {
            return (MType1 == arOther.MType1 && MType2 == arOther.MType2) || (MType1 == arOther.MType2 && MType2 == arOther.MType1);
        }

        bool operator!=(const BGSImpactManager::CollisionSoundHistoryItem &) const;
        unsigned int MType1;
        unsigned int MType2;
        unsigned __int64 uiLastCollisionTime;
    };
    class ImpactDebugDataManager {
    public:
        ImpactDebugDataManager()
            : uiTrackerIndex(0), eCurrentLogLevel(static_cast<BGSImpactManager::ISDD_LOG_LEVEL>(1)), bDebugEnabled(false),
              bDataChanged(false) {}

        void Enable(unsigned int auiLogSize);
        void Disable();
        void ChangeDebugLogLevel(bool abIncrease);
        BGSImpactManager::ISDD_LOG_LEVEL GetDebugLogLevel();
        void TrackImpact(const TESForm *apInitiatingForm, const BGSMaterialType *apImpactedMat, const BGSImpactDataSet *apImpactDataSet,
                         const BGSImpactData *apImpactData, BGSImpactManager::ISDD_LOG_LEVEL aeItemLogLevel);
        void Harvest(BGSImpactManager::IBGSImpactHarvester &arHarvester);
    private:
        BSTArray<BGSImpactManagerDebugDatum> DebugData;
        BSSpinLock DebugDataLock;
        unsigned int uiTrackerIndex;
        BGSImpactManager::ISDD_LOG_LEVEL eCurrentLogLevel;
        bool bDebugEnabled;
        bool bDataChanged;
    };
    virtual BSEventNotifyControl ProcessEvent(const BGSCollisionSoundEvent &, BSTEventSource<BGSCollisionSoundEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const BGSCombatImpactEvent &, BSTEventSource<BGSCombatImpactEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const BGSFootstepEvent &, BSTEventSource<BGSFootstepEvent> *);
    bool PlayImpactDataSounds(BGSImpactManager::ImpactSoundData &arSD, const BGSImpactManager::ImpactSoundDebugData &arDD);
    void CleanCollisionSoundHistory(unsigned __int64 auiCurrentTime);
    bool PlayImpactEffect(TESObjectREFR *apRefObject, BGSImpactDataSet *apString, const BSFixedString &apNodeString,
                          const NiPoint3A &aPickDir, float afPickLength, bool abApplyNodeRotation, bool abUseNodeLocalRotation);
    bool PlayImpactEffect(TESObjectREFR *apRefObject, const char *apString, const char *apNodeString, const NiPoint3A &aPickDir,
                          float afPickLength, bool abApplyNodeRotation, bool abUseNodeLocalRotation);
    void KnockAreaEffect(TESObjectREFR *apRefObject, float afMagnitude, float afRadius);
    void EnableDebugDataCollection(unsigned int auiLogSize) { DebugManager.Enable(auiLogSize); }
    void DisableDebugDataCollection() { DebugManager.Disable(); }
    void ChangeDebugLogLevel(bool abIncrease) { DebugManager.ChangeDebugLogLevel(abIncrease); }
    BGSImpactManager::ISDD_LOG_LEVEL GetDebugLogLevel() { return DebugManager.GetDebugLogLevel(); }
    void HarvestDebugData(BGSImpactManager::IBGSImpactHarvester &arHarvester) { DebugManager.Harvest(arHarvester); }
private:
    bool CollisionSoundPlayedRecently(const BGSImpactManager::CollisionSoundHistoryItem &arSearchItem, unsigned __int64 auiCurrentTime);
    void ApplyActorKnockEffect(Actor *apActor, const NiPoint3 &arSourceLocation, float afMagnitude, float afRadiusSqr);
    void DoFootstepFX(const BGSImpactData &arImpactData, Actor &arStepper, const char *apFootTag);
    BSTList<BGSImpactManager::CollisionSoundHistoryItem, BSTListHeapAllocator> CollisionSoundHistory;
    BGSImpactManager::ImpactDebugDataManager DebugManager;
};

struct BGSCollisionSoundEvent {
    BGSCollisionSoundEvent(unsigned int aMat1, unsigned int aMat2, NiPoint3 aLoc, float afVel)
        : Material1(aMat1), Material2(aMat2), Location(aLoc), fVelocity(afVel) {}

private:
    const BGSCollisionSoundEvent &operator=(const BGSCollisionSoundEvent &);
public:
    const unsigned int Material1;
    const unsigned int Material2;
    const NiPoint3 Location;
    const float fVelocity;
};

struct BGSImpactManagerDebugDatum {
    BGSImpactManagerDebugDatum() : pMaterial1(nullptr), pMaterial2(nullptr), pImpactDataSet(nullptr), pImpactData(nullptr) {}
    const char *pMaterial1;
    const char *pMaterial2;
    const char *pImpactDataSet;
    const char *pImpactData;
};
