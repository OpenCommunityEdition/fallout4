#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"

extern const hkClass hkaAnimationClass;
extern const hkClassEnum *hkaAnimationAnimationTypeEnum;
extern const hkClass hkaAnimatedReferenceFrameClass;
extern const hkClass hkaAnnotationTrackClass;
extern const hkClass hkReferencedObjectClass;

static const hkInternalClassEnumItem hkaAnimationAnimationTypeEnumItems[] = {
    {0, "HK_UNKNOWN_ANIMATION"},
    {1, "HK_INTERLEAVED_ANIMATION"},
    {2, "HK_MIRRORED_ANIMATION"},
    {3, "HK_SPLINE_COMPRESSED_ANIMATION"},
    {4, "HK_QUANTIZED_COMPRESSED_ANIMATION"},
    {5, "HK_PREDICTIVE_COMPRESSED_ANIMATION"},
    {6, "HK_REFERENCE_POSE_ANIMATION"},
};

static const hkInternalClassEnum hkaAnimationEnums[] = {
    {"AnimationType", hkaAnimationAnimationTypeEnumItems, 7, 0, 0},
};

const hkClassEnum *hkaAnimationAnimationTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkaAnimationEnums[0]);

const hkInternalClassMember hkaAnimation::Members[] = {
    {"type", 0, hkaAnimationAnimationTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT32, 0, 0, HK_OFFSET_OF(hkaAnimation, m_type), 0},
    {"duration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaAnimation, m_duration), 0},
    {"numberOfTransformTracks", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaAnimation, m_numberOfTransformTracks), 0},
    {"numberOfFloatTracks", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaAnimation, m_numberOfFloatTracks), 0},
    {"extractedMotion", &hkaAnimatedReferenceFrameClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkaAnimation, m_extractedMotion), 0},
    {"annotationTracks", &hkaAnnotationTrackClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkaAnimation, m_annotationTracks), 0},
};

const hkClass hkaAnimationClass(
    "hkaAnimation",
    &hkReferencedObjectClass,
    sizeof(hkaAnimation),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkaAnimationEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkaAnimation::Members),
    6,
    0,
    0,
    0,
    3);

const hkClass &hkaAnimation::staticClass() {
    return hkaAnimationClass;
}
