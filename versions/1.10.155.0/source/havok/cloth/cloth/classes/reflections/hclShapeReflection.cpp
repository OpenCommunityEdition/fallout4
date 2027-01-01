#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/source/cloth/cloth/collide/shape/hclshape.h"

extern const hkClass hclShapeClass;
extern const hkClass hkReferencedObjectClass;

static const hkInternalClassMember hclShapeClass_Members[] = {
    {"type", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT32, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hclShape, m_type), 0},
};

const hkClass hclShapeClass(
    "hclShape",
    &hkReferencedObjectClass,
    sizeof(hclShape),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclShapeClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hclShape::staticClass() {
    return hclShapeClass;
}
