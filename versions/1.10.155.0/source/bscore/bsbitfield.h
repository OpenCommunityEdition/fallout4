#pragma once
#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include <string.h>

#undef BS_FILE
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSCore/BSBitField.h"

// An array of bits. Up to 32 of them need no memory of their own.
template <class Allocator>
class BSBitField : public Allocator {
public:
    bool operator[](unsigned int auiIndex) const { return Check(auiIndex); }
    const unsigned int *QRawData() const { return uiArraySize > 1 ? Data.pArray : &Data.uiBits; }
    unsigned int *QRawData() { return uiArraySize > 1 ? Data.pArray : &Data.uiBits; }
    unsigned int QRawDataSizeInBytes() const { return uiArraySize * sizeof(unsigned int); }

    BSBitField(unsigned int auiNumBits);
    BSBitField(unsigned int auiNumBits, bool abInitialValue);
    BSBitField(const BSBitField<Allocator> &arOther);
    ~BSBitField();

    BSBitField<Allocator> &operator=(const BSBitField<Allocator> &arOther) {
        if (&arOther != this) {
            DestroyArray();
            CopyArray(arOther);
        }
        return *this;
    }

    void Set(unsigned int auiIndex, bool abValue);
    void Set(unsigned int auiIndex);
    void Clear(unsigned int auiIndex) { Set(auiIndex, false); }
    bool Check(unsigned int auiIndex) const;
    void SetAll() { memset(QRawData(), 0xFF, QRawDataSizeInBytes()); }
    void ClearAll() { memset(QRawData(), 0, QRawDataSizeInBytes()); }

private:
    void InitArray(unsigned int auiNumBits);
    void DestroyArray();
    void CopyArray(const BSBitField<Allocator> &arOther);

    union {
        unsigned int uiBits;
        unsigned int *pArray;
    } Data;
    unsigned int uiArraySize;
};

class BSBitFieldHeapAllocator {
public:
    BSBitFieldHeapAllocator() : pBuffer(nullptr) {}

    void Allocate(unsigned int auiNewSize) {
        Deallocate();
        pBuffer = new unsigned int[auiNewSize];
    }

    void Deallocate() {
        delete[] pBuffer;
        pBuffer = nullptr;
    }

    void Reallocate(unsigned int auiNewSize, unsigned int auiOldSize);
    const unsigned int *QBuffer() const { return pBuffer; }
    unsigned int *QBuffer() { return pBuffer; }

private:
    unsigned int *pBuffer;
};

template <class Allocator>
BSBitField<Allocator>::BSBitField(unsigned int auiNumBits) {
    Data.pArray = nullptr;
    InitArray(auiNumBits);
}

template <class Allocator>
BSBitField<Allocator>::BSBitField(unsigned int auiNumBits, bool abInitialValue) {
    Data.pArray = nullptr;
    InitArray(auiNumBits);
    unsigned int uiValue = abInitialValue ? 0xFFFFFFFF : 0;
    if (uiArraySize > 1)
        memset(Data.pArray, uiValue, uiArraySize * sizeof(unsigned int));
    else
        Data.uiBits = uiValue;
}

template <class Allocator>
BSBitField<Allocator>::BSBitField(const BSBitField<Allocator> &arOther) {
    Data.pArray = nullptr;
    CopyArray(arOther);
}

template <class Allocator>
BSBitField<Allocator>::~BSBitField() {
    DestroyArray();
}

template <class Allocator>
void BSBitField<Allocator>::InitArray(unsigned int auiNumBits) {
    uiArraySize = (auiNumBits + 31) / 32;
    if (uiArraySize > 1) {
        Allocator::Allocate(uiArraySize);
        Data.pArray = Allocator::QBuffer();
    }
}

template <class Allocator>
void BSBitField<Allocator>::DestroyArray() {
    BSASSERT(159, (uiArraySize > 1) == (Allocator::QBuffer() != nullptr),
             "Buffer should be allocated if and only if bit array won't fit within class");
    if (uiArraySize > 1) {
        Allocator::Deallocate();
        Data.pArray = nullptr;
    }
}

template <class Allocator>
void BSBitField<Allocator>::CopyArray(const BSBitField<Allocator> &arOther) {
    uiArraySize = arOther.uiArraySize;
    if (uiArraySize > 1) {
        Allocator::Allocate(uiArraySize);
        Data.pArray = Allocator::QBuffer();
        unsigned int uiSize = uiArraySize * sizeof(unsigned int);
        BSmemcpy(Data.pArray, uiSize, arOther.Data.pArray, uiSize);
    } else {
        Data.uiBits = arOther.Data.uiBits;
    }
}

template <class Allocator>
void BSBitField<Allocator>::Set(unsigned int auiIndex, bool abValue) {
    unsigned int uiWord = auiIndex / 32;
    unsigned int uiBit = auiIndex % 32;
    if (uiWord < uiArraySize) {
        unsigned int &ruiWord = uiArraySize == 1 ? Data.uiBits : Data.pArray[uiWord];
        if (abValue)
            ruiWord |= 1 << uiBit;
        else
            ruiWord &= ~(1 << uiBit);
    }
}

template <class Allocator>
void BSBitField<Allocator>::Set(unsigned int auiIndex) {
    unsigned int uiWord = auiIndex / 32;
    unsigned int uiBit = auiIndex % 32;
    if (uiWord < uiArraySize) {
        unsigned int &ruiWord = uiArraySize == 1 ? Data.uiBits : Data.pArray[uiWord];
        ruiWord |= 1 << uiBit;
    }
}

template <class Allocator>
bool BSBitField<Allocator>::Check(unsigned int auiIndex) const {
    unsigned int uiValue = 0;
    unsigned int uiWord = auiIndex / 32;
    auiIndex %= 32;
    if (uiWord < uiArraySize)
        uiValue = uiArraySize == 1 ? Data.uiBits : Data.pArray[uiWord];
    return (uiValue & (1 << auiIndex)) != 0;
}
