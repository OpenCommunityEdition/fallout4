#pragma once
#include "bspathfinding/imovementinterface.h"

class BSFixedString;
class BSPathingLocation;
class IMovementMessageInterface;
class MovementMessage;
class NiPoint3;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class IMovementMessageInterface : public IMovementInterface {
public:
    virtual void PostWarpToMessage(const BSPathingLocation &, const NiPoint3 &) = 0;
    virtual void PostMessageA(const BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual void SendMessageA(const MovementMessage &) = 0;
private:
    IMovementMessageInterface(const IMovementMessageInterface &);
public:
    IMovementMessageInterface() {}
    virtual ~IMovementMessageInterface() {}
    static const BSFixedString & QClassType() { return TypeString; }
private:
    const IMovementMessageInterface & operator=(const IMovementMessageInterface &);
public:
    static const BSFixedString TypeString;
};
