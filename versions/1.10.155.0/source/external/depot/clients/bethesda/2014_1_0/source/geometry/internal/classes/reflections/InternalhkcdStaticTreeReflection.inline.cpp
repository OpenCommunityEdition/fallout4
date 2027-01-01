// The inline functions and templates of headers that the original's compiler wrote out for InternalhkcdStaticTreeReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace hkcdStaticTree { class __declspec(dllexport) DefaultTreeStorage32; }
namespace hkcdStaticTree { class __declspec(dllexport) DefaultTreeStorage4; }
namespace hkcdStaticTree { class __declspec(dllexport) DefaultTreeStorage5; }
namespace hkcdStaticTree { class __declspec(dllexport) DynamicStorage32; }
namespace hkcdStaticTree { class __declspec(dllexport) DynamicStorage4; }
namespace hkcdStaticTree { class __declspec(dllexport) DefaultTreeStorage6; }

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictree.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hkcdStaticTree::CodecRaw>(hkcdStaticTree::CodecRaw *, int, hkTrait::TraitBool<1>);
template hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4>::DynamicStorage(hkFinishLoadedObjectFlag);
template hkcdStaticTree::DynamicStorage<hkcdStaticTree::CodecRaw>::DynamicStorage(hkFinishLoadedObjectFlag);
template hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage32>::Tree(hkFinishLoadedObjectFlag);
template hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::Tree(hkFinishLoadedObjectFlag);
template hkArray<hkcdStaticTree::Codec3Axis4, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkcdStaticTree::CodecRaw, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkcdStaticTree::Codec3Axis4>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkcdStaticTree::CodecRaw>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkcdStaticTree::DynamicStorage<hkcdStaticTree::CodecRaw>::~DynamicStorage();
template hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage32>::~Tree();
template hkArray<hkcdStaticTree::CodecRaw, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkcdStaticTree::CodecRaw>::~hkArrayBase();
template void * hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage32>::operator new(unsigned __int64, void *);
template void * hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::operator new(unsigned __int64, void *);
template void * hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::operator new(unsigned __int64, void *);
template void * hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::operator new(unsigned __int64, void *);
template void hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage32>::operator delete(void *, unsigned __int64);
template void hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::operator delete(void *, unsigned __int64);
template void hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::operator delete(void *, unsigned __int64);
template void hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::operator delete(void *, unsigned __int64);
template void hkArrayBase<hkcdStaticTree::CodecRaw>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkcdStaticTree::CodecRaw>::clear();
template void hkArray<hkcdStaticTree::CodecRaw, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkcdStaticTree::CodecRaw>::getCapacity() const;
