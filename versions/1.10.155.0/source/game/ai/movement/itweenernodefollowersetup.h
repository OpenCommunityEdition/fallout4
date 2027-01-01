#pragma once
#include "bspathfinding/imovementinterface.h"

class BSFixedString;
class ITweenerNodeFollowerSetup;
class NiAVObject;
template <class T> class NiPointer;

class ITweenerNodeFollowerSetup : public IMovementInterface {
public:
    virtual void SetFollowNode(NiPointer<NiAVObject> &) = 0;
private:
    ITweenerNodeFollowerSetup(const ITweenerNodeFollowerSetup &);
public:
    ITweenerNodeFollowerSetup() {}
    virtual ~ITweenerNodeFollowerSetup() {}
    static const BSFixedString & QClassType() { return TypeString; }
private:
    const ITweenerNodeFollowerSetup & operator=(const ITweenerNodeFollowerSetup &);
public:
    static const BSFixedString TypeString;
};
