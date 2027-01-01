#pragma once
#include "havok/common/base/math/vector/mx/hkmxmaskf.h"
#include "havok/common/base/math/vector/mx/hkmxquaternionf.h"
#include "havok/common/base/math/vector/mx/hkmxrealf.h"
#include "havok/common/base/math/vector/mx/hkmxsinglef.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.h"

template <int T>
class hkMxVector : public hkMxVectorf<T> {
};

template <int T>
class hkMxQuaternion : public hkMxQuaternionf<T> {
};

template <int T>
class hkMxReal : public hkMxRealf<T> {
};

template <int T>
class hkMxSingle : public hkMxSinglef<T> {
};

template <int T>
class hkMxMask : public hkMxMaskf<T> {
};
