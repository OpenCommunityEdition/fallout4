#include "havok/behavior/utilities/generator/animatedskeleton/hkbanimatedskeletongenerator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbAnimatedSkeletonGeneratorClass;
extern const hkClass hkbGeneratorClass;
extern const hkTypeInfo hkbAnimatedSkeletonGeneratorTypeInfo;

const hkInternalClassMember hkbAnimatedSkeletonGenerator::Members[] = {
    {"animatedSkeleton", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbAnimatedSkeletonGenerator, m_animatedSkeleton), 0},
};

const hkClass hkbAnimatedSkeletonGeneratorClass(
    "hkbAnimatedSkeletonGenerator",
    &hkbGeneratorClass,
    sizeof(hkbAnimatedSkeletonGenerator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbAnimatedSkeletonGenerator::Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbAnimatedSkeletonGenerator::staticClass() {
    return hkbAnimatedSkeletonGeneratorClass;
}

static void finishLoadedObjecthkbAnimatedSkeletonGenerator(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbAnimatedSkeletonGenerator(f);
}

static void cleanupLoadedObjecthkbAnimatedSkeletonGenerator(void *p) {
    static_cast<hkbAnimatedSkeletonGenerator *>(p)->~hkbAnimatedSkeletonGenerator();
}

static const void *getVtablehkbAnimatedSkeletonGenerator() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbAnimatedSkeletonGenerator)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbAnimatedSkeletonGenerator(f);
    return u.pointer;
}

const hkTypeInfo hkbAnimatedSkeletonGeneratorTypeInfo(
    "hkbAnimatedSkeletonGenerator",
    "!hkbAnimatedSkeletonGenerator",
    finishLoadedObjecthkbAnimatedSkeletonGenerator,
    cleanupLoadedObjecthkbAnimatedSkeletonGenerator,
    getVtablehkbAnimatedSkeletonGenerator(),
    sizeof(hkbAnimatedSkeletonGenerator));
