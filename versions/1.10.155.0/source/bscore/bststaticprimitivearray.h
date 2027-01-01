#pragma once
#include <new>
#include "bscore/memorymanager.h"

// An array of numbers in one piece of memory with its length. It is made with Create and freed with delete[] of a char array.
template <class T>
class BSTStaticPrimitiveArray {
public:
    static BSTStaticPrimitiveArray<T> *Create(unsigned int auiSize, const T *apSource = nullptr) {
        char *pc = new char[sizeof(unsigned int) + auiSize * sizeof(T)];
        BSTStaticPrimitiveArray<T> *parray = new (pc) BSTStaticPrimitiveArray<T>(auiSize);
        if (apSource)
            parray->Copy(apSource);
        return parray;
    }

    BSTStaticPrimitiveArray<T> *CreateCopy(unsigned int auiSize) const { return Create(auiSize, BufferA); }

    unsigned int QSize() const { return uiLen; }
    const T *QBuffer() const { return BufferA; }
    T *QBuffer() { return BufferA; }
    const T &operator[](unsigned int auiIndex) const { return BufferA[auiIndex]; }
    T &operator[](unsigned int auiIndex) { return BufferA[auiIndex]; }

protected:
    BSTStaticPrimitiveArray(unsigned int auiSize) : uiLen(auiSize) {}

    void Copy(const T *apSource) { BSmemcpy(QBuffer(), uiLen * sizeof(T), apSource, uiLen * sizeof(T)); }

public:
    unsigned int uiLen;

protected:
    T BufferA[1];
};
