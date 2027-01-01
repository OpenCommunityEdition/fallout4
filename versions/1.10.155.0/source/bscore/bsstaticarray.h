#pragma once

template <class T> class BSStaticArray;

template <class T>
class BSStaticArray {
    BSStaticArray(const BSStaticArray<T> & aiNumElements);
public:
    BSStaticArray(unsigned int aiNumElements);
    BSStaticArray();
    ~BSStaticArray();
    void SetSize(unsigned int aiNumElements);
    T & operator[](unsigned int aiIndex);
    const T & operator[](unsigned int aiIndex) const;
    unsigned int QNumElements() const;
    const T * QBase() const;
protected:
    void AllocateElements();
    void DeallocateElements();
    void ConstructElements();
    void DestructElements();
    T * pElements;
    unsigned int uiNumElements;
};
