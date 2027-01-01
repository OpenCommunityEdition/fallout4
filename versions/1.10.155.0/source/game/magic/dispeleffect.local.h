#pragma once
#include "bscore/bscoretypes.h"
#include "bssystem/bstsmartpointer.h"

class ActiveEffect;
class Actor;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace {

struct DispelAppropriateEffectsVisitor {
    DispelAppropriateEffectsVisitor(ActiveEffect *, Actor *);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &);
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spDispeller;
    Actor *pCost;
};

}  // namespace
