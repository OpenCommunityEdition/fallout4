#include "havok/cloth/cloth/collide/shape/convexheightfield/hclconvexheightfieldshape.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclConvexHeightFieldShapeClass;
extern const hkClass hclShapeClass;
extern const hkTypeInfo hclConvexHeightFieldShapeTypeInfo;

const hkInternalClassMember hclConvexHeightFieldShape::Members[] = {
    {"res", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclConvexHeightFieldShape, m_res), 0},
    {"resIncBorder", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclConvexHeightFieldShape, m_resIncBorder), 0},
    {"floatCorrectionOffset", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclConvexHeightFieldShape, m_floatCorrectionOffset), 0},
    {"heights", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hclConvexHeightFieldShape, m_heights), 0},
    {"faces", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 6, 0, HK_OFFSET_OF(hclConvexHeightFieldShape, m_faces), 0},
    {"localToMapTransform", 0, 0, hkClassMember::TYPE_TRANSFORM, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclConvexHeightFieldShape, m_localToMapTransform), 0},
    {"localToMapScale", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclConvexHeightFieldShape, m_localToMapScale), 0},
};

const hkClass hclConvexHeightFieldShapeClass(
    "hclConvexHeightFieldShape",
    &hclShapeClass,
    sizeof(hclConvexHeightFieldShape),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclConvexHeightFieldShape::Members),
    7,
    0,
    0,
    0,
    1);

const hkClass &hclConvexHeightFieldShape::staticClass() {
    return hclConvexHeightFieldShapeClass;
}

static void cleanupLoadedObjecthclConvexHeightFieldShape(void *p) {
    static_cast<hclConvexHeightFieldShape *>(p)->~hclConvexHeightFieldShape();
}

static const void *getVtablehclConvexHeightFieldShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclConvexHeightFieldShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclConvexHeightFieldShape(f);
    return u.pointer;
}

static void finishLoadedObjecthclConvexHeightFieldShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclConvexHeightFieldShape(f);
}

const hkTypeInfo hclConvexHeightFieldShapeTypeInfo(
    "hclConvexHeightFieldShape",
    "!hclConvexHeightFieldShape",
    finishLoadedObjecthclConvexHeightFieldShape,
    cleanupLoadedObjecthclConvexHeightFieldShape,
    getVtablehclConvexHeightFieldShape(),
    sizeof(hclConvexHeightFieldShape));
