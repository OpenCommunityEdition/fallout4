#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsassert.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bscore\\BSTArray.inl"

// An error message, which only the beta has.
#ifndef BSERROR
#ifdef BETAVERSION
namespace BSCoreMessage {
void Error(const char *pFormat, ...);
}
#define BSERROR(...) BSCoreMessage::Error(__VA_ARGS__)
#else
#define BSERROR(...) ((void)0)
#endif
#endif

template <class T, class Allocator>
BSTArray<T, Allocator>::BSTArray() {
}

template <class T, class Allocator>
BSTArray<T, Allocator>::BSTArray(unsigned int aiReserveSize) {
    if (!InitialReserve(aiReserveSize))
        BSERROR("BSTArray - Out of Memory");
}

template <class T, class Allocator>
BSTArray<T, Allocator>::BSTArray(unsigned int aiReserveSize, unsigned int aiInitialSize) {
    if (!InitialSetup(aiReserveSize, aiInitialSize))
        BSERROR("BSTArray - Out of Memory");
}

template <class T, class Allocator>
template <class P0>
BSTArray<T, Allocator>::BSTArray(unsigned int aiReserveSize, unsigned int aiInitialSize, P0 aP0) {
    if (!InitialReserve(aiReserveSize))
        BSERROR("BSTArray - Out of Memory");
    else
        AddN(aP0, aiInitialSize);
}

template <class T, class Allocator>
BSTArray<T, Allocator>::BSTArray(const BSTArray<T, Allocator> &aCopy) {
    if (!InitialReserve(aCopy.iSize))
        BSERROR("BSTArray - Out of Memory");

    for (const T &item : aCopy)
        Add(item);
}

template <class T, class Allocator>
template <class T2, class Allocator2>
BSTArray<T, Allocator>::BSTArray(const BSTArray<T2, Allocator2> &aCopy) {
    if (!InitialReserve(aCopy.QSize()))
        BSERROR("BSTArray - Out of Memory");

    for (const T2 &item : aCopy)
        Add(item);
}

template <class T, class Allocator>
template <class T2, class Allocator2, int iPageSize>
BSTArray<T, Allocator>::BSTArray(const BSTObjectArena<T2, Allocator2, iPageSize> &aCopy) {
    if (!InitialReserve(aCopy.QSize()))
        BSERROR("BSTArray - Out of Memory");

    for (const T2 &item : aCopy)
        Add(item);
}

template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray() {
    Clear(true);
}

template <class T, class Allocator>
template <class T2, class Allocator2>
bool BSTArray<T, Allocator>::CopyTo(BSTArray<T2, Allocator2> &arDestArray) const {
    if (arDestArray.QSize() >= iSize) {
        unsigned int index = 0;
        for (const T &item : *this)
            arDestArray[index++] = item;
        arDestArray.SetSize(iSize);
        return true;
    }

    if (arDestArray.QAllocSize() < iSize && !arDestArray.SetAllocSize(iSize))
        return false;

    unsigned int originalSize = arDestArray.QSize();
    unsigned int index = 0;
    for (const T &item : *this) {
        if (index < originalSize)
            arDestArray[index++] = item;
        else
            arDestArray.Add(item);
    }

    return true;
}

template <class T, class Allocator>
template <class T2, class Allocator2, int iPageSize>
bool BSTArray<T, Allocator>::CopyTo(BSTObjectArena<T2, Allocator2, iPageSize> &arDestObjectArena) const {
    arDestObjectArena.Clear(false);
    return AppendTo(arDestObjectArena);
}

template <class T, class Allocator>
template <class T2, class Allocator2>
bool BSTArray<T, Allocator>::AppendTo(BSTArray<T2, Allocator2> &arDestArray) const {
    unsigned int totalSize = arDestArray.QSize() + QSize();
    if (arDestArray.QAllocSize() < totalSize && !arDestArray.SetAllocSize(totalSize))
        return false;

    for (const T &item : *this)
        arDestArray.Add(item);

    return true;
}

template <class T, class Allocator>
template <class T2, class Allocator2, int iPageSize>
bool BSTArray<T, Allocator>::AppendTo(BSTObjectArena<T2, Allocator2, iPageSize> &arDestObjectArena) const {
    for (const T &item : *this)
        arDestObjectArena.Add(item);

    return true;
}

// The original returns false in every case.
template <class T, class Allocator>
template <class T2, class Allocator2>
bool BSTArray<T, Allocator>::PrependTo(BSTArray<T2, Allocator2> &arDestArray) const {
    unsigned int uioldSize = arDestArray.QSize();
    if (arDestArray.SetSize(uioldSize + iSize)) {
        arDestArray.MoveItems(iSize, 0, uioldSize);
        unsigned int index = 0;
        for (const T &item : *this)
            arDestArray[index++] = item;
    }

    return false;
}

template <class T, class Allocator>
typename BSTArray<T, Allocator>::ConstIterator BSTArray<T, Allocator>::begin() const {
    return ConstIterator(QEmpty() ? nullptr : static_cast<const T *>(this->QBuffer()));
}

template <class T, class Allocator>
typename BSTArray<T, Allocator>::Iterator BSTArray<T, Allocator>::begin() {
    return Iterator(QEmpty() ? nullptr : static_cast<T *>(this->QBuffer()));
}

template <class T, class Allocator>
typename BSTArray<T, Allocator>::ConstIterator BSTArray<T, Allocator>::end() const {
    return ConstIterator(QEmpty() ? nullptr : static_cast<const T *>(this->QBuffer()) + iSize);
}

template <class T, class Allocator>
typename BSTArray<T, Allocator>::Iterator BSTArray<T, Allocator>::end() {
    return Iterator(QEmpty() ? nullptr : static_cast<T *>(this->QBuffer()) + iSize);
}

template <class T, class Allocator>
typename BSTArray<T, Allocator>::ConstIterator BSTArray<T, Allocator>::RBegin() const {
    return ConstIterator(QEmpty() ? nullptr : static_cast<const T *>(this->QBuffer()) + (iSize - 1));
}

template <class T, class Allocator>
typename BSTArray<T, Allocator>::Iterator BSTArray<T, Allocator>::RBegin() {
    return Iterator(QEmpty() ? nullptr : static_cast<T *>(this->QBuffer()) + (iSize - 1));
}

template <class T, class Allocator>
typename BSTArray<T, Allocator>::ConstIterator BSTArray<T, Allocator>::REnd() const {
    return ConstIterator(QEmpty() ? nullptr : static_cast<const T *>(this->QBuffer()) - 1);
}

template <class T, class Allocator>
typename BSTArray<T, Allocator>::Iterator BSTArray<T, Allocator>::REnd() {
    return Iterator(QEmpty() ? nullptr : static_cast<T *>(this->QBuffer()) - 1);
}

template <class T, class Allocator>
unsigned int BSTArray<T, Allocator>::QAllocSize() const {
    return Allocator::QAllocSize();
}

template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(unsigned int aiNewSize) {
    BSASSERT(382, aiNewSize < 0xFFFFFFFD, "Invalid size %u passed in to SetSize()", aiNewSize);
    bool bres = true;

    if (aiNewSize == 0) {
        Clear(false);
    } else if (aiNewSize == iSize) {
        bres = true;
    } else if (aiNewSize > Allocator::QAllocSize()) {
        if (Allocator::QAllocSize() == 0)
            bres = Allocator::Allocate(aiNewSize, sizeof(T));
        else
            bres = Allocator::Reallocate(aiNewSize, iSize, 0, 0, sizeof(T));

        if (bres)
            ConstructDefaultItems(iSize, aiNewSize - iSize);
    } else if (aiNewSize < iSize) {
        DestructItems(aiNewSize, iSize - aiNewSize);
    } else {
        ConstructDefaultItems(iSize, aiNewSize - iSize);
    }

    if (bres)
        iSize = aiNewSize;
    return bres;
}

template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetAllocSize(unsigned int aiAllocSize) {
    return BSTArrayBase::SetAllocSize(AllocatorFunctorType(this), Allocator::QAllocSize(), aiAllocSize, sizeof(T));
}

template <class T, class Allocator>
T &BSTArray<T, Allocator>::operator[](unsigned int aiIndex) {
    BSASSERT(463, aiIndex < iSize, "Invalid index %u|%u passed to operator[]", aiIndex, iSize);
    BSASSERT(464, this->QBuffer() != nullptr, "Array doesn't have a buffer");
    return static_cast<T *>(this->QBuffer())[aiIndex];
}

template <class T, class Allocator>
const T &BSTArray<T, Allocator>::operator[](unsigned int aiIndex) const {
    BSASSERT(472, aiIndex < iSize, "Invalid index %u|%u passed to operator[]", aiIndex, iSize);
    BSASSERT(473, this->QBuffer() != nullptr, "Array doesn't have a buffer");
    return static_cast<const T *>(this->QBuffer())[aiIndex];
}

template <class T, class Allocator>
const T &BSTArray<T, Allocator>::GetAt(unsigned int aiIndex) const {
    BSASSERT(482, aiIndex < iSize, "Invalid index %u|%u passed to GetAt()", aiIndex, iSize);
    BSASSERT(483, this->QBuffer() != nullptr, "Array doesn't have a buffer");
    return static_cast<const T *>(this->QBuffer())[aiIndex];
}

template <class T, class Allocator>
void BSTArray<T, Allocator>::SetAt(unsigned int aiIndex, const T &aValue) {
    BSASSERT(493, aiIndex < iSize, "Invalid index %u|%u passed to SetAt", aiIndex, iSize);
    BSASSERT(494, this->QBuffer() != nullptr, "Array doesn't have a buffer");
    static_cast<T *>(this->QBuffer())[aiIndex] = aValue;
}

template <class T, class Allocator>
void BSTArray<T, Allocator>::SetFirst(const T &aValue) {
    BSASSERT(502, !QEmpty(), "Array is empty");
    BSASSERT(503, this->QBuffer() != nullptr, "Array doesn't have a buffer");
    static_cast<T *>(this->QBuffer())[0] = aValue;
}

template <class T, class Allocator>
const T &BSTArray<T, Allocator>::GetFirst() const {
    BSASSERT(511, !QEmpty(), "Array is empty");
    BSASSERT(512, this->QBuffer() != nullptr, "Array doesn't have a buffer");
    return static_cast<const T *>(this->QBuffer())[0];
}

template <class T, class Allocator>
T &BSTArray<T, Allocator>::GetFirst() {
    BSASSERT(520, !QEmpty(), "Array is empty");
    BSASSERT(521, this->QBuffer() != nullptr, "Array doesn't have a buffer");
    return static_cast<T *>(this->QBuffer())[0];
}

template <class T, class Allocator>
void BSTArray<T, Allocator>::SetLast(const T &aValue) {
    BSASSERT(529, !QEmpty(), "Array is empty");
    BSASSERT(530, this->QBuffer() != nullptr, "Array doesn't have a buffer");
    static_cast<T *>(this->QBuffer())[iSize - 1] = aValue;
}

template <class T, class Allocator>
const T &BSTArray<T, Allocator>::GetLast() const {
    BSASSERT(538, !QEmpty(), "Array is empty");
    BSASSERT(539, this->QBuffer() != nullptr, "Array doesn't have a buffer");
    return static_cast<const T *>(this->QBuffer())[iSize - 1];
}

template <class T, class Allocator>
T &BSTArray<T, Allocator>::GetLast() {
    BSASSERT(547, !QEmpty(), "Array is empty");
    BSASSERT(548, this->QBuffer() != nullptr, "Array doesn't have a buffer");
    return static_cast<T *>(this->QBuffer())[iSize - 1];
}

template <class T, class Allocator>
const T &BSTArray<T, Allocator>::GetAt(ConstIterator aWhere) const {
    BSASSERT(556, !QEmpty(), "Array is empty");
    BSASSERT(557, this->QBuffer() != nullptr, "Array doesn't have a buffer");
    BSASSERT(558, aWhere.pCurrent >= static_cast<const T *>(this->QBuffer()), "Invalid iterator");
    BSASSERT(559, aWhere.pCurrent < static_cast<const T *>(this->QBuffer()) + iSize, "Invalid iterator");
    return *aWhere.pCurrent;
}

template <class T, class Allocator>
void BSTArray<T, Allocator>::SetAt(Iterator aWhere, const T &aValue) {
    *const_cast<T *>(aWhere.pCurrent) = aValue;
}

template <class T, class Allocator>
unsigned int BSTArray<T, Allocator>::Add(const T &aValue) {
    unsigned int iindex = AddUninitialized();
    if (iindex != 0xFFFFFFFF)
        ConstructItems<const T &>(iindex, 1, aValue);
    return iindex;
}

template <class T, class Allocator>
unsigned int BSTArray<T, Allocator>::Add(T &&amValue) {
    unsigned int iindex = AddUninitialized();
    T *ploc = static_cast<T *>(this->QBuffer()) + iindex;
    new (ploc) T(static_cast<T &&>(amValue));
    return iindex;
}

template <class T, class Allocator>
unsigned int BSTArray<T, Allocator>::Add() {
    unsigned int iindex = AddUninitialized();
    if (iindex != 0xFFFFFFFF)
        ConstructDefaultItems(iindex, 1);
    return iindex;
}

template <class T, class Allocator>
template <class P0>
unsigned int BSTArray<T, Allocator>::Add(P0 aP0) {
    unsigned int iindex = AddUninitialized();
    if (iindex != 0xFFFFFFFF)
        ConstructItems<P0>(iindex, 1, aP0);
    return iindex;
}

template <class T, class Allocator>
template <class P0, class P1>
unsigned int BSTArray<T, Allocator>::Add(P0 aP0, P1 aP1) {
    unsigned int iindex = AddUninitialized();
    if (iindex != 0xFFFFFFFF)
        ConstructItems<P0, P1>(iindex, 1, aP0, aP1);
    return iindex;
}

template <class T, class Allocator>
template <class P0, class P1, class P2>
unsigned int BSTArray<T, Allocator>::Add(P0 aP0, P1 aP1, P2 aP2) {
    unsigned int iindex = AddUninitialized();
    if (iindex != 0xFFFFFFFF)
        ConstructItems<P0, P1, P2>(iindex, 1, aP0, aP1, aP2);
    return iindex;
}

template <class T, class Allocator>
template <class P0, class P1, class P2, class P3>
unsigned int BSTArray<T, Allocator>::Add(P0 aP0, P1 aP1, P2 aP2, P3 aP3) {
    unsigned int iindex = AddUninitialized();
    if (iindex != 0xFFFFFFFF)
        ConstructItems<P0, P1, P2, P3>(iindex, 1, aP0, aP1, aP2, aP3);
    return iindex;
}

template <class T, class Allocator>
template <class P0, class P1, class P2, class P3, class P4>
unsigned int BSTArray<T, Allocator>::Add(P0 aP0, P1 aP1, P2 aP2, P3 aP3, P4 aP4) {
    unsigned int iindex = AddUninitialized();
    if (iindex != 0xFFFFFFFF)
        ConstructItems<P0, P1, P2, P3, P4>(iindex, 1, aP0, aP1, aP2, aP3, aP4);
    return iindex;
}

template <class T, class Allocator>
template <class P0, class P1, class P2, class P3, class P4, class P5>
unsigned int BSTArray<T, Allocator>::Add(P0 aP0, P1 aP1, P2 aP2, P3 aP3, P4 aP4, P5 aP5) {
    unsigned int iindex = AddUninitialized();
    if (iindex != 0xFFFFFFFF)
        ConstructItems<P0, P1, P2, P3, P4, P5>(iindex, 1, aP0, aP1, aP2, aP3, aP4, aP5);
    return iindex;
}

template <class T, class Allocator>
unsigned int BSTArray<T, Allocator>::AddN(const T &aValue, unsigned int aiHowMany) {
    unsigned int ipreviousSize = iSize;
    if (!SetAllocSize(iSize + aiHowMany))
        return 0xFFFFFFFF;

    ConstructItems<const T &>(iSize, aiHowMany, aValue);
    iSize += aiHowMany;
    return ipreviousSize;
}

template <class T, class Allocator>
unsigned int BSTArray<T, Allocator>::AddUninitialized() {
    return BSTArrayBase::AddUninitialized(AllocatorFunctorType(this), Allocator::QAllocSize(), sizeof(T));
}

template <class T, class Allocator>
bool BSTArray<T, Allocator>::Insert(unsigned int aiIndex, const T &aValue) {
    bool bres = InsertUninitialized(aiIndex);
    if (bres)
        ConstructItems<const T &>(aiIndex, 1, aValue);
    return bres;
}

template <class T, class Allocator>
bool BSTArray<T, Allocator>::Insert(unsigned int aiIndex, T &&amValue) {
    bool bres = InsertUninitialized(aiIndex);
    if (bres) {
        T *ploc = static_cast<T *>(this->QBuffer()) + aiIndex;
        new (ploc) T(static_cast<T &&>(amValue));
    }
    return bres;
}

template <class T, class Allocator>
bool BSTArray<T, Allocator>::Insert(unsigned int aiIndex) {
    bool bres = InsertUninitialized(aiIndex);
    if (bres)
        ConstructDefaultItems(aiIndex, 1);
    return bres;
}

template <class T, class Allocator>
template <class P0>
bool BSTArray<T, Allocator>::Insert(unsigned int aiIndex, P0 aP0) {
    bool bres = InsertUninitialized(aiIndex);
    if (bres)
        ConstructItems<P0>(aiIndex, 1, aP0);
    return bres;
}

template <class T, class Allocator>
template <class P0, class P1>
bool BSTArray<T, Allocator>::Insert(unsigned int aiIndex, P0 aP0, P1 aP1) {
    bool bres = InsertUninitialized(aiIndex);
    if (bres)
        ConstructItems<P0, P1>(aiIndex, 1, aP0, aP1);
    return bres;
}

template <class T, class Allocator>
template <class P0, class P1, class P2>
bool BSTArray<T, Allocator>::Insert(unsigned int aiIndex, P0 aP0, P1 aP1, P2 aP2) {
    bool bres = InsertUninitialized(aiIndex);
    if (bres)
        ConstructItems<P0, P1, P2>(aiIndex, 1, aP0, aP1, aP2);
    return bres;
}

template <class T, class Allocator>
template <class P0, class P1, class P2, class P3>
bool BSTArray<T, Allocator>::Insert(unsigned int aiIndex, P0 aP0, P1 aP1, P2 aP2, P3 aP3) {
    bool bres = InsertUninitialized(aiIndex);
    if (bres)
        ConstructItems<P0, P1, P2, P3>(aiIndex, 1, aP0, aP1, aP2, aP3);
    return bres;
}

template <class T, class Allocator>
unsigned int BSTArray<T, Allocator>::GetIndex(Iterator aWhere) {
    BSASSERT(867,
             (!this->QBuffer() && !aWhere.pCurrent) || (aWhere.pCurrent >= static_cast<T *>(this->QBuffer()) &&
                                                        aWhere.pCurrent <= static_cast<T *>(this->QBuffer()) + iSize),
             "Invalid iterator");
    return static_cast<unsigned int>(aWhere.pCurrent - static_cast<T *>(this->QBuffer()));
}

template <class T, class Allocator>
typename BSTArray<T, Allocator>::Iterator BSTArray<T, Allocator>::Insert(Iterator aWhere, const T &aValue) {
    unsigned int iindex = GetIndex(aWhere);
    if (!Insert(iindex, aValue))
        return end();
    return Iterator(static_cast<T *>(this->QBuffer()) + iindex);
}

template <class T, class Allocator>
typename BSTArray<T, Allocator>::Iterator BSTArray<T, Allocator>::Insert(Iterator aWhere, T &&amValue) {
    unsigned int iindex = GetIndex(aWhere);
    if (!Insert(iindex, static_cast<T &&>(amValue)))
        return end();
    return Iterator(static_cast<T *>(this->QBuffer()) + iindex);
}

template <class T, class Allocator>
typename BSTArray<T, Allocator>::Iterator BSTArray<T, Allocator>::Insert(Iterator aWhere) {
    unsigned int iindex = GetIndex(aWhere);
    if (!Insert(iindex))
        return end();
    return Iterator(static_cast<T *>(this->QBuffer()) + iindex);
}

template <class T, class Allocator>
template <class P0>
typename BSTArray<T, Allocator>::Iterator BSTArray<T, Allocator>::Insert(Iterator aWhere, P0 aP0) {
    unsigned int iindex = GetIndex(aWhere);
    if (!Insert<P0>(iindex, aP0))
        return end();
    return Iterator(static_cast<T *>(this->QBuffer()) + iindex);
}

template <class T, class Allocator>
bool BSTArray<T, Allocator>::InsertUninitialized(unsigned int aiIndex) {
    return BSTArrayBase::InsertUninitialized(AllocatorFunctorType(this), this->QBuffer(), Allocator::QAllocSize(), aiIndex, sizeof(T));
}

template <class T, class Allocator>
void BSTArray<T, Allocator>::Remove(unsigned int aiIndex, unsigned int aiHowMany) {
    BSASSERT(1041, aiIndex < iSize, "Invalid index");
    BSASSERT(1042, aiHowMany < 0xFFFFFFFD, "Invalid remove count");
    BSASSERT(1043, aiIndex + aiHowMany <= iSize, "Too many items to remove");

    if (aiHowMany == iSize) {
        Clear(false);
    } else {
        DestructItems(aiIndex, aiHowMany);
        MoveItems(aiIndex, aiIndex + aiHowMany, iSize - aiIndex - aiHowMany);
        iSize -= aiHowMany;
    }
}

template <class T, class Allocator>
typename BSTArray<T, Allocator>::Iterator BSTArray<T, Allocator>::RemoveAt(Iterator aWhere) {
    BSASSERT(1077, !QEmpty(), "Array is empty");
    BSASSERT(1078, this->QBuffer() != nullptr, "Array doesn't have a buffer");

    unsigned int iindex = GetIndex(aWhere);
    Remove(iindex, 1);
    if (QEmpty())
        return end();
    return Iterator(static_cast<T *>(this->QBuffer()) + iindex);
}

template <class T, class Allocator>
typename BSTArray<T, Allocator>::Iterator BSTArray<T, Allocator>::RRemoveAt(Iterator aWhere) {
    BSASSERT(1099, !QEmpty(), "Array is empty");
    BSASSERT(1100, this->QBuffer() != nullptr, "Array doesn't have a buffer");

    unsigned int iindex = GetIndex(aWhere);
    Remove(iindex, 1);
    if (QEmpty())
        return REnd();
    return Iterator(static_cast<T *>(this->QBuffer()) + (iindex - 1));
}

template <class T, class Allocator>
typename BSTArray<T, Allocator>::Iterator BSTArray<T, Allocator>::RemoveFast(Iterator aWhere) {
    BSASSERT(1122, !QEmpty(), "Array is empty");
    BSASSERT(1123, this->QBuffer() != nullptr, "Array doesn't have a buffer");

    unsigned int iindex = GetIndex(aWhere);
    RemoveFast(iindex, 1);
    if (QEmpty())
        return end();
    return Iterator(static_cast<T *>(this->QBuffer()) + iindex);
}

template <class T, class Allocator>
void BSTArray<T, Allocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany) {
    BSASSERT(1147, aiIndex < iSize, "Invalid index");
    BSASSERT(1148, aiHowMany < 0xFFFFFFFD, "Invalid remove count");
    BSASSERT(1149, aiIndex + aiHowMany <= iSize, "Too many items to remove");

    unsigned int iitemsToMove = BSMIN(iSize - aiIndex - aiHowMany, aiHowMany);

    DestructItems(aiIndex, aiHowMany);
    MoveItems(aiIndex, iSize - iitemsToMove, iitemsToMove);
    iSize -= aiHowMany;
}

template <class T, class Allocator>
void BSTArray<T, Allocator>::RemoveLast() {
    BSASSERT(1174, iSize > 0, "Array is empty");
    BSASSERT(1175, this->QBuffer() != nullptr, "Array doesn't have a buffer");

    DestructItems(iSize - 1, 1);
    --iSize;
}

template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool abFreeMemory) {
    BSASSERT(1193, this->QBuffer() || (Allocator::QAllocSize() == 0 && iSize == 0), "Invalid array");

    if (this->QBuffer()) {
        DestructItems(0, iSize);
        if (abFreeMemory)
            Allocator::Deallocate();
        iSize = 0;
    }
}

namespace BSTArrayInternal {

void SwapElements(void *apBuffer1, void *apBuffer2, void *apBufferTemp, unsigned int aiElemSize);

template <class T, int iElemSize>
struct SwapItems {
    static void Swap(T *apItem1, T *apItem2) {
        char tempBuffer[iElemSize];
        SwapElements(apItem1, apItem2, tempBuffer, iElemSize);
    }
};

template <class T>
struct SwapItems<T, 1> {
    static void Swap(T *apItem1, T *apItem2) {
        char *pcitem1 = reinterpret_cast<char *>(apItem1);
        char *pcitem2 = reinterpret_cast<char *>(apItem2);
        char ctemp = *pcitem1;
        *pcitem1 = *pcitem2;
        *pcitem2 = ctemp;
    }
};

template <class T>
struct SwapItems<T, 2> {
    static void Swap(T *apItem1, T *apItem2) {
        unsigned short *pcitem1 = reinterpret_cast<unsigned short *>(apItem1);
        unsigned short *pcitem2 = reinterpret_cast<unsigned short *>(apItem2);
        unsigned short ctemp = *pcitem1;
        *pcitem1 = *pcitem2;
        *pcitem2 = ctemp;
    }
};

template <class T>
struct SwapItems<T, 4> {
    static void Swap(T *apItem1, T *apItem2) {
        unsigned int *pcitem1 = reinterpret_cast<unsigned int *>(apItem1);
        unsigned int *pcitem2 = reinterpret_cast<unsigned int *>(apItem2);
        unsigned int ctemp = *pcitem1;
        *pcitem1 = *pcitem2;
        *pcitem2 = ctemp;
    }
};

template <class T>
struct SwapItems<T, 8> {
    static void Swap(T *apItem1, T *apItem2) {
        unsigned __int64 *pcitem1 = reinterpret_cast<unsigned __int64 *>(apItem1);
        unsigned __int64 *pcitem2 = reinterpret_cast<unsigned __int64 *>(apItem2);
        unsigned __int64 ctemp = *pcitem1;
        *pcitem1 = *pcitem2;
        *pcitem2 = ctemp;
    }
};

}  // namespace BSTArrayInternal

template <class T, class Allocator>
void BSTArray<T, Allocator>::Swap(unsigned int aiIndex1, unsigned int aiIndex2) {
    BSTArrayInternal::SwapItems<T, sizeof(T)>::Swap(static_cast<T *>(this->QBuffer()) + aiIndex1,
                                                    static_cast<T *>(this->QBuffer()) + aiIndex2);
}

template <class T, class Allocator>
void BSTArray<T, Allocator>::ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount) {
    T *ploc = static_cast<T *>(this->QBuffer()) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        new (ploc) T;
        ++ploc;
    }
}

template <class T, class Allocator>
template <class P0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0) {
    T *ploc = static_cast<T *>(this->QBuffer()) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        new (ploc) T(aP0);
        ++ploc;
    }
}

template <class T, class Allocator>
template <class P0, class P1>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0, P1 aP1) {
    T *ploc = static_cast<T *>(this->QBuffer()) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        new (ploc) T(aP0, aP1);
        ++ploc;
    }
}

template <class T, class Allocator>
template <class P0, class P1, class P2>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0, P1 aP1, P2 aP2) {
    T *ploc = static_cast<T *>(this->QBuffer()) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        new (ploc) T(aP0, aP1, aP2);
        ++ploc;
    }
}

template <class T, class Allocator>
template <class P0, class P1, class P2, class P3>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0, P1 aP1, P2 aP2, P3 aP3) {
    T *ploc = static_cast<T *>(this->QBuffer()) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        new (ploc) T(aP0, aP1, aP2, aP3);
        ++ploc;
    }
}

template <class T, class Allocator>
template <class P0, class P1, class P2, class P3, class P4>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0, P1 aP1, P2 aP2, P3 aP3, P4 aP4) {
    T *ploc = static_cast<T *>(this->QBuffer()) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        new (ploc) T(aP0, aP1, aP2, aP3, aP4);
        ++ploc;
    }
}

template <class T, class Allocator>
template <class P0, class P1, class P2, class P3, class P4, class P5>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0, P1 aP1, P2 aP2, P3 aP3, P4 aP4,
                                            P5 aP5) {
    T *ploc = static_cast<T *>(this->QBuffer()) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        new (ploc) T(aP0, aP1, aP2, aP3, aP4, aP5);
        ++ploc;
    }
}

template <class T, class Allocator>
void BSTArray<T, Allocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount) {
    T *ploc = static_cast<T *>(this->QBuffer()) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ploc->~T();
        ++ploc;
    }
}

template <class T, class Allocator>
void BSTArray<T, Allocator>::MoveItems(unsigned int aiDestIndex, unsigned int aiSrcIndex, unsigned int aiCount) {
    BSTArrayBase::MoveItems(this->QBuffer(), aiDestIndex, aiSrcIndex, aiCount, sizeof(T));
}

template <class T, class Allocator>
bool BSTArray<T, Allocator>::InitialReserve(unsigned int aiReserveSize) {
    return BSTArrayBase::InitialReserve(AllocatorFunctorType(this), aiReserveSize, sizeof(T));
}

template <class T, class Allocator>
bool BSTArray<T, Allocator>::InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize) {
    iSize = 0;
    BSASSERT(1503, aiReserveSize >= aiInitialSize, "You shouldn't request a greater initial size than the reserved size!");
    aiReserveSize = BSMAX(aiReserveSize, aiInitialSize);

    bool bres = InitialReserve(aiReserveSize);
    if (bres && aiInitialSize > 0) {
        ConstructDefaultItems(0, aiInitialSize);
        iSize = aiInitialSize;
    }
    return bres;
}

inline void *BSTArrayHeapAllocator::QBuffer() {
    return pBuffer;
}

inline const void *BSTArrayHeapAllocator::QBuffer() const {
    return pBuffer;
}

template <class T>
BSTArrayConstIterator<T>::BSTArrayConstIterator() {
}

template <class T>
BSTArrayConstIterator<T>::~BSTArrayConstIterator() {
}

template <class T>
BSTArrayConstIterator<T>::BSTArrayConstIterator(const BSTArrayConstIterator<T> &aIt) : pCurrent(aIt.pCurrent) {
}

template <class T>
const BSTArrayConstIterator<T> &BSTArrayConstIterator<T>::operator=(const BSTArrayConstIterator<T> &aCIt) {
    pCurrent = aCIt.pCurrent;
    return *this;
}

template <class T>
bool BSTArrayConstIterator<T>::operator==(const BSTArrayConstIterator<T> &aCIt) const {
    return pCurrent == aCIt.pCurrent;
}

template <class T>
bool BSTArrayConstIterator<T>::operator!=(const BSTArrayConstIterator<T> &aCIt) const {
    return pCurrent != aCIt.pCurrent;
}

template <class T>
const T &BSTArrayConstIterator<T>::operator*() const {
    BSASSERT(1603, pCurrent, "Invalid iterator");
    return *pCurrent;
}

template <class T>
const T *BSTArrayConstIterator<T>::operator->() const {
    BSASSERT(1615, pCurrent, "Invalid iterator");
    return pCurrent;
}

template <class T>
BSTArrayConstIterator<T> &BSTArrayConstIterator<T>::operator++() {
    BSASSERT(1628, pCurrent, "Invalid iterator");
    ++pCurrent;
    return *this;
}

template <class T>
BSTArrayConstIterator<T> &BSTArrayConstIterator<T>::operator--() {
    BSASSERT(1640, pCurrent, "Invalid iterator");
    --pCurrent;
    return *this;
}

template <class T>
BSTArrayConstIterator<T>::BSTArrayConstIterator(const T *apCurrent) : pCurrent(apCurrent) {
}

template <class T>
BSTArrayIterator<T>::BSTArrayIterator() {
}

template <class T>
BSTArrayIterator<T>::~BSTArrayIterator() {
}

template <class T>
BSTArrayIterator<T>::BSTArrayIterator(const BSTArrayIterator<T> &aIt) : BSTArrayConstIterator<T>(aIt) {
}

template <class T>
BSTArrayIterator<T>::BSTArrayIterator(const BSTArrayConstIterator<T> &aIt) : BSTArrayConstIterator<T>(aIt) {
}

template <class T>
const BSTArrayIterator<T> &BSTArrayIterator<T>::operator=(const BSTArrayIterator<T> &aIt) {
    this->pCurrent = aIt.pCurrent;
    return *this;
}

template <class T>
const BSTArrayIterator<T> &BSTArrayIterator<T>::operator=(const BSTArrayConstIterator<T> &aIt) {
    BSTArrayConstIterator<T>::operator=(aIt);
    return *this;
}

template <class T>
T &BSTArrayIterator<T>::operator*() const {
    BSASSERT(1708, this->pCurrent, "Invalid iterator");
    return *const_cast<T *>(this->pCurrent);
}

template <class T>
T *BSTArrayIterator<T>::operator->() const {
    BSASSERT(1719, this->pCurrent, "Invalid iterator");
    return const_cast<T *>(this->pCurrent);
}

template <class T>
BSTArrayIterator<T> &BSTArrayIterator<T>::operator++() {
    BSASSERT(1730, this->pCurrent, "Invalid iterator");
    ++this->pCurrent;
    return *this;
}

template <class T>
BSTArrayIterator<T> &BSTArrayIterator<T>::operator--() {
    BSASSERT(1742, this->pCurrent, "Invalid iterator");
    --this->pCurrent;
    return *this;
}

template <class T>
BSTArrayIterator<T>::BSTArrayIterator(T *apCurrent) : BSTArrayConstIterator<T>(apCurrent) {
}
