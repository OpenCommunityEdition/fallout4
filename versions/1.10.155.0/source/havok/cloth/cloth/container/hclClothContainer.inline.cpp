// The inline functions and templates of headers that the original's compiler wrote out for hclClothContainer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hclClothContainer;

#include "havok/cloth/cloth/container/hclclothcontainer.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/cloth/cloth/cloth/hclclothdata.h"
#include "havok/source/cloth/cloth/collide/hclcollidable.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

template void hkArrayUtil::destruct<hkRefPtr<hclClothData>>(hkRefPtr<hclClothData> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefPtr<hclCollidable>>(hkRefPtr<hclCollidable> *, int, hkTrait::TraitBool<0>);
template hkArray<hkRefPtr<hclClothData>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hclClothData>, hkContainerHeapAllocator>::hkArray();
template hkArray<hkRefPtr<hclCollidable>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hclCollidable>, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkRefPtr<hclClothData>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hclClothData>>::hkArrayBase();
template hkArrayBase<hkRefPtr<hclCollidable>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hclCollidable>>::hkArrayBase();
template hkArray<hkRefPtr<hclClothData>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkRefPtr<hclCollidable>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkRefPtr<hclClothData>>::~hkArrayBase();
template hkArrayBase<hkRefPtr<hclCollidable>>::~hkArrayBase();
template hkRefPtr<hclCollidable>::~hkRefPtr();
template void hkRefPtr<hclCollidable>::operator delete(void *, unsigned __int64);
template void hkArrayBase<hkRefPtr<hclClothData>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hclCollidable>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hclClothData>>::clear();
template void hkArrayBase<hkRefPtr<hclCollidable>>::clear();
template void hkArray<hkRefPtr<hclClothData>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRefPtr<hclCollidable>, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkRefPtr<hclClothData>>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hclCollidable>>::getCapacity() const;
