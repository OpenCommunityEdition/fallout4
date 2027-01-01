// The inline functions and templates of headers that the original's compiler wrote out for hknpMaterialLibrary.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkSignal;
class __declspec(dllexport) hknpMaterialLibrary;
struct __declspec(dllexport) hkSlot;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hkptrandint.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hksignalslots.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkptrandint.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/base/types/hksignalslots.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterialid.h"
#include "havok/source/physics/physics/dynamics/material/hknpmateriallibrary.h"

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
template void hkArrayUtil::construct<hkFreeListArrayElement<hknpMaterial>>(hkFreeListArrayElement<hknpMaterial> *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkFreeListArrayElement<hknpMaterial>>(hkFreeListArrayElement<hknpMaterial> *, int, hkTrait::TraitBool<1>);
template hkArray<hkFreeListArrayElement<hknpMaterial>, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkFreeListArrayElement<hknpMaterial>>::hkArrayBase();
template hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations>::hkFreeListArray();
template hkPtrAndInt<hkSlot, unsigned int, 3>::hkPtrAndInt();
template hkSignal1<hknpMaterialId>::hkSignal1(char const *);
template hkArray<hkFreeListArrayElement<hknpMaterial>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkFreeListArrayElement<hknpMaterial>>::~hkArrayBase();
template hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations>::~hkFreeListArray();
template hkSignal1<hknpMaterialId>::~hkSignal1();
template hkFreeListArrayElement<hknpMaterial> & hkArrayBase<hkFreeListArrayElement<hknpMaterial>>::operator[](int);
template hknpMaterial & hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations>::operator[](hknpMaterialId);
template struct EmitConversion<hkRefPtr<hknpRefMaterial>, hknpRefMaterial *>;
template hknpRefMaterial * hkRefPtr<hknpRefMaterial>::operator->() const;
template void hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations>::_clear(hkTrait::TraitBool<1>);
template void hkArrayBase<hkFreeListArrayElement<hknpMaterial>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkSignal1<hknpMaterialId>::_fire(hknpMaterialId);
template unsigned int hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations>::_isAllocated(hknpMaterialId, hkTrait::TraitBool<1>) const;
template hkResult hkArrayBase<hkFreeListArrayElement<hknpMaterial>>::_reserveExactly(hkMemoryAllocator &, int);
template hknpMaterialId hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations>::allocate(hknpMaterial const &);
template void hkArrayBase<hkFreeListArrayElement<hknpMaterial>>::clear();
template void hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations>::clear();
template void hkArray<hkFreeListArrayElement<hknpMaterial>, hkContainerHeapAllocator>::clearAndDeallocate();
template hkFreeListArrayElement<hknpMaterial> * hkArrayBase<hkFreeListArrayElement<hknpMaterial>>::expandByUnchecked(int);
template void hkSignal1<hknpMaterialId>::fire(hknpMaterialId);
template int hkArrayBase<hkFreeListArrayElement<hknpMaterial>>::getCapacity() const;
template int hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations>::getCapacity() const;
template struct Emit<unsigned int (*)(const hknpMaterial &), &hknpMaterial::FreeListArrayOperations::getNext>;
template int hkArrayBase<hkFreeListArrayElement<hknpMaterial>>::getSize() const;
template hkArray<hknpMaterial, hkContainerHeapAllocator> const & hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations>::getStorage() const;
template unsigned int hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations>::isAllocated(hknpMaterialId) const;
template struct Emit<unsigned int (*)(const hknpMaterial &), &hknpMaterial::FreeListArrayOperations::isEmpty>;
template bool hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>::isValid() const;
template void hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations>::release(hknpMaterialId);
template hkResult hkArray<hkFreeListArrayElement<hknpMaterial>, hkContainerHeapAllocator>::reserveExactly(int);
template struct Emit<void (*)(hknpMaterial &, unsigned int), &hknpMaterial::FreeListArrayOperations::setEmpty>;
template void hkPtrAndInt<hkSlot, unsigned int, 3>::setInt(unsigned int);
template hknpRefMaterial * hkRefPtr<hknpRefMaterial>::val() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hknpMaterialLibrary::MaterialAddedSignal(); }
void EmitCall2(void *p) { ::new (p) hknpMaterialLibrary::MaterialModifiedSignal(); }
void EmitCall3(void *p) { ::new (p) hknpMaterialLibrary::MaterialRemovedSignal(); }
#pragma inline_depth()
