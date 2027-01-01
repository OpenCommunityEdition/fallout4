#pragma once
#include "havok/common/base/object/hkreferencedobject.h"

class hkQsTransformf;

class hkbDockingTarget : public hkReferencedObject {
public:
    virtual void getDockedTransform(const hkQsTransformf &, float, float, hkQsTransformf &) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkbDockingTarget);
};
