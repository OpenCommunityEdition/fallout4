// The inline functions and templates of headers that the original's compiler wrote out for hkMemoryMeshShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMeshShape;
class __declspec(dllexport) hkMemoryMeshShape;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h"
#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshshape.h"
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

template void hkArrayUtil::construct<hkMemoryMeshShape::Section>(hkMemoryMeshShape::Section *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkMemoryMeshShape::Section>(hkMemoryMeshShape::Section *, int, hkTrait::TraitBool<0>);
template hkArray<hkMemoryMeshShape::Section, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkMemoryMeshShape::Section, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkMemoryMeshShape::Section>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkMemoryMeshShape::Section>::hkArrayBase();
template hkRefPtr<hkMeshMaterial>::hkRefPtr(hkMeshMaterial *);
template hkRefPtr<hkMeshVertexBuffer>::hkRefPtr(hkRefPtr<hkMeshVertexBuffer> const &);
template hkRefPtr<hkMeshVertexBuffer>::hkRefPtr(hkMeshVertexBuffer *);
template hkArray<hkMemoryMeshShape::Section, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkMemoryMeshShape::Section>::~hkArrayBase();
template void hkRefPtr<hkMeshMaterial>::operator=(hkMeshMaterial *);
template void hkRefPtr<hkMeshVertexBuffer>::operator=(hkMeshVertexBuffer *);
template hkBool hkEnum<hkMeshSection::MeshSectionIndexType, unsigned char>::operator!=(hkMeshSection::MeshSectionIndexType) const;
template hkMemoryMeshShape::Section & hkArrayBase<hkMemoryMeshShape::Section>::operator[](int);
template struct EmitConversion<hkEnum<hkMeshSection::MeshSectionIndexType, unsigned char>, hkMeshSection::MeshSectionIndexType>;
template struct EmitConversion<hkEnum<hkMeshSection::PrimitiveType, unsigned char>, hkMeshSection::PrimitiveType>;
template struct EmitConversion<hkRefPtr<hkMeshMaterial>, hkMeshMaterial *>;
template struct EmitConversion<hkRefPtr<hkMeshVertexBuffer>, hkMeshVertexBuffer *>;
template void hkArrayBase<hkMemoryMeshShape::Section>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkMemoryMeshShape::Section>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkMemoryMeshShape::Section>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkMemoryMeshShape::Section>::clear();
template void hkArray<hkMemoryMeshShape::Section, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkMemoryMeshShape::Section>::getCapacity() const;
template int hkArrayBase<hkMemoryMeshShape::Section>::getSize() const;
template void hkArray<hkMemoryMeshShape::Section, hkContainerHeapAllocator>::setSize(int);
template hkMeshMaterial * hkRefPtr<hkMeshMaterial>::val() const;
template hkMeshVertexBuffer * hkRefPtr<hkMeshVertexBuffer>::val() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hkMemoryMeshShape::Section(); }
#pragma inline_depth()
