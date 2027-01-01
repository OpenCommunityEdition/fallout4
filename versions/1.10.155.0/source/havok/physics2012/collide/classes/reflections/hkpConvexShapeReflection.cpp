#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/physics2012/collide/shape/convex/hkpconvexshape.h"

extern const hkClass hkpConvexShapeClass;
extern const hkClass hkpConvexTransformShapeBaseClass;
extern const hkClass hkpSphereRepShapeClass;
extern const hkClass hkpSingleShapeContainerClass;

static const hkInternalClassEnumItem hkpConvexShapeWeldResultEnumItems[] = {
    {0, "WELD_RESULT_REJECT_CONTACT_POINT"},
    {1, "WELD_RESULT_ACCEPT_CONTACT_POINT_MODIFIED"},
    {2, "WELD_RESULT_ACCEPT_CONTACT_POINT_UNMODIFIED"},
};

static const hkInternalClassEnum hkpConvexShapeEnums[] = {
    {"WeldResult", hkpConvexShapeWeldResultEnumItems, 3, 0, 0},
};

const hkClassEnum *hkpConvexShapeWeldResultEnum = reinterpret_cast<const hkClassEnum *>(&hkpConvexShapeEnums[0]);

const hkInternalClassMember hkpConvexShape::Members[] = {
    {"radius", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpConvexShape, m_radius), 0},
};

const hkClass hkpConvexShapeClass(
    "hkpConvexShape",
    &hkpSphereRepShapeClass,
    sizeof(hkpConvexShape),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkpConvexShapeEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkpConvexShape::Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpConvexShape::staticClass() {
    return hkpConvexShapeClass;
}

const hkInternalClassMember hkpConvexTransformShapeBase::Members[] = {
    {"childShape", &hkpSingleShapeContainerClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpConvexTransformShapeBase, m_childShape), 0},
    {"childShapeSizeForSpu", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpConvexTransformShapeBase, m_childShapeSizeForSpu), 0},
};

const hkClass hkpConvexTransformShapeBaseClass(
    "hkpConvexTransformShapeBase",
    &hkpConvexShapeClass,
    sizeof(hkpConvexTransformShapeBase),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpConvexTransformShapeBase::Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkpConvexTransformShapeBase::staticClass() {
    return hkpConvexTransformShapeBaseClass;
}
