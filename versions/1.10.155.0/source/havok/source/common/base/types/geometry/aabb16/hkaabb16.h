#pragma once

class hkClass;
class hkVector4f;
struct hkAabb16;
struct hkInternalClassMember;

struct hkAabb16 {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    void getKey(unsigned int & key) const;
    void getKey(unsigned short & key) const;
    void setEmpty();
    void setEndMarker();
    bool isEndMarker() const;
    void set(const hkAabb16 & other);
    bool isEmpty() const;
    bool isEqual(const hkAabb16 &) const;
    void setEmptyKeyUnchanged();
    bool isValid() const;
    unsigned int getMinXSortKey() const;
    unsigned int getMaxXSortKey() const;
    void getExtent(unsigned int * extent) const;
    unsigned int getMajorExtent() const;
    unsigned int disjoint(const hkAabb16 &) const;
    unsigned int overlaps(const hkAabb16 &) const;
    void includePoint(unsigned int * c);
    void includeAabb(const hkAabb16 & in);
    void setExtents(const hkAabb16 *, int);
    void setExtentsOfCenters(const hkAabb16 *, int);
    void setIntersection(const hkAabb16 & aabb0, const hkAabb16 & aabb1);
    void setUnion(const hkAabb16 &, const hkAabb16 &);
    unsigned int contains(const hkAabb16 & testAabb) const;
    unsigned int containsDontTouch(const hkAabb16 & testAabb) const;
    void getCenter(unsigned int * c) const;
    void getCenter2(hkVector4f & c) const;
    void getCenter2(unsigned int * c) const;
    void getExtents(hkVector4f &) const;
    static unsigned int yzDisjoint(const hkAabb16 & a, const hkAabb16 & b);
    static const hkInternalClassMember Members[0];
    unsigned short m_min[3];  // 0x0
    unsigned short m_key;  // 0x6
    unsigned short m_max[3];  // 0x8
    unsigned short m_key1;  // 0xe
};
