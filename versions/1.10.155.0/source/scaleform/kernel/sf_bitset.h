#pragma once
#include <string.h>
#include "scaleform/kernel/sf_types.h"
#include "scaleform/kernel/sf_allocator.h"

namespace Scaleform {

// A set of bits whose number is given at construction.
template <class Allocator>
class FixedBitSetBase {
public:
    FixedBitSetBase(const void *pheapAddr, unsigned bitsCount) : BitsCount(bitsCount) {
        unsigned numBytes = (bitsCount + 7) / 8;
        pData = (UByte *)Allocator::Alloc(pheapAddr, numBytes, __FILE__, __LINE__);
        memset(pData, 0, numBytes);
    }

    FixedBitSetBase(const FixedBitSetBase &o) : BitsCount(o.BitsCount) {
        unsigned numBytes = (BitsCount + 7) / 8;
        pData = (UByte *)Allocator::Alloc(Memory::GetHeapByAddress(o.pData), numBytes, __FILE__, __LINE__);
        memcpy(pData, o.pData, numBytes);
    }

    ~FixedBitSetBase() { Allocator::Free(pData); }

    FixedBitSetBase &operator=(const FixedBitSetBase &o) {
        if (this != &o) {
            Allocator::Free(pData);
            BitsCount = o.BitsCount;
            unsigned numBytes = (BitsCount + 7) / 8;
            pData = (UByte *)Allocator::Alloc(Memory::GetHeapByAddress(o.pData), numBytes, __FILE__, __LINE__);
            memcpy(pData, o.pData, numBytes);
        }
        return *this;
    }

    void Set(unsigned bitIndex) { pData[bitIndex >> 3] |= (1 << (bitIndex & 7)); }

    void Set(unsigned bitIndex, bool state) {
        if (state)
            Set(bitIndex);
        else
            Clear(bitIndex);
    }

    void Clear(unsigned bitIndex) { pData[bitIndex >> 3] &= ~(1 << (bitIndex & 7)); }

    bool IsSet(unsigned bitIndex) const { return (pData[bitIndex >> 3] & (1 << (bitIndex & 7))) != 0; }
    bool operator[](unsigned bitIndex) const { return IsSet(bitIndex); }

protected:
    UByte *pData;
    unsigned BitsCount;
};

template <int SID = 2>
class FixedBitSetLH : public FixedBitSetBase<AllocatorLH<UByte, SID> > {
    typedef FixedBitSetBase<AllocatorLH<UByte, SID> > BaseType;

    void *getThis() { return this; }

public:
    FixedBitSetLH(unsigned bitsCount) : BaseType(getThis(), bitsCount) { }
};

template <int SID = 2>
class FixedBitSetDH : public FixedBitSetBase<AllocatorDH<UByte, SID> > {
    typedef FixedBitSetBase<AllocatorDH<UByte, SID> > BaseType;

public:
    FixedBitSetDH(MemoryHeap *pheap, unsigned bitsCount) : BaseType(pheap, bitsCount) { }
};

}  // namespace Scaleform
