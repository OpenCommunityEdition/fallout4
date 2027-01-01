#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/base/types/geometry/aabb16/hkaabb16.h"

extern const hkClass hkAabb16Class;
extern const hkTypeInfo hkAabb16TypeInfo;

static const hkInternalClassMember hkAabb16Class_Members[] = {
    {"min", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 3, hkClassMember::ALIGN_16, HK_OFFSET_OF(hkAabb16, m_min), 0},
    {"key", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkAabb16, m_key), 0},
    {"max", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 3, 0, HK_OFFSET_OF(hkAabb16, m_max), 0},
    {"key1", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkAabb16, m_key1), 0},
};

const hkClass hkAabb16Class(
    "hkAabb16",
    0,
    sizeof(hkAabb16),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkAabb16Class_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hkAabb16::staticClass() {
    return hkAabb16Class;
}

static void cleanupLoadedObjecthkAabb16(void *p) {
    static_cast<hkAabb16 *>(p)->~hkAabb16();
}

const hkTypeInfo hkAabb16TypeInfo(
    "hkAabb16",
    "!hkAabb16",
    0,
    cleanupLoadedObjecthkAabb16,
    0,
    sizeof(hkAabb16));
