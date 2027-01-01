// The inline functions and templates of headers that the original's compiler wrote out for hkpEntity.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpMaterial;
class __declspec(dllexport) hkpCollidable;
class __declspec(dllexport) hkpLinkedCollidable;
class __declspec(dllexport) hkpBoxMotion;
class __declspec(dllexport) hkpEntity;
class __declspec(dllexport) hkpFixedRigidMotion;
class __declspec(dllexport) hkpThinBoxMotion;
class __declspec(dllexport) hkpWorldObject;

#include <new>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/array/hksmallarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/debugutil/determinismutil/hkcheckdeterminismutil.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics2012/dynamics/entity/hkpentity.local.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/debugutil/determinismutil/hkcheckdeterminismutil.h"
#include "havok/source/common/base/types/geometry/localframe/hklocalframe.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/base/types/properties/hksimpleproperty.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void hkCheckDeterminismUtil::checkMt<unsigned short>(int, unsigned short const &);
template void hkArrayUtil::construct<hkpConstraintInstance *>(hkpConstraintInstance **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkpConstraintInstance *>(hkpConstraintInstance **, int, hkTrait::TraitBool<1>);








template hkArray<hkpConstraintInstance *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkpConstraintInstance *>::hkArrayBase();
template hkRefPtr<hkLocalFrame>::hkRefPtr(hkFinishLoadedObjectFlag);





template hkArray<hkpConstraintInstance *, hkContainerHeapAllocator>::~hkArray();

template hkArray<hkSimpleProperty, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkpConstraintInstance *>::~hkArrayBase();

template hkArrayBase<hkSimpleProperty>::~hkArrayBase();
template hkpConstraintInstance *& hkArrayBase<hkpConstraintInstance *>::operator[](int);






template void hkArrayBase<hkpConstraintInstance *>::_clearAndDeallocate(hkMemoryAllocator &);

template void hkArrayBase<hkSimpleProperty>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkpConstraintInstance *>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkpConstraintInstance *>::_setSize(hkMemoryAllocator &, int);
template hkpConstraintInstance ** hkArrayBase<hkpConstraintInstance *>::begin();
template void hkArrayBase<hkpConstraintInstance *>::clear();

template void hkArrayBase<hkSimpleProperty>::clear();
template void hkArray<hkpConstraintInstance *, hkContainerHeapAllocator>::clearAndDeallocate();

template void hkArray<hkSimpleProperty, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkpConstraintInstance *>::getCapacity() const;






















template void hkArray<hkpConstraintInstance *, hkContainerHeapAllocator>::setSize(int);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkpEntity::SpuCollisionCallback(a0); }
#pragma inline_depth()
