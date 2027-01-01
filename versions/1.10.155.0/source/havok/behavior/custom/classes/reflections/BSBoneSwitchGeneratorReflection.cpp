#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/custom/generator/bsboneswitch/bsboneswitchgenerator.h"

extern hkClass BSBoneSwitchGeneratorClass;

const hkClass &BSBoneSwitchGenerator::staticClass() {
    return BSBoneSwitchGeneratorClass;
}
