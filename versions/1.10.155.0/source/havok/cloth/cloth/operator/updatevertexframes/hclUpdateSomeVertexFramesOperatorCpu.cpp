#include "havok/cloth/cloth/operator/updatevertexframes/hclupdatesomevertexframesoperator.h"
#include "havok/cloth/cloth/transformset/usage/hcltransformsetusagetracker.h"

void hclUpdateSomeVertexFramesOperator::getTransformSetUsage(hclTransformSetUsageTracker &arHclTransformSetUsageTracker) const {}

unsigned int hclUpdateSomeVertexFramesOperator::spuElfsSupported() const {
    return 1;
}
