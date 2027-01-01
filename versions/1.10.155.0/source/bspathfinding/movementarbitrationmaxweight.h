#pragma once
#include "bspathfinding/imovementparameters.h"
#include "bspathfinding/movementarbitrationscheme.h"
#include "bspathfinding/movementmodifiers.h"
#include "bspathfinding/movementtypes.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"


template <class T>
class MovementArbitrationMaxWeight : public MovementArbitrationScheme<T> {
public:
    MovementArbitrationMaxWeight() {}
    virtual ~MovementArbitrationMaxWeight() {}

    virtual bool Arbitrate(WeightedModifierVisitor<T> &arVisitor, T &arRetValue) { return DoArbitrate(arVisitor, arRetValue); }

    static bool DoArbitrate(WeightedModifierVisitor<T> &arVisitor, T &arRetValue) {
        bool bResult = false;
        WeightedModifier<T> Modifier;
        if (arVisitor.GetFirst(Modifier)) {
            arRetValue = Modifier.Value;
            float fMaxWeight = Modifier.fWeight;
            while (arVisitor.GetNext(Modifier)) {
                if (Modifier.fWeight > fMaxWeight) {
                    fMaxWeight = Modifier.fWeight;
                    arRetValue = Modifier.Value;
                }
            }
            bResult = fMaxWeight > 0.0f;
        }
        return bResult;
    }
};

class MovementArbitrationMaxWeightParameters : public MovementArbitrationMaxWeight<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> > {
};

class MovementArbitrationMaxWeightPoint : public MovementArbitrationMaxWeight<NiPoint3> {
};
