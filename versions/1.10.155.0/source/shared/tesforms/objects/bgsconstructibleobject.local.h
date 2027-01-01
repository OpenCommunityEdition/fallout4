#pragma once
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

namespace `anonymous-namespace' {

struct RecipeFinder {
    RecipeFinder(const TESForm *);
    BSContainer::ForEachResult operator()(TESForm *);
    BGSConstructibleObject * QFound() const;
private:
    const TESForm * pSearch;  // 0x0
    BGSConstructibleObject * pFound;  // 0x8
};

class ComponentFinder {
    ComponentFinder(const `anonymous-namespace'::ComponentFinder &);
public:
    ComponentFinder(BGSComponent *, unsigned int, BSScrapArray<BSTTuple<TESBoundObject *, unsigned int> > *, BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> *);
    BSContainer::ForEachResult operator()(const BGSInventoryItem &);
    unsigned int QStillNeeded() const;
    bool QHasRequired() const;
    void SetEvalScrapItems(bool);
private:
    `anonymous-namespace'::ComponentFinder & operator=(const `anonymous-namespace'::ComponentFinder &);
    BGSComponent * pSearchComp;  // 0x0
    BSScrapArray<BSTTuple<TESBoundObject *, unsigned int> > * pOutItemsA;  // 0x8
    BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> * pRequiredItemsA;  // 0x10
    unsigned int uiRequiredCount;  // 0x18
    unsigned int uiStillNeeded;  // 0x1c
    bool EvaluatingScrapItems;  // 0x20
};

}  // namespace `anonymous-namespace'
