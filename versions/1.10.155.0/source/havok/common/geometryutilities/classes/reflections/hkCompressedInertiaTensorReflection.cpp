#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/geometryutilities/inertia/hkcompressedinertiatensor.h"

extern const hkClass hkCompressedMassPropertiesClass;
extern const hkTypeInfo hkCompressedMassPropertiesTypeInfo;

static const hkInternalClassMember hkCompressedMassPropertiesClass_Members[] = {
    {"centerOfMass", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 4, 0, HK_OFFSET_OF(hkCompressedMassProperties, m_centerOfMass), 0},
    {"inertia", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 4, 0, HK_OFFSET_OF(hkCompressedMassProperties, m_inertia), 0},
    {"majorAxisSpace", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 4, 0, HK_OFFSET_OF(hkCompressedMassProperties, m_majorAxisSpace), 0},
    {"mass", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkCompressedMassProperties, m_mass), 0},
    {"volume", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkCompressedMassProperties, m_volume), 0},
};

const hkClass hkCompressedMassPropertiesClass(
    "hkCompressedMassProperties",
    0,
    sizeof(hkCompressedMassProperties),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkCompressedMassPropertiesClass_Members),
    5,
    0,
    0,
    0,
    0);

const hkClass &hkCompressedMassProperties::staticClass() {
    return hkCompressedMassPropertiesClass;
}

static void cleanupLoadedObjecthkCompressedMassProperties(void *p) {
    static_cast<hkCompressedMassProperties *>(p)->~hkCompressedMassProperties();
}

const hkTypeInfo hkCompressedMassPropertiesTypeInfo(
    "hkCompressedMassProperties",
    "!hkCompressedMassProperties",
    0,
    cleanupLoadedObjecthkCompressedMassProperties,
    0,
    sizeof(hkCompressedMassProperties));
