#pragma once
#include <new>
#include "bscore/memorymanager.h"

// An array whose size only changes all at once: the items are constructed again.
template <class T>
class BSStaticArray {
    BSStaticArray(const BSStaticArray<T> &);

public:
    BSStaticArray() : pElements(nullptr), uiNumElements(0) {}
    BSStaticArray(unsigned int aiNumElements);
    ~BSStaticArray();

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
    if (uiNumElements > 0) {
        size_t uisize = uiNumElements * sizeof(T);
        pElements = static_cast<T *>(ourMalloc(uisize));
    } else {
        pElements = nullptr;
    }
}

template <class T>
void BSStaticArray<T>::DeallocateElements() {
    if (pElements) {
        ourFree(pElements);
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
    ConstructElements();
}

template <class T>
BSStaticArray<T>::~BSStaticArray() {
    DestructElements();
    DeallocateElements();
}

template <class T>
void BSStaticArray<T>::SetSize(unsigned int aiNumElements) {
    if (aiNumElements != uiNumElements) {
        DestructElements();
        DeallocateElements();
        uiNumElements = aiNumElements;
        AllocateElements();
        ConstructElements();
    }
}
