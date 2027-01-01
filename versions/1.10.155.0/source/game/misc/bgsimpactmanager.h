#pragma once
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

class BGSImpactManager : public BSTEventSink<BGSFootstepEvent>, public BSTEventSink<BGSCombatImpactEvent>, public BSTEventSink<BGSCollisionSoundEvent>, public BSTSingletonSDM<BGSImpactManager, BSTSingletonSDMOpStaticBuffer> {
public:
    class SoundHandlePool {
    public:
        struct HandleEntry {
            HandleEntry();
            BSSoundHandle hSndHandle;  // 0x0
            unsigned __int64 uiTimestamp;  // 0x8
            float fSqAudibleFactor;  // 0x10
        };
        SoundHandlePool(unsigned int auiPoolSize);
        bool PlayInstance(BGSSoundDescriptorForm * apSoundForm, const NiPoint3 & arLocation, NiAVObject * apObjectToFollow);
    private:
        BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry, BSTArrayHeapAllocator> Entries;  // 0x0
    };
    struct ImpactSoundData {
    private:
        ImpactSoundData(const BGSImpactManager::ImpactSoundData &);
    public:
        ImpactSoundData(const BGSImpactData & arImpData, const NiPoint3 & arLoc, NiAVObject * apObjToFollow, bool abPlaySound1, bool abPlaySound2, bool abLowPriority, BSSoundHandle * apSndHndl1, BSSoundHandle * apSndHndl2, BGSImpactManager::SoundHandlePool * apPool);
    private:
        BGSImpactManager::ImpactSoundData & operator=(const BGSImpactManager::ImpactSoundData &);
    public:
        const BGSImpactData & rImpactData;  // 0x0
        const NiPoint3 & rLocation;  // 0x8
        NiAVObject * pObjectToFollow;  // 0x10
        BSSoundHandle * pSoundHandle1;  // 0x18
        BSSoundHandle * pSoundHandle2;  // 0x20
        bool bPlaySound1;  // 0x28
        bool bPlaySound2;  // 0x29
        bool bLowPriority;  // 0x2a
        BGSImpactManager::SoundHandlePool * pPool;  // 0x30
    };
    enum ISDD_LOG_LEVEL {
        ISDD_LOG_QUIET,
        ISDD_LOG_MEDIUM,
        ISDD_LOG_VERBOSE,
        ISDD_LOG_LEVEL_COUNT,
    };
    struct ImpactSoundDebugData {
        ImpactSoundDebugData(const TESForm * apInitiatingForm, const BGSMaterialType * apImpactedMat, const BGSImpactDataSet * apImpactDataSet, BGSImpactManager::ISDD_LOG_LEVEL aeLogLevel);
    };
    class IBGSImpactHarvester {
    public:
        virtual ~IBGSImpactHarvester();
        virtual BSContainer::ForEachResult operator()(const BGSImpactManagerDebugDatum &) = 0;
    };
    struct CollisionSoundHistoryItem {
        CollisionSoundHistoryItem(unsigned int aType1, unsigned int aType2, unsigned __int64 auiLastTime);
        bool operator==(const BGSImpactManager::CollisionSoundHistoryItem & arOther) const;
        bool operator!=(const BGSImpactManager::CollisionSoundHistoryItem &) const;
        unsigned int MType1;  // 0x0
        unsigned int MType2;  // 0x4
        unsigned __int64 uiLastCollisionTime;  // 0x8
    };
    class ImpactDebugDataManager {
    public:
        ImpactDebugDataManager();
        void Enable(unsigned int auiLogSize);
        void Disable();
        void ChangeDebugLogLevel(bool abIncrease);
        BGSImpactManager::ISDD_LOG_LEVEL GetDebugLogLevel();
        void TrackImpact(const TESForm * apInitiatingForm, const BGSMaterialType * apImpactedMat, const BGSImpactDataSet * apImpactDataSet, const BGSImpactData * apImpactData, BGSImpactManager::ISDD_LOG_LEVEL aeItemLogLevel);
        void Harvest(BGSImpactManager::IBGSImpactHarvester & arHarvester);
    private:
        BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator> DebugData;  // 0x0
        BSSpinLock DebugDataLock;  // 0x18
        unsigned int uiTrackerIndex;  // 0x20
        BGSImpactManager::ISDD_LOG_LEVEL eCurrentLogLevel;  // 0x24
        bool bDebugEnabled;  // 0x28
        bool bDataChanged;  // 0x29
    };
    virtual BSEventNotifyControl ProcessEvent(const BGSCollisionSoundEvent &, BSTEventSource<BGSCollisionSoundEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const BGSCombatImpactEvent &, BSTEventSource<BGSCombatImpactEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const BGSFootstepEvent &, BSTEventSource<BGSFootstepEvent> *);
    bool PlayImpactDataSounds(BGSImpactManager::ImpactSoundData & arSD, const BGSImpactManager::ImpactSoundDebugData & arDD);
    void CleanCollisionSoundHistory(unsigned __int64 auiCurrentTime);
    bool PlayImpactEffect(TESObjectREFR * apRefObject, BGSImpactDataSet * apString, const BSFixedString & apNodeString, const NiPoint3A & aPickDir, float afPickLength, bool abApplyNodeRotation, bool abUseNodeLocalRotation);
    bool PlayImpactEffect(TESObjectREFR * apRefObject, const char * apString, const char * apNodeString, const NiPoint3A & aPickDir, float afPickLength, bool abApplyNodeRotation, bool abUseNodeLocalRotation);
    void KnockAreaEffect(TESObjectREFR * apRefObject, float afMagnitude, float afRadius);
    void EnableDebugDataCollection(unsigned int auiLogSize);
    void DisableDebugDataCollection();
    void ChangeDebugLogLevel(bool abIncrease);
    BGSImpactManager::ISDD_LOG_LEVEL GetDebugLogLevel();
    void HarvestDebugData(BGSImpactManager::IBGSImpactHarvester & arHarvester);
private:
    bool CollisionSoundPlayedRecently(const BGSImpactManager::CollisionSoundHistoryItem & arSearchItem, unsigned __int64 auiCurrentTime);
    void ApplyActorKnockEffect(Actor * apActor, const NiPoint3 & arSourceLocation, float afMagnitude, float afRadiusSqr);
    void DoFootstepFX(const BGSImpactData & arImpactData, Actor & arStepper, const char * apFootTag);
    BSTList<BGSImpactManager::CollisionSoundHistoryItem, BSTListHeapAllocator> CollisionSoundHistory;  // 0x20
    BGSImpactManager::ImpactDebugDataManager DebugManager;  // 0x28
};

struct BGSCollisionSoundEvent {
    BGSCollisionSoundEvent(unsigned int aMat1, unsigned int aMat2, NiPoint3 aLoc, float afVel);
private:
    const BGSCollisionSoundEvent & operator=(const BGSCollisionSoundEvent &);
public:
    const unsigned int Material1;  // 0x0
    const unsigned int Material2;  // 0x4
    const NiPoint3 Location;  // 0x8
    const float fVelocity;  // 0x14
};

struct BGSImpactManagerDebugDatum {
    BGSImpactManagerDebugDatum();
    const char * pMaterial1;  // 0x0
    const char * pMaterial2;  // 0x8
    const char * pImpactDataSet;  // 0x10
    const char * pImpactData;  // 0x18
};
