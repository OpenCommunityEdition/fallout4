// The inline functions and templates of headers that the original's compiler wrote out for hknpCompoundShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpScaledConvexShapeBase;
class __declspec(dllexport) hkMatrix4f;
class __declspec(dllexport) hkSimdFloat32;

#include "havok/common/base/container/array/hkfixedinplacearray.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/geometryutilities/inertia/hkinertiatensorcomputer.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/shape/decorator/scaled/hknpscaledconvexshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapesignals.h"

template hkMassElement * hkAllocateStack<hkMassElement>(int, char const *);
template void hkDeallocateStack<hkMassElement>(hkMassElement *, int);
template hkFlags<hknpShapeSignals::MutationFlagsEnum, unsigned char>::hkFlags(unsigned char);
template hkLocalArray<hkMassElement>::hkLocalArray(int);
template hkRefPtr<hknpShape const>::hkRefPtr(hkRefPtr<hknpShape const> const &);
template hkLocalArray<hkMassElement>::~hkLocalArray();
template hknpShapeTagPathEntry & hkFixedInplaceArray<hknpShapeTagPathEntry, 8>::expandOne();
template unsigned char hkFlags<hknpShapeSignals::MutationFlagsEnum, unsigned char>::get() const;
template void hkFlags<hknpShapeSignals::MutationFlagsEnum, unsigned char>::orWith(unsigned char);
template hkBool hkLocalArray<hkMassElement>::wasReallocated() const;

#ifdef BETAVERSION
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
unsigned char (*phkMath_max2_unsigned_char_unsigned_char)(unsigned char, unsigned char) = &hkMath::max2<unsigned char, unsigned char>;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
#endif
