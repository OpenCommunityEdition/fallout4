// The inline functions and templates of headers that the original's compiler wrote out for hkDefaultCompoundMeshShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/mesh/hkmeshbody.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#endif

#ifdef BETAVERSION
template void hkArrayUtil::construct<hkMeshBody *>(hkMeshBody **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkMeshBody *>(hkMeshBody **, int, hkTrait::TraitBool<1>);
template hkMeshSectionCinfo const ** hkAllocateStack<hkMeshSectionCinfo const *>(int, char const *);
template hkMeshShape const ** hkAllocateStack<hkMeshShape const *>(int, char const *);
template hkMeshSectionCinfo * hkAllocateStack<hkMeshSectionCinfo>(int, char const *);
template void hkDeallocateStack<hkMeshSectionCinfo const *>(hkMeshSectionCinfo const **, int);
template void hkDeallocateStack<hkMeshShape const *>(hkMeshShape const **, int);
template void hkDeallocateStack<hkMeshSectionCinfo>(hkMeshSectionCinfo *, int);
template hkArray<hkMeshBody *, hkContainerHeapAllocator>::hkArray<hkMeshBody *, hkContainerHeapAllocator>();
template hkArrayBase<hkMeshBody *>::hkArrayBase<hkMeshBody *>();
template hkFixedArray<hkMeshSectionCinfo const *>::hkFixedArray<hkMeshSectionCinfo const *>();
template hkLocalArray<hkMeshShape const *>::hkLocalArray(int);
template hkLocalArray<hkMeshSectionCinfo>::hkLocalArray(int);
template hkLocalBuffer<hkMeshSectionCinfo const *>::hkLocalBuffer(int, char const *);
template hkPadSpu<hkMeshSectionCinfo const **>::hkPadSpu<hkMeshSectionCinfo const **>();
template hkArray<hkMeshBody *, hkContainerHeapAllocator>::~hkArray<hkMeshBody *, hkContainerHeapAllocator>();
template hkArrayBase<hkMeshBody *>::~hkArrayBase<hkMeshBody *>();
template hkLocalArray<hkMeshShape const *>::~hkLocalArray<hkMeshShape const *>();
template hkLocalBuffer<hkMeshSectionCinfo const *>::~hkLocalBuffer<hkMeshSectionCinfo const *>();
template void hkPadSpu<hkMeshSectionCinfo const **>::operator=(hkMeshSectionCinfo const **);
template hkMeshBody *& hkArrayBase<hkMeshBody *>::operator[](int);
template hkMeshSectionCinfo const *& hkFixedArray<hkMeshSectionCinfo const *>::operator[](int);
template hkPadSpu<hkMeshSectionCinfo const **>::operator hkMeshSectionCinfo const **() const;
template void hkArrayBase<hkMeshBody *>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkMeshBody *>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkMeshSectionCinfo>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkMeshBody *>::_setSize(hkMemoryAllocator &, int);
template hkMeshShape const ** hkArrayBase<hkMeshShape const *>::begin();
template hkMeshSectionCinfo * hkArrayBase<hkMeshSectionCinfo>::begin();
template hkMeshSectionCinfo const ** hkFixedArray<hkMeshSectionCinfo const *>::begin();
template void hkArrayBase<hkMeshBody *>::clear();
template void hkArray<hkMeshBody *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkMeshBody *>::getCapacity() const;
template int hkArrayBase<hkMeshBody *>::getSize() const;
template int hkArrayBase<hkMeshShape const *>::getSize() const;
template void hkArray<hkMeshBody *, hkContainerHeapAllocator>::setSize(int);
template hkMeshSectionCinfo const ** hkPadSpu<hkMeshSectionCinfo const **>::val() const;
template hkBool hkLocalArray<hkMeshShape const *>::wasReallocated() const;
template hkBool hkLocalArray<hkMeshSectionCinfo>::wasReallocated() const;
#endif
