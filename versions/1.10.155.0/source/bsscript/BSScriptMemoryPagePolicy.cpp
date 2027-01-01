#include "bsscript/bsscriptmemorypagepolicy.h"

namespace BSScript {

IMemoryPagePolicy::~IMemoryPagePolicy() {}

unsigned int SimpleAllocMemoryPagePolicy::MaximumPageSize() const {
    return uiMaxPageSizeC;
}

unsigned int SimpleAllocMemoryPagePolicy::MaximumStackDepth() const {
    return MaxStackDepthC;
}

}  // namespace BSScript
