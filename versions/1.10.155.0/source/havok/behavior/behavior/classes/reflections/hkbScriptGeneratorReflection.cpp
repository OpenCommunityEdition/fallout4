#include "havok/behavior/behavior/generator/script/hkbscriptgenerator.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbScriptGeneratorClass;

const hkClass &hkbScriptGenerator::staticClass() {
    return hkbScriptGeneratorClass;
}
