// The inline functions and templates of headers that the original's compiler wrote out for hkbLodUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"

int (*phkMath_countBitsSet)(unsigned int) = &hkMath::countBitsSet;
short (*phkMath_min2_short_short)(short, short) = &hkMath::min2<short, short>;
template hkLocalArray<float>::hkLocalArray(int);
template hkLocalArray<float>::~hkLocalArray();
template hkBool hkLocalArray<float>::wasReallocated() const;
