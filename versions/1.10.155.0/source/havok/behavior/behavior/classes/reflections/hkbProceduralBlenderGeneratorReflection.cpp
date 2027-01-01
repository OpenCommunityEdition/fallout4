#include "havok/behavior/behavior/generator/parametricmotion/hkbproceduralblendergenerator.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbProceduralBlenderGeneratorClass;

const hkClass &hkbProceduralBlenderGenerator::staticClass() {
    return hkbProceduralBlenderGeneratorClass;
}
