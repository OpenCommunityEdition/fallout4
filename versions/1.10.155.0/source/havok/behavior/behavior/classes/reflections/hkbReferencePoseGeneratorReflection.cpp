#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/generator/referencepose/hkbreferenceposegenerator.h"

extern hkClass hkbReferencePoseGeneratorClass;

const hkClass &hkbReferencePoseGenerator::staticClass() {
    return hkbReferencePoseGeneratorClass;
}
