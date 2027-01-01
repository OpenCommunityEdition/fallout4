#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
struct hkInternalClassMember;

struct __declspec(align(16)) hkAabb16 {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkAabb16);
    static const hkClass &staticClass();
    void getKey(unsigned short &key) const;
    void getKey(unsigned int &key) const;
    template <class T> void setKey(T key);
    void setEmpty();
    void setEndMarker();
    bool isEndMarker() const;
    void set(const hkAabb16 &other);
    bool isEmpty() const;
    bool isEqual(const hkAabb16 &other) const;
    void setEmptyKeyUnchanged();
    bool isValid() const;
    unsigned int getMinXSortKey() const;
    unsigned int getMaxXSortKey() const;
    void getExtent(unsigned int extent[3]) const;
    unsigned int getMajorExtent() const;
    unsigned int disjoint(const hkAabb16 &testAabb) const;
    unsigned int overlaps(const hkAabb16 &testAabb) const;
    void includePoint(unsigned int c[3]);
    void includeAabb(const hkAabb16 &in);
    void setExtents(const hkAabb16 *, int);
    void setExtentsOfCenters(const hkAabb16 *, int);
    void setIntersection(const hkAabb16 &aabb0, const hkAabb16 &aabb1);
    void setUnion(const hkAabb16 &aabb0, const hkAabb16 &aabb1);
    unsigned int contains(const hkAabb16 &testAabb) const;
    unsigned int containsDontTouch(const hkAabb16 &testAabb) const;
    void getCenter(unsigned int c[3]) const;
    void getCenter2(hkVector4f &c) const;
    void getCenter2(unsigned int c[3]) const;
    void getExtents(hkVector4f &) const;
    static unsigned int yzDisjoint(const hkAabb16 &a, const hkAabb16 &b);
    static const hkInternalClassMember Members[];
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};

inline unsigned int operator<(const hkAabb16 &a, const hkAabb16 &b) {
    return a.m_min[0] < b.m_min[0];
}

#include "havok/common/base/types/geometry/aabb16/hkaabb16.inl"
