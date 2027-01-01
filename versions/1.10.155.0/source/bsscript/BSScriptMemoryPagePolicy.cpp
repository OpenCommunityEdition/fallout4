#include "bsscript/bsscriptmemorypagepolicy.h"

namespace BSScript {

IMemoryPagePolicy::~IMemoryPagePolicy() {}

SimpleAllocMemoryPagePolicy::~SimpleAllocMemoryPagePolicy() {}

unsigned int SimpleAllocMemoryPagePolicy::MaximumPageSize() const {
    return uiMaxPageSizeC;
}

unsigned int SimpleAllocMemoryPagePolicy::MaximumStackDepth() const {
    return MaxStackDepthC;
}

}  // namespace BSScript
