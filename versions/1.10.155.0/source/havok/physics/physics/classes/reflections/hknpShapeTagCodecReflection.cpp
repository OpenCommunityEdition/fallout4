#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"

extern const hkClass hknpShapeTagCodecClass;
extern const hkClassEnum *hknpShapeTagCodecTypeEnum;
extern const hkClass hkReferencedObjectClass;

static const hkInternalClassEnumItem hknpShapeTagCodecTypeEnumItems[] = {
    {0, "TYPE_NULL"},
    {1, "TYPE_MATERIAL_PALETTE"},
    {2, "TYPE_UFM"},
    {3, "TYPE_USER"},
};

static const hkInternalClassEnum hknpShapeTagCodecEnums[] = {
    {"Type", hknpShapeTagCodecTypeEnumItems, 4, 0, 0},
};

const hkClassEnum *hknpShapeTagCodecTypeEnum = reinterpret_cast<const hkClassEnum *>(&hknpShapeTagCodecEnums[0]);

static const hkInternalClassMember hknpShapeTagCodecClass_Members[] = {
    {"type", 0, hknpShapeTagCodecTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hknpShapeTagCodec, m_type), 0},
};

const hkClass hknpShapeTagCodecClass(
    "hknpShapeTagCodec",
    &hkReferencedObjectClass,
    sizeof(hknpShapeTagCodec),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hknpShapeTagCodecEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hknpShapeTagCodecClass_Members),
    1,
    0,
    0,
    0,
    1);

const hkClass &hknpShapeTagCodec::staticClass() {
    return hknpShapeTagCodecClass;
}
