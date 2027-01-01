#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/custom/generator/gamebryosequence/bgsgamebryosequencegenerator.h"

extern hkClass BGSGamebryoSequenceGeneratorClass;

const hkClass &BGSGamebryoSequenceGenerator::staticClass() {
    return BGSGamebryoSequenceGeneratorClass;
}
