#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

// @f4 0x141aa9f90
// hkDisplaySemiCircle::hkDisplaySemiCircle   hkdisplaysemicircle.cpp:26
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141aa9fa0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const hkVector4f DAT_143828620;
extern const hkVector4f DAT_143828630;
extern const hkVector4f DAT_143828640;

class hkDisplayGeometry : public hkReferencedObject
{
public:
    hkDisplayGeometry() : m_geometry(0), m_type(5)
    {
        m_transform.getColumn(0) = DAT_143828620;
        m_transform.getColumn(1) = DAT_143828630;
        m_transform.getColumn(2) = DAT_143828640;
        m_transform.getTranslation().setZero();
    }
    virtual ~hkDisplayGeometry();

    void* m_geometry;
    hkTransformf m_transform;
    int m_type;
};

class hkDisplaySemiCircle : public hkDisplayGeometry
{
public:
    hkDisplaySemiCircle(const hkVector4f& center, const hkVector4f& normal, const hkVector4f& startPerp,
                        float thetaMin, float thetaMax, float radius, int numSegments);
    virtual ~hkDisplaySemiCircle();

    hkVector4f m_normal;
    hkVector4f m_perp;
    hkVector4f m_center;
    float m_thetaMin;
    float m_thetaMax;
    float m_radius;
    int m_numSegments;
};

// src: PC_PDB_2019 0x141aa9fa0
hkDisplaySemiCircle::hkDisplaySemiCircle(const hkVector4f& center, const hkVector4f& normal,
                                         const hkVector4f& startPerp, float thetaMin, float thetaMax,
                                         float radius, int numSegments)
    : m_normal(normal), m_perp(startPerp), m_center(center), m_thetaMin(thetaMin), m_thetaMax(thetaMax),
      m_radius(radius), m_numSegments(numSegments)
{
}
}   // namespace f4m_141aa9fa0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
