#pragma once
#include "bspathfinding/imovementinterface.h"

class BSFixedString;
class MovementCorrection;
struct MovementCorrectionData;

class IMovementSetTweener : public IMovementInterface {
public:
    virtual bool SetupTweenerForNextAnim(const MovementCorrection &) = 0;
    virtual void ClearTweenerData() = 0;
    virtual void InitTweeningCorrection() = 0;
protected:
    IMovementSetTweener() {}
public:
    virtual ~IMovementSetTweener() {}
    static const BSFixedString & QClassType() { return TypeString; }
    static const BSFixedString TypeString;
};

struct IMovementSetCorrectionData : public IMovementInterface {
    virtual void SetCorrectionData(const MovementCorrectionData &) = 0;
    virtual ~IMovementSetCorrectionData();
    static const BSFixedString & QClassType() { return TypeString; }
    static const BSFixedString TypeString;
};

struct IMovementQueryTweenerState : public IMovementInterface {
    virtual bool GetTweenerActive() const = 0;
    virtual float GetTweenerTimeRemaining() const = 0;
    virtual ~IMovementQueryTweenerState();
    static const BSFixedString & QClassType() { return TypeString; }
    static const BSFixedString TypeString;
};
