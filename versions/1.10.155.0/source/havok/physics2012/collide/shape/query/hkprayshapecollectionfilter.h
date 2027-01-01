#pragma once

class hkBool;
class hkClass;
class hkpShapeContainer;
struct hkInternalClassMember;
struct hkpShapeRayCastInput;

class hkpRayShapeCollectionFilter {
public:
    virtual hkBool isCollisionEnabled(const hkpShapeRayCastInput &, const hkpShapeContainer &, unsigned int) const = 0;
    virtual ~hkpRayShapeCollectionFilter() {}
    static const hkClass &staticClass();
    static const hkInternalClassMember Members[];
};
