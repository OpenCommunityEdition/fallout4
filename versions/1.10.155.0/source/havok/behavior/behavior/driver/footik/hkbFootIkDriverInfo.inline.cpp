// The inline functions and templates of headers that the original's compiler wrote out for hkbFootIkDriverInfo.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkVector4f;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/behavior/behavior/driver/footik/hkbfootikdriverinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hkbFootIkDriverInfo::Leg const & hkArrayBase<hkbFootIkDriverInfo::Leg>::operator[](int) const;
