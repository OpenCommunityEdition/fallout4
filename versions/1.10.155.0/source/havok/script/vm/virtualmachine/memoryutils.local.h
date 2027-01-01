#pragma once
#include "havok/havokenums.h"

namespace hkbInternal { namespace hks { class MemoryManager; }}

namespace hkbInternal {

namespace hks {

struct getMemoryNoSweepAllocator {
    static void * allocate(hkbInternal::hks::MemoryManager &, unsigned __int64, hkbInternal::hks::AllocTypes);
};

struct getMemoryNoHeaderAllocator {
    static void * allocate(hkbInternal::hks::MemoryManager &, unsigned __int64, hkbInternal::hks::AllocTypes);
};

struct getMemoryAllocator {
    static void * allocate(hkbInternal::hks::MemoryManager &, unsigned __int64, hkbInternal::hks::AllocTypes);
};

}  // namespace hks

}  // namespace hkbInternal
