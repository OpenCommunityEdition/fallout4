#include "havok/cloth/setup/operator/movefixedparticles/hclmovefixedparticlessetupobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclMoveFixedParticlesSetupObjectClass;
extern const hkClass hclSimClothSetupObjectClass;
extern const hkClass hclBufferSetupObjectClass;
extern const hkClass hclOperatorSetupObjectClass;
extern const hkTypeInfo hclMoveFixedParticlesSetupObjectTypeInfo;

static const hkInternalClassMember hclMoveFixedParticlesSetupObjectClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMoveFixedParticlesSetupObject, m_name), 0},
    {"simClothSetupObject", &hclSimClothSetupObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclMoveFixedParticlesSetupObject, m_simClothSetupObject), 0},
    {"displayBufferSetup", &hclBufferSetupObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclMoveFixedParticlesSetupObject, m_displayBufferSetup), 0},
};

const hkClass hclMoveFixedParticlesSetupObjectClass(
    "hclMoveFixedParticlesSetupObject",
    &hclOperatorSetupObjectClass,
    sizeof(hclMoveFixedParticlesSetupObject),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclMoveFixedParticlesSetupObjectClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hclMoveFixedParticlesSetupObject::staticClass() {
    return hclMoveFixedParticlesSetupObjectClass;
}

static void finishLoadedObjecthclMoveFixedParticlesSetupObject(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclMoveFixedParticlesSetupObject(f);
}

static void cleanupLoadedObjecthclMoveFixedParticlesSetupObject(void *p) {
    static_cast<hclMoveFixedParticlesSetupObject *>(p)->~hclMoveFixedParticlesSetupObject();
}

static const void *getVtablehclMoveFixedParticlesSetupObject() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclMoveFixedParticlesSetupObject)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclMoveFixedParticlesSetupObject(f);
    return u.pointer;
}

const hkTypeInfo hclMoveFixedParticlesSetupObjectTypeInfo(
    "hclMoveFixedParticlesSetupObject",
    "!hclMoveFixedParticlesSetupObject",
    finishLoadedObjecthclMoveFixedParticlesSetupObject,
    cleanupLoadedObjecthclMoveFixedParticlesSetupObject,
    getVtablehclMoveFixedParticlesSetupObject(),
    sizeof(hclMoveFixedParticlesSetupObject));
