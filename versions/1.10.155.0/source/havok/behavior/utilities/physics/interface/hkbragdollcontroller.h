#pragma once
#include "havok/common/base/object/hkreferencedobject.h"

struct hkbRagdollControllerData;

class hkbRagdollController : public hkReferencedObject {
public:
    virtual void driveToPose(const hkbRagdollControllerData &, float) = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};
