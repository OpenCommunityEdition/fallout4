#pragma once
#include "bscore/bstsmallarray.h"

template <int iInternalBufferSize>
BSTSmallArrayHeapAllocator<iInternalBufferSize>::BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.Core.Initialize();
}

template <int iInternalBufferSize>
inline unsigned int BSTSmallArrayHeapAllocator<iInternalBufferSize>::QAllocSize() const {
    return ExtendedBuffer.Core.QAllocSize();
}

template <int iInternalBufferSize>
bool BSTSmallArrayHeapAllocator<iInternalBufferSize>::Allocate(unsigned int auiMinNewSize, unsigned int auiElemSize) {
    return ExtendedBuffer.Core.Allocate(auiMinNewSize, auiElemSize, iInternalBufferSize);
}

template <int iInternalBufferSize>
bool BSTSmallArrayHeapAllocator<iInternalBufferSize>::Reallocate(unsigned int auiMinNewSizeInItems, unsigned int auiFrontCopyCount,
                                                                 unsigned int auiShiftCount, unsigned int auiBackCopyCount,
                                                                 unsigned int auiElemSize) {
    return ExtendedBuffer.Core.Reallocate(auiMinNewSizeInItems, auiFrontCopyCount, auiShiftCount, auiBackCopyCount, auiElemSize,
                                          iInternalBufferSize);
}

template <int iInternalBufferSize>
void BSTSmallArrayHeapAllocator<iInternalBufferSize>::Deallocate() {
    ExtendedBuffer.Core.Deallocate();
}

template <int iInternalBufferSize>
inline void *BSTSmallArrayHeapAllocator<iInternalBufferSize>::QBuffer() {
    return ExtendedBuffer.Core.QBuffer();
}

template <int iInternalBufferSize>
inline const void *BSTSmallArrayHeapAllocator<iInternalBufferSize>::QBuffer() const {
    return ExtendedBuffer.Core.QBuffer();
}

template <int iInternalBufferSize>
template <int iOtherInternalBufferSize>
void BSTSmallArrayHeapAllocator<iInternalBufferSize>::Adopt(BSTSmallArrayHeapAllocator<iOtherInternalBufferSize> &arOther,
                                                            unsigned int auiOtherItemCount, unsigned int auiElemSize) {
    ExtendedBuffer.Core.Adopt(arOther.ExtendedBuffer.Core, auiOtherItemCount, auiElemSize, iInternalBufferSize);
}

template <class T, int iInternalItemCount>
BSTSmallArray<T, iInternalItemCount>::BSTSmallArray() {
}

template <class T, int iInternalItemCount>
BSTSmallArray<T, iInternalItemCount>::BSTSmallArray(unsigned int auiReserveSize)
    : BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * iInternalItemCount> >(auiReserveSize) {
}

template <class T, int iInternalItemCount>
BSTSmallArray<T, iInternalItemCount>::BSTSmallArray(unsigned int auiReserveSize, unsigned int auiInitialSize)
    : BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * iInternalItemCount> >(auiReserveSize, auiInitialSize) {
}

template <class T, int iInternalItemCount>
BSTSmallArray<T, iInternalItemCount>::BSTSmallArray(const BSTSmallArray<T, iInternalItemCount> &aCopy)
    : BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * iInternalItemCount> >(aCopy) {
}

template <class T, int iInternalItemCount>
template <class Allocator>
BSTSmallArray<T, iInternalItemCount>::BSTSmallArray(const BSTArray<T, Allocator> &aCopy)
    : BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * iInternalItemCount> >(aCopy) {
}

template <class T, int iInternalItemCount>
template <class Allocator, int iPageSize>
BSTSmallArray<T, iInternalItemCount>::BSTSmallArray(const BSTObjectArena<T, Allocator, iPageSize> &aCopy)
    : BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * iInternalItemCount> >(aCopy) {
}

template <class T, int iInternalItemCount>
template <int iOtherInternalItemCount>
void BSTSmallArray<T, iInternalItemCount>::Adopt(BSTSmallArray<T, iOtherInternalItemCount> &arOther) {
    this->Clear(false);
    BSTSmallArrayHeapAllocator<sizeof(T) * iInternalItemCount>::Adopt(arOther, arOther.iSize, sizeof(T));
    this->iSize = arOther.iSize;
    arOther.iSize = 0;
}
