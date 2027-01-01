#pragma once
#include "bsaudio/bssoundhandle.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bspointerhandle.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/tesobjectrefr.h"

class Actor;
class ActorCause;
class BGSHazard;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSTArrayHeapAllocator;
class EffectSetting;
class Hazard;
class MagicItem;
class NiLight;
class NiNode;
class NiPoint3;
class TESObjectCELL;
struct BSAnimationGraphEvent;
struct BSPackedTask;
struct SpawnData;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <int T, int U> class BSUntypedPointerHandle;
namespace BSModelDB { struct DBTraits; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }

struct SpawnData {
    SpawnData()
        : pHazard(0), pCell(0), ImpactNormal(NiPoint3::ZERO), ForwardVector(NiPoint3::ZERO), pActorCause(0), fDuration(0.0f), fRadius(0.0f),
          fMagnitude(0.0f), bMustSpawn(false), bPersistent(false), bIgnoreRadiusCheck(false) {}
    void InheritAndScale(MagicItem * apSpell, EffectSetting * apEffect, bool abDualCast, float afScale);
    BGSHazard * pHazard;  // 0x0
    TESObjectCELL * pCell;  // 0x8
    NiPoint3 Location;  // 0x10
    NiPoint3 ImpactNormal;  // 0x1c
    NiPoint3 ForwardVector;  // 0x28
    ActorCause * pActorCause;  // 0x38
    float fDuration;  // 0x40
    float fRadius;  // 0x44
    float fMagnitude;  // 0x48
    bool bMustSpawn;  // 0x4c
    bool bPersistent;  // 0x4d
    bool bIgnoreRadiusCheck;  // 0x4e
};

class Hazard : public TESObjectREFR {
public:
    enum Flags {
        WAITING = 1,
        DONE,
        INITIALIZED = 4,
        KILLED = 8,
        QUEUED_3D = 16,
    };
    class Manager : public BSTSingletonSDM<Hazard::Manager, BSTSingletonSDMOpStaticBuffer> {
    public:
        Manager() {}
        ~Manager() {}
        void Add(Hazard * apHazard);
        void Remove(Hazard * apHazard);
        void RemoveAll();
        void Update(float afSecondsElapsed);
        void Update();
        void CheckHazardLimit(const SpawnData & arSpawnData);
        template <class T> void ForEach(T &functor) { listData.ForEach(functor); }
    private:

        void RemoveAt(unsigned int aiIndex) {
            if (aiIndex < listData.QSize())
                RemoveAtChecked(aiIndex);
        }

        void RemoveAtChecked(unsigned int auiIndex);
    protected:
        static Hazard::Manager * pInstance;
        BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> listData;  // 0x8
    };
    Hazard(BGSHazard * apHazard, TESObjectCELL * apCell, const NiPoint3 & arLocation, ActorCause * apActorCause);
    Hazard();
    virtual ~Hazard();
    static Hazard * Spawn(const SpawnData & arSpawnData);
    void Kill();
    void Initialize();
    virtual void Release3DRelatedData();
    void Update(float afDelta);
    virtual bool GetAllowPromoteToPersistent() const;
    virtual void InitItemImpl();
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer *);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent &, BSTEventSource<BSAnimationGraphEvent> *);
    BGSHazard * QHazardBase() const { return pHazard; }
    float QAge() const { return fAge; }
    void SetAge(float afVal) { fAge = afVal; }
    float QLifetime() const { return fLifetime; }
    void SetLifetime(float afVal) { fLifetime = afVal; }
    float QRadius() const { return fRadius; }
    void SetRadius(float afVal) { fRadius = afVal; }
    float QMagnitude() const { return fMagnitude; }
    void SetMagnitude(float afVal) { fMagnitude = afVal; }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QOwnerActor() const { return hOwnerActor; }
    virtual void SetActorCause(ActorCause * apActorCause);
    void AttachLight();
    void UpdateLight(float afDelta);
    void DetachLight();
    bool IsEditorCreated();
    bool IsPermanent();
    void HandleExpiredReference();
    void HandleInitializeHazard3D();
    bool IsFlagSet(Hazard::Flags aeFlag) const { return (uiFlags & aeFlag) != 0; }
    void SetFlag(Hazard::Flags aeFlag, bool abValue) {
        if (abValue)
            uiFlags |= aeFlag;
        else
            uiFlags &= ~aeFlag;
    }
    static void QueuedClear(const BSPackedTask & arTask);
    virtual bool OnAddCellPerformQueueReference(TESObjectCELL &) const;
protected:
    void StartSounds();
    void StopSounds();
    void FindTargets();
    bool GetHazardArtReady();
private:
    void KillNow();
    bool CheckInit3D();
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > hHazardDBHandle;  // 0x110
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hOwnerActor;  // 0x118
    float fAge;  // 0x11c
    float fLifetime;  // 0x120
    float fTargetTimer;  // 0x124
    float fRadius;  // 0x128
    float fMagnitude;  // 0x12c
    BGSHazard * pHazard;  // 0x130
    NiPointer<NiLight> spLight;  // 0x138
    BSSoundHandle hSound;  // 0x140
    unsigned int uiFlags;  // 0x148
};
