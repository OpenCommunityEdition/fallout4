#pragma once
#include "havok/source/common/base/container/bitfield/hkbitfield.h"

struct hkContainerHeapAllocator;
template <class T, int U, class V> class hkInplaceArray;
template <int T> struct hkBitFieldInplaceStorage;

template <int T>
struct hkBitFieldInplaceStorage : public hkBitFieldStorage<hkInplaceArray<DEPENDENT, T, hkContainerHeapAllocator> > {
    // TODO hkBitFieldInplaceStorage: DEPENDENT hkBitFieldInplaceStorage(DEPENDENT, DEPENDENT)
};

template <int T>
class hkInplaceBitField : public hkBitFieldBase<hkBitFieldInplaceStorage<DEPENDENT> > {
    // TODO hkInplaceBitField: DEPENDENT hkInplaceBitField()
};
