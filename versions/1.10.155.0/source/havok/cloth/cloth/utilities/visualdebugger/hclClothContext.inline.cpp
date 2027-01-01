// The inline functions and templates of headers that the original's compiler wrote out for hclClothContext.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/cloth/cloth/utilities/visualdebugger/hclclothcontext.h"
#include "havok/source/cloth/cloth/world/hclworld.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
template void hkArrayUtil::constructWithCopy<hclClothContextWorldListener *>(hclClothContextWorldListener **, int, hclClothContextWorldListener *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hclWorld *>(hclWorld **, int, hclWorld *const &, hkTrait::TraitBool<1>);
template hclClothContextWorldListener *& hkArrayBase<hclClothContextWorldListener *>::operator[](int);
template void hkArrayBase<hclClothContextWorldListener *>::_pushBack(hkMemoryAllocator &, hclClothContextWorldListener *const &);
template void hkArrayBase<hclWorld *>::_pushBack(hkMemoryAllocator &, hclWorld *const &);
template int hkArrayBase<hclClothContextWorldListener *>::getSize() const;
template int hkArrayBase<hclClothContextWorldListener *>::indexOf(hclClothContextWorldListener *const &, int, int) const;
template int hkArrayBase<hclWorld *>::indexOf(hclWorld *const &, int, int) const;
template void hkArray<hclClothContextWorldListener *, hkContainerHeapAllocator>::pushBack(hclClothContextWorldListener *const &);
template void hkArray<hclWorld *, hkContainerHeapAllocator>::pushBack(hclWorld *const &);
template void hkArrayBase<hclClothContextWorldListener *>::removeAt(int);
template void hkArrayBase<hclWorld *>::removeAt(int);
#endif
