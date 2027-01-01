#pragma once
#include "bspathfinding/imovementinterface.h"

class BSFixedString;
class IMovementQueryStaticAvoider;
class IMovementSetStaticAvoider;
class MovementErrorTracker;

class IMovementSetStaticAvoider : public IMovementInterface {
public:
    virtual void ResetErrorTracker() = 0;
    virtual void SetTriggerPathFailure(bool) = 0;
private:
    IMovementSetStaticAvoider(const IMovementSetStaticAvoider &);
public:
    IMovementSetStaticAvoider() {}
    virtual ~IMovementSetStaticAvoider();
    static const BSFixedString & QClassType() { return TypeString; }
private:
    IMovementSetStaticAvoider & operator=(const IMovementSetStaticAvoider &);
public:
    static const BSFixedString TypeString;
};

class IMovementQueryStaticAvoider : public IMovementInterface {
public:
    virtual const MovementErrorTracker & GetErrorTracker() const = 0;
    virtual bool GetIsBlocked() const = 0;
    virtual bool GetHadTimeToFindErrors() const = 0;
private:
    IMovementQueryStaticAvoider(const IMovementQueryStaticAvoider &);
public:
    IMovementQueryStaticAvoider() {}
    virtual ~IMovementQueryStaticAvoider();
    static const BSFixedString & QClassType() { return TypeString; }
private:
    IMovementQueryStaticAvoider & operator=(const IMovementQueryStaticAvoider &);
public:
    static const BSFixedString TypeString;
};
