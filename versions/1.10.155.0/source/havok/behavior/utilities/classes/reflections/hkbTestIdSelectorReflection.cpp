#include "havok/behavior/utilities/utils/hkbtestidselector.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbTestIdSelectorClass;

const hkClass &hkbTestIdSelector::staticClass() {
    return hkbTestIdSelectorClass;
}
