#pragma once
#include "bspathfinding/imovementinterface.h"

class BSFixedString;
class IMovementPlannerDirectControl;
class NiPoint3;

class IMovementPlannerDirectControl : public IMovementInterface {
public:
    virtual void SetPlannerDirectControl() = 0;
    virtual void SetTargetDirection(const NiPoint3 &) = 0;
    virtual void SetTargetSpeed(float) = 0;
    virtual void SetTargetAngle(const NiPoint3 &) = 0;
    virtual void ClearPlannerDirectControl() = 0;
private:
    IMovementPlannerDirectControl(const IMovementPlannerDirectControl &);
public:
    IMovementPlannerDirectControl() {}
    virtual ~IMovementPlannerDirectControl() {}
    static const BSFixedString & QClassType() { return TypeString; }
private:
    const IMovementPlannerDirectControl & operator=(const IMovementPlannerDirectControl &);
public:
    static const BSFixedString TypeString;
};
