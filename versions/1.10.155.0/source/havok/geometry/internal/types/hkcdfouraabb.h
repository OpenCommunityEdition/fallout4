#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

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
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkcdFourAabb);
    static const hkClass &staticClass();
    hkcdFourAabb(hkFinishLoadedObjectFlag) {}
    hkcdFourAabb() {}
    void setEmpty();
    void getAabb(int index, hkAabb *aabb) const;
    void getCompoundAabb(hkAabb *__restrict aabb) const;
    void setAllAabbs(const hkAabb &, const hkAabb &, const hkAabb &, const hkAabb &);
    void setAabb(int index, const hkAabb &aabb);
    static const hkInternalClassMember Members[];
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

#include "havok/geometry/internal/types/hkcdfouraabb.inl"
