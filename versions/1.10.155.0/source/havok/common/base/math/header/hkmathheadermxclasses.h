#pragma once
#include "havok/common/base/math/vector/mx/hkmxmaskf.h"
#include "havok/common/base/math/vector/mx/hkmxquaternionf.h"
#include "havok/common/base/math/vector/mx/hkmxrealf.h"
#include "havok/common/base/math/vector/mx/hkmxsinglef.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.h"

template <int N>
class hkMxVector : public hkMxVectorf<N> {
};

template <int N>
class hkMxQuaternion : public hkMxQuaternionf<N> {
};

template <int N>
class hkMxReal : public hkMxRealf<N> {
};

template <int N>
class hkMxSingle : public hkMxSinglef<N> {
};

template <int N>
class hkMxMask : public hkMxMaskf<N> {
};
