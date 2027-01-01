#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics2012/collide/shape/convex/triangle/hkptriangleshape.h"

extern const hkClass hkpTriangleShapeClass;
extern const hkClassEnum *hkpWeldingUtilityWeldingTypeEnum;
extern const hkClass hkpConvexShapeClass;
extern const hkTypeInfo hkpTriangleShapeTypeInfo;

const hkInternalClassMember hkpTriangleShape::Members[] = {
    {"weldingInfo", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpTriangleShape, m_weldingInfo), 0},
    {"weldingType", 0, hkpWeldingUtilityWeldingTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkpTriangleShape, m_weldingType), 0},
    {"isExtruded", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpTriangleShape, m_isExtruded), 0},
    {"vertexA", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpTriangleShape, m_vertexA), 0},
    {"vertexB", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpTriangleShape, m_vertexB), 0},
    {"vertexC", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpTriangleShape, m_vertexC), 0},
    {"extrusion", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpTriangleShape, m_extrusion), 0},
};

namespace {
struct hkpTriangleShape_DefaultStruct {
    int s_defaultOffsets[7];
    unsigned char m_weldingType;
};
const hkpTriangleShape_DefaultStruct hkpTriangleShape_Default = {
    {-2, HK_OFFSET_OF(hkpTriangleShape_DefaultStruct, m_weldingType), -1, -1, -1, -1, -1},
    6,
};
}  // namespace

const hkClass hkpTriangleShapeClass(
    "hkpTriangleShape",
    &hkpConvexShapeClass,
    sizeof(hkpTriangleShape),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpTriangleShape::Members),
    7,
    &hkpTriangleShape_Default,
    0,
    0,
    0);

const hkClass &hkpTriangleShape::staticClass() {
    return hkpTriangleShapeClass;
}

static void finishLoadedObjecthkpTriangleShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpTriangleShape(f);
}

static void cleanupLoadedObjecthkpTriangleShape(void *p) {
    static_cast<hkpTriangleShape *>(p)->~hkpTriangleShape();
}

static const void *getVtablehkpTriangleShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpTriangleShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpTriangleShape(f);
    return u.pointer;
}

const hkTypeInfo hkpTriangleShapeTypeInfo(
    "hkpTriangleShape",
    "!hkpTriangleShape",
    finishLoadedObjecthkpTriangleShape,
    cleanupLoadedObjecthkpTriangleShape,
    getVtablehkpTriangleShape(),
    sizeof(hkpTriangleShape));
