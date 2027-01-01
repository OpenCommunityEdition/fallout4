// The inline functions and templates of headers that the original's compiler wrote out for hknpPairCollisionFilter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpCollisionFilter;
class __declspec(dllexport) hknpPairCollisionFilter;

#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/collide/filter/hknpcollisionfilter.h"
#include "havok/physics/physics/collide/filter/pair/hknppaircollisionfilter.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/filter/hknpcollisionfilter.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
template hkEnum<hknpCollisionFilter::Type, unsigned char>::hkEnum();
template hkMap<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations, hkContainerHeapAllocator>::hkMap(int);
template hkMapBase<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations>::hkMapBase(hkMapBase<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations>::InternalInitializer);
template hkMapBase<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations>::hkMapBase();
template hkRefPtr<hknpCollisionFilter const>::hkRefPtr(hknpCollisionFilter const *);
template hkRefPtr<hknpCollisionFilter const>::hkRefPtr(hkFinishLoadedObjectFlag);
template void * hkMapBase<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations>::operator new(unsigned __int64);
template void * hkMapBase<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations>::operator new(unsigned __int64, void *);
template void hkMapBase<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations>::operator delete(void *, void *);
template void hkMapBase<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations>::operator delete(void *, unsigned __int64);
template struct EmitConversion<hkRefPtr<hknpCollisionFilter const>, hknpCollisionFilter const *>;
template hknpCollisionFilter const * hkRefPtr<hknpCollisionFilter const>::operator->() const;
template void * hkMapBase<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations>::operator new[](unsigned __int64, void *);
template void hkMapBase<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations>::operator delete[](void *, void *);
template int hkMapBase<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations>::getCapacity() const;
template hknpPairCollisionFilter::Key hkMapBase<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations>::getKey(Dummy *) const;
template void * hkMapBase<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations>::getMemStart() const;
template int hkMapBase<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations>::getSize() const;
template unsigned int hkMapBase<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations>::getValue(Dummy *) const;
template hkBool hkMapBase<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations>::hasKey(hknpPairCollisionFilter::Key) const;
template struct Emit<unsigned int (*)(hknpPairCollisionFilter::Key, unsigned int), &hknpPairCollisionFilter::MapOperations::hash>;
template unsigned int hkMap<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations, hkContainerHeapAllocator>::insert(hknpPairCollisionFilter::Key, unsigned int);
template struct Emit<void (*)(hknpPairCollisionFilter::Key &), &hknpPairCollisionFilter::MapOperations::invalidate>;
template unsigned int hkMapBase<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations>::isPower2(unsigned int);
template hkBool hkMapBase<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations>::isValid(Dummy *) const;
template void hkMap<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations, hkContainerHeapAllocator>::reserve(int);
template void hkMapBase<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations>::setValue(Dummy *, unsigned int);
template hknpCollisionFilter const * hkRefPtr<hknpCollisionFilter const>::val() const;
template hkBool hkMapBase<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations>::wasReallocated() const;
