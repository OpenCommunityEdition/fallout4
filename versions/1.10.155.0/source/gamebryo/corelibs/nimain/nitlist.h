#pragma once
#include "gamebryo/corelibs/nimain/nitpointerlistbase.h"

template <class T> class DFALL;
template <class T> class NiTListItem;

template <class T>
class NiTList : public NiTPointerListBase<DFALL<NiTListItem<T> >, T> {
};
