// The inline functions and templates of headers that the original's compiler wrote out for hkDefaultCompoundMeshShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkDefaultCompoundMeshBody;
class __declspec(dllexport) hkDefaultCompoundMeshShape;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/mesh/hkmeshbody.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void hkArrayUtil::construct<hkMeshBody *>(hkMeshBody **, int, hkTrait::TraitBool<1>);

template void hkArrayUtil::destruct<hkMeshBody *>(hkMeshBody **, int, hkTrait::TraitBool<1>);

template hkMeshSectionCinfo const ** hkAllocateStack<hkMeshSectionCinfo const *>(int, char const *);
template hkMeshShape const ** hkAllocateStack<hkMeshShape const *>(int, char const *);
template hkMeshSectionCinfo * hkAllocateStack<hkMeshSectionCinfo>(int, char const *);
template void hkDeallocateStack<hkMeshSectionCinfo const *>(hkMeshSectionCinfo const **, int);
template void hkDeallocateStack<hkMeshShape const *>(hkMeshShape const **, int);
template void hkDeallocateStack<hkMeshSectionCinfo>(hkMeshSectionCinfo *, int);
template hkArray<hkMeshBody *, hkContainerHeapAllocator>::hkArray();

template hkArrayBase<hkMeshBody *>::hkArrayBase();

template hkFixedArray<hkMeshSectionCinfo const *>::hkFixedArray();
template hkLocalArray<hkMeshShape const *>::hkLocalArray(int);
template hkLocalArray<hkMeshSectionCinfo>::hkLocalArray(int);
template hkLocalBuffer<hkMeshSectionCinfo const *>::hkLocalBuffer(int, char const *);
template hkPadSpu<hkMeshSectionCinfo const **>::hkPadSpu();
template hkArray<hkMeshBody *, hkContainerHeapAllocator>::~hkArray();

template hkArrayBase<hkMeshBody *>::~hkArrayBase();

template hkLocalArray<hkMeshShape const *>::~hkLocalArray();
template hkLocalArray<hkMeshSectionCinfo>::~hkLocalArray();
template hkLocalBuffer<hkMeshSectionCinfo const *>::~hkLocalBuffer();
template void hkPadSpu<hkMeshSectionCinfo const **>::operator=(hkMeshSectionCinfo const **);
template hkMeshBody *& hkArrayBase<hkMeshBody *>::operator[](int);

template hkMeshSectionCinfo const *& hkFixedArray<hkMeshSectionCinfo const *>::operator[](int);
template struct EmitConversion<hkPadSpu<hkMeshSectionCinfo const **>, hkMeshSectionCinfo const **>;
template void hkArrayBase<hkMeshBody *>::_clearAndDeallocate(hkMemoryAllocator &);


template void hkArrayBase<hkMatrix4f>::_insertAt(hkMemoryAllocator &, int, hkMatrix4f const *, int);
template hkResult hkArrayBase<hkMeshBody *>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkMeshSectionCinfo>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkMeshBody *>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkMeshSectionCinfo>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkMatrix4f>::_spliceInto(hkMemoryAllocator &, int, int, hkMatrix4f const *, int);
template hkMeshShape const ** hkArrayBase<hkMeshShape const *>::begin();
template hkMeshSectionCinfo * hkArrayBase<hkMeshSectionCinfo>::begin();
template hkMeshSectionCinfo const ** hkFixedArray<hkMeshSectionCinfo const *>::begin();
template void hkArrayBase<hkMeshBody *>::clear();

template void hkArray<hkMeshBody *, hkContainerHeapAllocator>::clearAndDeallocate();


template int hkArrayBase<hkMeshBody *>::getCapacity() const;

template int hkArrayBase<hkMeshBody *>::getSize() const;
template int hkArrayBase<hkMeshShape const *>::getSize() const;

template void hkArray<hkMatrix4f, hkContainerHeapAllocator>::insertAt(int, hkMatrix4f const *, int);
template hkBool hkArrayBase<hkMatrix4f>::isEmpty() const;
template hkResult hkArray<hkMatrix4f, hkContainerHeapAllocator>::reserve(int);
template void hkArray<hkMeshBody *, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkMeshSectionCinfo, hkContainerHeapAllocator>::setSize(int);
template hkMeshSectionCinfo const ** hkPadSpu<hkMeshSectionCinfo const **>::val() const;
template hkBool hkLocalArray<hkMeshShape const *>::wasReallocated() const;
template hkBool hkLocalArray<hkMeshSectionCinfo>::wasReallocated() const;
