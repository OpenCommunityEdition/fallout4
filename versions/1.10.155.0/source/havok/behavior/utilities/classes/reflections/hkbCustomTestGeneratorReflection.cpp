#include "havok/behavior/utilities/generator/customtest/hkbcustomtestgenerator.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbCustomTestGeneratorHiddenTypesClass;
extern hkClass hkbCustomTestGeneratorSimpleTypesClass;
extern hkClass hkbCustomTestGeneratorComplexTypesClass;
extern hkClass hkbCustomTestGeneratorNestedTypesBaseClass;
extern hkClass hkbCustomTestGeneratorNestedTypesClass;
extern hkClass hkbCustomTestGeneratorBoneTypesClass;
extern hkClass hkbCustomTestGeneratorAnnotatedTypesClass;
extern hkClass hkbCustomTestGeneratorClass;

const hkClass &hkbCustomTestGenerator::staticClass() {
    return hkbCustomTestGeneratorClass;
}

const hkClass &hkbCustomTestGeneratorAnnotatedTypes::staticClass() {
    return hkbCustomTestGeneratorAnnotatedTypesClass;
}

const hkClass &hkbCustomTestGeneratorBoneTypes::staticClass() {
    return hkbCustomTestGeneratorBoneTypesClass;
}

const hkClass &hkbCustomTestGeneratorComplexTypes::staticClass() {
    return hkbCustomTestGeneratorComplexTypesClass;
}

const hkClass &hkbCustomTestGeneratorHiddenTypes::staticClass() {
    return hkbCustomTestGeneratorHiddenTypesClass;
}

const hkClass &hkbCustomTestGeneratorNestedTypes::staticClass() {
    return hkbCustomTestGeneratorNestedTypesClass;
}

const hkClass &hkbCustomTestGeneratorNestedTypesBase::staticClass() {
    return hkbCustomTestGeneratorNestedTypesBaseClass;
}

const hkClass &hkbCustomTestGeneratorSimpleTypes::staticClass() {
    return hkbCustomTestGeneratorSimpleTypesClass;
}
