#include "havok/behavior/behavior/utils/hkbcustomidselector.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbCustomIdSelectorClass;

const hkClass &hkbCustomIdSelector::staticClass() {
    return hkbCustomIdSelectorClass;
}
