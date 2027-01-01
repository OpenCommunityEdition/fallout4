#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
extern "C" { extern const __declspec(align(16)) int hkVector4fComparison_maskToComparison_f[16*4]; }
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141dff560
// hclPlaneShape::createTransformedShape   hclplaneshape.inl:63
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141dff570 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f

#define HK_DISABLE_MATH_CONSTRUCTORS

class hclPlaneShape {
public:
    hclPlaneShape(const hkVector4f& planeEquation);
};

struct Obj_141dff570 {
    char pad[0x20];
    hkVector4f m_planeEquation;

    hclPlaneShape* hclPlaneShape_createTransformedShape(const hkTransformf& t, void* mem) const;
};

hclPlaneShape* Obj_141dff570::hclPlaneShape_createTransformedShape(const hkTransformf& t, void* mem) const {
    hkVector4f transformedPlane;
    transformedPlane._setRotatedDir(t.getRotation(), m_planeEquation);
    hkSimdFloat32 d = m_planeEquation.getComponent(3) - transformedPlane.dot<3>(t.getTranslation());
    transformedPlane(3) = d.getReal();
    if (mem) {
        return new (mem) hclPlaneShape(transformedPlane);
    }
    return 0;
}
}   // namespace f4m_141dff570
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141dff600
// hclPlaneShape::createTransformedShapeVirtual   hclplaneshape.h:45
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141dff610 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f

#define HK_DISABLE_MATH_CONSTRUCTORS

class hclPlaneShape {
public:
    hclPlaneShape(const hkVector4f& planeEquation);
};

struct Obj_141dff570 {
    char pad[0x20];
    hkVector4f m_planeEquation;

    hclPlaneShape* hclPlaneShape_createTransformedShape(const hkTransformf& t, void* mem) const;
};

hclPlaneShape* Obj_141dff570::hclPlaneShape_createTransformedShape(const hkTransformf& t, void* mem) const {
    hkVector4f transformedPlane;
    transformedPlane._setRotatedDir(t.getRotation(), m_planeEquation);
    hkSimdFloat32 d = m_planeEquation.getComponent(3) - transformedPlane.dot<3>(t.getTranslation());
    transformedPlane(3) = d.getReal();
    if (mem) {
        return new (mem) hclPlaneShape(transformedPlane);
    }
    return 0;
}
}   // namespace f4m_141dff610
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
