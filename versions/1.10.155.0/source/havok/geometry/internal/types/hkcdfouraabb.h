#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"

class hkAabb;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

struct hkcdFourAabb {
    enum BoundIndex {
        X_MIN,
        X_MAX,
        Y_MIN,
        Y_MAX,
        Z_MIN,
        Z_MAX,
    };
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkcdFourAabb(hkFinishLoadedObjectFlag);
    hkcdFourAabb();
    void setEmpty();
    void getAabb(int index, hkAabb * aabb) const;
    void getCompoundAabb(hkAabb * aabb) const;
    void setAllAabbs(const hkAabb &, const hkAabb &, const hkAabb &, const hkAabb &);
    void setAabb(int index, const hkAabb & aabb);
    static const hkInternalClassMember Members[0];
    hkVector4f m_lx;  // 0x0
    hkVector4f m_hx;  // 0x10
    hkVector4f m_ly;  // 0x20
    hkVector4f m_hy;  // 0x30
    hkVector4f m_lz;  // 0x40
    hkVector4f m_hz;  // 0x50
};
