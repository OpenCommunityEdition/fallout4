#pragma once
#include "havok/common/base/math/types/mx/hkmxmathtypes.h"

template <int T> class hkMxVectord;
template <int T> class hkMxVectorf;

template <int T>
class hkMxHalf8 {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void pack(const hkMxVectord<T> & v0, const hkMxVectord<T> & v1);
    void pack(const hkMxVectorf<T> & v0, const hkMxVectorf<T> & v1);
    void packFirst(const hkMxVectord<T> &);
    void packFirst(const hkMxVectorf<T> &);
    void packSecond(const hkMxVectord<T> &);
    void packSecond(const hkMxVectorf<T> &);
    void unpack(hkMxVectord<T> & v0, hkMxVectord<T> & v1) const;
    void unpack(hkMxVectorf<T> & v0, hkMxVectorf<T> & v1) const;
    void unpackFirst(hkMxVectord<T> &) const;
    void unpackFirst(hkMxVectorf<T> &) const;
    void unpackSecond(hkMxVectord<T> &) const;
    void unpackSecond(hkMxVectorf<T> &) const;
    void setZero();
    static void reducePrecision(hkMxVectord<T> & v);
    static void reducePrecision(hkMxVectorf<T> & v);
protected:
    hkMxHalf8Storage<T> m_half;
};
