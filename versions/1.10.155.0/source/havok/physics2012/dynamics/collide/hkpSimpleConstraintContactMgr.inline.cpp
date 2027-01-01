// The inline functions and templates of headers that the original's compiler wrote out for hkpSimpleConstraintContactMgr.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpDynamicsCpIdMgr;
class __declspec(dllexport) hkpSimpleConstraintContactMgr;
class __declspec(dllexport) hkpDynamicsContactMgr;
class __declspec(dllexport) hkpSimpleContactConstraintData;
class __declspec(dllexport) hkpConstraintInstance;
class __declspec(dllexport) hkpEntity;
class __declspec(dllexport) hkpSimpleContactConstraintAtom;
class __declspec(dllexport) hkpProcessCollisionData;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/physics/contactpoint/hkcontactpoint.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
float (*phkMath_sqrt)(const float) = &hkMath::sqrt;
int (*phkMath_hkToIntFast)(const float) = &hkMath::hkToIntFast;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
unsigned short (*phkMath_min2_unsigned_short_unsigned_short)(unsigned short, unsigned short) = &hkMath::min2<unsigned short, unsigned short>;


template hkContactPoint const * hkAddByteOffsetConst<hkContactPoint>(hkContactPoint const *, __int64);



template hkPadSpu<bool>::hkPadSpu(bool);
template hkInplaceArray<unsigned char, 8, hkContainerHeapAllocator>::~hkInplaceArray();

template bool hkPadSpu<bool>::val() const;
