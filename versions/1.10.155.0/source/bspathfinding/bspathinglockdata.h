#pragma once
#include "bssystem/bstsmartpointer.h"

class BSPathingDoor;
class BSPathingStreamRead;
class BSPathingStreamWrite;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class BSPathingLockData : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingLockData() {}
    virtual unsigned int GetType() const = 0;
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &, float &) const = 0;
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &, float &, bool &) const = 0;
    virtual void Write(BSPathingStreamWrite &) const = 0;
    virtual void Read(BSPathingStreamRead &) = 0;
#ifdef BETAVERSION
    virtual void PrintActorName(char *, unsigned int) const = 0;
#endif
protected:
    BSPathingLockData() {}
};
