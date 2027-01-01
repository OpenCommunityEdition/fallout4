#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/behavior/generator/behaviorreference/hkbbehaviorreferencegenerator.h"

extern const hkClass hkbBehaviorReferenceGeneratorClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkbGeneratorClass;
extern const hkTypeInfo hkbBehaviorReferenceGeneratorTypeInfo;

static const hkbRoleAttribute hkbBehaviorReferenceGenerator_behaviorName_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkInternalCustomAttributes::Attribute hkbBehaviorReferenceGenerator_behaviorName_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbBehaviorReferenceGenerator_behaviorName_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbBehaviorReferenceGenerator_behaviorName_Attributes = {hkbBehaviorReferenceGenerator_behaviorName_AttributesList, 1};

const hkInternalClassMember hkbBehaviorReferenceGenerator::Members[] = {
    {"behaviorName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBehaviorReferenceGenerator, m_behaviorName), &hkbBehaviorReferenceGenerator_behaviorName_Attributes},
    {"behavior", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorReferenceGenerator, m_behavior), 0},
};

const hkClass hkbBehaviorReferenceGeneratorClass(
    "hkbBehaviorReferenceGenerator",
    &hkbGeneratorClass,
    sizeof(hkbBehaviorReferenceGenerator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbBehaviorReferenceGenerator::Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkbBehaviorReferenceGenerator::staticClass() {
    return hkbBehaviorReferenceGeneratorClass;
}

static void finishLoadedObjecthkbBehaviorReferenceGenerator(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbBehaviorReferenceGenerator(f);
}

static void cleanupLoadedObjecthkbBehaviorReferenceGenerator(void *p) {
    static_cast<hkbBehaviorReferenceGenerator *>(p)->~hkbBehaviorReferenceGenerator();
}

static const void *getVtablehkbBehaviorReferenceGenerator() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbBehaviorReferenceGenerator)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbBehaviorReferenceGenerator(f);
    return u.pointer;
}

const hkTypeInfo hkbBehaviorReferenceGeneratorTypeInfo(
    "hkbBehaviorReferenceGenerator",
    "!hkbBehaviorReferenceGenerator",
    finishLoadedObjecthkbBehaviorReferenceGenerator,
    cleanupLoadedObjecthkbBehaviorReferenceGenerator,
    getVtablehkbBehaviorReferenceGenerator(),
    sizeof(hkbBehaviorReferenceGenerator));
