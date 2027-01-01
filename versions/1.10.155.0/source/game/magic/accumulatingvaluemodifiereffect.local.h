#pragma once
#include "bscore/bscoretypes.h"
#include "bssystem/bstsmartpointer.h"

class AccumulatingValueModifierEffect;
class ActiveEffect;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class FindMaxMagnitudeVisitor {
public:
    FindMaxMagnitudeVisitor(AccumulatingValueModifierEffect *apIgnoreEffect);
    float QMaxMagnitude() const;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &arspEffect);
private:
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spIgnoreEffect;
    float fMaxMagnitude;
};

class FinishActiveEffectVisitor {
public:
    FinishActiveEffectVisitor(AccumulatingValueModifierEffect *apEndingEffect);
    bool QFound() const;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &arspEffect);
private:
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEndingEffect;
    bool bFound;
};
