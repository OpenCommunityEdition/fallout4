#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstevent.h"
#include "bscore/bstobjectarena.h"
#include "shared/tesforms/world/tesobjectcell.h"

class BSLeafAnimNode;
class BSTriShape;
class NiAVObject;
class NiPoint3;
class NiUpdateData;
class TESActorBase;
class TESForm;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
struct BSTObjectArenaScrapAlloc;
struct TESCellReadyToApplyDecalsEvent;
template <class T> class BSScrapArray;
template <class T> class BSTEventSource;
template <class T> class NiPointer;
template <class T> class NiTList;
namespace CELLJobs { class TransUpdateFunctor; struct AnimatedRefJobData; }

namespace {

enum CELLREFITER {
    CRIS_MULTIBOUNDS,
    CRIS_EVERYTHINGELSE,
    CRIS_DONE,
};

struct CollectedObjectData {
    typedef BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32> TriArrayType;
    typedef BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32> HavokArrayType;
    typedef BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32> LeafAnimArrayType;
    CollectedObjectData();
    BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32> TriArray;
    BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32> HavokArray;
    BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32> LeafAnimArray;
};

struct CollectedObjectEntry {
    CollectedObjectEntry(const CollectedObjectEntry &);
    CollectedObjectEntry(unsigned int, CollectedObjectData *);
    CollectedObjectEntry();
    ~CollectedObjectEntry();
    const CollectedObjectEntry &operator=(const CollectedObjectEntry &);
    unsigned int QKey() const;
    CollectedObjectData *QValue() const;
    void Set(unsigned int, CollectedObjectData *);
    void SetKey(unsigned int);
    void SetValue(CollectedObjectData *);
    unsigned int Key;
    CollectedObjectData *pValue;
};

}

namespace CELLJobs {

class TransUpdateFunctor {
public:
    TransUpdateFunctor(const CELLJobs::AnimatedRefJobData &arData, NiUpdateData &arUpdateData);
    BSContainer::ForEachResult operator()(NiAVObject *apObject) const;
private:
    CELLJobs::TransUpdateFunctor &operator=(const CELLJobs::TransUpdateFunctor &);
    const CELLJobs::AnimatedRefJobData &rData;
    NiUpdateData &rUpdateData;
};

}  // namespace CELLJobs

namespace {

struct IsActorInListFunctor {
    IsActorInListFunctor(TESActorBase *);
    BSContainer::ForEachResult operator()(TESForm *);
    bool bInList;
    TESActorBase *pActorBase;
};

struct PickRandomTeleportDoorInSpaceFunctor {
private:
    PickRandomTeleportDoorInSpaceFunctor(const PickRandomTeleportDoorInSpaceFunctor &);
public:
    PickRandomTeleportDoorInSpaceFunctor(TESForm *, BSScrapArray<TESObjectREFR *> &);
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR> &) const;
private:
    PickRandomTeleportDoorInSpaceFunctor &operator=(const PickRandomTeleportDoorInSpaceFunctor &);
    TESForm *pTargetSpace;
    BSScrapArray<TESObjectREFR *> &DoorA;
};

struct BuildTeleportDoorsA {
private:
    BuildTeleportDoorsA(const BuildTeleportDoorsA &);
public:
    BuildTeleportDoorsA(const NiPoint3 &, float, const NiPoint3 &, float, bool (*)(TESObjectREFR *, __int64), __int64, BSScrapArray<TESObjectREFR *> &, const NiTList<TESObjectCELL *> &, float &, TESWorldSpace *, NiPoint3 &);
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR> &) const;
    bool QStop() const;
    TESWorldSpace *QExteriorWorld() const;
private:
    BuildTeleportDoorsA &operator=(const BuildTeleportDoorsA &);
    const NiPoint3 &Point1;
    const NiPoint3 &Point2;
    float fRadius1;
    float fRadius2;
    float &fExtDoorDist;
    TESWorldSpace *pExtWorld;
    NiPoint3 &ExtCoord;
    bool (*pfnEnumFunc)(TESObjectREFR *, __int64);
    __int64 iEnumData;
    bool bStopEnum;
    BSScrapArray<TESObjectREFR *> &TeleportDoorA;
    const NiTList<TESObjectCELL *> &CheckedCells;
};

class DecalApplier : public BSTEventSink<TESCellReadyToApplyDecalsEvent> {
public:
    DecalApplier();
    virtual ~DecalApplier();
    virtual BSEventNotifyControl ProcessEvent(const TESCellReadyToApplyDecalsEvent &, BSTEventSource<TESCellReadyToApplyDecalsEvent> *);
};

struct TestRefs {
private:
    TestRefs(const TestRefs &);
public:
    TestRefs(TESObjectCELL *, TESObjectCELL::RENDER_TEST_DATA *);
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR> &) const;
    bool QSuccess() const;
private:
    TestRefs &operator=(const TestRefs &);
    TESObjectCELL *pCell;
    TESObjectCELL::RENDER_TEST_DATA *pTestData;
    bool bSuccess;
};

struct PosStruct {
    unsigned int uiSpace[5];
};

}
