#pragma once
#include "bspathfinding/imovementinterface.h"

class BSFixedString;
class IMovementMotionDrivenControl;

class IMovementMotionDrivenControl : public IMovementInterface {
public:
    virtual void SetAnimationDriven() = 0;
    virtual void SetMotionDriven() = 0;
    virtual void SetAnimationDrivenAllowRotation() = 0;
    virtual bool GetMotionDriven() const = 0;
    virtual bool GetAnimationDriven() const = 0;
    virtual bool GetAllowRotation() const = 0;
    virtual bool GetGraphDriven() const = 0;
    virtual void SetAnimationDrivenMotionFeedbackAllowed(bool) = 0;
    virtual bool GetAnimationDrivenMotionFeedbackAllowed() const = 0;
private:
    IMovementMotionDrivenControl(const IMovementMotionDrivenControl &);
public:
    IMovementMotionDrivenControl() {}
    virtual ~IMovementMotionDrivenControl() {}
    static const BSFixedString & QClassType() { return TypeString; }
private:
    const IMovementMotionDrivenControl & operator=(const IMovementMotionDrivenControl &);
public:
    static const BSFixedString TypeString;
};
