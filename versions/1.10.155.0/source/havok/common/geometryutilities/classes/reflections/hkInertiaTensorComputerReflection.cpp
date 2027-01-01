#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/geometryutilities/inertia/hkinertiatensorcomputer.h"

extern const hkClass hkMassPropertiesClass;
extern const hkTypeInfo hkMassPropertiesTypeInfo;

static const hkInternalClassMember hkMassPropertiesClass_Members[] = {
    {"volume", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMassProperties, m_volume), 0},
    {"mass", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMassProperties, m_mass), 0},
    {"centerOfMass", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMassProperties, m_centerOfMass), 0},
    {"inertiaTensor", 0, 0, hkClassMember::TYPE_MATRIX3, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMassProperties, m_inertiaTensor), 0},
};

const hkClass hkMassPropertiesClass(
    "hkMassProperties",
    0,
    sizeof(hkMassProperties),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkMassPropertiesClass_Members),
    4,
    0,
    0,
    0,
    1);

const hkClass &hkMassProperties::staticClass() {
    return hkMassPropertiesClass;
}

static void finishLoadedObjecthkMassProperties(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkMassProperties(f);
}

static void cleanupLoadedObjecthkMassProperties(void *p) {
    static_cast<hkMassProperties *>(p)->~hkMassProperties();
}

const hkTypeInfo hkMassPropertiesTypeInfo(
    "hkMassProperties",
    "!hkMassProperties",
    finishLoadedObjecthkMassProperties,
    cleanupLoadedObjecthkMassProperties,
    0,
    sizeof(hkMassProperties));
