#pragma once

class hkBool;
template <class T, class U> class hkFlags;
template <class T> class hkPadSpu;

template <class T, class U>
class hkEnum {
public:
    hkEnum(T e);
    hkEnum();
    operator T() const;
    hkBool operator==(T e) const;
    hkBool operator!=(T e) const;
    U val() const;
private:
    U m_storage;
};

template <class T, class U>
class hkFlags {
public:
    typedef U StorageType;
    hkFlags(U s);
    hkFlags();
    void clear(U);
    void clear();
    void setAll(U);
    void orWith(U s);
    void xorWith(U);
    void andWith(U s);
    void setWithMask(U, U);
    U get(U mask) const;
    U get() const;
    unsigned int anyIsSet(U mask) const;
    unsigned int noneIsSet(U mask) const;
    bool allAreSet(U mask) const;
    bool operator==(const hkFlags<T, U> &) const;
    unsigned int operator!=(const hkFlags<T, U> &) const;
private:
    U m_storage;
};

template <class T>
class hkPadSpu {
public:
    hkPadSpu(T e);
    hkPadSpu();
    T val() const;
    T & ref() const;
    T operator->() const;
    operator T() const;
    void operator+=(T e);
    void operator|=(T);
    void operator&=(T);
    void operator-=(T e);
    T operator++(int);
    hkPadSpu<T> & operator++();
    T operator--(int);
    hkPadSpu<T> & operator--();
private:
    T m_storage;
};
