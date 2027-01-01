#pragma once

class hkBool;

template <class T, int U>
class hkFixedInplaceArray {
public:
    typedef T ItemType;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkFixedInplaceArray();
    int getSize() const;
    bool isFull() const;
    void clear();
    int getCapacity() const;
    const T * begin() const;
    T * begin();
    void append(const T * items, int count);
    void setSize(int size);
    void setSizeUnchecked(int);
    hkBool isEmpty() const;
    T & expandOne();
    T * expandBy(int);
    const T & operator[](int i) const;
    T & operator[](int i);
    void pushBack(const T & e);
    void pushBackUnchecked(const T &);
    void popBack();
    void removeAt(int);
    void insertAt(int, const T &);
    const T & back() const;
    T & back();
    int indexOf(const T & v) const;
protected:
    T m_data[U];
    int m_size;
};
