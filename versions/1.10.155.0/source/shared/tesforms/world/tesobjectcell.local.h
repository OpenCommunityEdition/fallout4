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

namespace `anonymous-namespace' {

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
    BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32> TriArray;  // 0x0
    BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32> HavokArray;  // 0x40
    BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32> LeafAnimArray;  // 0x80
};

struct CollectedObjectEntry {
    CollectedObjectEntry(const `anonymous-namespace'::CollectedObjectEntry &);
    CollectedObjectEntry(unsigned int, `anonymous-namespace'::CollectedObjectData *);
    CollectedObjectEntry();
    ~CollectedObjectEntry();
    const `anonymous-namespace'::CollectedObjectEntry & operator=(const `anonymous-namespace'::CollectedObjectEntry &);
    unsigned int QKey() const;
    `anonymous-namespace'::CollectedObjectData * QValue() const;
    void Set(unsigned int, `anonymous-namespace'::CollectedObjectData *);
    void SetKey(unsigned int);
    void SetValue(`anonymous-namespace'::CollectedObjectData *);
    unsigned int Key;  // 0x0
    `anonymous-namespace'::CollectedObjectData * pValue;  // 0x8
};

}  // namespace `anonymous-namespace'

namespace CELLJobs {

class TransUpdateFunctor {
public:
    TransUpdateFunctor(const CELLJobs::AnimatedRefJobData & arData, NiUpdateData & arUpdateData);
    BSContainer::ForEachResult operator()(NiAVObject * apObject) const;
private:
    CELLJobs::TransUpdateFunctor & operator=(const CELLJobs::TransUpdateFunctor &);
    const CELLJobs::AnimatedRefJobData & rData;  // 0x0
    NiUpdateData & rUpdateData;  // 0x8
};

}  // namespace CELLJobs

namespace `anonymous-namespace' {

struct IsActorInListFunctor {
    IsActorInListFunctor(TESActorBase *);
    BSContainer::ForEachResult operator()(TESForm *);
    bool bInList;  // 0x0
    TESActorBase * pActorBase;  // 0x8
};

struct PickRandomTeleportDoorInSpaceFunctor {
private:
    PickRandomTeleportDoorInSpaceFunctor(const `anonymous-namespace'::PickRandomTeleportDoorInSpaceFunctor &);
public:
    PickRandomTeleportDoorInSpaceFunctor(TESForm *, BSScrapArray<TESObjectREFR *> &);
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR> &) const;
private:
    `anonymous-namespace'::PickRandomTeleportDoorInSpaceFunctor & operator=(const `anonymous-namespace'::PickRandomTeleportDoorInSpaceFunctor &);
    TESForm * pTargetSpace;  // 0x0
    BSScrapArray<TESObjectREFR *> & DoorA;  // 0x8
};

struct BuildTeleportDoorsA {
private:
    BuildTeleportDoorsA(const `anonymous-namespace'::BuildTeleportDoorsA &);
public:
    BuildTeleportDoorsA(const NiPoint3 &, float, const NiPoint3 &, float, bool (*)(TESObjectREFR *, __int64), __int64, BSScrapArray<TESObjectREFR *> &, const NiTList<TESObjectCELL *> &, float &, TESWorldSpace *, NiPoint3 &);
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR> &) const;
    bool QStop() const;
    TESWorldSpace * QExteriorWorld() const;
private:
    `anonymous-namespace'::BuildTeleportDoorsA & operator=(const `anonymous-namespace'::BuildTeleportDoorsA &);
    const NiPoint3 & Point1;  // 0x0
    const NiPoint3 & Point2;  // 0x8
    float fRadius1;  // 0x10
    float fRadius2;  // 0x14
    float & fExtDoorDist;  // 0x18
    TESWorldSpace * pExtWorld;  // 0x20
    NiPoint3 & ExtCoord;  // 0x28
    bool (*pfnEnumFunc)(TESObjectREFR *, __int64);  // 0x30
    __int64 iEnumData;  // 0x38
    bool bStopEnum;  // 0x40
    BSScrapArray<TESObjectREFR *> & TeleportDoorA;  // 0x48
    const NiTList<TESObjectCELL *> & CheckedCells;  // 0x50
};

class DecalApplier : public BSTEventSink<TESCellReadyToApplyDecalsEvent> {
public:
    DecalApplier();
    virtual ~DecalApplier();
    virtual BSEventNotifyControl ProcessEvent(const TESCellReadyToApplyDecalsEvent &, BSTEventSource<TESCellReadyToApplyDecalsEvent> *);
};

struct TestRefs {
private:
    TestRefs(const `anonymous-namespace'::TestRefs &);
public:
    TestRefs(TESObjectCELL *, TESObjectCELL::RENDER_TEST_DATA *);
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR> &) const;
    bool QSuccess() const;
private:
    `anonymous-namespace'::TestRefs & operator=(const `anonymous-namespace'::TestRefs &);
    TESObjectCELL * pCell;  // 0x0
    TESObjectCELL::RENDER_TEST_DATA * pTestData;  // 0x8
    bool bSuccess;  // 0x10
};

struct PosStruct {
    unsigned int uiSpace[5];  // 0x0
};

}  // namespace `anonymous-namespace'
