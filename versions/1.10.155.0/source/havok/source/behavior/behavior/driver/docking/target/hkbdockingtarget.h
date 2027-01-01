#pragma once
#include "havok/common/base/object/hkreferencedobject.h"

class hkQsTransformf;

class hkbDockingTarget : public hkReferencedObject {
public:
    virtual void getDockedTransform(const hkQsTransformf &, float, float, hkQsTransformf &) = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};
