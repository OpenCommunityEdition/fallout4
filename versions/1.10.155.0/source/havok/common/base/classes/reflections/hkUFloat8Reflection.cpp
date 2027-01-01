#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/base/types/hkufloat8.h"

extern const hkClass hkUFloat8Class;
extern const hkTypeInfo hkUFloat8TypeInfo;

static const hkInternalClassMember hkUFloat8Class_Members[] = {
    {"value", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkUFloat8, m_value), 0},
};

const hkClass hkUFloat8Class(
    "hkUFloat8",
    0,
    sizeof(hkUFloat8),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkUFloat8Class_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkUFloat8::staticClass() {
    return hkUFloat8Class;
}

static void cleanupLoadedObjecthkUFloat8(void *p) {
    static_cast<hkUFloat8 *>(p)->~hkUFloat8();
}

const hkTypeInfo hkUFloat8TypeInfo(
    "hkUFloat8",
    "!hkUFloat8",
    0,
    cleanupLoadedObjecthkUFloat8,
    0,
    sizeof(hkUFloat8));
