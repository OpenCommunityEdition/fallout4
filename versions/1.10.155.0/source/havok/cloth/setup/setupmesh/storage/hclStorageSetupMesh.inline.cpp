// The inline functions and templates of headers that the original's compiler wrote out for hclStorageSetupMesh.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclStorageSetupMesh;
class __declspec(dllexport) hclStorageSetupMeshSection;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;













template hkArray<hclStorageSetupMeshSection *, hkContainerHeapAllocator>::hkArray();




template hkArrayBase<hclStorageSetupMeshSection *>::hkArrayBase();










template hclStorageSetupMeshSection *& hkArrayBase<hclStorageSetupMeshSection *>::operator[](int);
template hclStorageSetupMeshSection *const & hkArrayBase<hclStorageSetupMeshSection *>::operator[](int) const;









template void hkArrayBase<hclStorageSetupMeshSection *>::_pushBack(hkMemoryAllocator &, hclStorageSetupMeshSection *const &);













template int hkArrayBase<hclStorageSetupMeshSection *>::getSize() const;





template void hkArray<hclStorageSetupMeshSection *, hkContainerHeapAllocator>::pushBack(hclStorageSetupMeshSection *const &);






