#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/event/hkbeventinfo.h"

extern const hkClass hkbEventInfoClass;
extern const hkClassEnum *hkbEventInfoFlagsEnum;
extern const hkTypeInfo hkbEventInfoTypeInfo;

static const hkInternalClassEnumItem hkbEventInfoFlagsEnumItems[] = {
    {1, "FLAG_SILENT"},
    {2, "FLAG_SYNC_POINT"},
};

static const hkInternalClassEnum hkbEventInfoEnums[] = {
    {"Flags", hkbEventInfoFlagsEnumItems, 2, 0, 0},
};

const hkClassEnum *hkbEventInfoFlagsEnum = reinterpret_cast<const hkClassEnum *>(&hkbEventInfoEnums[0]);

static const hkInternalClassMember hkbEventInfoClass_Members[] = {
    {"flags", 0, hkbEventInfoFlagsEnum, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hkbEventInfo, m_flags), 0},
};

const hkClass hkbEventInfoClass(
    "hkbEventInfo",
    0,
    sizeof(hkbEventInfo),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbEventInfoEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkbEventInfoClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbEventInfo::staticClass() {
    return hkbEventInfoClass;
}

static void cleanupLoadedObjecthkbEventInfo(void *p) {
    static_cast<hkbEventInfo *>(p)->~hkbEventInfo();
}

const hkTypeInfo hkbEventInfoTypeInfo(
    "hkbEventInfo",
    "!hkbEventInfo",
    0,
    cleanupLoadedObjecthkbEventInfo,
    0,
    sizeof(hkbEventInfo));
