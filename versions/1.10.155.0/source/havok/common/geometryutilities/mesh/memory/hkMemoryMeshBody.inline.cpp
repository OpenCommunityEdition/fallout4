// The inline functions and templates of headers that the original's compiler wrote out for hkMemoryMeshBody.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMeshBody;
class __declspec(dllexport) hkIndexedTransformSet;
class __declspec(dllexport) hkMemoryMeshBody;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/mesh/hkmeshbody.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h"
#include "havok/common/geometryutilities/mesh/indexedtransformset/hkindexedtransformset.h"
#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshbody.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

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

template void hkArrayUtil::construct<hkMeshVertexBuffer *>(hkMeshVertexBuffer **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkMeshVertexBuffer *>(hkMeshVertexBuffer **, int, hkMeshVertexBuffer *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkMeshVertexBuffer *>(hkMeshVertexBuffer **, int, hkTrait::TraitBool<1>);
template hkMeshVertexBuffer ** hkAllocateStack<hkMeshVertexBuffer *>(int, char const *);
template void hkDeallocateStack<hkMeshVertexBuffer *>(hkMeshVertexBuffer **, int);
template void hkReferencedObject::removeReferences<hkMeshVertexBuffer>(hkMeshVertexBuffer const *const *, int, int);
template hkArray<hkMeshVertexBuffer *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkMeshVertexBuffer *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkMeshVertexBuffer *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkMeshVertexBuffer *>::hkArrayBase();
template hkLocalArray<hkMeshVertexBuffer *>::hkLocalArray(int);
template hkRefPtr<hkMeshShape const>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkMeshShape const>::hkRefPtr();
template hkRefPtr<hkIndexedTransformSet>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkIndexedTransformSet>::hkRefPtr();
template hkArray<hkMeshVertexBuffer *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkMeshVertexBuffer *>::~hkArrayBase();
template hkLocalArray<hkMeshVertexBuffer *>::~hkLocalArray();
template hkRefPtr<hkMeshShape const>::~hkRefPtr();
template hkRefPtr<hkIndexedTransformSet>::~hkRefPtr();
template void hkRefPtr<hkMeshShape const>::operator=(hkMeshShape const *);
template void hkRefPtr<hkIndexedTransformSet>::operator=(hkIndexedTransformSet *);
template hkMeshVertexBuffer *& hkArrayBase<hkMeshVertexBuffer *>::operator[](int);
template struct EmitConversion<hkRefPtr<hkMeshShape const>, hkMeshShape const *>;
template struct EmitConversion<hkRefPtr<hkIndexedTransformSet>, hkIndexedTransformSet *>;
template hkIndexedTransformSet * hkRefPtr<hkIndexedTransformSet>::operator->() const;
template void hkArrayBase<hkMeshVertexBuffer *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkMeshVertexBuffer *>::_pushBack(hkMemoryAllocator &, hkMeshVertexBuffer *const &);
template hkResult hkArrayBase<hkMeshVertexBuffer *>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkMeshVertexBuffer *>::_setSize(hkMemoryAllocator &, int);
template hkMeshVertexBuffer ** hkArrayBase<hkMeshVertexBuffer *>::begin();
template hkMeshBoneIndexMapping const * hkArrayBase<hkMeshBoneIndexMapping>::begin() const;
template void hkArrayBase<hkMeshVertexBuffer *>::clear();
template void hkArray<hkMeshVertexBuffer *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkMeshVertexBuffer *>::getCapacity() const;
template struct Emit<const hkArray<hkMeshBoneIndexMapping, hkContainerHeapAllocator> & (hkIndexedTransformSet::*)() const, &hkIndexedTransformSet::getIndexMappings>;
template int hkArrayBase<hkMeshVertexBuffer *>::getSize() const;
template int hkArrayBase<hkMeshVertexBuffer *>::indexOf(hkMeshVertexBuffer *const &, int, int) const;
template void hkArray<hkMeshVertexBuffer *, hkContainerHeapAllocator>::pushBack(hkMeshVertexBuffer *const &);
template void hkArray<hkMeshVertexBuffer *, hkContainerHeapAllocator>::setSize(int);
template hkMeshShape const * hkRefPtr<hkMeshShape const>::val() const;
template hkIndexedTransformSet * hkRefPtr<hkIndexedTransformSet>::val() const;
template hkBool hkLocalArray<hkMeshVertexBuffer *>::wasReallocated() const;
