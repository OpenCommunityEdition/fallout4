#include "havok/animation/animation/animation/predictivecompressed/hkapredictivecompressedanimation.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkaPredictiveCompressedAnimationClass;
extern const hkClass hkaPredictiveCompressedAnimationTrackCompressionParamsClass;
extern const hkTypeInfo hkaPredictiveCompressedAnimationTrackCompressionParamsTypeInfo;
extern const hkClass hkaAnimationClass;
extern const hkTypeInfo hkaPredictiveCompressedAnimationTypeInfo;

static const hkInternalClassMember hkaPredictiveCompressedAnimation_TrackCompressionParamsClass_Members[] = {
    {"staticTranslationTolerance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaPredictiveCompressedAnimation::TrackCompressionParams, m_staticTranslationTolerance), 0},
    {"staticRotationTolerance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaPredictiveCompressedAnimation::TrackCompressionParams, m_staticRotationTolerance), 0},
    {"staticScaleTolerance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaPredictiveCompressedAnimation::TrackCompressionParams, m_staticScaleTolerance), 0},
    {"staticFloatTolerance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaPredictiveCompressedAnimation::TrackCompressionParams, m_staticFloatTolerance), 0},
    {"dynamicTranslationTolerance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaPredictiveCompressedAnimation::TrackCompressionParams, m_dynamicTranslationTolerance), 0},
    {"dynamicRotationTolerance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaPredictiveCompressedAnimation::TrackCompressionParams, m_dynamicRotationTolerance), 0},
    {"dynamicScaleTolerance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaPredictiveCompressedAnimation::TrackCompressionParams, m_dynamicScaleTolerance), 0},
    {"dynamicFloatTolerance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaPredictiveCompressedAnimation::TrackCompressionParams, m_dynamicFloatTolerance), 0},
};

const hkClass hkaPredictiveCompressedAnimationTrackCompressionParamsClass(
    "hkaPredictiveCompressedAnimationTrackCompressionParams",
    0,
    sizeof(hkaPredictiveCompressedAnimation::TrackCompressionParams),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkaPredictiveCompressedAnimation_TrackCompressionParamsClass_Members),
    8,
    0,
    0,
    0,
    0);

const hkClass &hkaPredictiveCompressedAnimation::TrackCompressionParams::staticClass() {
    return hkaPredictiveCompressedAnimationTrackCompressionParamsClass;
}

static void cleanupLoadedObjecthkaPredictiveCompressedAnimationTrackCompressionParams(void *p) {
    static_cast<hkaPredictiveCompressedAnimation::TrackCompressionParams *>(p)->~TrackCompressionParams();
}

const hkTypeInfo hkaPredictiveCompressedAnimationTrackCompressionParamsTypeInfo(
    "hkaPredictiveCompressedAnimationTrackCompressionParams",
    "!hkaPredictiveCompressedAnimation::TrackCompressionParams",
    0,
    cleanupLoadedObjecthkaPredictiveCompressedAnimationTrackCompressionParams,
    0,
    sizeof(hkaPredictiveCompressedAnimation::TrackCompressionParams));

static const hkInternalClassEnumItem hkaPredictiveCompressedAnimationStorageClassEnumItems[] = {
    {0, "STORAGE_STATIC"},
    {1, "STORAGE_REFERENCE"},
    {2, "STORAGE_DYNAMIC_RANGE"},
    {3, "STORAGE_DYNAMIC_FIXED"},
};

static const hkInternalClassEnumItem hkaPredictiveCompressedAnimationIntArrayIDEnumItems[] = {
    {0, "BLOCK_OFFSETS"},
    {1, "FIRST_FLOAT_BLOCK_OFFSETS"},
    {2, "IS_ANIMATED_BITMAP"},
    {3, "IS_FIXED_RANGE_BITMAP"},
    {4, "DYNAMIC_BONE_TRACK_INDEX"},
    {5, "DYNAMIC_FLOAT_TRACK_INDEX"},
    {6, "STATIC_BONE_TRACK_INDEX"},
    {7, "STATIC_FLOAT_TRACK_INDEX"},
    {8, "RENORM_QUATERNION_INDEX"},
    {9, "NUM_INT_ARRAYS"},
};

static const hkInternalClassEnumItem hkaPredictiveCompressedAnimationFloatArrayIDEnumItems[] = {
    {0, "STATIC_VALUES"},
    {1, "DYNAMIC_SCALES"},
    {2, "DYNAMIC_OFFSETS"},
    {3, "NUM_FLOAT_ARRAYS"},
};

static const hkInternalClassEnum hkaPredictiveCompressedAnimationEnums[] = {
    {"StorageClass", hkaPredictiveCompressedAnimationStorageClassEnumItems, 4, 0, 0},
    {"IntArrayID", hkaPredictiveCompressedAnimationIntArrayIDEnumItems, 10, 0, 0},
    {"FloatArrayID", hkaPredictiveCompressedAnimationFloatArrayIDEnumItems, 4, 0, 0},
};

const hkClassEnum *hkaPredictiveCompressedAnimationStorageClassEnum = reinterpret_cast<const hkClassEnum *>(&hkaPredictiveCompressedAnimationEnums[0]);
const hkClassEnum *hkaPredictiveCompressedAnimationIntArrayIDEnum = reinterpret_cast<const hkClassEnum *>(&hkaPredictiveCompressedAnimationEnums[1]);
const hkClassEnum *hkaPredictiveCompressedAnimationFloatArrayIDEnum = reinterpret_cast<const hkClassEnum *>(&hkaPredictiveCompressedAnimationEnums[2]);

const hkInternalClassMember hkaPredictiveCompressedAnimation::Members[] = {
    {"compressedData", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkaPredictiveCompressedAnimation, m_compressedData), 0},
    {"intData", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hkaPredictiveCompressedAnimation, m_intData), 0},
    {"intArrayOffsets", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 9, 0, HK_OFFSET_OF(hkaPredictiveCompressedAnimation, m_intArrayOffsets), 0},
    {"floatData", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkaPredictiveCompressedAnimation, m_floatData), 0},
    {"floatArrayOffsets", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 3, 0, HK_OFFSET_OF(hkaPredictiveCompressedAnimation, m_floatArrayOffsets), 0},
    {"numBones", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaPredictiveCompressedAnimation, m_numBones), 0},
    {"numFloatSlots", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaPredictiveCompressedAnimation, m_numFloatSlots), 0},
    {"numFrames", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaPredictiveCompressedAnimation, m_numFrames), 0},
    {"firstFloatBlockScaleAndOffsetIndex", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaPredictiveCompressedAnimation, m_firstFloatBlockScaleAndOffsetIndex), 0},
    {"skeleton", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkaPredictiveCompressedAnimation, m_skeleton), 0},
    {"maxCompressedBytesPerFrame", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkaPredictiveCompressedAnimation, m_maxCompressedBytesPerFrame), 0},
};

const hkClass hkaPredictiveCompressedAnimationClass(
    "hkaPredictiveCompressedAnimation",
    &hkaAnimationClass,
    sizeof(hkaPredictiveCompressedAnimation),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkaPredictiveCompressedAnimationEnums),
    3,
    reinterpret_cast<const hkClassMember *>(hkaPredictiveCompressedAnimation::Members),
    11,
    0,
    0,
    0,
    1);

const hkClass &hkaPredictiveCompressedAnimation::staticClass() {
    return hkaPredictiveCompressedAnimationClass;
}

static void finishLoadedObjecthkaPredictiveCompressedAnimation(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkaPredictiveCompressedAnimation(f);
}

static void cleanupLoadedObjecthkaPredictiveCompressedAnimation(void *p) {
    static_cast<hkaPredictiveCompressedAnimation *>(p)->~hkaPredictiveCompressedAnimation();
}

static const void *getVtablehkaPredictiveCompressedAnimation() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkaPredictiveCompressedAnimation)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkaPredictiveCompressedAnimation(f);
    return u.pointer;
}

const hkTypeInfo hkaPredictiveCompressedAnimationTypeInfo(
    "hkaPredictiveCompressedAnimation",
    "!hkaPredictiveCompressedAnimation",
    finishLoadedObjecthkaPredictiveCompressedAnimation,
    cleanupLoadedObjecthkaPredictiveCompressedAnimation,
    getVtablehkaPredictiveCompressedAnimation(),
    sizeof(hkaPredictiveCompressedAnimation));
