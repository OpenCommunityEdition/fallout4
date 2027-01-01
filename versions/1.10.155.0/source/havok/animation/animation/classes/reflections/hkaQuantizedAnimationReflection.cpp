#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/animation/animation/animation/quantized/hkaquantizedanimation.h"

extern const hkClass hkaQuantizedAnimationClass;
extern const hkClass hkaQuantizedAnimationTrackCompressionParamsClass;
extern const hkTypeInfo hkaQuantizedAnimationTrackCompressionParamsTypeInfo;
extern const hkClass hkaAnimationClass;
extern const hkTypeInfo hkaQuantizedAnimationTypeInfo;

static const hkInternalClassMember hkaQuantizedAnimation_TrackCompressionParamsClass_Members[] = {
    {"rotationTolerance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaQuantizedAnimation::TrackCompressionParams, m_rotationTolerance), 0},
    {"translationTolerance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaQuantizedAnimation::TrackCompressionParams, m_translationTolerance), 0},
    {"scaleTolerance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaQuantizedAnimation::TrackCompressionParams, m_scaleTolerance), 0},
    {"floatingTolerance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaQuantizedAnimation::TrackCompressionParams, m_floatingTolerance), 0},
};

const hkClass hkaQuantizedAnimationTrackCompressionParamsClass(
    "hkaQuantizedAnimationTrackCompressionParams",
    0,
    sizeof(hkaQuantizedAnimation::TrackCompressionParams),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkaQuantizedAnimation_TrackCompressionParamsClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hkaQuantizedAnimation::TrackCompressionParams::staticClass() {
    return hkaQuantizedAnimationTrackCompressionParamsClass;
}

static void cleanupLoadedObjecthkaQuantizedAnimationTrackCompressionParams(void *p) {
    static_cast<hkaQuantizedAnimation::TrackCompressionParams *>(p)->~TrackCompressionParams();
}

const hkTypeInfo hkaQuantizedAnimationTrackCompressionParamsTypeInfo(
    "hkaQuantizedAnimationTrackCompressionParams",
    "!hkaQuantizedAnimation::TrackCompressionParams",
    0,
    cleanupLoadedObjecthkaQuantizedAnimationTrackCompressionParams,
    0,
    sizeof(hkaQuantizedAnimation::TrackCompressionParams));

const hkInternalClassMember hkaQuantizedAnimation::Members[] = {
    {"data", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkaQuantizedAnimation, m_data), 0},
    {"endian", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaQuantizedAnimation, m_endian), 0},
    {"skeleton", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkaQuantizedAnimation, m_skeleton), 0},
};

const hkClass hkaQuantizedAnimationClass(
    "hkaQuantizedAnimation",
    &hkaAnimationClass,
    sizeof(hkaQuantizedAnimation),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkaQuantizedAnimation::Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkaQuantizedAnimation::staticClass() {
    return hkaQuantizedAnimationClass;
}

static void cleanupLoadedObjecthkaQuantizedAnimation(void *p) {
    static_cast<hkaQuantizedAnimation *>(p)->~hkaQuantizedAnimation();
}

static const void *getVtablehkaQuantizedAnimation() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkaQuantizedAnimation)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkaQuantizedAnimation(f);
    return u.pointer;
}

static void finishLoadedObjecthkaQuantizedAnimation(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkaQuantizedAnimation(f);
}

const hkTypeInfo hkaQuantizedAnimationTypeInfo(
    "hkaQuantizedAnimation",
    "!hkaQuantizedAnimation",
    finishLoadedObjecthkaQuantizedAnimation,
    cleanupLoadedObjecthkaQuantizedAnimation,
    getVtablehkaQuantizedAnimation(),
    sizeof(hkaQuantizedAnimation));
