#pragma once
#include "havok/common/base/math/types/mx/hkmxmathtypes.h"
#include "havok/common/base/math/vector/hkhalf8util.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

template <int N> class hkMxVectord;

template <int N>
class hkMxHalf8 {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMxHalf8);
    void pack(const hkMxVectord<N> &v0, const hkMxVectord<N> &v1);
    void pack(const hkMxVectorf<N> &v0, const hkMxVectorf<N> &v1);
    void packFirst(const hkMxVectord<N> &);
    void packFirst(const hkMxVectorf<N> &);
    void packSecond(const hkMxVectord<N> &);
    void packSecond(const hkMxVectorf<N> &);
    void unpack(hkMxVectord<N> &v0, hkMxVectord<N> &v1) const;
    void unpack(hkMxVectorf<N> &v0, hkMxVectorf<N> &v1) const;
    void unpackFirst(hkMxVectord<N> &) const;
    void unpackFirst(hkMxVectorf<N> &) const;
    void unpackSecond(hkMxVectord<N> &) const;
    void unpackSecond(hkMxVectorf<N> &) const;
    void setZero();
    template <int BYTE_ADDRESS_INCREMENT> void scatter(hkHalf *base) const;
    static void reducePrecision(hkMxVectord<N> &v);
    static void reducePrecision(hkMxVectorf<N> &v);
protected:
    hkMxHalf8Storage<N> m_half;
};

#include "havok/common/base/math/vector/mx/hkmxhalf8f.inl"
