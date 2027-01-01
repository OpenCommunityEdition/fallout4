#pragma once

template <class T> class hkRelArray;

template <class T>
class hkRelArray {
public:
    static void * operator new(unsigned __int64, hkRelArray<T> *);
protected:
    hkRelArray(const hkRelArray<T> &);
public:
    hkRelArray(unsigned short, const void *);
    hkRelArray();
    void set(unsigned short, const void *);
    ~hkRelArray();
    const T & operator[](int index) const;
    T & operator[](int index);
    unsigned short getSize() const;
    unsigned short getOffset() const;
    T * begin();
    const T * begin() const;
    void _setSize(int size);
    void _setOffset(int offset);
protected:
    void operator=(const hkRelArray<T> &);
    unsigned short m_size;
    unsigned short m_offset;
};
