#include "havok/animation/animation/motion/default/hkadefaultanimatedreferenceframe.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"

extern const hkClass hkaDefaultAnimatedReferenceFrameClass;
extern const hkClass hkaAnimatedReferenceFrameClass;

static const hkInternalClassMember hkaDefaultAnimatedReferenceFrameClass_Members[] = {
    {"up", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaDefaultAnimatedReferenceFrame, m_up), 0},
    {"forward", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaDefaultAnimatedReferenceFrame, m_forward), 0},
    {"duration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaDefaultAnimatedReferenceFrame, m_duration), 0},
    {"referenceFrameSamples", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VECTOR4, 0, 0, HK_OFFSET_OF(hkaDefaultAnimatedReferenceFrame, m_referenceFrameSamples), 0},
};

const hkClass hkaDefaultAnimatedReferenceFrameClass(
    "hkaDefaultAnimatedReferenceFrame",
    &hkaAnimatedReferenceFrameClass,
    sizeof(hkaDefaultAnimatedReferenceFrame),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkaDefaultAnimatedReferenceFrameClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hkaDefaultAnimatedReferenceFrame::staticClass() {
    return hkaDefaultAnimatedReferenceFrameClass;
}
