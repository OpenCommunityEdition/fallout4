#pragma once
#include "havok/common/base/math/largeint/hkint64vector4.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hkvector4d.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
template <int T> class hkSimdInt;
namespace hkcdPlanarGeometryPrimitives { struct Plane; }

namespace hkcdPlanarGeometryPrimitives {

struct Plane {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    Plane(hkFinishLoadedObjectFlag);
    Plane();
    void getExactNormal(hkInt64Vector4 &) const;
    void getExactOffset(hkSimdInt<128> &) const;
    const hkVector4d & getApproxEquation() const;
    void setExactEquation(const hkInt64Vector4 &, const hkSimdInt<128> &, bool);
    void setOpposite(const hkcdPlanarGeometryPrimitives::Plane &);
    unsigned int isEqual(const hkcdPlanarGeometryPrimitives::Plane &) const;
    void computeApproxEquation();
protected:
    hkVector4d & accessApproxEquation();
    void setExactNormal(const hkInt64Vector4 &);
    void setExactOffset(const hkSimdInt<128> &);
    void simplify();
public:
    static const hkInternalClassMember Members[0];
protected:
    hkInt64Vector4 m_iEqn;  // 0x0
    hkVector4d m_dEqn;  // 0x20
};

struct Vertex {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void set(const hkIntVector &);
    const hkIntVector & getExactPosition() const;
    const hkVector4d & getApproxPosition() const;
protected:
    hkVector4d & accessApproxPosition();
    hkIntVector m_iPos;  // 0x0
    hkVector4d m_dPos;  // 0x20
};

enum PlaneIdConstants {
    NUM_BITS_PLANE_ID = 28,
    FLIPPED_PLANE_BIT = 28,
    FLIPPED_PLANE_FLAG = 0x10000000,
    INVALID_PLANE_ID = 0xfffffff,
    PLANE_ID_MASK = 0x1fffffff,
};

}  // namespace hkcdPlanarGeometryPrimitives
