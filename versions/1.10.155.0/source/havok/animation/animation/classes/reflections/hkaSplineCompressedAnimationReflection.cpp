#include "havok/animation/animation/animation/splinecompressed/hkasplinecompressedanimation.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkaSplineCompressedAnimationClass;
extern const hkClass hkaSplineCompressedAnimationTrackCompressionParamsClass;
extern const hkClass hkaSplineCompressedAnimationAnimationCompressionParamsClass;
extern const hkClassEnum *hkaSplineCompressedAnimationTrackCompressionParamsRotationQuantizationEnum;
extern const hkClassEnum *hkaSplineCompressedAnimationTrackCompressionParamsScalarQuantizationEnum;
extern const hkTypeInfo hkaSplineCompressedAnimationTrackCompressionParamsTypeInfo;
extern const hkTypeInfo hkaSplineCompressedAnimationAnimationCompressionParamsTypeInfo;
extern const hkClass hkaAnimationClass;
extern const hkTypeInfo hkaSplineCompressedAnimationTypeInfo;

const hkInternalClassMember hkaSplineCompressedAnimation_TrackCompressionParamsClass_Members[] = {
    { "rotationTolerance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 0, 0 },
    { "translationTolerance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 4, 0 },
    { "scaleTolerance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 8, 0 },
    { "floatingTolerance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 12, 0 },
    { "rotationDegree", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 16, 0 },
    { "translationDegree", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 18, 0 },
    { "scaleDegree", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 20, 0 },
    { "floatingDegree", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 22, 0 },
    { "rotationQuantizationType", 0, hkaSplineCompressedAnimationTrackCompressionParamsRotationQuantizationEnum, hkClassMember::TYPE_ENUM,
        hkClassMember::TYPE_UINT8, 0, hkClassMember::FLAGS_NONE, 24, 0 },
    { "translationQuantizationType", 0, hkaSplineCompressedAnimationTrackCompressionParamsScalarQuantizationEnum, hkClassMember::TYPE_ENUM,
        hkClassMember::TYPE_UINT8, 0, hkClassMember::FLAGS_NONE, 25, 0 },
    { "scaleQuantizationType", 0, hkaSplineCompressedAnimationTrackCompressionParamsScalarQuantizationEnum, hkClassMember::TYPE_ENUM,
        hkClassMember::TYPE_UINT8, 0, hkClassMember::FLAGS_NONE, 26, 0 },
    { "floatQuantizationType", 0, hkaSplineCompressedAnimationTrackCompressionParamsScalarQuantizationEnum, hkClassMember::TYPE_ENUM,
        hkClassMember::TYPE_UINT8, 0, hkClassMember::FLAGS_NONE, 27, 0 },
};



const hkClass &hkaSplineCompressedAnimation::TrackCompressionParams::staticClass() {
    return hkaSplineCompressedAnimationTrackCompressionParamsClass;
}

static void cleanupLoadedObjecthkaSplineCompressedAnimationTrackCompressionParams(void *p) {
    static_cast<hkaSplineCompressedAnimation::TrackCompressionParams *>(p)->~TrackCompressionParams();
}

const hkTypeInfo hkaSplineCompressedAnimationTrackCompressionParamsTypeInfo(
    "hkaSplineCompressedAnimationTrackCompressionParams",
    "!hkaSplineCompressedAnimation::TrackCompressionParams",
    0,
    cleanupLoadedObjecthkaSplineCompressedAnimationTrackCompressionParams,
    0,
    sizeof(hkaSplineCompressedAnimation::TrackCompressionParams));

static const hkInternalClassMember hkaSplineCompressedAnimation_AnimationCompressionParamsClass_Members[] = {
    {"maxFramesPerBlock", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaSplineCompressedAnimation::AnimationCompressionParams, m_maxFramesPerBlock), 0},
    {"enableSampleSingleTracks", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaSplineCompressedAnimation::AnimationCompressionParams, m_enableSampleSingleTracks), 0},
};

const hkClass hkaSplineCompressedAnimationAnimationCompressionParamsClass(
    "hkaSplineCompressedAnimationAnimationCompressionParams",
    0,
    sizeof(hkaSplineCompressedAnimation::AnimationCompressionParams),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkaSplineCompressedAnimation_AnimationCompressionParamsClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkaSplineCompressedAnimation::AnimationCompressionParams::staticClass() {
    return hkaSplineCompressedAnimationAnimationCompressionParamsClass;
}

static void cleanupLoadedObjecthkaSplineCompressedAnimationAnimationCompressionParams(void *p) {
    static_cast<hkaSplineCompressedAnimation::AnimationCompressionParams *>(p)->~AnimationCompressionParams();
}

const hkTypeInfo hkaSplineCompressedAnimationAnimationCompressionParamsTypeInfo(
    "hkaSplineCompressedAnimationAnimationCompressionParams",
    "!hkaSplineCompressedAnimation::AnimationCompressionParams",
    0,
    cleanupLoadedObjecthkaSplineCompressedAnimationAnimationCompressionParams,
    0,
    sizeof(hkaSplineCompressedAnimation::AnimationCompressionParams));

const hkInternalClassMember hkaSplineCompressedAnimation::Members[] = {
    {"numFrames", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaSplineCompressedAnimation, m_numFrames), 0},
    {"numBlocks", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaSplineCompressedAnimation, m_numBlocks), 0},
    {"maxFramesPerBlock", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaSplineCompressedAnimation, m_maxFramesPerBlock), 0},
    {"maskAndQuantizationSize", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaSplineCompressedAnimation, m_maskAndQuantizationSize), 0},
    {"blockDuration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaSplineCompressedAnimation, m_blockDuration), 0},
    {"blockInverseDuration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaSplineCompressedAnimation, m_blockInverseDuration), 0},
    {"frameDuration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaSplineCompressedAnimation, m_frameDuration), 0},
    {"blockOffsets", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hkaSplineCompressedAnimation, m_blockOffsets), 0},
    {"floatBlockOffsets", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hkaSplineCompressedAnimation, m_floatBlockOffsets), 0},
    {"transformOffsets", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hkaSplineCompressedAnimation, m_transformOffsets), 0},
    {"floatOffsets", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hkaSplineCompressedAnimation, m_floatOffsets), 0},
    {"data", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkaSplineCompressedAnimation, m_data), 0},
    {"endian", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaSplineCompressedAnimation, m_endian), 0},
};

const hkClass hkaSplineCompressedAnimationClass(
    "hkaSplineCompressedAnimation",
    &hkaAnimationClass,
    sizeof(hkaSplineCompressedAnimation),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkaSplineCompressedAnimation::Members),
    13,
    0,
    0,
    0,
    0);

const hkClass &hkaSplineCompressedAnimation::staticClass() {
    return hkaSplineCompressedAnimationClass;
}

static void cleanupLoadedObjecthkaSplineCompressedAnimation(void *p) {
    static_cast<hkaSplineCompressedAnimation *>(p)->~hkaSplineCompressedAnimation();
}

static const void *getVtablehkaSplineCompressedAnimation() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkaSplineCompressedAnimation)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkaSplineCompressedAnimation(f);
    return u.pointer;
}

static void finishLoadedObjecthkaSplineCompressedAnimation(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkaSplineCompressedAnimation(f);
}

const hkTypeInfo hkaSplineCompressedAnimationTypeInfo(
    "hkaSplineCompressedAnimation",
    "!hkaSplineCompressedAnimation",
    finishLoadedObjecthkaSplineCompressedAnimation,
    cleanupLoadedObjecthkaSplineCompressedAnimation,
    getVtablehkaSplineCompressedAnimation(),
    sizeof(hkaSplineCompressedAnimation));
