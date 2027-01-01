#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/generator/manualselector/hkbmanualselectorgenerator.h"

extern hkClass hkbManualSelectorGeneratorClass;

const hkClass &hkbManualSelectorGenerator::staticClass() {
    return hkbManualSelectorGeneratorClass;
}
