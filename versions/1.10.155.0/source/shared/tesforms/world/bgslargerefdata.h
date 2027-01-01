#pragma once
#include "bscore/bstscattertable.h"
#include "bscore/bsthashmap.h"

class BSTArrayHeapAllocator;
class QueuedPromoteLargeReferencesTask;
class TESFile;
class TESObjectCELL;
class TESObjectREFR;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class NiPointer;

class BGSLargeRefData {
public:
    struct REF_CELL_DATA {
        unsigned int uiRefID;
        unsigned int uiParentCellKey;
    };
    BGSLargeRefData();
    ~BGSLargeRefData();
    void LoadChunk(TESFile *apFile);
    void AddOverlapData(unsigned int auiRefID, unsigned int auiRefParentCellKey, unsigned int auiOverlapCellKey);
    void RemoveOverlapDataForRef(unsigned int auiRefID);
    void ClearAllOverlapData();
    void AddOverlapDataForRef(TESObjectREFR *apRef);
    static bool IsLargeRef(TESObjectREFR *apRef);
    static bool ShouldAttachLargeRef(TESObjectREFR *apRef);
    void HandleCellAttachDetach(TESObjectCELL *apCell, bool abAttach);
    void PromoteLargeRefsForCell(TESObjectCELL *apCell);
    void DemoteLargeRefsForCell(TESObjectCELL *apCell);
    void ClearPromoteTask(TESObjectCELL *apCell);
private:
    BSTHashMap<unsigned int, BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> CellOverlappingRefMap;
    BSTHashMap<unsigned int, NiPointer<QueuedPromoteLargeReferencesTask>, BSTDefaultScatterTable> CellPromoteTaskMap;
};
