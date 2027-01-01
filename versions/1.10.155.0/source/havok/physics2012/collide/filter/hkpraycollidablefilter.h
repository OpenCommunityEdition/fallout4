#pragma once

class hkBool;
class hkClass;
class hkpCollidable;
struct hkInternalClassMember;
struct hkpWorldRayCastInput;

class hkpRayCollidableFilter {
public:
    virtual ~hkpRayCollidableFilter() {}
    virtual hkBool isCollisionEnabled(const hkpWorldRayCastInput &, const hkpCollidable &) const = 0;
    static const hkClass &staticClass();
    static const hkInternalClassMember Members[];
};
