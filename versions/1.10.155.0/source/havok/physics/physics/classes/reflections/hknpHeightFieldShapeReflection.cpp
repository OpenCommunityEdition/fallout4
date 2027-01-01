#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/physics/physics/collide/shape/composite/heightfield/hknpheightfieldshape.h"

extern const hkClass hknpHeightFieldShapeClass;
extern const hkClass hkAabbClass;
extern const hkClass hknpMinMaxQuadTreeClass;
extern const hkClass hknpCompositeShapeClass;

static const hkInternalClassMember hknpHeightFieldShapeClass_Members[] = {
    {"aabb", &hkAabbClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpHeightFieldShape, m_aabb), 0},
    {"floatToIntScale", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpHeightFieldShape, m_floatToIntScale), 0},
    {"intToFloatScale", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpHeightFieldShape, m_intToFloatScale), 0},
    {"intSizeX", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpHeightFieldShape, m_intSizeX), 0},
    {"intSizeZ", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpHeightFieldShape, m_intSizeZ), 0},
    {"numBitsX", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpHeightFieldShape, m_numBitsX), 0},
    {"numBitsZ", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpHeightFieldShape, m_numBitsZ), 0},
    {"minMaxTree", &hknpMinMaxQuadTreeClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpHeightFieldShape, m_minMaxTree), 0},
    {"minMaxTreeCoarseness", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpHeightFieldShape, m_minMaxTreeCoarseness), 0},
    {"includeShapeKeyInSdfContacts", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpHeightFieldShape, m_includeShapeKeyInSdfContacts), 0},
};

const hkClass hknpHeightFieldShapeClass(
    "hknpHeightFieldShape",
    &hknpCompositeShapeClass,
    sizeof(hknpHeightFieldShape),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpHeightFieldShapeClass_Members),
    10,
    0,
    0,
    0,
    2);

const hkClass &hknpHeightFieldShape::staticClass() {
    return hknpHeightFieldShapeClass;
}
