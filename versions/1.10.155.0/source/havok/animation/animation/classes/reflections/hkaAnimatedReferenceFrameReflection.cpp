#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/source/animation/animation/motion/hkaanimatedreferenceframe.h"

extern const hkClass hkaAnimatedReferenceFrameClass;
extern const hkClass hkReferencedObjectClass;

static const hkInternalClassEnumItem hkaAnimatedReferenceFramehkaReferenceFrameTypeEnumEnumItems[] = {
    {0, "REFERENCE_FRAME_UNKNOWN"},
    {1, "REFERENCE_FRAME_DEFAULT"},
    {2, "REFERENCE_FRAME_PARAMETRIC"},
};

static const hkInternalClassEnum hkaAnimatedReferenceFrameEnums[] = {
    {"hkaReferenceFrameTypeEnum", hkaAnimatedReferenceFramehkaReferenceFrameTypeEnumEnumItems, 3, 0, 0},
};

const hkClassEnum *hkaAnimatedReferenceFramehkaReferenceFrameTypeEnumEnum = reinterpret_cast<const hkClassEnum *>(&hkaAnimatedReferenceFrameEnums[0]);

static const hkInternalClassMember hkaAnimatedReferenceFrameClass_Members[] = {
    {"frameType", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkaAnimatedReferenceFrame, m_frameType), 0},
};

const hkClass hkaAnimatedReferenceFrameClass(
    "hkaAnimatedReferenceFrame",
    &hkReferencedObjectClass,
    sizeof(hkaAnimatedReferenceFrame),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkaAnimatedReferenceFrameEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkaAnimatedReferenceFrameClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkaAnimatedReferenceFrame::staticClass() {
    return hkaAnimatedReferenceFrameClass;
}
