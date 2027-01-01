#pragma once
#include "gamebryo/corelibs/nimain/nitpointerallocatorsinglethread.h"
#include "gamebryo/corelibs/nimain/nitpointerlistbase.h"

// For lists that only one thread uses.
template <class T>
class NiTPointerListSingleThread : public NiTPointerListBase<NiTPointerAllocatorSingleThread<size_t>, T> {
};
