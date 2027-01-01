#pragma once
#include "gamebryo/corelibs/nimain/nitpointerallocator.h"
#include "gamebryo/corelibs/nimain/nitmapbase.h"

template <class TKEY, class TVAL>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<size_t>, TKEY, TVAL> {
public:
    NiTPointerMap(unsigned int uiHashSize = 37);
    virtual ~NiTPointerMap();

    virtual NiTMapItem<TKEY, TVAL> *NewItem();
    virtual void DeleteItem(NiTMapItem<TKEY, TVAL> *pkItem);
};

#include "gamebryo/corelibs/nimain/nitpointermap.inl"
