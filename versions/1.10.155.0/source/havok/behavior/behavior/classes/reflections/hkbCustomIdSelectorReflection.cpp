#include "havok/behavior/behavior/utils/hkbcustomidselector.h"
#include "havok/common/base/reflection/hkclass.h"

extern const hkClass hkbCustomIdSelectorClass;
extern const hkClass hkReferencedObjectClass;

const hkClass hkbCustomIdSelectorClass(
    "hkbCustomIdSelector",
    &hkReferencedObjectClass,
    sizeof(hkbCustomIdSelector),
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

const hkClass &hkbCustomIdSelector::staticClass() {
    return hkbCustomIdSelectorClass;
}
