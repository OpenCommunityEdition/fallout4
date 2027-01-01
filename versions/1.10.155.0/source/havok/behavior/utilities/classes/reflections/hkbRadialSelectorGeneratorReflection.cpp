#include "havok/behavior/utilities/generator/radialselector/hkbradialselectorgenerator.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbRadialSelectorGeneratorClass;
extern hkClass hkbRadialSelectorGeneratorGeneratorInfoClass;
extern hkClass hkbRadialSelectorGeneratorGeneratorPairClass;

const hkClass &hkbRadialSelectorGenerator::GeneratorInfo::staticClass() {
    return hkbRadialSelectorGeneratorGeneratorInfoClass;
}

const hkClass &hkbRadialSelectorGenerator::GeneratorPair::staticClass() {
    return hkbRadialSelectorGeneratorGeneratorPairClass;
}

const hkClass &hkbRadialSelectorGenerator::staticClass() {
    return hkbRadialSelectorGeneratorClass;
}
