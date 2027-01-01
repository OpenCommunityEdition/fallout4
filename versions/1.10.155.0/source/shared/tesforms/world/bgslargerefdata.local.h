#pragma once
#include "bscore/bscoretypes.h"
#include "shared/misc/bgsdynamicpersistencemanager.h"
#include "shared/tesforms/world/bgslargerefdata.h"

class BSTArrayHeapAllocator;
class TESForm;
class TESObjectCELL;
class TESObjectREFR;
template <class T, class U> class BSTArray;

class QueuedPromoteLargeReferencesTask : public QueuedPromoteReferencesTask {
public:
    QueuedPromoteLargeReferencesTask(TESObjectCELL *apOwner);
    virtual bool GetDescription(char *apDescription, unsigned int aiSize) const;
    virtual void Finish();
    virtual void PostProcess();
};

class OverlapRefDataRemoverFunc {
public:
    OverlapRefDataRemoverFunc(unsigned int auiRefID);
    BSContainer::ForEachResult operator()(BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator> *apSearchArray);
private:
    unsigned int uiRemoveRefID;
};

namespace {

struct OwnerCellChecker {
    OwnerCellChecker(const OwnerCellChecker &);
    OwnerCellChecker(const TESObjectREFR &);
    BSContainer::ForEachResult operator()(TESForm *);
    OwnerCellChecker &operator=(const OwnerCellChecker &);
    const TESObjectREFR &rRef;
    bool bAttached;
};

}
