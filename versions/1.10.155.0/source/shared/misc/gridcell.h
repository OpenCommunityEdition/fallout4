#pragma once
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/misc/gridarray.h"

class BSTArrayHeapAllocator;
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
        QueuedAttach(TESObjectCELL * apCell);
        QueuedAttach();
        bool operator==(const GridCellArray::QueuedAttach & arRhs) const;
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
        QueuedDetach(TESObjectCELL * apCell);
        QueuedDetach();
        bool operator==(const GridCellArray::QueuedDetach & arRhs) const;
        TESObjectCELL * pCell;  // 0x0
        GridCellArray::QueuedDetach::ProgressiveDetachState DetachState;  // 0x8
    };
    struct AutoDisableQueuedCellAttachDetach {
    private:
        AutoDisableQueuedCellAttachDetach(const GridCellArray::AutoDisableQueuedCellAttachDetach & arGrid);
        AutoDisableQueuedCellAttachDetach();
    public:
        AutoDisableQueuedCellAttachDetach(GridCellArray & arGrid);
        ~AutoDisableQueuedCellAttachDetach();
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
