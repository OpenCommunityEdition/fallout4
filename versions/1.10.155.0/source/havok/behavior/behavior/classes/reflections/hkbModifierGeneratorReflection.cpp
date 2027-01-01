#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/generator/modifier/hkbmodifiergenerator.h"

extern const hkClass hkbModifierGeneratorClass;
extern const hkClass hkbModifierClass;
extern const hkClass hkbGeneratorClass;
extern const hkTypeInfo hkbModifierGeneratorTypeInfo;

static const hkInternalClassMember hkbModifierGeneratorClass_Members[] = {
    {"modifier", &hkbModifierClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbModifierGenerator, m_modifier), 0},
    {"generator", &hkbGeneratorClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbModifierGenerator, m_generator), 0},
};

const hkClass hkbModifierGeneratorClass(
    "hkbModifierGenerator",
    &hkbGeneratorClass,
    sizeof(hkbModifierGenerator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbModifierGeneratorClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkbModifierGenerator::staticClass() {
    return hkbModifierGeneratorClass;
}

static void finishLoadedObjecthkbModifierGenerator(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbModifierGenerator(f);
}

static void cleanupLoadedObjecthkbModifierGenerator(void *p) {
    static_cast<hkbModifierGenerator *>(p)->~hkbModifierGenerator();
}

static const void *getVtablehkbModifierGenerator() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbModifierGenerator)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbModifierGenerator(f);
    return u.pointer;
}

const hkTypeInfo hkbModifierGeneratorTypeInfo(
    "hkbModifierGenerator",
    "!hkbModifierGenerator",
    finishLoadedObjecthkbModifierGenerator,
    cleanupLoadedObjecthkbModifierGenerator,
    getVtablehkbModifierGenerator(),
    sizeof(hkbModifierGenerator));
