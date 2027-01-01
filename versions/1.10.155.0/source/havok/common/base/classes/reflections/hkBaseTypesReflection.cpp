#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/base/types/hkbasetypes.h"

extern const hkClass hkFloat16Class;
extern const hkTypeInfo hkFloat16TypeInfo;

const hkInternalClassMember hkFloat16::Members[] = {
    {"value", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkFloat16, m_value), 0},
};

const hkClass hkFloat16Class(
    "hkFloat16",
    0,
    sizeof(hkFloat16),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkFloat16::Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkFloat16::staticClass() {
    return hkFloat16Class;
}

static void cleanupLoadedObjecthkFloat16(void *p) {
    static_cast<hkFloat16 *>(p)->~hkFloat16();
}

const hkTypeInfo hkFloat16TypeInfo(
    "hkFloat16",
    "!hkFloat16",
    0,
    cleanupLoadedObjecthkFloat16,
    0,
    sizeof(hkFloat16));
