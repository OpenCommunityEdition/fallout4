#include "havok/cloth/cloth/collide/shape/taperedcapsule/hcltaperedcapsuleshape.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclTaperedCapsuleShapeClass;
extern const hkClass hclShapeClass;
extern const hkTypeInfo hclTaperedCapsuleShapeTypeInfo;

const hkInternalClassMember hclTaperedCapsuleShape::Members[] = {
    {"small", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTaperedCapsuleShape, m_small), 0},
    {"big", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTaperedCapsuleShape, m_big), 0},
    {"coneApex", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTaperedCapsuleShape, m_coneApex), 0},
    {"coneAxis", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTaperedCapsuleShape, m_coneAxis), 0},
    {"lVec", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTaperedCapsuleShape, m_lVec), 0},
    {"dVec", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTaperedCapsuleShape, m_dVec), 0},
    {"tanThetaVecNeg", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTaperedCapsuleShape, m_tanThetaVecNeg), 0},
    {"smallRadius", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTaperedCapsuleShape, m_smallRadius), 0},
    {"bigRadius", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTaperedCapsuleShape, m_bigRadius), 0},
    {"l", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTaperedCapsuleShape, m_l), 0},
    {"d", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTaperedCapsuleShape, m_d), 0},
    {"cosTheta", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTaperedCapsuleShape, m_cosTheta), 0},
    {"sinTheta", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTaperedCapsuleShape, m_sinTheta), 0},
    {"tanTheta", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTaperedCapsuleShape, m_tanTheta), 0},
    {"tanThetaSqr", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTaperedCapsuleShape, m_tanThetaSqr), 0},
};

const hkClass hclTaperedCapsuleShapeClass(
    "hclTaperedCapsuleShape",
    &hclShapeClass,
    sizeof(hclTaperedCapsuleShape),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclTaperedCapsuleShape::Members),
    15,
    0,
    0,
    0,
    2);

const hkClass &hclTaperedCapsuleShape::staticClass() {
    return hclTaperedCapsuleShapeClass;
}

static void cleanupLoadedObjecthclTaperedCapsuleShape(void *p) {
    static_cast<hclTaperedCapsuleShape *>(p)->~hclTaperedCapsuleShape();
}

static const void *getVtablehclTaperedCapsuleShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclTaperedCapsuleShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclTaperedCapsuleShape(f);
    return u.pointer;
}

static void finishLoadedObjecthclTaperedCapsuleShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclTaperedCapsuleShape(f);
}

const hkTypeInfo hclTaperedCapsuleShapeTypeInfo(
    "hclTaperedCapsuleShape",
    "!hclTaperedCapsuleShape",
    finishLoadedObjecthclTaperedCapsuleShape,
    cleanupLoadedObjecthclTaperedCapsuleShape,
    getVtablehclTaperedCapsuleShape(),
    sizeof(hclTaperedCapsuleShape));
