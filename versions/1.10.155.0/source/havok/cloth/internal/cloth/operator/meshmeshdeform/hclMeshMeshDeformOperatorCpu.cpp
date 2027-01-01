#include "havok/cloth/cloth/operator/meshmeshdeform/hclmeshmeshdeformoperator.h"
#include "havok/cloth/cloth/transformset/usage/hcltransformsetusagetracker.h"
#include "havok/cloth/internal/cloth/operator/bonespacemeshmeshdeform/hclbonespacemeshmeshdeformoperatorcpu.local.h"
#include "havok/common/base/math/vector/hkvector4f.h"

unsigned int hclMeshMeshDeformOperator::spuElfsSupported() const {
    return 1;
}

void MethodAPPLY::apply(hkVector4f &arVector4f) {}

void hclMeshMeshDeformOperator::getTransformSetUsage(hclTransformSetUsageTracker &arHclTransformSetUsageTracker) const {}
