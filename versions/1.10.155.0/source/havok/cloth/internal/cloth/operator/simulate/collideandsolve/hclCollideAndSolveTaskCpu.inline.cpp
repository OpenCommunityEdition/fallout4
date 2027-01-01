// The inline functions and templates of headers that the original's compiler wrote out for hclCollideAndSolveTaskCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclShape;
class __declspec(dllexport) hclRegularContactHandler;

#include "havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcontacthandler.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/collide/shape/hclshape.h"
#include "havok/source/common/base/container/array/hkarray.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template hkBool const * hkArrayBase<hkBool>::begin() const;
template void hkArrayBase<unsigned short>::setSizeUnchecked(int);
template void hkArrayBase<float>::setSizeUnchecked(int);

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
#endif
