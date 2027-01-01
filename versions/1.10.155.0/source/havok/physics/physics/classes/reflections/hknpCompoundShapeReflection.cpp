#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/physics/physics/collide/shape/composite/compound/hknpcompoundshape.h"

extern const hkClass hknpCompoundShapeClass;
extern const hkClass hknpCompoundShapeKeyMaskClass;
extern const hkClass hkFreeListArrayhknpShapeInstancehkHandleshort32767hknpShapeInstanceIdDiscriminant8hknpShapeInstanceClass;
extern const hkClass hkAabbClass;
extern const hkClass hknpShapeSignalsClass;
extern const hkClass hknpCompositeShapeClass;
extern const hkClass hknpShapeKeyMaskClass;

const hkInternalClassMember hknpCompoundShape::Members[] = {
    {"instances", &hkFreeListArrayhknpShapeInstancehkHandleshort32767hknpShapeInstanceIdDiscriminant8hknpShapeInstanceClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(hknpCompoundShape, m_instances), 0},
    {"aabb", &hkAabbClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpCompoundShape, m_aabb), 0},
    {"isMutable", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpCompoundShape, m_isMutable), 0},
    {"mutationSignals", &hknpShapeSignalsClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpCompoundShape, m_mutationSignals), 0},
};

const hkClass hknpCompoundShapeClass(
    "hknpCompoundShape",
    &hknpCompositeShapeClass,
    sizeof(hknpCompoundShape),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpCompoundShape::Members),
    4,
    0,
    0,
    0,
    2);

const hkClass &hknpCompoundShape::staticClass() {
    return hknpCompoundShapeClass;
}

const hkClass hknpCompoundShapeKeyMaskClass(
    "hknpCompoundShapeKeyMask",
    &hknpShapeKeyMaskClass,
    sizeof(hknpCompoundShapeKeyMask),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hknpCompoundShapeKeyMask::staticClass() {
    return hknpCompoundShapeKeyMaskClass;
}
