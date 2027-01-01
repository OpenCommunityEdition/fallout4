#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

// @f4 0x141aaa6f0
// hkDisplayPlane::hkDisplayPlane   hkdisplayplane.cpp:20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141aaa700 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkGeometry;
class hkDisplayGeometry : public hkReferencedObject {
public:
    hkDisplayGeometry(int type) : m_geometry(0), m_type(type) { m_transform.setIdentity(); }
    virtual void buildGeometry() = 0;
    hkGeometry* m_geometry;
    hkTransformf m_transform;
    int m_type;
};

class hkDisplayPlane : public hkDisplayGeometry {
public:
    hkDisplayPlane(const hkVector4f& normal, const hkVector4f& perpToNormal,
        const hkVector4f& center, const hkVector4f& extent);
    virtual void buildGeometry();
    hkVector4f m_normal;
    hkVector4f m_center;
    hkVector4f m_perpToNormal;
    hkVector4f m_extent;
};

// src: PC_PDB_2019 0x141aaa700
hkDisplayPlane::hkDisplayPlane(const hkVector4f& normal, const hkVector4f& perpToNormal,
    const hkVector4f& center, const hkVector4f& extent)
    : hkDisplayGeometry(7), m_normal(normal), m_center(center), m_perpToNormal(perpToNormal), m_extent(extent) {}

}   // namespace f4m_141aaa700
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
