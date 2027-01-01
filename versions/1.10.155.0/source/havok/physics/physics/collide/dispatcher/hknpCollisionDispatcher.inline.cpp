// The inline functions and templates of headers that the original's compiler wrote out for hknpCollisionDispatcher.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpCollisionDispatcher;
class __declspec(dllexport) hknpMaterialLibrary;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/collide/dispatcher/hknpcollisiondispatcher.h"
#include "havok/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/source/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/source/physics/physics/hknptypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkFixedArray<hknpMaterial const>::hkFixedArray(hknpMaterial const *, int);
template hkPadSpu<hknpMaterial const *>::hkPadSpu(hknpMaterial const *);
template hknpMaterial const & hkFixedArray<hknpMaterial const>::operator[](int);
template struct EmitConversion<hkEnum<hknpCollisionDispatchType::Enum, unsigned char>, hknpCollisionDispatchType::Enum>;
template hkResult hkArrayBase<hknpCollisionCacheRange>::_reserveExactly(hkMemoryAllocator &, int);
template hknpMaterial const * hkArrayBase<hknpMaterial>::begin() const;
template hknpCollisionCacheRange * hkArrayBase<hknpCollisionCacheRange>::expandByUnchecked(int);
template hkResult hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator>::reserveExactly(int);
template void hkFlags<void, int>::setAll(int);
