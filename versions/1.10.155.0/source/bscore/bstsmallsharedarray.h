#pragma once

template <class T> class BSTSmallSharedArray;

template <class T>
class BSTSmallSharedArray {
public:
    BSTSmallSharedArray(const BSTSmallSharedArray<T> & arOther);
    BSTSmallSharedArray();
    ~BSTSmallSharedArray();
    BSTSmallSharedArray<T> & operator=(const BSTSmallSharedArray<T> & arOther);
    unsigned int QSize() const;
    void Clear();
    void Add();
    void RemoveFast(unsigned int auiIndex);
    const T & operator[](unsigned int auiIndex) const;
    T & operator[](unsigned int auiIndex);
private:
    const T * QPtr() const;
    T * QPtr();
    // TODO InternalStorage: its type differs between instantiations, such as unsigned char[8]
    unsigned int uiSize;
    T * pExternalStorage;
};
