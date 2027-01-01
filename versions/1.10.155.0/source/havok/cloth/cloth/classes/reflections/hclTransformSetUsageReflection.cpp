#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/cloth/cloth/transformset/usage/hcltransformsetusage.h"

extern hkClass hclTransformSetUsageClass;
extern hkClass hclTransformSetUsageTransformTrackerClass;

const hkClass &hclTransformSetUsage::TransformTracker::staticClass() {
    return hclTransformSetUsageTransformTrackerClass;
}

const hkClass &hclTransformSetUsage::staticClass() {
    return hclTransformSetUsageClass;
}
