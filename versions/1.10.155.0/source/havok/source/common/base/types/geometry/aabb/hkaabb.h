#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"

class hkAabb;
class hkClass;
class hkSimdFloat32;
struct hkAabbUint32;
struct hkInternalClassMember;

class hkAabb {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    void setFromCenterRadius(const hkVector4f & center, const hkVector4f & radius);
    void setFromCenterRadius(const hkVector4f & center, const hkSimdFloat32 & radius);
    void setFromPoint(const hkVector4f &);
    void setFromLine(const hkVector4f & x, const hkVector4f & y);
    void setFromTriangle(const hkVector4f & x, const hkVector4f & y, const hkVector4f & z);
    void setFromTetrahedron(const hkVector4f & x, const hkVector4f & y, const hkVector4f & z, const hkVector4f & w);
    unsigned int overlaps(const hkAabb & other) const;
    unsigned int overlapsUpdateSmallestNonExtraHitAabb(const hkAabb & other, hkAabb & smallestNonHitAabbInOut) const;
    bool isValid() const;
    unsigned int contains(const hkAabb & other) const;
    unsigned int notContains(const hkAabb & other) const;
    unsigned int containsPoint(const hkVector4f & other) const;
    void includePoint(const hkVector4f & point);
    void includeAabb(const hkAabb & aabb);
    void setFull();
    void setEmpty();
    bool isEmpty() const;
    void getCenter(hkVector4f & c) const;
    void getCenter2(hkVector4f & c) const;
    void getHalfExtents(hkVector4f & he) const;
    void getExtents(hkVector4f & e) const;
    void getVertex(int, hkVector4f &) const;
    void expandBy(const hkSimdFloat32 & exp);
    void expandInDirection(const hkVector4f &);
    void scaleBy(const hkSimdFloat32 & scale);
    void setExpandBy(const hkAabb & aabb, const hkSimdFloat32 & exp);
    unsigned int equals(const hkAabb & aabb) const;
    void setIntersection(const hkAabb & aabb0, const hkAabb & aabb1);
    void setEmptyIfInvalid();
    void setUnion(const hkAabb & aabb0, const hkAabb & aabb1);
    void setMinkowskiSum(const hkAabb &, const hkAabb &);
    void projectPoint(const hkVector4f &, hkVector4f &) const;
    static const hkInternalClassMember Members[0];
    hkVector4f m_min;  // 0x0
    hkVector4f m_max;  // 0x10
};

struct hkAabbUint32 {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    void operator=(const hkAabbUint32 &);
    void setInvalid();
    void setInvalidY();
    static const hkInternalClassMember Members[0];
    unsigned int m_min[3];  // 0x0
    unsigned char m_expansionMin[3];  // 0xc
    unsigned char m_expansionShift;  // 0xf
    unsigned int m_max[3];  // 0x10
    unsigned char m_expansionMax[3];  // 0x1c
    unsigned char m_shapeKeyByte;  // 0x1f
};
