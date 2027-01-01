#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/filter/hkpcollisionfilter.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkpCdBody;
class hkpCollidable;
class hkpShapeContainer;
struct hkInternalClassMember;
struct hkpCollisionInput;
struct hkpShapeRayCastInput;
struct hkpWorldRayCastInput;

class hkpNullCollisionFilter : public hkpCollisionFilter {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpNullCollisionFilter);
    static const hkClass &staticClass();
    hkpNullCollisionFilter(hkFinishLoadedObjectFlag);
    hkpNullCollisionFilter();
    virtual ~hkpNullCollisionFilter();
    virtual hkBool isCollisionEnabled(const hkpWorldRayCastInput &, const hkpCollidable &) const { return hkBool(true); }
    virtual hkBool isCollisionEnabled(const hkpShapeRayCastInput &, const hkpShapeContainer &, unsigned int) const { return hkBool(true); }
    virtual hkBool isCollisionEnabled(const hkpCollisionInput &, const hkpCdBody &, const hkpCdBody &, const hkpShapeContainer &, const hkpShapeContainer &, unsigned int, unsigned int) const {
        return hkBool(true);
    }
    virtual hkBool isCollisionEnabled(const hkpCollisionInput &, const hkpCdBody &, const hkpCdBody &, const hkpShapeContainer &, unsigned int) const {
        return hkBool(true);
    }
    virtual hkBool isCollisionEnabled(const hkpCollidable &, const hkpCollidable &) const { return hkBool(true); }
    static const hkInternalClassMember Members[];
};
