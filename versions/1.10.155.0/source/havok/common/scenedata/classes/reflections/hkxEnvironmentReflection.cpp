#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/environment/hkxenvironment.h"

extern const hkClass hkxEnvironmentVariableClass;
extern const hkClass hkxEnvironmentClass;
extern const hkTypeInfo hkxEnvironmentVariableTypeInfo;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxEnvironmentTypeInfo;

static const hkInternalClassMember hkxEnvironment_VariableClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxEnvironment::Variable, m_name), 0},
    {"value", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxEnvironment::Variable, m_value), 0},
};

const hkClass hkxEnvironmentVariableClass(
    "hkxEnvironmentVariable",
    0,
    sizeof(hkxEnvironment::Variable),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxEnvironment_VariableClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkxEnvironment::Variable::staticClass() {
    return hkxEnvironmentVariableClass;
}

static void finishLoadedObjecthkxEnvironmentVariable(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxEnvironment::Variable(f);
}

static void cleanupLoadedObjecthkxEnvironmentVariable(void *p) {
    static_cast<hkxEnvironment::Variable *>(p)->~Variable();
}

const hkTypeInfo hkxEnvironmentVariableTypeInfo(
    "hkxEnvironmentVariable",
    "!hkxEnvironment::Variable",
    finishLoadedObjecthkxEnvironmentVariable,
    cleanupLoadedObjecthkxEnvironmentVariable,
    0,
    sizeof(hkxEnvironment::Variable));

const hkInternalClassMember hkxEnvironment::Members[] = {
    {"variables", &hkxEnvironmentVariableClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkxEnvironment, m_variables), 0},
};

const hkClass hkxEnvironmentClass(
    "hkxEnvironment",
    &hkReferencedObjectClass,
    sizeof(hkxEnvironment),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxEnvironment::Members),
    1,
    0,
    0,
    0,
    1);

const hkClass &hkxEnvironment::staticClass() {
    return hkxEnvironmentClass;
}

static void finishLoadedObjecthkxEnvironment(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxEnvironment(f);
}

static void cleanupLoadedObjecthkxEnvironment(void *p) {
    static_cast<hkxEnvironment *>(p)->~hkxEnvironment();
}

static const void *getVtablehkxEnvironment() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxEnvironment)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxEnvironment(f);
    return u.pointer;
}

const hkTypeInfo hkxEnvironmentTypeInfo(
    "hkxEnvironment",
    "!hkxEnvironment",
    finishLoadedObjecthkxEnvironment,
    cleanupLoadedObjecthkxEnvironment,
    getVtablehkxEnvironment(),
    sizeof(hkxEnvironment));
