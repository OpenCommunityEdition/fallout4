// The inline functions and templates of headers that the original's compiler wrote out for hkbGeneratorPartitionInfo.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbGeneratorPartitionInfo;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/bitfield/hkbitfield.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorpartitioninfo.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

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

int (*phkMath_countBitsSet)(unsigned int) = &hkMath::countBitsSet;
unsigned int (*phkBitFieldImpl_op_and)(unsigned int, unsigned int) = &hkBitFieldImpl::op_and;
unsigned int (*phkBitFieldImpl_op_or)(unsigned int, unsigned int) = &hkBitFieldImpl::op_or;
void (*phkBitFieldImpl_inplaceBitwiseOp_hkBitFieldStorage_hkArray_unsigned_int_hkContainerHeapAllocator_hkBitFieldStorage_hkArray_unsigned_int_hkContainerHeapAllocator_unsigned_int___cdecl_unsigned_int_unsigned_int)(hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > &, const hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > &, unsigned int (*)(unsigned int, unsigned int)) = &hkBitFieldImpl::inplaceBitwiseOp<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> >, hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> >, unsigned int (__cdecl*)(unsigned int, unsigned int)>;
template void hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::andWith<hkBitFieldStorage<hkLocalArray<unsigned int>>>(hkBitFieldBase<hkBitFieldStorage<hkLocalArray<unsigned int>>> const &);
template void hkBitFieldBase<hkBitFieldStorage<hkLocalArray<unsigned int>>>::assignAll<0>();
template void hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::orWith<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>(hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>> const &);
template hkFixedArray<short>::hkFixedArray();
template hkLocalBuffer<short>::hkLocalBuffer(int, char const *);
template hkPadSpu<short *>::hkPadSpu();
template hkLocalBuffer<short>::~hkLocalBuffer();
template void hkPadSpu<short *>::operator=(short *);
template hkaSkeleton::Partition const & hkArrayBase<hkaSkeleton::Partition>::operator[](int) const;
template short & hkFixedArray<short>::operator[](int);
template struct EmitConversion<hkPadSpu<short *>, short *>;
template short * hkFixedArray<short>::begin();
template struct Emit<short (hkaSkeleton::Partition::*)() const, &hkaSkeleton::Partition::getEndBoneIndex>;
template int hkBitFieldBase<hkBitFieldStorage<hkLocalArray<unsigned int>>>::getNumWords() const;
template int hkBitFieldBase<hkBitFieldStorage<hkLocalArray<unsigned int>>>::getOffset() const;
template unsigned int const * hkBitFieldBase<hkBitFieldStorage<hkLocalArray<unsigned int>>>::getWords() const;
template short * hkPadSpu<short *>::val() const;

template short * hkAllocateStack<short>(int, char const *);
template void hkDeallocateStack<short>(short *, int);
template int hkArrayBase<hkaSkeleton::Partition>::getSize() const;
