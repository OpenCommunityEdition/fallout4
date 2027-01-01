#pragma once

// An array somewhere behind this object in the same piece of memory.
template <class T>
class hkRelArray {
public:
    static void *operator new(unsigned __int64, hkRelArray<T> *p) { return p; }
    static void operator delete(void *, hkRelArray<T> *) {}
protected:
    hkRelArray(const hkRelArray<T> &);
public:
    hkRelArray(unsigned short size, const void *ptr);
    hkRelArray() {}
    void set(unsigned short size, const void *ptr);
    ~hkRelArray() {}
    const T &operator[](int index) const;
    T &operator[](int index);
    unsigned short getSize() const;
    unsigned short getOffset() const;
    T *begin();
    const T *begin() const;
    void _setSize(int size);
    void _setOffset(int offset);
protected:
    void operator=(const hkRelArray<T> &);
    unsigned short m_size;
    unsigned short m_offset;
};

#include "havok/common/base/container/relarray/hkrelarray.inl"
