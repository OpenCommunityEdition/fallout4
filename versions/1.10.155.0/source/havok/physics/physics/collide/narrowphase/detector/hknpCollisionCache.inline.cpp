// The inline functions and templates of headers that the original's compiler wrote out for hknpCollisionCache.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpCollisionShapeKeyArrayCache;

#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"

int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
