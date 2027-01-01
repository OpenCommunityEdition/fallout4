#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/misc/gridarray.h"

class GridCellArray;
class NiNode;
class TESObjectCELL;
class TESObjectREFR;
struct GridCell;
struct RunAnimationsParams;
template <class T> class BSScrapArray;
template <class T> class NiPointer;
namespace BSJobs { class JobList; }

struct GridCell {
    TESObjectCELL * pCell;  // 0x0
};

class GridCellArray : public GridArray {
public:
    class QueuedAttach {
    public:
        enum ProgressiveAttachState {
            PROGRESSIVE_ATTACH_TO_WORLD,
            PROGRESSIVE_ATTACH_MODELS,
            PROGRESSIVE_ATTACH_REGISTER_COMBINED_OBJECT_VISIBILITY,
            PROGRESSIVE_ATTACH_DONE,
        };
        QueuedAttach(TESObjectCELL *apCell) : pCell(apCell), AttachState(PROGRESSIVE_ATTACH_TO_WORLD) {}
        QueuedAttach();
        bool operator==(const GridCellArray::QueuedAttach &arRhs) const { return pCell == arRhs.pCell; }
        TESObjectCELL * pCell;  // 0x0
        GridCellArray::QueuedAttach::ProgressiveAttachState AttachState;  // 0x8
    };
    class QueuedDetach {
    public:
        enum ProgressiveDetachState {
            PROGRESSIVE_DETACH_ACTORS_NEXT,
            PROGRESSIVE_DETACH_REFS_NEXT,
            PROGRESSIVE_DETACH_COMBINED_ART_NEXT,
            PROGRESSIVE_DETACH_DONE,
        };
        QueuedDetach(TESObjectCELL *apCell) : pCell(apCell), DetachState(PROGRESSIVE_DETACH_ACTORS_NEXT) {}
        QueuedDetach();
        bool operator==(const GridCellArray::QueuedDetach &arRhs) const { return pCell == arRhs.pCell; }
        TESObjectCELL * pCell;  // 0x0
        GridCellArray::QueuedDetach::ProgressiveDetachState DetachState;  // 0x8
    };
    struct AutoDisableQueuedCellAttachDetach {
    private:
        AutoDisableQueuedCellAttachDetach(const GridCellArray::AutoDisableQueuedCellAttachDetach & arGrid);
        AutoDisableQueuedCellAttachDetach();
    public:
        AutoDisableQueuedCellAttachDetach(GridCellArray &arGrid) : rGrid(arGrid) { rGrid.EnableQueuedCellAttachDetach(false); }
        ~AutoDisableQueuedCellAttachDetach() { rGrid.EnableQueuedCellAttachDetach(true); }
    private:
        GridCellArray::AutoDisableQueuedCellAttachDetach & operator=(const GridCellArray::AutoDisableQueuedCellAttachDetach &);
        GridCellArray & rGrid;  // 0x0
    };
    GridCellArray();
    virtual ~GridCellArray();
    GridCell * Get(unsigned int aiX, unsigned int aiY) const;
    void Set(unsigned int aiX, unsigned int aiY, TESObjectCELL * apGridCell);
    void Set(unsigned int aiX, unsigned int aiY, GridCell * apGridCell);
    bool GetAttached(unsigned int aiX, unsigned int aiY) const;
    bool HasAllCellsLoaded() const;
    bool HasPendingAttachDetach() const;
    void Init(bool abInitStatics);
    virtual void KillAll();
    virtual bool SetCenter(int aiX, int aiY);
    virtual void Detach(unsigned int aiX, unsigned int aiY);
    virtual void ClearItem(unsigned int aiX, unsigned int aiY);
    virtual void MoveItem(unsigned int aiX1, unsigned int aiY1, unsigned int aiX2, unsigned int aiY2);
    virtual void SwapItem(unsigned int aiX1, unsigned int aiY1, unsigned int aiX2, unsigned int aiY2);
    void ClearLandAttached();
    void AttachAllLand3D();
    void UpdateDistantLandBlending();
    void RunReferenceMovement(BSScrapArray<NiPointer<TESObjectREFR> > & arOutRefsToMoveToNewSpacesA);
    void AttachToWorld(NiNode * apRoot, unsigned int aiX, unsigned int aiY);
    void UpdateManagedNodes(float afTime, BSJobs::JobList * apJobList);
    void RunAnimations(const RunAnimationsParams & arParams) const;
    void ShowLandBorders(bool abShow);
    void ShowPrimitives(bool abShow);
    void ToggleCollisionGeometry();
    void ShowWaterCurrentGeometry(bool abShow);
    void ClearItemForCell(TESObjectCELL * apCell);
    static void FixGridsToLoadINISetting();

    // Calls a functor for the attached cells, from the given cell on.
    template <class Functor>
    BSContainer::ForEachResult ForEachAttachedCell(Functor &arFunctor, TESObjectCELL *apStartCell = 0) {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (unsigned int x = 0; x < iDimension && eresult == BSContainer::Continue; ++x) {
            for (unsigned int y = 0; y < iDimension && eresult == BSContainer::Continue; ++y) {
                TESObjectCELL *pcell = Get(x, y)->pCell;
                if (pcell && pcell->GetAttached()) {
                    if (apStartCell && apStartCell == pcell)
                        apStartCell = 0;
                    if (!apStartCell)
                        eresult = arFunctor(*pcell);
                }
            }
        }
        return eresult;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachAttachedCell(const Functor &arFunctor, TESObjectCELL *apStartCell = 0) {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (unsigned int x = 0; x < iDimension && eresult == BSContainer::Continue; ++x) {
            for (unsigned int y = 0; y < iDimension && eresult == BSContainer::Continue; ++y) {
                TESObjectCELL *pcell = Get(x, y)->pCell;
                if (pcell && pcell->GetAttached()) {
                    if (apStartCell && apStartCell == pcell)
                        apStartCell = 0;
                    if (!apStartCell)
                        eresult = arFunctor(*pcell);
                }
            }
        }
        return eresult;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachCell(const Functor &arFunctor) {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (unsigned int x = 0; x < iDimension && eresult == BSContainer::Continue; ++x) {
            for (unsigned int y = 0; y < iDimension && eresult == BSContainer::Continue; ++y) {
                TESObjectCELL *pcell = Get(x, y)->pCell;
                if (pcell)
                    eresult = arFunctor(*pcell);
            }
        }
        return eresult;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachQueuedDetachCell(const Functor &arFunctor) {
        return QueuedDetachA.ForEach(arFunctor);
    }

    void EnableQueuedCellAttachDetach(bool abEnable);
    void PerformQueuedCellAttachDetach(bool abAll);
    void ReleaseCell(TESObjectCELL * apCell);
protected:
    GridCell * pGridCellA;  // 0x18
    unsigned int CellAttachDetachQueueDisabled;  // 0x20
    BSTArray<GridCellArray::QueuedAttach, BSTArrayHeapAllocator> QueuedAttachA;  // 0x28
    BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator> QueuedDetachA;  // 0x40
    NiPoint3 WorldCenter;  // 0x58
    bool bLandAttached;  // 0x64
};
