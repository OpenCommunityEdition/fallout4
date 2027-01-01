#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/base/types/geometry/aabb/hkaabbhalf.h"

extern const hkClass hkAabbHalfClass;
extern const hkTypeInfo hkAabbHalfTypeInfo;

static const hkInternalClassMember hkAabbHalfClass_Members[] = {
    {"data", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 8, 0, HK_OFFSET_OF(hkAabbHalf, m_data), 0},
};

const hkClass hkAabbHalfClass(
    "hkAabbHalf",
    0,
    sizeof(hkAabbHalf),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkAabbHalfClass_Members),
    1,
    0,
    0,
    0,
    1);

const hkClass &hkAabbHalf::staticClass() {
    return hkAabbHalfClass;
}

static void cleanupLoadedObjecthkAabbHalf(void *p) {
    static_cast<hkAabbHalf *>(p)->~hkAabbHalf();
}

const hkTypeInfo hkAabbHalfTypeInfo(
    "hkAabbHalf",
    "!hkAabbHalf",
    0,
    cleanupLoadedObjecthkAabbHalf,
    0,
    sizeof(hkAabbHalf));
