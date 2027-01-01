#include "havok/animation/animation/animation/lossless/hkalosslessanimation.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkaLosslessCompressedAnimationClass;
extern const hkClass hkaAnimationClass;
extern const hkTypeInfo hkaLosslessCompressedAnimationTypeInfo;

static const hkInternalClassEnumItem hkaLosslessCompressedAnimationLosslessTrackTypeEnumItems[] = {
    {0, "TRACK_TYPE_CLEAR"},
    {1, "TRACK_TYPE_STATIC"},
    {2, "TRACK_TYPE_DYNAMIC"},
};

static const hkInternalClassEnum hkaLosslessCompressedAnimationEnums[] = {
    {"LosslessTrackType", hkaLosslessCompressedAnimationLosslessTrackTypeEnumItems, 3, 0, 0},
};

const hkClassEnum *hkaLosslessCompressedAnimationLosslessTrackTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkaLosslessCompressedAnimationEnums[0]);

static const hkInternalClassMember hkaLosslessCompressedAnimationClass_Members[] = {
    {"dynamicTranslations", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkaLosslessCompressedAnimation, m_dynamicTranslations), 0},
    {"staticTranslations", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkaLosslessCompressedAnimation, m_staticTranslations), 0},
    {"translationTypeAndOffsets", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT64, 0, 0, HK_OFFSET_OF(hkaLosslessCompressedAnimation, m_translationTypeAndOffsets), 0},
    {"dynamicRotations", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_QUATERNION, 0, 0, HK_OFFSET_OF(hkaLosslessCompressedAnimation, m_dynamicRotations), 0},
    {"staticRotations", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_QUATERNION, 0, 0, HK_OFFSET_OF(hkaLosslessCompressedAnimation, m_staticRotations), 0},
    {"rotationTypeAndOffsets", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hkaLosslessCompressedAnimation, m_rotationTypeAndOffsets), 0},
    {"dynamicScales", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkaLosslessCompressedAnimation, m_dynamicScales), 0},
    {"staticScales", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkaLosslessCompressedAnimation, m_staticScales), 0},
    {"scaleTypeAndOffsets", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT64, 0, 0, HK_OFFSET_OF(hkaLosslessCompressedAnimation, m_scaleTypeAndOffsets), 0},
    {"floats", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkaLosslessCompressedAnimation, m_floats), 0},
    {"numFrames", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaLosslessCompressedAnimation, m_numFrames), 0},
};

const hkClass hkaLosslessCompressedAnimationClass(
    "hkaLosslessCompressedAnimation",
    &hkaAnimationClass,
    sizeof(hkaLosslessCompressedAnimation),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkaLosslessCompressedAnimationEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkaLosslessCompressedAnimationClass_Members),
    11,
    0,
    0,
    0,
    0);

const hkClass &hkaLosslessCompressedAnimation::staticClass() {
    return hkaLosslessCompressedAnimationClass;
}

static void finishLoadedObjecthkaLosslessCompressedAnimation(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkaLosslessCompressedAnimation(f);
}

static void cleanupLoadedObjecthkaLosslessCompressedAnimation(void *p) {
    static_cast<hkaLosslessCompressedAnimation *>(p)->~hkaLosslessCompressedAnimation();
}

static const void *getVtablehkaLosslessCompressedAnimation() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkaLosslessCompressedAnimation)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkaLosslessCompressedAnimation(f);
    return u.pointer;
}

const hkTypeInfo hkaLosslessCompressedAnimationTypeInfo(
    "hkaLosslessCompressedAnimation",
    "!hkaLosslessCompressedAnimation",
    finishLoadedObjecthkaLosslessCompressedAnimation,
    cleanupLoadedObjecthkaLosslessCompressedAnimation,
    getVtablehkaLosslessCompressedAnimation(),
    sizeof(hkaLosslessCompressedAnimation));
