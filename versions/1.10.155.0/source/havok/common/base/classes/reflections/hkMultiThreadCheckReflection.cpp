#include "havok/common/base/debugutil/multithreadcheck/hkmultithreadcheck.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkMultiThreadCheckClass;
extern const hkTypeInfo hkMultiThreadCheckTypeInfo;

static const hkInternalClassEnumItem hkMultiThreadCheckAccessTypeEnumItems[] = {
    {0, "HK_ACCESS_IGNORE"},
    {1, "HK_ACCESS_RO"},
    {2, "HK_ACCESS_RW"},
};

static const hkInternalClassEnumItem hkMultiThreadCheckReadModeEnumItems[] = {
    {0, "THIS_OBJECT_ONLY"},
    {1, "RECURSIVE"},
};

static const hkInternalClassEnum hkMultiThreadCheckEnums[] = {
    {"AccessType", hkMultiThreadCheckAccessTypeEnumItems, 3, 0, 0},
    {"ReadMode", hkMultiThreadCheckReadModeEnumItems, 2, 0, 0},
};

const hkClassEnum *hkMultiThreadCheckAccessTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkMultiThreadCheckEnums[0]);
const hkClassEnum *hkMultiThreadCheckReadModeEnum = reinterpret_cast<const hkClassEnum *>(&hkMultiThreadCheckEnums[1]);

const hkInternalClassMember hkMultiThreadCheck::Members[] = {
    {"threadId", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkMultiThreadCheck, m_threadId), 0},
    {"stackTraceId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkMultiThreadCheck, m_stackTraceId), 0},
    {"markCount", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkMultiThreadCheck, m_markCount), 0},
    {"markBitStack", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkMultiThreadCheck, m_markBitStack), 0},
};

const hkClass hkMultiThreadCheckClass(
    "hkMultiThreadCheck",
    0,
    sizeof(hkMultiThreadCheck),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkMultiThreadCheckEnums),
    2,
    reinterpret_cast<const hkClassMember *>(hkMultiThreadCheck::Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hkMultiThreadCheck::staticClass() {
    return hkMultiThreadCheckClass;
}

static void cleanupLoadedObjecthkMultiThreadCheck(void *p) {
    static_cast<hkMultiThreadCheck *>(p)->~hkMultiThreadCheck();
}

const hkTypeInfo hkMultiThreadCheckTypeInfo(
    "hkMultiThreadCheck",
    "!hkMultiThreadCheck",
    0,
    cleanupLoadedObjecthkMultiThreadCheck,
    0,
    sizeof(hkMultiThreadCheck));
