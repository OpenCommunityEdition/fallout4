#pragma once
#include "havok/common/base/object/hkreferencedobject.h"

struct hkbRagdollControllerData;

class hkbRagdollController : public hkReferencedObject {
public:
    virtual void driveToPose(const hkbRagdollControllerData &, float) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkbRagdollController);
};
