#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/generator/referencepose/hkbreferenceposegenerator.h"

extern const hkClass hkbReferencePoseGeneratorClass;
extern const hkClass hkbGeneratorClass;
extern const hkTypeInfo hkbReferencePoseGeneratorTypeInfo;

const hkInternalClassMember hkbReferencePoseGenerator::Members[] = {
    {"skeleton", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbReferencePoseGenerator, m_skeleton), 0},
};

const hkClass hkbReferencePoseGeneratorClass(
    "hkbReferencePoseGenerator",
    &hkbGeneratorClass,
    sizeof(hkbReferencePoseGenerator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbReferencePoseGenerator::Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbReferencePoseGenerator::staticClass() {
    return hkbReferencePoseGeneratorClass;
}

static void finishLoadedObjecthkbReferencePoseGenerator(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbReferencePoseGenerator(f);
}

static void cleanupLoadedObjecthkbReferencePoseGenerator(void *p) {
    static_cast<hkbReferencePoseGenerator *>(p)->~hkbReferencePoseGenerator();
}

static const void *getVtablehkbReferencePoseGenerator() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbReferencePoseGenerator)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbReferencePoseGenerator(f);
    return u.pointer;
}

const hkTypeInfo hkbReferencePoseGeneratorTypeInfo(
    "hkbReferencePoseGenerator",
    "!hkbReferencePoseGenerator",
    finishLoadedObjecthkbReferencePoseGenerator,
    cleanupLoadedObjecthkbReferencePoseGenerator,
    getVtablehkbReferencePoseGenerator(),
    sizeof(hkbReferencePoseGenerator));
