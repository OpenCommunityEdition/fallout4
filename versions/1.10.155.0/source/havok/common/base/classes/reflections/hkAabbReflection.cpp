#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"

extern const hkClass hkAabbClass;
extern const hkClass hkAabbUint32Class;
extern const hkTypeInfo hkAabbTypeInfo;
extern const hkTypeInfo hkAabbUint32TypeInfo;

static const hkInternalClassMember hkAabbClass_Members[] = {
    {"min", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkAabb, m_min), 0},
    {"max", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkAabb, m_max), 0},
};

const hkClass hkAabbClass(
    "hkAabb",
    0,
    sizeof(hkAabb),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkAabbClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkAabb::staticClass() {
    return hkAabbClass;
}

static void cleanupLoadedObjecthkAabb(void *p) {
    static_cast<hkAabb *>(p)->~hkAabb();
}

const hkTypeInfo hkAabbTypeInfo(
    "hkAabb",
    "!hkAabb",
    0,
    cleanupLoadedObjecthkAabb,
    0,
    sizeof(hkAabb));

static const hkInternalClassMember hkAabbUint32Class_Members[] = {
    {"min", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 3, hkClassMember::ALIGN_16, HK_OFFSET_OF(hkAabbUint32, m_min), 0},
    {"expansionMin", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 3, 0, HK_OFFSET_OF(hkAabbUint32, m_expansionMin), 0},
    {"expansionShift", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkAabbUint32, m_expansionShift), 0},
    {"max", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 3, 0, HK_OFFSET_OF(hkAabbUint32, m_max), 0},
    {"expansionMax", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 3, 0, HK_OFFSET_OF(hkAabbUint32, m_expansionMax), 0},
    {"shapeKeyByte", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkAabbUint32, m_shapeKeyByte), 0},
};

const hkClass hkAabbUint32Class(
    "hkAabbUint32",
    0,
    sizeof(hkAabbUint32),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkAabbUint32Class_Members),
    6,
    0,
    0,
    0,
    0);

const hkClass &hkAabbUint32::staticClass() {
    return hkAabbUint32Class;
}

static void cleanupLoadedObjecthkAabbUint32(void *p) {
    static_cast<hkAabbUint32 *>(p)->~hkAabbUint32();
}

const hkTypeInfo hkAabbUint32TypeInfo(
    "hkAabbUint32",
    "!hkAabbUint32",
    0,
    cleanupLoadedObjecthkAabbUint32,
    0,
    sizeof(hkAabbUint32));
