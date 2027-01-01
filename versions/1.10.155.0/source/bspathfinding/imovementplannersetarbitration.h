#pragma once
#include "bspathfinding/imovementinterface.h"

class BSFixedString;
class IMovementParameters;
class MovementVector;
class NiPoint3;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class MovementArbitrationScheme;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class IMovementPlannerSetArbitration : public IMovementInterface {
public:
    virtual void SetTranslationArbitration(const BSTSmartPointer<MovementArbitrationScheme<MovementVector>, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual void SetAngleArbitration(const BSTSmartPointer<MovementArbitrationScheme<NiPoint3>, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual void SetMovementParametersArbitration(const BSTSmartPointer<MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> >, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual void DoNotArbitrateNextFrame() = 0;
    virtual bool GetArbitrateNextFrame() const = 0;
    virtual float GetTimeSinceLastUnblockedTranslation() const = 0;
    IMovementPlannerSetArbitration() {}
    virtual ~IMovementPlannerSetArbitration() {}
    static const BSFixedString & QClassType() { return TypeString; }
    static const BSFixedString TypeString;
};
