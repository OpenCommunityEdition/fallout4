#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/kernel/sf_ampinterface.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include <string.h>

namespace Scaleform { class RefCountNTSImpl; }
namespace Scaleform { namespace GFx { namespace AS3 { class ASRefCountCollector; class GASRefCountBase; class Value; class WeakProxy; template <int StatType> class RefCountCollector; }}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

// The base of everything the garbage collector can free. An object whose count drops but not to zero may be held by a cycle: it goes to the collector's roots,
// from which Collect subtracts the references inside of the graph and frees what has none left.
template <int StatType>
class RefCountBaseGC : public NewOverrideBase<StatType> {
    friend class RefCountCollector<StatType>;
    friend class STPtr;
    friend class Value;
    template <class T> friend class SPtr;
    template <class T> friend class Scaleform::Pickable;
    template <class T> friend class Scaleform::Ptr;

public:
    enum OperationGC {
        Operation_Release,
        Operation_MarkInCycle,
        Operation_ScanInUse,
        Operation_Disable,
        Operation_ScanTempInUse,
        Operation_Collect
    };

    enum Generation {
        Gen_NewBorn,
        Gen_Young,
        Gen_Old,
        Gen__Reserved,
        Gen_Max = Gen_Old
    };

    enum States {
        State_InUse,
        State_InCycle,
        State_Garbage,
        State_Root,
        State_Removed,
        State_TempInUse
    };

    typedef RefCountCollector<StatType> Collector;
    typedef void (*GcOp)(Collector *prcc, const RefCountBaseGC<StatType> **pchild);

    virtual void ForEachChild_GC(Collector *prcc, GcOp op) const = 0;

protected:
    virtual ~RefCountBaseGC() { }
    virtual void Finalize_GC() { }

private:
    enum {
        Mask_RefCount = 0x3FFFFF,
        Flag_ToBeFinalized = 0x400000,
        Flag_DelayedRelease = 0x800000,
        Flag_InList = 0x1000000,
        Flag_HasFinalize = 0x2000000,
        Flag_HasWeakRef = 0x4000000,
        Flag_DeleteLast = 0x8000000,
        Shift_State = 28,
        Mask_State = 7,
        Flag_InRootList = 0x80000000
    };

    Generation GetGen() const { return Generation(pRCCRaw & Gen__Reserved); }

    void SetGen(Generation g) const {
        pRCCRaw &= ~UPInt(Gen__Reserved);
        pRCCRaw |= g & Gen__Reserved;
    }

    void UpgradeGen() const;

    void Increment() const { ++RefCount; }

    unsigned Decrement() const {
        --RefCount;
        return RefCount & Mask_RefCount;
    }

    void MarkInCycle(Collector *prcc) const;

public:
    static void ReleaseCall(Collector *prcc, const RefCountBaseGC<StatType> **pchild) {
        if ((*pchild)->Decrement() == 0) {
            prcc->RemoveFromRoots(*pchild);
            (*pchild)->SetDelayedRelease();
            prcc->AddToList(*pchild);
        }
        else
            (*pchild)->ReleaseInternal();
    }

    static void MarkInCycleCall(Collector *prcc, const RefCountBaseGC<StatType> **pchild) {
        (*pchild)->Decrement();
        prcc->AddToList(*pchild);
    }

    static void ScanInUseCall(Collector *prcc, const RefCountBaseGC<StatType> **pchild) {
        (*pchild)->Increment();
        if (!(*pchild)->IsInState(State_InUse)) {
            (*pchild)->SetState(State_InUse);
            prcc->ReinsertToList(*pchild);
        }
    }

    static void ScanTempInUseCall(Collector *prcc, const RefCountBaseGC<StatType> **pchild) {
        (*pchild)->Increment();
        if (!(*pchild)->IsInState(State_TempInUse) && !(*pchild)->IsInState(State_InUse)) {
            (*pchild)->SetState(State_TempInUse);
            prcc->ReinsertToList(*pchild);
        }
    }

    // Marks the pointer, so that the SPtr with it releases nothing when the object that has it is freed.
    static void DisableCall(Collector *, const RefCountBaseGC<StatType> **pchild) { ++*reinterpret_cast<UPInt *>(pchild); }

private:
    void ExecuteForEachChild_GC(Collector *prcc, OperationGC operation) const {
        switch (operation) {
        case Operation_Release:
            ForEachChild_GC(prcc, ReleaseCall);
            break;
        case Operation_MarkInCycle:
            ForEachChild_GC(prcc, MarkInCycleCall);
            break;
        case Operation_ScanInUse:
            ForEachChild_GC(prcc, ScanInUseCall);
            break;
        case Operation_ScanTempInUse:
            ForEachChild_GC(prcc, ScanTempInUseCall);
            break;
        case Operation_Disable:
            ForEachChild_GC(prcc, DisableCall);
            break;
        case Operation_Collect:
            ForEachChild_GC(prcc, prcc->CollectorFunc);
            break;
        }
    }

    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }

    void SetInList() const { RefCount |= Flag_InList; }
    void ClearInList(Collector *) const { RefCount &= ~Flag_InList; }
    bool IsInList() const { return (RefCount & Flag_InList) != 0; }

    void SetInRootList() const { RefCount |= Flag_InRootList; }
    void ClearInRootList() const { RefCount &= ~Flag_InRootList; }
    bool IsInRootList() const { return (RefCount & Flag_InRootList) != 0; }

    void SetDelayedRelease() const { RefCount |= Flag_DelayedRelease; }
    void ClearDelayedRelease() const { RefCount &= ~Flag_DelayedRelease; }
    bool IsDelayedRelease() const { return (RefCount & Flag_DelayedRelease) != 0; }

    bool HasFinalize() const { return (RefCount & Flag_HasFinalize) != 0; }
    void ClearFinalize() const { RefCount &= ~(Flag_HasFinalize | Flag_ToBeFinalized); }
    bool ToBeFinalized() const { return (RefCount & Flag_ToBeFinalized) != 0; }
    void MarkToBeFinalized() const { RefCount |= Flag_ToBeFinalized; }

    void SetState(States state) const {
        RefCount &= ~(Mask_State << Shift_State);
        RefCount |= (state & Mask_State) << Shift_State;
    }

    States GetState() const { return States((RefCount >> Shift_State) & Mask_State); }
    bool IsInState(States state) const { return GetState() == state; }

    void Free_GC(Collector *prcc) const {
        ForEachChild_GC(prcc, DisableCall);
        delete this;
    }

    void RemoveFromList() const {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        ClearInList(0);
    }

    void ReleaseInternal() const;
    void FreeThis(Collector *prcc) const;

public:
    RefCountBaseGC(Collector *prcc) : RefCount(1) { _pRCC = prcc; }

    Collector *GetCollector() const { return reinterpret_cast<Collector *>(pRCCRaw & ~UPInt(Gen__Reserved)); }

    void AddRef_Unsafe() const { AddRef(); }
    void Release_Unsafe() const { Release(); }
    bool HasWeakRef() const { return (RefCount & Flag_HasWeakRef) != 0; }
    bool IsDeleteLast() const { return (RefCount & Flag_DeleteLast) != 0; }
    unsigned GetRefCount() const { return RefCount & Mask_RefCount; }

protected:
    void SetWeakRef() const { RefCount |= Flag_HasWeakRef; }
    void SetNotWeakRef() const { RefCount &= ~Flag_HasWeakRef; }
    void SetDeleteLast() const { RefCount |= Flag_DeleteLast; }
    void SetHasFinalize() const { RefCount |= Flag_HasFinalize; }

private:
    RefCountBaseGC(const RefCountBaseGC<StatType> &);
    RefCountBaseGC<StatType> &operator=(const RefCountBaseGC<StatType> &);

    void AddRef() const {
        Increment();
        RefCount &= ~((Mask_State << Shift_State) | Flag_ToBeFinalized);
    }

    void Release() const;

    // The lowest two bits of the pointer are the generation.
    union {
        mutable Collector *_pRCC;
        mutable UPInt pRCCRaw;
    };
    union {
        mutable const RefCountBaseGC<StatType> *pNext;
        mutable const RefCountBaseGC<StatType> *pNextRoot;
    };
    union {
        mutable const RefCountBaseGC<StatType> *pPrev;
        mutable const RefCountBaseGC<StatType> *pPrevRoot;
    };
    mutable unsigned long RefCount;
};

// Keeps objects that another thread let go until the collector can release them.
template <int StatType>
struct PtrReleaseProxy : public RefCountBase<PtrReleaseProxy<StatType>, StatType> {
    Ptr<RefCountNTSImpl> Data;
    SPtr<GASRefCountBase> Data2;
    Ptr<PtrReleaseProxy<StatType> > pNext;
};

template <int StatType>
class RefCountCollector : public RefCountBase<RefCountCollector<StatType>, StatType> {
    friend class RefCountBaseGC<StatType>;

public:
    struct RootDesc {
        const RefCountBaseGC<StatType> *pRootHead;
        unsigned nRoots;
    };

    class ListRootNode : public RefCountBaseGC<StatType> {
    public:
        ListRootNode() : RefCountBaseGC<StatType>(0) { }
        virtual void ForEachChild_GC(RefCountCollector<StatType> *, typename RefCountBaseGC<StatType>::GcOp) const { }
    };

    struct Stats {
        Ptr<AmpStats> AdvanceStats;
        unsigned RootsNumber;
        unsigned RootsFreedTotal;
        unsigned ObjectsIteratedNumber;
        unsigned ObjectsFreedTotal;
        unsigned GensNumber;

        Stats(AmpStats *advanceStats = 0) : AdvanceStats(advanceStats) { ResetStats(); }

        void ResetStats() {
            RootsNumber = RootsFreedTotal = ObjectsIteratedNumber = ObjectsFreedTotal = GensNumber = 0;
        }
    };

protected:
    enum {
        Flags_Collecting = 1,
        Flags_AddingRoot = 2,
        Flags_InCollect = 4,
        Flags_MarkInCycle = 8,
        Flags_RequireMoreCollect = 0x10,
        Flags_ForcedCleanup = 0x20
    };

    void CleanDelayedReleaseProxies(AmpStats *advanceStats);
    void AddToRootList(RootDesc &root, const RefCountBaseGC<StatType> *p);
    void AddRoot(const RefCountBaseGC<StatType> *p, bool force = false);

    RootDesc &GetRootDesc(const RefCountBaseGC<StatType> *p) { return Roots[p->GetGen()]; }
    const RootDesc &GetRootDesc(const RefCountBaseGC<StatType> *p) const { return Roots[p->GetGen()]; }

    // Whether the object is of a generation older than those collected now.
    bool IsExcluded(const RefCountBaseGC<StatType> *p) const { return unsigned(p->GetGen()) > CurrentMaxGen; }

public:
    void AddToList(const RefCountBaseGC<StatType> *p);
    void ReinsertToList(const RefCountBaseGC<StatType> *p);
    void RemoveFromRoots(const RefCountBaseGC<StatType> *p);
    void AddToExcludedRoots(const RefCountBaseGC<StatType> *p);
    void RemoveFromExcludedRoots(const RefCountBaseGC<StatType> *p);

private:
    RefCountCollector(const RefCountCollector<StatType> &);
    RefCountCollector<StatType> &operator=(const RefCountCollector<StatType> &);

public:
    RefCountCollector() : Flags(0), pExcludedRoots(0) {
        CurrentMaxGen = RefCountBaseGC<StatType>::Gen_Max;
        pLastPtr = &ListRoot;
        memset(Roots, 0, sizeof(Roots));
        memset(&FinalizeRoots, 0, sizeof(FinalizeRoots));
    }

    virtual ~RefCountCollector() {
        Flags |= Flags_ForcedCleanup;
        Collect(RefCountBaseGC<StatType>::Gen_Max, false, 0);
    }

    bool Collect(unsigned maxGeneration, bool upgradeGen, Stats *pstats);

    UPInt GetRootsCount(unsigned maxGeneration) const {
        UPInt count = 0;
        for (unsigned i = 0; i <= maxGeneration; ++i)
            count += Roots[i].nRoots;
        return count;
    }

    bool IsCollecting() const { return (Flags & Flags_Collecting) != 0; }
    bool IsAddingRoot() const { return (Flags & Flags_AddingRoot) != 0; }
    bool IsMarkInCycle() const { return (Flags & Flags_MarkInCycle) != 0; }
    bool IsInCollect() const { return (Flags & Flags_InCollect) != 0; }
    bool DoesRequireAdditionalCollect() const { return (Flags & Flags_RequireMoreCollect) != 0; }

    void AddDelayedReleaseProxy(PtrReleaseProxy<StatType> *p);

    static bool IsDisableOp(typename RefCountBaseGC<StatType>::GcOp op) { return op == RefCountBaseGC<StatType>::DisableCall; }
    static bool IsReleaseOp(typename RefCountBaseGC<StatType>::GcOp op) { return op == RefCountBaseGC<StatType>::ReleaseCall; }

    void CollectChildren(const RefCountBaseGC<StatType> *p);

private:
    void HandleWeakRef(const RefCountBaseGC<StatType> *p);

protected:
    RootDesc Roots[RefCountBaseGC<StatType>::Gen_Max + 1];
    RootDesc FinalizeRoots;
    typename RefCountBaseGC<StatType>::GcOp CollectorFunc;
    ListRootNode ListRoot;  // the head of the ring of objects that Collect looks at
    const RefCountBaseGC<StatType> *pLastPtr;
    Hash<GASRefCountBase *, WeakProxy *> WProxyHash;
    unsigned CurrentMaxGen;
    unsigned char Flags;
    Ptr<PtrReleaseProxy<StatType> > HeadDelayedPtrRelease;
    const RefCountBaseGC<StatType> *pExcludedRoots;
};

template <int StatType>
inline void RefCountBaseGC<StatType>::Release() const {
    if (!IsRefCntZero()) {
        --RefCount;
        ReleaseInternal();
    }
}

template <int StatType>
void RefCountBaseGC<StatType>::FreeThis(Collector *) const {
    SetState(State_InUse);
    if (IsInList())
        RemoveFromList();
    else if (IsInRootList())
        GetCollector()->RemoveFromRoots(this);
    delete this;
}

template <int StatType>
void RefCountBaseGC<StatType>::UpgradeGen() const {
    Generation g = GetGen();
    if (g < Gen_Max)
        SetGen(Generation(g + 1));
}

template <int StatType>
void RefCountBaseGC<StatType>::ReleaseInternal() const {
    Collector *prcc = GetCollector();
    if (IsRefCntZero()) {
        if (HasFinalize())
            const_cast<RefCountBaseGC<StatType> *>(this)->Finalize_GC();
        if (IsInList())
            SetDelayedRelease();
        else
            FreeThis(prcc);
    }
    else if (!IsInState(State_Root)) {
        if (!IsInList() && !IsInRootList())
            prcc->AddRoot(this);
        else
            SetState(State_Root);
    }
}

template <int StatType>
void RefCountBaseGC<StatType>::MarkInCycle(Collector *prcc) const {
    if (!IsInState(State_InCycle)) {
        SetState(State_InCycle);
        ForEachChild_GC(prcc, MarkInCycleCall);
    }
}

// Moves the object behind the one that is scanned now.
template <int StatType>
void RefCountCollector<StatType>::ReinsertToList(const RefCountBaseGC<StatType> *p) {
    if (p->IsInList()) {
        p->pPrev->pNext = p->pNext;
        p->pNext->pPrev = p->pPrev;
        p->pPrev = pLastPtr->pNext->pPrev;
        p->pNext = pLastPtr->pNext;
        pLastPtr->pNext->pPrev = p;
        pLastPtr->pNext = p;
    }
}

template <int StatType>
void RefCountCollector<StatType>::AddToList(const RefCountBaseGC<StatType> *p) {
    RemoveFromRoots(p);
    if (!p->IsInList()) {
        p->pPrev = pLastPtr->pNext->pPrev;
        p->pNext = pLastPtr->pNext;
        pLastPtr->pNext->pPrev = p;
        pLastPtr->pNext = p;
        pLastPtr = p;
        p->SetInList();
    }
}

template <int StatType>
void RefCountCollector<StatType>::AddDelayedReleaseProxy(PtrReleaseProxy<StatType> *p) {
    if (p) {
        if (!HeadDelayedPtrRelease) {
            HeadDelayedPtrRelease = p;
            p->pNext = 0;
        }
        else {
            p->pNext = HeadDelayedPtrRelease;
            HeadDelayedPtrRelease = p;
        }
    }
}

template <int StatType>
void RefCountCollector<StatType>::CleanDelayedReleaseProxies(AmpStats *) {
    Ptr<PtrReleaseProxy<StatType> > p = HeadDelayedPtrRelease;
    HeadDelayedPtrRelease = 0;
    if (p)
        Flags |= Flags_RequireMoreCollect;
    while (p) {
        Ptr<PtrReleaseProxy<StatType> > next = p->pNext;
        p->pNext = 0;
        p = next;
    }
}

template <int StatType>
inline void RefCountCollector<StatType>::AddToRootList(RootDesc &root, const RefCountBaseGC<StatType> *p) {
    p->pNextRoot = root.pRootHead;
    p->pPrevRoot = 0;
    if (root.pRootHead)
        root.pRootHead->pPrevRoot = p;
    ++root.nRoots;
    root.pRootHead = p;
    p->SetInRootList();
}

template <int StatType>
inline void RefCountCollector<StatType>::AddRoot(const RefCountBaseGC<StatType> *p, bool force) {
    if (!IsMarkInCycle() || force) {
        AddToRootList(GetRootDesc(p), p);
        p->SetState(RefCountBaseGC<StatType>::State_Root);
    }
}

template <int StatType>
void RefCountCollector<StatType>::RemoveFromRoots(const RefCountBaseGC<StatType> *p) {
    if (p->IsInRootList() && !p->IsInList()) {
        RootDesc &root = GetRootDesc(p);
        if (p->pPrevRoot)
            p->pPrevRoot->pNextRoot = p->pNextRoot;
        else
            root.pRootHead = p->pNextRoot;
        if (p->pNextRoot)
            p->pNextRoot->pPrevRoot = p->pPrevRoot;
        p->ClearInRootList();
        p->pPrevRoot = p->pNextRoot = 0;
        --root.nRoots;
    }
}

template <int StatType>
bool RefCountCollector<StatType>::Collect(unsigned maxGeneration, bool upgradeGen, Stats *pstats) {
    typedef RefCountBaseGC<StatType> Object;

    Flags &= ~Flags_RequireMoreCollect;
    if (!IsInCollect() && !IsAddingRoot()) {
        AmpStats *advanceStats = pstats ? pstats->AdvanceStats : 0;
        Flags |= Flags_InCollect;

        unsigned rootsNumber = 0;
        unsigned objectsFreed = 0;
        unsigned objectsIterated = 0;
        if (Flags & Flags_ForcedCleanup) {
            maxGeneration = Object::Gen_Max;
            upgradeGen = false;
        }
        CurrentMaxGen = maxGeneration;

        do {
            Flags |= Flags_Collecting;
            ListRoot.pNext = ListRoot.pPrev = pLastPtr = &ListRoot;
            ListRoot.SetInList();

            // Subtract the references that the objects reachable from the roots have to each other.
            unsigned roots = 0;
            Flags |= Flags_MarkInCycle;
            for (unsigned i = 0; i < maxGeneration + 1; ++i) {
                RootDesc &root = Roots[i];
                while (root.pRootHead) {
                    const Object *pcur = root.pRootHead;
                    root.pRootHead = pcur->pNextRoot;
                    if (root.pRootHead)
                        root.pRootHead->pPrevRoot = 0;
                    pcur->ClearInRootList();
                    --root.nRoots;

                    if (pcur->IsInState(Object::State_Root)) {
                        if (!IsExcluded(pcur)) {
                            AddToList(pcur);
                            while (pcur != &ListRoot) {
                                const Object *pnext;
                                if (!IsExcluded(pcur)) {
                                    pcur->MarkInCycle(this);
                                    pnext = pcur->pNext;
                                }
                                else {
                                    pnext = pcur->pNext;
                                    if (pcur->IsInList()) {
                                        if (pLastPtr == pcur)
                                            pLastPtr = pcur->pPrev;
                                        pcur->RemoveFromList();
                                    }
                                    if (!pcur->IsInRootList()) {
                                        pcur->SetState(Object::State_InUse);
                                        AddRoot(pcur, true);
                                    }
                                    else
                                        pcur->SetState(Object::State_Root);
                                }
                                pcur = pnext;
                            }
                        }
                        else {
                            pcur->SetState(Object::State_InUse);
                            AddRoot(pcur, true);
                        }
                    }
                    ++roots;
                }
            }
            Flags &= ~Flags_MarkInCycle;
            if (roots == 0)
                break;
            rootsNumber += roots;

            // What still has references is in use, with everything it refers to.
            bool finalize = false;
            for (const Object *pcur = ListRoot.pNext; pcur != &ListRoot; pcur = pcur->pNext) {
                ++objectsIterated;
                if (pcur->GetRefCount() > 0) {
                    pcur->SetState(Object::State_InUse);
                    pLastPtr = pcur;
                    pcur->ForEachChild_GC(this, Object::ScanInUseCall);
                }
                else {
                    if (pcur->HasFinalize())
                        finalize = true;
                    pcur->SetState(Object::State_Garbage);
                }
            }

            // Garbage with a finalizer, and everything it refers to, lives until the finalizer has run.
            if (finalize) {
                const Object *pcur = ListRoot.pNext;
                pLastPtr = &ListRoot;
                while (pcur != &ListRoot) {
                    if (pcur->IsInState(Object::State_Garbage)) {
                        if (pcur->HasFinalize()) {
                            pcur->SetState(Object::State_InUse);
                            pLastPtr = pcur;
                            pcur->ForEachChild_GC(this, Object::ScanTempInUseCall);
                            pcur->MarkToBeFinalized();
                        }
                    }
                    else if (pcur->IsInState(Object::State_TempInUse)) {
                        pcur->SetState(Object::State_InUse);
                        pLastPtr = pcur;
                        pcur->ForEachChild_GC(this, Object::ScanTempInUseCall);
                    }
                    pcur = pcur->pNext;
                }
            }

            const Object *pcur = ListRoot.pNext;
            pLastPtr = &ListRoot;
            while (pcur != &ListRoot) {
                const Object *pnext = pcur->pNext;
                if (pcur->IsInState(Object::State_Garbage)) {
                    if (!pcur->IsDeleteLast()) {
                        pcur->RemoveFromList();
                        HandleWeakRef(pcur);
                        pcur->Free_GC(this);
                        ++objectsFreed;
                    }
                }
                else {
                    if (upgradeGen)
                        pcur->UpgradeGen();
                    pcur->RemoveFromList();
                    if (pcur->IsDelayedRelease()) {
                        pcur->ClearDelayedRelease();
                        pcur->ReleaseInternal();
                    }
                    else if (pcur->ToBeFinalized())
                        AddToRootList(FinalizeRoots, pcur);
                    else if (pcur->IsInState(Object::State_Root) && !pcur->IsInRootList()) {
                        pcur->SetState(Object::State_InUse);
                        AddRoot(pcur);
                    }
                }
                pcur = pnext;
            }

            // Only the objects to delete last are left.
            pcur = ListRoot.pNext;
            while (pcur != &ListRoot) {
                const Object *pnext = pcur->pNext;
                HandleWeakRef(pcur);
                pcur->Free_GC(this);
                ++objectsFreed;
                pcur = pnext;
            }
            pLastPtr = &ListRoot;
            ListRoot.ClearInList(this);
            Flags &= ~Flags_Collecting;

            if (finalize) {
                while (FinalizeRoots.pRootHead) {
                    const Object *pobj = FinalizeRoots.pRootHead;
                    FinalizeRoots.pRootHead = pobj->pNextRoot;
                    if (FinalizeRoots.pRootHead)
                        FinalizeRoots.pRootHead->pPrevRoot = 0;
                    pobj->ClearInRootList();
                    if (pobj->ToBeFinalized()) {
                        pobj->ClearFinalize();
                        pobj->Increment();
                        const_cast<Object *>(pobj)->Finalize_GC();
                        pobj->Decrement();
                        RemoveFromRoots(pobj);
                        pobj->SetState(Object::State_InUse);
                        pobj->SetGen(Object::Gen_NewBorn);
                        AddRoot(pobj);
                    }
                }
            }
            upgradeGen = false;
        } while (Roots[Object::Gen_NewBorn].pRootHead || (maxGeneration == Object::Gen_Old && Roots[Object::Gen_Old].pRootHead) ||
                 (maxGeneration >= Object::Gen_Young && Roots[Object::Gen_Young].pRootHead));

        if (pstats) {
            pstats->RootsNumber = rootsNumber;
            pstats->ObjectsFreedTotal = objectsFreed;
            pstats->RootsFreedTotal = rootsNumber < objectsFreed ? rootsNumber : objectsFreed;
            pstats->ObjectsIteratedNumber = objectsIterated;
            pstats->GensNumber = maxGeneration + 1;
            if (advanceStats) {
                advanceStats->AddGcRoots(pstats->RootsNumber);
                advanceStats->AddGcFreedRoots(pstats->RootsFreedTotal);
            }
        }
        Flags &= ~(Flags_InCollect | Flags_ForcedCleanup);
        CleanDelayedReleaseProxies(advanceStats);
        return true;
    }
    if (pstats)
        pstats->ResetStats();
    return false;
}


class ASRefCountCollector : public RefCountCollector<328> {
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
    void Collect(unsigned maxGeneration, bool upgradeGen, Stats *pstats) {
        RefCountCollector<328>::Collect(maxGeneration, upgradeGen, pstats);
    }
    unsigned CheckGenerations(bool *);
public:
    ASRefCountCollector();
    void SetParams(unsigned, unsigned, unsigned, unsigned, unsigned);
    void AdvanceFrame(unsigned *, unsigned *, AmpStats *);
    void ForceCollect(AmpStats *, unsigned);
    void ForceEmergencyCollect(AmpStats *);
    void ScheduleCollect(unsigned collectFlags) { CollectionScheduledFlags = (collectFlags & ~Collect_UpgradeGens) | Collect_Quick; }

    void CollectIfScheduled(AmpStats *advanceStats) {
        unsigned collectFlags = CollectionScheduledFlags;
        if (collectFlags) {
            CollectionScheduledFlags = 0;
            ForceCollect(advanceStats, collectFlags);
        }
    }

    void SuspendGC(bool suspend) {
        if (suspend)
            ++SuspendCnt;
        else
            --SuspendCnt;
    }

    bool IsSuspended() const { return SuspendCnt > 0; }
private:
    unsigned FrameCnt;
    unsigned MaxRootCount;
    unsigned PeakRootCount;
    unsigned LastRootCount;
    unsigned LastCollectedRoots;
    unsigned LastPeakRootCount;
    unsigned TotalFramesCount;
    unsigned LastCollectionFrameNum;
    unsigned PresetMaxRootCount;
    unsigned MaxFramesBetweenCollections;
    unsigned RunsCnt;
    unsigned RunsToUpgradeGen;
    unsigned RunsToCollectYoung;
    unsigned RunsToCollectOld;
    unsigned CollectionScheduledFlags;
    unsigned char SuspendCnt;
};

class WeakProxy : public NewOverrideBase<328> {
    WeakProxy(const WeakProxy &);
public:
    WeakProxy(GASRefCountBase *pobject) : RefCount(1), pObject(pobject) { }
    bool IsAlive() const { return pObject != 0; }
    void NotifyObjectDied() { pObject = 0; }
    GASRefCountBase *GetObjectA() const { return pObject; }
    void AddRef() const { ++RefCount; }

    void Release() const {
        if (--RefCount == 0)
            delete this;
    }

private:
    void operator=(const WeakProxy &);
    mutable int RefCount;
    GASRefCountBase *pObject;
};

class GASRefCountBase : public RefCountBaseGC<328> {
    GASRefCountBase(const GASRefCountBase &);
public:
    GASRefCountBase(ASRefCountCollector *prcc) : RefCountBaseGC<328>(prcc) { }
    virtual ~GASRefCountBase();
    Pickable<WeakProxy> CreateWeakProxy();
};

template <int StatType>
void RefCountCollector<StatType>::HandleWeakRef(const RefCountBaseGC<StatType> *p) {
    if (p->HasWeakRef()) {
        p->SetNotWeakRef();
        WeakProxy *proxy;
        if (WProxyHash.Get((GASRefCountBase *)p, &proxy) && proxy) {
            proxy->NotifyObjectDied();
            proxy->Release();
            WProxyHash.Remove((GASRefCountBase *)p);
        }
    }
}

// For the implementations of ForEachChild_GC: calls op with a member that is not null.
inline void ForEachChild_GC(RefCountCollector<328> *prcc, const Value &v, RefCountBaseGC<328>::GcOp op);

template <class T, int StatType>
inline void ForEachChild_GC(RefCountCollector<StatType> *prcc, const SPtr<T> &sp, typename RefCountBaseGC<StatType>::GcOp op) {
    if (sp.GetPtr())
        op(prcc, (const RefCountBaseGC<StatType> **)sp.GetRawPtr());
}

template <class T, int StatType>
inline void ForEachChild_GC_Const(RefCountCollector<StatType> *prcc, const SPtr<T> &sp, typename RefCountBaseGC<StatType>::GcOp op) {
    if (sp.GetPtr())
        op(prcc, (const RefCountBaseGC<StatType> **)sp.GetRawPtr());
}

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
