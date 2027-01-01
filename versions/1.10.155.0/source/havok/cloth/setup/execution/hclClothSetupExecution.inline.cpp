// The inline functions and templates of headers that the original's compiler wrote out for hclClothSetupExecution.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclClothData;

#include "havok/cloth/setup/cloth/hclclothsetupobject.h"
#include "havok/cloth/setup/setupmesh/hclsetupmeshsection.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/cloth/cloth/buffer/hclbufferdefinition.h"
#include "havok/source/cloth/cloth/cloth/hclclothdata.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothdata.h"
#include "havok/source/cloth/cloth/state/hclclothstate.h"
#include "havok/source/cloth/cloth/transformset/hcltransformsetdefinition.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template unsigned int hkPointerMap<hclBufferSetupObject const *, unsigned int, hkContainerHeapAllocator>::LoadCast<unsigned int>(unsigned __int64);
template unsigned int hkPointerMap<hclClothStateSetupObject const *, unsigned int, hkContainerHeapAllocator>::LoadCast<unsigned int>(unsigned __int64);
template unsigned int hkPointerMap<hclOperatorSetupObject const *, unsigned int, hkContainerHeapAllocator>::LoadCast<unsigned int>(unsigned __int64);
template unsigned int hkPointerMap<hclSimClothSetupObject const *, unsigned int, hkContainerHeapAllocator>::LoadCast<unsigned int>(unsigned __int64);
template unsigned int hkPointerMap<hclTransformSetSetupObject const *, unsigned int, hkContainerHeapAllocator>::LoadCast<unsigned int>(unsigned __int64);
template unsigned __int64 hkPointerMap<hclBufferSetupObject const *, unsigned int, hkContainerHeapAllocator>::StoreCast<unsigned int>(unsigned int);
template unsigned __int64 hkPointerMap<hclClothStateSetupObject const *, unsigned int, hkContainerHeapAllocator>::StoreCast<unsigned int>(unsigned int);
template unsigned __int64 hkPointerMap<hclOperatorSetupObject const *, unsigned int, hkContainerHeapAllocator>::StoreCast<unsigned int>(unsigned int);
template unsigned __int64 hkPointerMap<hclSimClothSetupObject const *, unsigned int, hkContainerHeapAllocator>::StoreCast<unsigned int>(unsigned int);
template unsigned __int64 hkPointerMap<hclTransformSetSetupObject const *, unsigned int, hkContainerHeapAllocator>::StoreCast<unsigned int>(unsigned int);
template unsigned __int64 hkPointerMap<hclBufferSetupObject const *, unsigned int, hkContainerHeapAllocator>::StoreCast<hclBufferSetupObject const *>(hclBufferSetupObject const *);
template unsigned __int64 hkPointerMap<hclClothStateSetupObject const *, unsigned int, hkContainerHeapAllocator>::StoreCast<hclClothStateSetupObject const *>(hclClothStateSetupObject const *);
template unsigned __int64 hkPointerMap<hclOperatorSetupObject const *, unsigned int, hkContainerHeapAllocator>::StoreCast<hclOperatorSetupObject const *>(hclOperatorSetupObject const *);
template unsigned __int64 hkPointerMap<hclSimClothSetupObject const *, unsigned int, hkContainerHeapAllocator>::StoreCast<hclSimClothSetupObject const *>(hclSimClothSetupObject const *);
template unsigned __int64 hkPointerMap<hclTransformSetSetupObject const *, unsigned int, hkContainerHeapAllocator>::StoreCast<hclTransformSetSetupObject const *>(hclTransformSetSetupObject const *);
template void hkArrayUtil::constructWithCopy<hclBufferDefinition const *>(hclBufferDefinition const **, int, hclBufferDefinition const *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hclClothState const *>(hclClothState const **, int, hclClothState const *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hclSimClothData const *>(hclSimClothData const **, int, hclSimClothData const *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hclTransformSetDefinition const *>(hclTransformSetDefinition const **, int, hclTransformSetDefinition const *const &, hkTrait::TraitBool<1>);

template void hkArrayUtil::destruct<hclBufferDefinition *>(hclBufferDefinition **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hclOperator *>(hclOperator **, int, hkTrait::TraitBool<1>);


template hkArray<hclBufferDefinition *, hkContainerHeapAllocator>::hkArray();
template hkArray<hclOperator *, hkContainerHeapAllocator>::hkArray();

template hkArrayBase<hclBufferDefinition *>::hkArrayBase();
template hkArrayBase<hclOperator *>::hkArrayBase();

template hkPointerMap<hclBufferSetupObject const *, unsigned int, hkContainerHeapAllocator>::hkPointerMap();
template hkPointerMap<hclClothStateSetupObject const *, unsigned int, hkContainerHeapAllocator>::hkPointerMap();
template hkPointerMap<hclOperatorSetupObject const *, unsigned int, hkContainerHeapAllocator>::hkPointerMap();
template hkPointerMap<hclSimClothSetupObject const *, unsigned int, hkContainerHeapAllocator>::hkPointerMap();
template hkPointerMap<hclTransformSetSetupObject const *, unsigned int, hkContainerHeapAllocator>::hkPointerMap();
template hkArray<hclBufferDefinition *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclOperator *, hkContainerHeapAllocator>::~hkArray();

template hkArrayBase<hclBufferDefinition *>::~hkArrayBase();
template hkArrayBase<hclOperator *>::~hkArrayBase();

template hkPointerMap<hclBufferSetupObject const *, unsigned int, hkContainerHeapAllocator>::~hkPointerMap();
template hkPointerMap<hclClothStateSetupObject const *, unsigned int, hkContainerHeapAllocator>::~hkPointerMap();
template hkPointerMap<hclOperatorSetupObject const *, unsigned int, hkContainerHeapAllocator>::~hkPointerMap();
template hkPointerMap<hclSimClothSetupObject const *, unsigned int, hkContainerHeapAllocator>::~hkPointerMap();
template hkPointerMap<hclTransformSetSetupObject const *, unsigned int, hkContainerHeapAllocator>::~hkPointerMap();



template hclBufferDefinition *& hkArrayBase<hclBufferDefinition *>::operator[](int);
template hclOperator *& hkArrayBase<hclOperator *>::operator[](int);
template hclBufferSetupObject const *const & hkArrayBase<hclBufferSetupObject const *>::operator[](int) const;
template hclTransformSetSetupObject const *const & hkArrayBase<hclTransformSetSetupObject const *>::operator[](int) const;

template struct EmitConversion<hkEnum<hclClothData::Platform, unsigned int>, hclClothData::Platform>;
template unsigned __int64 hkPointerMapCast<hclBufferSetupObject const *, unsigned __int64>::StoreCast(hclBufferSetupObject const *);
template unsigned __int64 hkPointerMapCast<hclClothStateSetupObject const *, unsigned __int64>::StoreCast(hclClothStateSetupObject const *);
template unsigned __int64 hkPointerMapCast<hclOperatorSetupObject const *, unsigned __int64>::StoreCast(hclOperatorSetupObject const *);
template unsigned __int64 hkPointerMapCast<hclSimClothSetupObject const *, unsigned __int64>::StoreCast(hclSimClothSetupObject const *);
template unsigned __int64 hkPointerMapCast<hclTransformSetSetupObject const *, unsigned __int64>::StoreCast(hclTransformSetSetupObject const *);
template void hkArrayBase<hclBufferDefinition *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclOperator *>::_clearAndDeallocate(hkMemoryAllocator &);

template void hkArrayBase<hclBufferDefinition const *>::_pushBack(hkMemoryAllocator &, hclBufferDefinition const *const &);
template void hkArrayBase<hclClothState const *>::_pushBack(hkMemoryAllocator &, hclClothState const *const &);
template void hkArrayBase<hclSimClothData const *>::_pushBack(hkMemoryAllocator &, hclSimClothData const *const &);
template void hkArrayBase<hclTransformSetDefinition const *>::_pushBack(hkMemoryAllocator &, hclTransformSetDefinition const *const &);

template void hkArrayBase<hclBufferDefinition *>::clear();
template void hkArrayBase<hclOperator *>::clear();

template void hkArray<hclBufferDefinition *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclOperator *, hkContainerHeapAllocator>::clearAndDeallocate();

template int hkArrayBase<hclBufferDefinition *>::getCapacity() const;
template int hkArrayBase<hclOperator *>::getCapacity() const;

template int hkArrayBase<hclBufferDefinition *>::getSize() const;
template int hkArrayBase<hclOperator *>::getSize() const;

template unsigned int hkPointerMap<hclBufferSetupObject const *, unsigned int, hkContainerHeapAllocator>::getWithDefault(hclBufferSetupObject const *, unsigned int) const;
template unsigned int hkPointerMap<hclClothStateSetupObject const *, unsigned int, hkContainerHeapAllocator>::getWithDefault(hclClothStateSetupObject const *, unsigned int) const;
template unsigned int hkPointerMap<hclOperatorSetupObject const *, unsigned int, hkContainerHeapAllocator>::getWithDefault(hclOperatorSetupObject const *, unsigned int) const;
template unsigned int hkPointerMap<hclSimClothSetupObject const *, unsigned int, hkContainerHeapAllocator>::getWithDefault(hclSimClothSetupObject const *, unsigned int) const;
template unsigned int hkPointerMap<hclTransformSetSetupObject const *, unsigned int, hkContainerHeapAllocator>::getWithDefault(hclTransformSetSetupObject const *, unsigned int) const;
template int hkArrayBase<hkReferencedObject const *>::indexOf(hkReferencedObject const *const &, int, int) const;
template unsigned int hkPointerMap<hclBufferSetupObject const *, unsigned int, hkContainerHeapAllocator>::insert(hclBufferSetupObject const *, unsigned int);
template unsigned int hkPointerMap<hclClothStateSetupObject const *, unsigned int, hkContainerHeapAllocator>::insert(hclClothStateSetupObject const *, unsigned int);
template unsigned int hkPointerMap<hclOperatorSetupObject const *, unsigned int, hkContainerHeapAllocator>::insert(hclOperatorSetupObject const *, unsigned int);
template unsigned int hkPointerMap<hclSimClothSetupObject const *, unsigned int, hkContainerHeapAllocator>::insert(hclSimClothSetupObject const *, unsigned int);
template unsigned int hkPointerMap<hclTransformSetSetupObject const *, unsigned int, hkContainerHeapAllocator>::insert(hclTransformSetSetupObject const *, unsigned int);
template hkBool hkArrayBase<hclOperator *>::isEmpty() const;
template void hkArray<hclBufferDefinition const *, hkContainerHeapAllocator>::pushBack(hclBufferDefinition const *const &);
template void hkArray<hclClothState const *, hkContainerHeapAllocator>::pushBack(hclClothState const *const &);
template void hkArray<hclSimClothData const *, hkContainerHeapAllocator>::pushBack(hclSimClothData const *const &);
template void hkArray<hclTransformSetDefinition const *, hkContainerHeapAllocator>::pushBack(hclTransformSetDefinition const *const &);

