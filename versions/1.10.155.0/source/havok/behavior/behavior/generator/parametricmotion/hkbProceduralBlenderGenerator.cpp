#include "havok/behavior/behavior/generator/blender/hkbblendergenerator.h"
#include "havok/behavior/behavior/generator/parametricmotion/hkbproceduralblendergenerator.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbProceduralBlenderGenerator::hkbProceduralBlenderGenerator(hkbNodeType aeHkbNodeType) : hkbGenerator(aeHkbNodeType) {}

void hkbProceduralBlenderGenerator::activate(const hkbContext &arHkbContext) {
    precompute(arHkbContext);
    updateWeights(arHkbContext);
}

int hkbProceduralBlenderGenerator::getMaxNumChildren(int aiValue) {
    if ((static_cast<unsigned char>(aiValue) & 1) != 0)
        return 1;
    return getNumGenerators();
}

bool hkbProceduralBlenderGenerator::isValid(const hkbCharacter *apHkbCharacter, hkStringPtr &arStringPtr) const {
    return true;
}

bool hkbProceduralBlenderGenerator::canRecycleOutput() const {
    return true;
}

void hkbProceduralBlenderGenerator::preUpdate(const hkbContext &arHkbContext, float afValue) {
    updateWeights(arHkbContext);
}

void hkbProceduralBlenderGenerator::cleanup() {
    destroyBlender();
}

hkbBlenderGenerator *hkbProceduralBlenderGenerator::getBlender() const {
    return m_blender;
}
