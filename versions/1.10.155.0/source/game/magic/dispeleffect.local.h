#pragma once
#include "bscore/bscoretypes.h"
#include "bssystem/bstsmartpointer.h"

class ActiveEffect;
class Actor;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace `anonymous-namespace' {

struct DispelAppropriateEffectsVisitor {
    DispelAppropriateEffectsVisitor(ActiveEffect *, Actor *);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &);
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spDispeller;  // 0x0
    Actor * pCost;  // 0x8
};

}  // namespace `anonymous-namespace'
