#include "havok/cloth/cloth/operator/vertexgather/hclgatherallverticesoperator.h"
#include "havok/cloth/cloth/transformset/usage/hcltransformsetusagetracker.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"

hkBool hclGatherAllVerticesOperator::spuSupported(const hclClothInstance *apHclClothInstance) const {
    return hkBool(true);
}

void hclGatherAllVerticesOperator::getTransformSetUsage(hclTransformSetUsageTracker &arHclTransformSetUsageTracker) const {}

unsigned int hclGatherAllVerticesOperator::spuElfsSupported() const {
    return 1;
}
