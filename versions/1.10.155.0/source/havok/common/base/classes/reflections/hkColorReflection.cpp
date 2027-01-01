#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/base/types/color/hkcolor.h"

extern const hkClass hkColorClass;
extern const hkTypeInfo hkColorTypeInfo;

const hkClass hkColorClass(
    "hkColor",
    0,
    sizeof(hkColor),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkColor::staticClass() {
    return hkColorClass;
}

static void cleanupLoadedObjecthkColor(void *p) {
    static_cast<hkColor *>(p)->~hkColor();
}

const hkTypeInfo hkColorTypeInfo(
    "hkColor",
    "!hkColor",
    0,
    cleanupLoadedObjecthkColor,
    0,
    sizeof(hkColor));
