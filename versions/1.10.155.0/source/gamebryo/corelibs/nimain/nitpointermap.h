#pragma once
#include "gamebryo/corelibs/nimain/nitmapbase.h"

template <class T, class U> class NiTMapItem;
template <class T> class NiTPointerAllocator;

template <class T, class U>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, T, U> {
public:
    NiTPointerMap(unsigned int uiHashSize);
    virtual ~NiTPointerMap();
    virtual NiTMapItem<T, U> * NewItem();
    virtual void DeleteItem(NiTMapItem<T, U> * pkItem);
};
