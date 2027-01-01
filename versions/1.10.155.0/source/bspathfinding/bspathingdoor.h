#pragma once
#include "bssystem/bstsmartpointer.h"

class BSPathingDoor;
class BSPathingLocation;
class BSPathingNumericIDVisitor;
class BSPathingStreamRead;
class BSPathingStreamWrite;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class BSPathingDoor : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingDoor() {}
    virtual unsigned int GetType() const = 0;
    virtual unsigned int GetNumericID() const = 0;
    virtual void Write(BSPathingStreamWrite &) const = 0;
    virtual void Read(BSPathingStreamRead &) = 0;
    virtual void FixupNumericID(BSPathingNumericIDVisitor &) = 0;
    virtual bool IsOpen() const = 0;
    virtual bool IsClosed() const = 0;
    virtual bool IsOpening() const = 0;
    virtual bool IsClosing() const = 0;
    virtual bool GetThisSideDoorLoc(BSPathingLocation &) const = 0;
    virtual bool GetOtherSideDoorLoc(BSPathingLocation &) const = 0;
    virtual bool GetThisSideHeading(float &) const = 0;
    virtual bool GetOtherSideHeading(float &) const = 0;
    virtual float GetApproachDistance() const = 0;
    virtual float GetAdditionalPathingCost() const = 0;
    virtual bool GetOtherSideDoor(BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual bool IsEqual(const BSTSmartPointer<const BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual void PrintDebugText(char *, int) const = 0;
protected:
    BSPathingDoor() {}
};
