#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/base/types/uuid/hkuuid.h"

extern const hkClass hkUuidClass;
extern const hkTypeInfo hkUuidTypeInfo;

const hkInternalClassMember hkUuid::Members[] = {
    {"data", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 4, 0, HK_OFFSET_OF(hkUuid, m_data), 0},
};

const hkClass hkUuidClass(
    "hkUuid",
    0,
    sizeof(hkUuid),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkUuid::Members),
    1,
    0,
    0,
    0,
    1);

const hkClass &hkUuid::staticClass() {
    return hkUuidClass;
}

static void finishLoadedObjecthkUuid(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkUuid(f);
}

static void cleanupLoadedObjecthkUuid(void *p) {
    static_cast<hkUuid *>(p)->~hkUuid();
}

const hkTypeInfo hkUuidTypeInfo(
    "hkUuid",
    "!hkUuid",
    finishLoadedObjecthkUuid,
    cleanupLoadedObjecthkUuid,
    0,
    sizeof(hkUuid));
