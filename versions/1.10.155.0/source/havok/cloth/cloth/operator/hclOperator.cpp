#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/cloth/cloth/operator/hcloperatorexecutiondata.h"
#include "havok/source/cloth/cloth/world/hclworld.h"

unsigned int hclOperator::spuElfsSupported() const {
    return 0;
}

void hclOperator::notifyPreExecution(const hclOperatorExecutionData &arHclOperatorExecutionData) const {}

unsigned int hclOperator::_getStepTempMemorySize(const hclWorld *apHclWorld, const hclClothInstance *apHclClothInstance) const {
    return 0;
}

unsigned int hclOperator::_prepareStepTempMemory(const hclWorld *apHclWorld, const hclClothInstance *apHclClothInstance,
                                                 void *apBuffer) const {
    return 0;
}

unsigned int hclOperator::_getOperatorTempMemorySize(const hclClothInstance *apHclClothInstance) const {
    return 0;
}

unsigned int hclOperator::_prepareOperatorTempMemory(const hclClothInstance *apHclClothInstance, void *apBuffer) const {
    return 0;
}
