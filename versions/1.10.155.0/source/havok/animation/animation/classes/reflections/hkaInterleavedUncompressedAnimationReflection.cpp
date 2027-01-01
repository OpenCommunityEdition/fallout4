#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/animation/animation/animation/interleaved/hkainterleaveduncompressedanimation.h"

extern const hkClass hkaInterleavedUncompressedAnimationClass;
extern const hkClass hkaAnimationClass;
extern const hkTypeInfo hkaInterleavedUncompressedAnimationTypeInfo;

static const hkInternalClassMember hkaInterleavedUncompressedAnimationClass_Members[] = {
    {"transforms", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_QSTRANSFORM, 0, 0, HK_OFFSET_OF(hkaInterleavedUncompressedAnimation, m_transforms), 0},
    {"floats", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkaInterleavedUncompressedAnimation, m_floats), 0},
};

const hkClass hkaInterleavedUncompressedAnimationClass(
    "hkaInterleavedUncompressedAnimation",
    &hkaAnimationClass,
    sizeof(hkaInterleavedUncompressedAnimation),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkaInterleavedUncompressedAnimationClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkaInterleavedUncompressedAnimation::staticClass() {
    return hkaInterleavedUncompressedAnimationClass;
}

static void finishLoadedObjecthkaInterleavedUncompressedAnimation(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkaInterleavedUncompressedAnimation(f);
}

static void cleanupLoadedObjecthkaInterleavedUncompressedAnimation(void *p) {
    static_cast<hkaInterleavedUncompressedAnimation *>(p)->~hkaInterleavedUncompressedAnimation();
}

static const void *getVtablehkaInterleavedUncompressedAnimation() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkaInterleavedUncompressedAnimation)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkaInterleavedUncompressedAnimation(f);
    return u.pointer;
}

const hkTypeInfo hkaInterleavedUncompressedAnimationTypeInfo(
    "hkaInterleavedUncompressedAnimation",
    "!hkaInterleavedUncompressedAnimation",
    finishLoadedObjecthkaInterleavedUncompressedAnimation,
    cleanupLoadedObjecthkaInterleavedUncompressedAnimation,
    getVtablehkaInterleavedUncompressedAnimation(),
    sizeof(hkaInterleavedUncompressedAnimation));
