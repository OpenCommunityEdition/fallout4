#pragma once

class hkBool;
class hkClass;
class hkpCollidable;
struct hkInternalClassMember;

class hkpCollidableCollidableFilter {
public:
    virtual ~hkpCollidableCollidableFilter() {}
    virtual hkBool isCollisionEnabled(const hkpCollidable &, const hkpCollidable &) const = 0;
    static const hkClass &staticClass();
    static const hkInternalClassMember Members[];
};
