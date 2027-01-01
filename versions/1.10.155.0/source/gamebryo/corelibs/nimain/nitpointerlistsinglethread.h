#pragma once
#include "gamebryo/corelibs/nimain/nitpointerlistbase.h"

template <class T> class NiTPointerAllocator;

template <class T>
class NiTPointerListSingleThread : public NiTPointerListBase<NiTPointerAllocator<DEPENDENT>, T> {
};
