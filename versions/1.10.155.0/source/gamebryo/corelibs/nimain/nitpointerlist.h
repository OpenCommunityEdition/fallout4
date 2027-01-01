#pragma once
#include "gamebryo/corelibs/nimain/nitpointerlistbase.h"

template <class T> class NiTPointerAllocator;

template <class T>
class NiTPointerList : public NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, T> {
};
