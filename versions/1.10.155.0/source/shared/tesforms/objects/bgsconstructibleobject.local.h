#pragma once
#include "bscore/bsttuple.h"
#include "bscore/bscoretypes.h"

class BGSComponent;
class BGSConstructibleObject;
class BGSInventoryItem;
class BSTArrayHeapAllocator;
class TESBoundObject;
class TESForm;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTTuple;
template <class T> class BSScrapArray;
namespace BGSTypedFormValuePair { union SharedVal; }

namespace {

struct RecipeFinder {
    RecipeFinder(const TESForm *);
    BSContainer::ForEachResult operator()(TESForm *);
    BGSConstructibleObject *QFound() const;
private:
    const TESForm *pSearch;
    BGSConstructibleObject *pFound;
};

class ComponentFinder {
    ComponentFinder(const ComponentFinder &);
public:
    ComponentFinder(BGSComponent *, unsigned int, BSScrapArray<BSTTuple<TESBoundObject *, unsigned int> > *, BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> *);
    BSContainer::ForEachResult operator()(const BGSInventoryItem &);
    unsigned int QStillNeeded() const;
    bool QHasRequired() const;
    void SetEvalScrapItems(bool);
private:
    ComponentFinder &operator=(const ComponentFinder &);
    BGSComponent *pSearchComp;
    BSScrapArray<BSTTuple<TESBoundObject *, unsigned int> > *pOutItemsA;
    BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> *pRequiredItemsA;
    unsigned int uiRequiredCount;
    unsigned int uiStillNeeded;
    bool EvaluatingScrapItems;
};

}
