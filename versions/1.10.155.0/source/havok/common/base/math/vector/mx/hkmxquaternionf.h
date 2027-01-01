#pragma once
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4util.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

template <int N> class hkMxQuaternionf;

template <int N>
class hkMxQuaternionf : public hkMxVectorf<N> {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMxQuaternionf);
    void setInverse(const hkMxQuaternionf<N> &);
    void setMulQ(const hkMxQuaternionf<N> &p, const hkMxQuaternionf<N> &q);
    void setMulInverseQ(const hkMxQuaternionf<N> &p, const hkMxQuaternionf<N> &q);
    void setInverseMulQ(const hkMxQuaternionf<N> &, const hkMxQuaternionf<N> &);
    template <int BYTE_ADDRESS_INCREMENT> void gather(const hkQuaternionf *base);
    template <int BYTE_ADDRESS_INCREMENT> void convertAndScatter(hkRotationf *__restrict base) const;
};

#include "havok/common/base/math/vector/mx/hkmxquaternionf.inl"
