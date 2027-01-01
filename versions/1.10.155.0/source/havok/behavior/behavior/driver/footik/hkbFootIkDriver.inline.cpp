// The inline functions and templates of headers that the original's compiler wrote out for hkbFootIkDriver.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkBinaryReal;
class __declspec(dllexport) hkMatrixfNm;
class __declspec(dllexport) hkQsTransformf;
class __declspec(dllexport) hkaPose;
struct __declspec(dllexport) hkbFootIkGains;
class __declspec(dllexport) hkaFootPlacementIkSolver;
class __declspec(dllexport) hkbFootIkDriver;
class __declspec(dllexport) BSIFootIkRaycastInterfaceDB;
class __declspec(dllexport) hkVector4f;
class __declspec(dllexport) hkbCharacter;
class __declspec(dllexport) hkbGeneratorOutput;
class __declspec(dllexport) hkbSpatialQueryInterface;

#include <xmmintrin.h>
#include "havok/behavior/behavior/modifier/footik/bsifootikraycastinterfacedb.h"
#include "havok/behavior/behavior/modifier/footik/hkbfootikgains.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/matrix/hkmatrixfnm.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/ik/footplacement/hkafootplacementiksolver.h"
#include "havok/source/animation/animation/rig/hkapose.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/driver/footik/hkbfootikdriver.h"
#include "havok/source/behavior/behavior/driver/footik/hkbfootikdriverinfo.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/hkbbase.h"
#include "havok/source/behavior/utilities/physics/interface/hkbspatialqueryinterface.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
template void hkArrayUtil::construct<hkQuaternionf>(hkQuaternionf *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbFootIkDriver::InternalLegData>(hkbFootIkDriver::InternalLegData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkQuaternionf>(hkQuaternionf *, int, hkTrait::TraitBool<1>);
template bool * hkAllocateStack<bool>(int, char const *);
template void hkDeallocateStack<bool>(bool *, int);
template void hkMath::swap<float>(float &, float &);
template hkArray<float, hkContainerHeapAllocator>::hkArray(float *, int, int);
template hkArray<hkbFootIkDriver::InternalLegData, hkContainerHeapAllocator>::hkArray();
template hkArray<hkQsTransformf, hkContainerHeapAllocator>::hkArray(hkQsTransformf *, int, int);
template hkArray<hkQuaternionf, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<float>::hkArrayBase(float *, int, int);
template hkArrayBase<hkbFootIkDriver::InternalLegData>::hkArrayBase();
template hkArrayBase<hkQsTransformf>::hkArrayBase(hkQsTransformf *, int, int);
template hkArrayBase<hkQuaternionf>::hkArrayBase();
template hkFixedArray<bool>::hkFixedArray();
template hkLocalBuffer<bool>::hkLocalBuffer(int, char const *);
template hkPadSpu<bool *>::hkPadSpu();
template hkArray<hkbFootIkDriver::InternalLegData, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkQuaternionf, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbFootIkDriver::InternalLegData>::~hkArrayBase();
template hkArrayBase<hkQuaternionf>::~hkArrayBase();
template hkLocalBuffer<bool>::~hkLocalBuffer();
template void hkPadSpu<bool *>::operator=(bool *);
template hkbFootIkDriver::InternalLegData & hkArrayBase<hkbFootIkDriver::InternalLegData>::operator[](int);
template hkbFootIkDriver::InternalLegData const & hkArrayBase<hkbFootIkDriver::InternalLegData>::operator[](int) const;
template hkQuaternionf & hkArrayBase<hkQuaternionf>::operator[](int);
template bool & hkFixedArray<bool>::operator[](int);
template struct EmitConversion<hkPadSpu<bool *>, bool *>;
template hkbFootIkDriverInfo * hkRefPtr<hkbFootIkDriverInfo>::operator->() const;
template void hkArrayBase<hkbFootIkDriver::InternalLegData>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkQuaternionf>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkbFootIkDriver::InternalLegData>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkQuaternionf>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkQuaternionf>::_setSize(hkMemoryAllocator &, int);
template char * hkFixedArray<char>::begin();
template hkVector4f * hkFixedArray<hkVector4f>::begin();
template void hkArrayBase<hkbFootIkDriver::InternalLegData>::clear();
template void hkArrayBase<hkQuaternionf>::clear();
template void hkArray<hkbFootIkDriver::InternalLegData, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkQuaternionf, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbFootIkDriver::InternalLegData>::getCapacity() const;
template int hkArrayBase<hkQuaternionf>::getCapacity() const;
template int hkArrayBase<hkbFootIkDriver::InternalLegData>::getSize() const;
template void hkArray<hkQuaternionf, hkContainerHeapAllocator>::setSize(int);
template bool * hkPadSpu<bool *>::val() const;
