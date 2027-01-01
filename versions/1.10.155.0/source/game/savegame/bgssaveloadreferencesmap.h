#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bsthashmap.h"

class BGSCellNumericIDArrayMap;
class BGSReconstructFormsInAllFilesMap;
class BSTArrayHeapAllocator;
class NiPoint3;
class TESObjectCELL;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTDefaultScatterTable;

class BGSCellNumericIDArrayMap : public BSTHashMap<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> {
public:
    BGSCellNumericIDArrayMap();
    ~BGSCellNumericIDArrayMap();
    void Clear();
    void AddReference(unsigned int aiCellID, unsigned int aiReferenceID);
    void RemoveReference(unsigned int aiCellID, unsigned int aiReferenceID);
};

class BGSSaveLoadReferencesMap {
public:
    BGSSaveLoadReferencesMap();
    ~BGSSaveLoadReferencesMap();
    void Clear();
    void AddMovedReference(unsigned int aiFormID);
    bool GetMovedReference(unsigned int aiFormID) const;
    bool RemoveMovedReference(unsigned int aiFormID);
    void AddReference(unsigned int aiWorldSpaceID, unsigned int aiReferenceID, const NiPoint3 & arReferenceLocation);
    void AddReference(unsigned int aiCellID, unsigned int aiReferenceID);
    void RemoveReference(unsigned int aiWorldSpaceID, unsigned int aiReferenceID, const NiPoint3 & arReferenceLocation);
    void RemoveReference(unsigned int aiCellID, unsigned int aiReferenceID);
    void LoadReferencesForCell(TESObjectCELL * apCell, BGSReconstructFormsInAllFilesMap * apReconstructForms);
    void LoadChangedReference(unsigned int aiRefID, BGSReconstructFormsInAllFilesMap * apReconstructForms);
protected:
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> MovedReferencesMap;  // 0x0
    BGSCellNumericIDArrayMap InteriorReferencesMap;  // 0x30
    BSTHashMap<unsigned int, BGSCellNumericIDArrayMap *, BSTDefaultScatterTable> WorldspaceReferencesMap;  // 0x60
    BSSpinLock Lock;  // 0x90
};
