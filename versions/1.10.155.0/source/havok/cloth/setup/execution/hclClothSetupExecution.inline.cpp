// The inline functions and templates of headers that the original's compiler wrote out for hclClothSetupExecution.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclClothData;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/hclbufferdefinition.h"
#include "havok/source/cloth/cloth/cloth/hclclothdata.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothdata.h"
#include "havok/source/cloth/cloth/state/hclclothstate.h"
#include "havok/source/cloth/cloth/transformset/hcltransformsetdefinition.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkArray<hclBufferDefinition *, hkContainerHeapAllocator>::hkArray();
template hkArray<hclOperator *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclBufferDefinition *>::hkArrayBase();
template hkArrayBase<hclOperator *>::hkArrayBase();
template hkArray<hclBufferDefinition *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclOperator *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclBufferDefinition *>::~hkArrayBase();
template hkArrayBase<hclOperator *>::~hkArrayBase();
template hclBufferDefinition *& hkArrayBase<hclBufferDefinition *>::operator[](int);
template hclOperator *& hkArrayBase<hclOperator *>::operator[](int);
template struct EmitConversion<hkEnum<hclClothData::Platform, unsigned int>, hclClothData::Platform>;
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
template int hkArrayBase<hkReferencedObject const *>::indexOf(hkReferencedObject const *const &, int, int) const;
template hkBool hkArrayBase<hclOperator *>::isEmpty() const;
template void hkArray<hclBufferDefinition const *, hkContainerHeapAllocator>::pushBack(hclBufferDefinition const *const &);
template void hkArray<hclClothState const *, hkContainerHeapAllocator>::pushBack(hclClothState const *const &);
template void hkArray<hclSimClothData const *, hkContainerHeapAllocator>::pushBack(hclSimClothData const *const &);
template void hkArray<hclTransformSetDefinition const *, hkContainerHeapAllocator>::pushBack(hclTransformSetDefinition const *const &);
