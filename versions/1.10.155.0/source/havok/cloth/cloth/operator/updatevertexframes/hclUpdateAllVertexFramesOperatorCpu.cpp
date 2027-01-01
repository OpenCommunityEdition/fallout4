#include "havok/cloth/cloth/operator/updatevertexframes/hclupdateallvertexframesoperator.h"
#include "havok/cloth/cloth/transformset/usage/hcltransformsetusagetracker.h"

void hclUpdateAllVertexFramesOperator::getTransformSetUsage(hclTransformSetUsageTracker &arHclTransformSetUsageTracker) const {}

unsigned int hclUpdateAllVertexFramesOperator::spuElfsSupported() const {
    return 1;
}
