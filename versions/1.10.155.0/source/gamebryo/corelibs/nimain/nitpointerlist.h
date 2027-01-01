#pragma once
#include "gamebryo/corelibs/nimain/nitpointerallocator.h"
#include "gamebryo/corelibs/nimain/nitpointerlistbase.h"

template <class T>
class NiTPointerList : public NiTPointerListBase<NiTPointerAllocator<size_t>, T> {
};
