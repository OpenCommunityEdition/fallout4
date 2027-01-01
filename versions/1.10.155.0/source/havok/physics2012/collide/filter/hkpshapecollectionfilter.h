#pragma once

class hkAabb;
class hkBool;
class hkClass;
class hkpBvTreeShape;
class hkpCdBody;
class hkpShapeContainer;
struct hkInternalClassMember;
struct hkpCollisionInput;

class hkpShapeCollectionFilter {
public:
    virtual hkBool isCollisionEnabled(const hkpCollisionInput &, const hkpCdBody &, const hkpCdBody &, const hkpShapeContainer &, unsigned int) const = 0;
    virtual hkBool isCollisionEnabled(const hkpCollisionInput &, const hkpCdBody &, const hkpCdBody &, const hkpShapeContainer &, const hkpShapeContainer &, unsigned int, unsigned int) const = 0;
    virtual int numShapeKeyHitsLimitBreached(const hkpCollisionInput &, const hkpCdBody &, const hkpCdBody &, const hkpBvTreeShape *, hkAabb &, unsigned int *, int) const = 0;
    virtual ~hkpShapeCollectionFilter() {}
    static const hkClass &staticClass();
    static const hkInternalClassMember Members[];
};
