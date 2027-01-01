#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { class AmpStats; class RefCountNTSImpl; template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class ASRefCountCollector; class GASRefCountBase; class WeakProxy; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; template <int T> struct PtrReleaseProxy; }}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

template <int T>
class RefCountBaseGC : public Scaleform::NewOverrideBase<T> {
public:
    enum OperationGC {
        Operation_Release,
        Operation_MarkInCycle,
        Operation_ScanInUse,
        Operation_Disable,
        Operation_ScanTempInUse,
        Operation_Collect,
    };
    enum Generation {
        Gen_NewBorn,
        Gen_Young,
        Gen_Old,
        Gen__Reserved,
        Gen_Max = 2,
    };
    enum States {
        State_InUse,
        State_InCycle,
        State_Garbage,
        State_Root,
        State_Removed,
        State_TempInUse,
    };
    typedef Scaleform::GFx::AS3::RefCountCollector<T> Collector;
    // TODO typedef DEPENDENT (*GcOp)(Scaleform::GFx::AS3::RefCountCollector<T> *, const Scaleform::GFx::AS3::RefCountBaseGC<T> **)
    // TODO ForEachChild_GC: DEPENDENT ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<T> *, DEPENDENT (*)(Scaleform::GFx::AS3::RefCountCollector<T> *, const Scaleform::GFx::AS3::RefCountBaseGC<T> **))
    // TODO ~RefCountBaseGC: DEPENDENT ~RefCountBaseGC()
    // TODO Finalize_GC: DEPENDENT Finalize_GC()
private:
    Scaleform::GFx::AS3::RefCountBaseGC<328>::Generation GetGen() const;
    // TODO SetGen: DEPENDENT SetGen(Scaleform::GFx::AS3::RefCountBaseGC<328>::Generation)
    // TODO UpgradeGen: DEPENDENT UpgradeGen()
    // TODO Increment: DEPENDENT Increment()
    // TODO Decrement: DEPENDENT Decrement()
    // TODO MarkInCycle: DEPENDENT MarkInCycle(Scaleform::GFx::AS3::RefCountCollector<T> *)
    // TODO ReleaseCall: DEPENDENT ReleaseCall(Scaleform::GFx::AS3::RefCountCollector<T> *, const Scaleform::GFx::AS3::RefCountBaseGC<T> **)
    // TODO MarkInCycleCall: DEPENDENT MarkInCycleCall(Scaleform::GFx::AS3::RefCountCollector<T> *, const Scaleform::GFx::AS3::RefCountBaseGC<T> **)
    // TODO ScanInUseCall: DEPENDENT ScanInUseCall(Scaleform::GFx::AS3::RefCountCollector<T> *, const Scaleform::GFx::AS3::RefCountBaseGC<T> **)
    // TODO ScanTempInUseCall: DEPENDENT ScanTempInUseCall(Scaleform::GFx::AS3::RefCountCollector<T> *, const Scaleform::GFx::AS3::RefCountBaseGC<T> **)
    // TODO DisableCall: DEPENDENT DisableCall(Scaleform::GFx::AS3::RefCountCollector<T> *, const Scaleform::GFx::AS3::RefCountBaseGC<T> **)
    // TODO ExecuteForEachChild_GC: DEPENDENT ExecuteForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<T> *, Scaleform::GFx::AS3::RefCountBaseGC<328>::OperationGC)
    // TODO IsRefCntZero: DEPENDENT IsRefCntZero()
    // TODO SetInList: DEPENDENT SetInList()
    // TODO ClearInList: DEPENDENT ClearInList(Scaleform::GFx::AS3::RefCountCollector<T> *)
    // TODO IsInList: DEPENDENT IsInList()
    // TODO SetInRootList: DEPENDENT SetInRootList()
    // TODO ClearInRootList: DEPENDENT ClearInRootList()
    // TODO IsInRootList: DEPENDENT IsInRootList()
    // TODO SetDelayedRelease: DEPENDENT SetDelayedRelease()
    // TODO ClearDelayedRelease: DEPENDENT ClearDelayedRelease()
    // TODO IsDelayedRelease: DEPENDENT IsDelayedRelease()
    // TODO HasFinalize: DEPENDENT HasFinalize()
    // TODO ClearFinalize: DEPENDENT ClearFinalize()
    // TODO ToBeFinalized: DEPENDENT ToBeFinalized()
    // TODO MarkToBeFinalized: DEPENDENT MarkToBeFinalized()
    // TODO SetState: DEPENDENT SetState(Scaleform::GFx::AS3::RefCountBaseGC<328>::States)
    Scaleform::GFx::AS3::RefCountBaseGC<328>::States GetState() const;
    // TODO IsInState: DEPENDENT IsInState(Scaleform::GFx::AS3::RefCountBaseGC<328>::States)
    // TODO Free_GC: DEPENDENT Free_GC(Scaleform::GFx::AS3::RefCountCollector<T> *)
    // TODO RemoveFromList: DEPENDENT RemoveFromList()
    // TODO ReleaseInternal: DEPENDENT ReleaseInternal()
    // TODO FreeThis: DEPENDENT FreeThis(Scaleform::GFx::AS3::RefCountCollector<T> *)
    // TODO RefCountBaseGC: DEPENDENT RefCountBaseGC(const Scaleform::GFx::AS3::RefCountBaseGC<T> &)
    // TODO RefCountBaseGC: DEPENDENT RefCountBaseGC(Scaleform::GFx::AS3::RefCountCollector<T> *)
public:
    Scaleform::GFx::AS3::RefCountCollector<T> * GetCollector() const;
    // TODO AddRef_Unsafe: DEPENDENT AddRef_Unsafe()
    // TODO Release_Unsafe: DEPENDENT Release_Unsafe()
    // TODO HasWeakRef: DEPENDENT HasWeakRef()
    // TODO IsDeleteLast: DEPENDENT IsDeleteLast()
    // TODO GetRefCount: DEPENDENT GetRefCount()
    // TODO SetWeakRef: DEPENDENT SetWeakRef()
    // TODO SetNotWeakRef: DEPENDENT SetNotWeakRef()
    // TODO SetDeleteLast: DEPENDENT SetDeleteLast()
    // TODO SetHasFinalize: DEPENDENT SetHasFinalize()
    // TODO AddRef: DEPENDENT AddRef()
    // TODO Release: DEPENDENT Release()
private:
    Scaleform::GFx::AS3::RefCountBaseGC<T> & operator=(const Scaleform::GFx::AS3::RefCountBaseGC<T> &);
    // TODO pRCCRaw: its type differs between instantiations, such as unsigned __int64
    // TODO RefCount: its type differs between instantiations, such as unsigned long
    Scaleform::GFx::AS3::RefCountCollector<T> * _pRCC;
    union {
        const Scaleform::GFx::AS3::RefCountBaseGC<T> * pNext;
        const Scaleform::GFx::AS3::RefCountBaseGC<T> * pNextRoot;
    };
    union {
        const Scaleform::GFx::AS3::RefCountBaseGC<T> * pPrev;
        const Scaleform::GFx::AS3::RefCountBaseGC<T> * pPrevRoot;
    };
};

template <int T>
struct PtrReleaseProxy : public Scaleform::RefCountBase<Scaleform::GFx::AS3::PtrReleaseProxy<T>, T> {
    Scaleform::Ptr<Scaleform::RefCountNTSImpl> Data;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::GASRefCountBase> Data2;
    Scaleform::Ptr<Scaleform::GFx::AS3::PtrReleaseProxy<T> > pNext;
};

template <int T>
class RefCountCollector : public Scaleform::RefCountBase<Scaleform::GFx::AS3::RefCountCollector<T>, T> {
public:
    struct RootDesc {
        // TODO nRoots: its type differs between instantiations, such as unsigned int
        const Scaleform::GFx::AS3::RefCountBaseGC<T> * pRootHead;
    };
    class ListRootNode : public Scaleform::GFx::AS3::RefCountBaseGC<T> {
        // TODO ListRootNode: DEPENDENT ListRootNode()
        // TODO ForEachChild_GC: DEPENDENT ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<T> *, DEPENDENT (*)(Scaleform::GFx::AS3::RefCountCollector<T> *, const Scaleform::GFx::AS3::RefCountBaseGC<T> **))
    };
    struct Stats {
        // TODO Stats: DEPENDENT Stats(Scaleform::AmpStats *)
        // TODO ResetStats: DEPENDENT ResetStats()
        // TODO RootsNumber: its type differs between instantiations, such as unsigned int
        // TODO RootsFreedTotal: its type differs between instantiations, such as unsigned int
        // TODO ObjectsIteratedNumber: its type differs between instantiations, such as unsigned int
        // TODO ObjectsFreedTotal: its type differs between instantiations, such as unsigned int
        // TODO GensNumber: its type differs between instantiations, such as unsigned int
        Scaleform::Ptr<Scaleform::AmpStats> AdvanceStats;
    };
    // TODO CleanDelayedReleaseProxies: DEPENDENT CleanDelayedReleaseProxies(Scaleform::AmpStats *)
    // TODO AddToRootList: DEPENDENT AddToRootList(Scaleform::GFx::AS3::RefCountCollector<328>::RootDesc &, const Scaleform::GFx::AS3::RefCountBaseGC<T> *)
    // TODO AddRoot: DEPENDENT AddRoot(const Scaleform::GFx::AS3::RefCountBaseGC<T> *, DEPENDENT)
protected:
    Scaleform::GFx::AS3::RefCountCollector<328>::RootDesc & GetRootDesc(const Scaleform::GFx::AS3::RefCountBaseGC<T> *);
    const Scaleform::GFx::AS3::RefCountCollector<328>::RootDesc & GetRootDesc(const Scaleform::GFx::AS3::RefCountBaseGC<T> *) const;
    // TODO IsExcluded: DEPENDENT IsExcluded(const Scaleform::GFx::AS3::RefCountBaseGC<T> *)
    // TODO AddToList: DEPENDENT AddToList(const Scaleform::GFx::AS3::RefCountBaseGC<T> *)
    // TODO ReinsertToList: DEPENDENT ReinsertToList(const Scaleform::GFx::AS3::RefCountBaseGC<T> *)
    // TODO RemoveFromRoots: DEPENDENT RemoveFromRoots(const Scaleform::GFx::AS3::RefCountBaseGC<T> *)
    // TODO AddToExcludedRoots: DEPENDENT AddToExcludedRoots(const Scaleform::GFx::AS3::RefCountBaseGC<T> *)
    // TODO RemoveFromExcludedRoots: DEPENDENT RemoveFromExcludedRoots(const Scaleform::GFx::AS3::RefCountBaseGC<T> *)
    // TODO RefCountCollector: DEPENDENT RefCountCollector(const Scaleform::GFx::AS3::RefCountCollector<T> &)
    // TODO RefCountCollector: DEPENDENT RefCountCollector()
    // TODO ~RefCountCollector: DEPENDENT ~RefCountCollector()
    // TODO Collect: DEPENDENT Collect(DEPENDENT, DEPENDENT, Scaleform::GFx::AS3::RefCountCollector<328>::Stats *)
    // TODO GetRootsCount: DEPENDENT GetRootsCount(DEPENDENT)
    // TODO IsCollecting: DEPENDENT IsCollecting()
    // TODO IsAddingRoot: DEPENDENT IsAddingRoot()
    // TODO IsMarkInCycle: DEPENDENT IsMarkInCycle()
    // TODO IsInCollect: DEPENDENT IsInCollect()
    // TODO DoesRequireAdditionalCollect: DEPENDENT DoesRequireAdditionalCollect()
    // TODO AddDelayedReleaseProxy: DEPENDENT AddDelayedReleaseProxy(Scaleform::GFx::AS3::PtrReleaseProxy<T> *)
    // TODO IsDisableOp: DEPENDENT IsDisableOp(DEPENDENT (*)(Scaleform::GFx::AS3::RefCountCollector<T> *, const Scaleform::GFx::AS3::RefCountBaseGC<T> **))
    // TODO IsReleaseOp: DEPENDENT IsReleaseOp(DEPENDENT (*)(Scaleform::GFx::AS3::RefCountCollector<T> *, const Scaleform::GFx::AS3::RefCountBaseGC<T> **))
    // TODO CollectChildren: DEPENDENT CollectChildren(const Scaleform::GFx::AS3::RefCountBaseGC<T> *)
    // TODO HandleWeakRef: DEPENDENT HandleWeakRef(const Scaleform::GFx::AS3::RefCountBaseGC<T> *)
private:
    Scaleform::GFx::AS3::RefCountCollector<T> & operator=(const Scaleform::GFx::AS3::RefCountCollector<T> &);
    // TODO CollectorFunc: its type differs between instantiations, such as ?
    // TODO WProxyHash: its type differs between instantiations, such as ?
    // TODO CurrentMaxGen: its type differs between instantiations, such as unsigned int
    // TODO Flags: its type differs between instantiations, such as unsigned char
protected:
    Scaleform::GFx::AS3::RefCountCollector<328>::RootDesc Roots[3];
    Scaleform::GFx::AS3::RefCountCollector<328>::RootDesc FinalizeRoots;
    Scaleform::GFx::AS3::RefCountCollector<328>::ListRootNode ListRoot;
    const Scaleform::GFx::AS3::RefCountBaseGC<T> * pLastPtr;
    Scaleform::Ptr<Scaleform::GFx::AS3::PtrReleaseProxy<T> > HeadDelayedPtrRelease;
    const Scaleform::GFx::AS3::RefCountBaseGC<T> * pExcludedRoots;
};

class ASRefCountCollector : public Scaleform::GFx::AS3::RefCountCollector<328> {
public:
    enum CollectFlags {
        Collect_Shutdown = 1,
        Collect_Emergency,
        Collect_UpgradeGens = 4,
        Collect_Quick = 8,
        Collect_Medium = 16,
        Collect_Full = 32,
    };
private:
    void Collect(unsigned int, bool, Scaleform::GFx::AS3::RefCountCollector<328>::Stats *);
    unsigned int CheckGenerations(bool *);
public:
    ASRefCountCollector();
    void SetParams(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
    void AdvanceFrame(unsigned int *, unsigned int *, Scaleform::AmpStats *);
    void ForceCollect(Scaleform::AmpStats *, unsigned int);
    void ForceEmergencyCollect(Scaleform::AmpStats *);
    void ScheduleCollect(unsigned int);
    void CollectIfScheduled(Scaleform::AmpStats *);
    void SuspendGC(bool);
    bool IsSuspended() const;
private:
    unsigned int FrameCnt;  // 0xa8
    unsigned int MaxRootCount;  // 0xac
    unsigned int PeakRootCount;  // 0xb0
    unsigned int LastRootCount;  // 0xb4
    unsigned int LastCollectedRoots;  // 0xb8
    unsigned int LastPeakRootCount;  // 0xbc
    unsigned int TotalFramesCount;  // 0xc0
    unsigned int LastCollectionFrameNum;  // 0xc4
    unsigned int PresetMaxRootCount;  // 0xc8
    unsigned int MaxFramesBetweenCollections;  // 0xcc
    unsigned int RunsCnt;  // 0xd0
    unsigned int RunsToUpgradeGen;  // 0xd4
    unsigned int RunsToCollectYoung;  // 0xd8
    unsigned int RunsToCollectOld;  // 0xdc
    unsigned int CollectionScheduledFlags;  // 0xe0
    unsigned char SuspendCnt;  // 0xe4
};

class WeakProxy : public Scaleform::NewOverrideBase<328> {
    WeakProxy(const Scaleform::GFx::AS3::WeakProxy &);
public:
    WeakProxy(Scaleform::GFx::AS3::GASRefCountBase *);
    bool IsAlive() const;
    void NotifyObjectDied();
    Scaleform::GFx::AS3::GASRefCountBase * GetObjectA() const;
    void AddRef() const;
    void Release() const;
private:
    void operator=(const Scaleform::GFx::AS3::WeakProxy &);
    int RefCount;  // 0x0
    Scaleform::GFx::AS3::GASRefCountBase * pObject;  // 0x8
};

class GASRefCountBase : public Scaleform::GFx::AS3::RefCountBaseGC<328> {
    GASRefCountBase(const Scaleform::GFx::AS3::GASRefCountBase &);
public:
    GASRefCountBase(Scaleform::GFx::AS3::ASRefCountCollector *);
    virtual ~GASRefCountBase();
    Scaleform::Pickable<Scaleform::GFx::AS3::WeakProxy> CreateWeakProxy();
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
