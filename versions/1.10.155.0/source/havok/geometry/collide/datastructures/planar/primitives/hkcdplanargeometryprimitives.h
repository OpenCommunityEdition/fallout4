#pragma once
#include "havok/common/base/math/largeint/hkint64vector4.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hkvector4d.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkhandle.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
template <int T> class hkSimdInt;
namespace hkcdPlanarGeometryPrimitives { struct Plane; }

namespace hkcdPlanarGeometryPrimitives {

struct PlaneIdDiscriminant {
};

struct Plane {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Plane);
    static const hkClass &staticClass();
    Plane(hkFinishLoadedObjectFlag);
    Plane();
    void getExactNormal(hkInt64Vector4 &) const;
    void getExactOffset(hkSimdInt<128> &) const;
    const hkVector4d &getApproxEquation() const { return m_dEqn; }
    void setExactEquation(const hkInt64Vector4 &, const hkSimdInt<128> &, bool);
    void setOpposite(const hkcdPlanarGeometryPrimitives::Plane &);
    unsigned int isEqual(const hkcdPlanarGeometryPrimitives::Plane &other) const;
    void computeApproxEquation();
protected:
    hkVector4d &accessApproxEquation() { return m_dEqn; }
    void setExactNormal(const hkInt64Vector4 &);
    void setExactOffset(const hkSimdInt<128> &);
    void simplify();
public:
    static const hkInternalClassMember Members[];
protected:
    hkInt64Vector4 m_iEqn;
    hkVector4d m_dEqn;
};

struct Vertex {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Vertex);
    void set(const hkIntVector &);
    const hkIntVector &getExactPosition() const;
    const hkVector4d &getApproxPosition() const;
protected:
    hkVector4d &accessApproxPosition();
    hkIntVector m_iPos;
    hkVector4d m_dPos;
};

enum PlaneIdConstants {
    NUM_BITS_PLANE_ID = 28,
    FLIPPED_PLANE_BIT = 28,
    FLIPPED_PLANE_FLAG = 0x10000000,
    INVALID_PLANE_ID = 0xfffffff,
    PLANE_ID_MASK = 0x1fffffff,
};

}  // namespace hkcdPlanarGeometryPrimitives

#include "havok/geometry/collide/datastructures/planar/primitives/hkcdplanargeometryprimitives.inl"
