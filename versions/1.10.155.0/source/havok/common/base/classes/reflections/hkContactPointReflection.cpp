#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/base/types/physics/contactpoint/hkcontactpoint.h"

extern const hkClass hkContactPointClass;
extern const hkTypeInfo hkContactPointTypeInfo;

const hkInternalClassMember hkContactPoint::Members[] = {
    {"position", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkContactPoint, m_position), 0},
    {"separatingNormal", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkContactPoint, m_separatingNormal), 0},
};

const hkClass hkContactPointClass(
    "hkContactPoint",
    0,
    sizeof(hkContactPoint),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkContactPoint::Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkContactPoint::staticClass() {
    return hkContactPointClass;
}

static void cleanupLoadedObjecthkContactPoint(void *p) {
    static_cast<hkContactPoint *>(p)->~hkContactPoint();
}

const hkTypeInfo hkContactPointTypeInfo(
    "hkContactPoint",
    "!hkContactPoint",
    0,
    cleanupLoadedObjecthkContactPoint,
    0,
    sizeof(hkContactPoint));
