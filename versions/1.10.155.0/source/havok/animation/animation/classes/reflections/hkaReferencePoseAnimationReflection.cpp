#include "havok/animation/animation/animation/referencepose/hkareferenceposeanimation.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkaReferencePoseAnimationClass;
extern const hkClass hkaSkeletonClass;
extern const hkClass hkaAnimationClass;
extern const hkTypeInfo hkaReferencePoseAnimationTypeInfo;

const hkInternalClassMember hkaReferencePoseAnimation::Members[] = {
    {"skeleton", &hkaSkeletonClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkaReferencePoseAnimation, m_skeleton), 0},
};

const hkClass hkaReferencePoseAnimationClass(
    "hkaReferencePoseAnimation",
    &hkaAnimationClass,
    sizeof(hkaReferencePoseAnimation),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkaReferencePoseAnimation::Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkaReferencePoseAnimation::staticClass() {
    return hkaReferencePoseAnimationClass;
}

static void finishLoadedObjecthkaReferencePoseAnimation(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkaReferencePoseAnimation(f);
}

static void cleanupLoadedObjecthkaReferencePoseAnimation(void *p) {
    static_cast<hkaReferencePoseAnimation *>(p)->~hkaReferencePoseAnimation();
}

static const void *getVtablehkaReferencePoseAnimation() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkaReferencePoseAnimation)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkaReferencePoseAnimation(f);
    return u.pointer;
}

const hkTypeInfo hkaReferencePoseAnimationTypeInfo(
    "hkaReferencePoseAnimation",
    "!hkaReferencePoseAnimation",
    finishLoadedObjecthkaReferencePoseAnimation,
    cleanupLoadedObjecthkaReferencePoseAnimation,
    getVtablehkaReferencePoseAnimation(),
    sizeof(hkaReferencePoseAnimation));
