#pragma once
#include "bscore/bscoretypes.h"
#include <new>

// An array that keeps its size. Its memory comes from the MemoryManager.
template <class T>
class BSStaticArray {
    BSStaticArray(const BSStaticArray<T> &aiNumElements);

public:
    BSStaticArray() : pElements(nullptr), uiNumElements(0) {}
    BSStaticArray(unsigned int aiNumElements);
    ~BSStaticArray();

    // The elements are new ones afterwards.
    void SetSize(unsigned int aiNumElements);

    const T &operator[](unsigned int aiIndex) const { return pElements[aiIndex]; }
    T &operator[](unsigned int aiIndex) { return pElements[aiIndex]; }
    unsigned int QNumElements() const { return uiNumElements; }
    const T *QBase() const { return pElements; }

protected:
    void AllocateElements();
    void DeallocateElements();
    void ConstructElements();
    void DestructElements();

    T *pElements;
    unsigned int uiNumElements;
};

template <class T>
void BSStaticArray<T>::AllocateElements() {
    if (uiNumElements)
        pElements = reinterpret_cast<T *>(new char[uiNumElements * sizeof(T)]);
    else
        pElements = nullptr;
    ConstructElements();
}

template <class T>
void BSStaticArray<T>::DeallocateElements() {
    if (pElements) {
        DestructElements();
        delete[] reinterpret_cast<char *>(pElements);
        pElements = nullptr;
    }
}

template <class T>
void BSStaticArray<T>::ConstructElements() {
    for (unsigned int i = 0; i < uiNumElements; ++i)
        new (&pElements[i]) T;
}

template <class T>
void BSStaticArray<T>::DestructElements() {
    for (unsigned int i = 0; i < uiNumElements; ++i)
        pElements[i].~T();
}

template <class T>
BSStaticArray<T>::BSStaticArray(unsigned int aiNumElements) : pElements(nullptr), uiNumElements(aiNumElements) {
    AllocateElements();
}

template <class T>
BSStaticArray<T>::~BSStaticArray() {
    DeallocateElements();
}

template <class T>
void BSStaticArray<T>::SetSize(unsigned int aiNumElements) {
    if (aiNumElements != uiNumElements) {
        DeallocateElements();
        uiNumElements = aiNumElements;
        AllocateElements();
    }
}
