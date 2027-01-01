#pragma once
#include "gamebryo/corelibs/nimain/nitmapbase.h"

template <class T, class U> class NiTMapItem;
template <class T> class DFALL;

template <class T, class U>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<T, U> >, T, U> {
public:
    NiTMap(unsigned int uiHashSize);
    virtual ~NiTMap();
    virtual NiTMapItem<T, U> * NewItem();
    virtual void DeleteItem(NiTMapItem<T, U> * pkItem);
};
