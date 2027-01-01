// The inline functions and templates of headers that the original's compiler wrote out for hclClothSetupExecution.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/hclbufferdefinition.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/cloth/cloth/state/hclclothstate.h"
#include "havok/source/cloth/cloth/transformset/hcltransformsetdefinition.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
template hkArray<hclBufferDefinition *, hkContainerHeapAllocator>::hkArray<hclBufferDefinition *, hkContainerHeapAllocator>();
template hkArray<hclOperator *, hkContainerHeapAllocator>::hkArray<hclOperator *, hkContainerHeapAllocator>();
template hkArrayBase<hclBufferDefinition *>::hkArrayBase<hclBufferDefinition *>();
template hkArrayBase<hclOperator *>::hkArrayBase<hclOperator *>();
template hkArray<hclBufferDefinition *, hkContainerHeapAllocator>::~hkArray<hclBufferDefinition *, hkContainerHeapAllocator>();
template hkArray<hclOperator *, hkContainerHeapAllocator>::~hkArray<hclOperator *, hkContainerHeapAllocator>();
template hkArrayBase<hclBufferDefinition *>::~hkArrayBase<hclBufferDefinition *>();
template hkArrayBase<hclOperator *>::~hkArrayBase<hclOperator *>();
template hclBufferDefinition *& hkArrayBase<hclBufferDefinition *>::operator[](int);
template hclOperator *& hkArrayBase<hclOperator *>::operator[](int);
template void hkArrayBase<hclBufferDefinition *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclOperator *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclBufferDefinition const *>::_pushBack(hkMemoryAllocator &, hclBufferDefinition const *const &);
template void hkArrayBase<hclClothState const *>::_pushBack(hkMemoryAllocator &, hclClothState const *const &);
template void hkArrayBase<hclTransformSetDefinition const *>::_pushBack(hkMemoryAllocator &, hclTransformSetDefinition const *const &);
template void hkArrayBase<hclBufferDefinition *>::clear();
template void hkArrayBase<hclOperator *>::clear();
template void hkArray<hclBufferDefinition *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclOperator *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclBufferDefinition *>::getCapacity() const;
template int hkArrayBase<hclOperator *>::getCapacity() const;
template int hkArrayBase<hclBufferDefinition *>::getSize() const;
template int hkArrayBase<hclOperator *>::getSize() const;
template hkBool hkArrayBase<hclOperator *>::isEmpty() const;
template void hkArray<hclBufferDefinition const *, hkContainerHeapAllocator>::pushBack(hclBufferDefinition const *const &);
template void hkArray<hclClothState const *, hkContainerHeapAllocator>::pushBack(hclClothState const *const &);
template void hkArray<hclTransformSetDefinition const *, hkContainerHeapAllocator>::pushBack(hclTransformSetDefinition const *const &);
#endif
