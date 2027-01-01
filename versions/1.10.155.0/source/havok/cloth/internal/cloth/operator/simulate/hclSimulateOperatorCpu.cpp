#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/operator/simulate/hclsimulateoperator.h"
#include "havok/source/cloth/cloth/world/hclworld.h"

namespace {

int hexCharToInt(char c) {
    return static_cast<unsigned char>(c - 48) <= 9 ? c - 48 : static_cast<unsigned char>(c - 65) <= 5 ? c - 55 :
        static_cast<unsigned char>(c - 97) <= 5 ? c - 87 : -1;
}

}  // namespace

unsigned int hclSimulateOperator::spuElfsSupported() const {
    return 1;
}

unsigned int hclSimulateOperator::_getStepTempMemorySize(const hclWorld *apHclWorld, const hclClothInstance *apHclClothInstance) const {
    return 0;
}

unsigned int hclSimulateOperator::_prepareStepTempMemory(const hclWorld *apHclWorld, const hclClothInstance *apHclClothInstance,
                                                         void *apBuffer) const {
    return 0;
}
