#pragma once
#include "bssystem/bstsmartpointer.h"

class BSPathingSpace;
class NiPoint3;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class BSPathingSpace : public BSIntrusiveRefCounted {
public:
    virtual unsigned int GetType() const = 0;
    virtual bool IsEqual(const BSTSmartPointer<BSPathingSpace, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual bool GetFlightMaximumHeightAtPosition(const NiPoint3 &, float, float &) const = 0;
    virtual ~BSPathingSpace() {}
protected:
    BSPathingSpace() {}
};
