// The inline functions and templates of headers that the original's compiler wrote out for hkpSaveContactPointsUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpSerializedTrack1nInfo;
class __declspec(dllexport) hkpSerializedAgentNnEntry;
class __declspec(dllexport) hkpSerializedSubTrack1nInfo;

#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/physics/contactpoint/hkcontactpoint.h"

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









template hkArray<hkpSerializedSubTrack1nInfo *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkContactPoint, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkpSerializedSubTrack1nInfo *>::hkArrayBase();
template hkArrayBase<hkContactPoint>::hkArrayBase();

template hkArray<hkpSerializedSubTrack1nInfo *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkContactPoint, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkpSerializedSubTrack1nInfo *>::~hkArrayBase();
template hkArrayBase<hkContactPoint>::~hkArrayBase();



template hkpSerializedSubTrack1nInfo *const & hkArrayBase<hkpSerializedSubTrack1nInfo *>::operator[](int) const;

template void hkArrayBase<hkpSerializedSubTrack1nInfo *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkContactPoint>::_clearAndDeallocate(hkMemoryAllocator &);



template hkResult hkArrayBase<hkContactPoint>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkContactPoint>::_setSize(hkMemoryAllocator &, int);

template hkContactPoint * hkArrayBase<hkContactPoint>::begin();
template hkContactPoint const * hkArrayBase<hkContactPoint>::begin() const;
template void hkArrayBase<hkpSerializedSubTrack1nInfo *>::clear();
template void hkArrayBase<hkContactPoint>::clear();
template void hkArray<hkpSerializedSubTrack1nInfo *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkContactPoint, hkContainerHeapAllocator>::clearAndDeallocate();


template int hkArrayBase<hkpSerializedSubTrack1nInfo *>::getCapacity() const;
template int hkArrayBase<hkContactPoint>::getCapacity() const;

template int hkArrayBase<hkpSerializedSubTrack1nInfo *>::getSize() const;


template void hkArray<hkpSerializedSubTrack1nInfo *, hkContainerHeapAllocator>::pushBack(hkpSerializedSubTrack1nInfo *const &);
template void hkArray<hkContactPoint, hkContainerHeapAllocator>::setSize(int);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(hkpSaveContactPointsUtil::EntitySelector *p) { p->hkpSaveContactPointsUtil::EntitySelector::~EntitySelector(); }
#pragma inline_depth()
