#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/shape/query/hkpshaperaycastoutput.h"

class hkBool;
class hkpCollidable;

struct hkpWorldRayCastOutput : public hkpShapeRayCastOutput {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpWorldRayCastOutput);
    hkpWorldRayCastOutput();
    hkBool hasHit() const;
    hkBool operator<(const hkpWorldRayCastOutput &) const;
    void reset();
    const hkpCollidable *m_rootCollidable;
};
