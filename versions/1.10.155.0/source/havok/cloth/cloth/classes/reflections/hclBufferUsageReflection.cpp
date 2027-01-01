#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/cloth/cloth/buffer/usage/hclbufferusage.h"

extern hkClass hclBufferUsageClass;

const hkClass &hclBufferUsage::staticClass() {
    return hclBufferUsageClass;
}
