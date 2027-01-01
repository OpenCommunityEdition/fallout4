#include "havok/behavior/behavior/generator/docking/hkbdockinggenerator.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbDockingGeneratorClass;

const hkClass &hkbDockingGenerator::staticClass() {
    return hkbDockingGeneratorClass;
}
