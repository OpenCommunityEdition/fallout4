#pragma once
#include "gamebryo/corelibs/nimain/nitdefaultallocator.h"
#include "gamebryo/corelibs/nimain/nitmapbase.h"

template <class TKEY, class TVAL>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<TKEY, TVAL> >, TKEY, TVAL> {
public:
    NiTMap(unsigned int uiHashSize = 37);
    virtual ~NiTMap();

    virtual NiTMapItem<TKEY, TVAL> *NewItem();
    virtual void DeleteItem(NiTMapItem<TKEY, TVAL> *pkItem);
};

#include "gamebryo/corelibs/nimain/nitmap.inl"
