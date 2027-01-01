#pragma once
#include "bscore/bsscraparray.h"

template <class T>
BSScrapArray<T>::BSScrapArray() {
}

template <class T>
BSScrapArray<T>::BSScrapArray(unsigned int auiReserveSize) : BSTArray<T, BSScrapArrayAllocator>(auiReserveSize) {
}

template <class T>
BSScrapArray<T>::BSScrapArray(unsigned int auiReserveSize, unsigned int auiInitialSize)
    : BSTArray<T, BSScrapArrayAllocator>(auiReserveSize, auiInitialSize) {
}

template <class T>
template <class P0>
BSScrapArray<T>::BSScrapArray(unsigned int auiReserveSize, unsigned int auiInitialSize, P0 aP0)
    : BSTArray<T, BSScrapArrayAllocator>(auiReserveSize, auiInitialSize, aP0) {
}

template <class T>
BSScrapArray<T>::BSScrapArray(const BSScrapArray<T> &aCopy) : BSTArray<T, BSScrapArrayAllocator>(aCopy) {
}

template <class T>
template <class T2, class Allocator>
BSScrapArray<T>::BSScrapArray(const BSTArray<T2, Allocator> &aCopy) : BSTArray<T, BSScrapArrayAllocator>(aCopy) {
}

template <class T>
void BSScrapArray<T>::Swap(BSScrapArray<T> &arOther) {
    BSSwap(this->iSize, arOther.iSize);
    BSSwap(this->pScrapHeap, arOther.pScrapHeap);
    BSSwap(this->pBuffer, arOther.pBuffer);
    BSSwap(this->uiAllocSize, arOther.uiAllocSize);
}

inline BSScrapArrayAllocator::BSScrapArrayAllocator() : pScrapHeap(nullptr), pBuffer(nullptr), uiAllocSize(0) {
}

inline BSScrapArrayAllocator::~BSScrapArrayAllocator() {
}

inline void *BSScrapArrayAllocator::QBuffer() {
    return pBuffer;
}

inline const void *BSScrapArrayAllocator::QBuffer() const {
    return pBuffer;
}
