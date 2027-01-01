#pragma once
#include "bscore/bsautolock.h"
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

    void AddMovedReference(unsigned int aiFormID) {
        BSAutoLock<BSSpinLock> lock(Lock);
        MovedReferencesMap.SetAt(aiFormID, aiFormID);
    }

    bool GetMovedReference(unsigned int aiFormID) const {
        BSAutoLock<BSSpinLock> lock(Lock);
        return MovedReferencesMap.QContainsKey(aiFormID);
    }

    bool RemoveMovedReference(unsigned int aiFormID) {
        BSAutoLock<BSSpinLock> lock(Lock);
        return MovedReferencesMap.Remove(aiFormID);
    }

    void AddReference(unsigned int aiWorldSpaceID, unsigned int aiReferenceID, const NiPoint3 &arReferenceLocation);

    void AddReference(unsigned int aiCellID, unsigned int aiReferenceID) {
        BSAutoLock<BSSpinLock> lock(Lock);
        InteriorReferencesMap.AddReference(aiCellID, aiReferenceID);
    }

    void RemoveReference(unsigned int aiWorldSpaceID, unsigned int aiReferenceID, const NiPoint3 &arReferenceLocation);

    void RemoveReference(unsigned int aiCellID, unsigned int aiReferenceID) {
        BSAutoLock<BSSpinLock> lock(Lock);
        InteriorReferencesMap.RemoveReference(aiCellID, aiReferenceID);
    }

    void LoadReferencesForCell(TESObjectCELL *apCell, BGSReconstructFormsInAllFilesMap *apReconstructForms);
    void LoadChangedReference(unsigned int aiRefID, BGSReconstructFormsInAllFilesMap *apReconstructForms);
protected:
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> MovedReferencesMap;
    BGSCellNumericIDArrayMap InteriorReferencesMap;
    BSTHashMap<unsigned int, BGSCellNumericIDArrayMap *, BSTDefaultScatterTable> WorldspaceReferencesMap;
    mutable BSSpinLock Lock;
};
