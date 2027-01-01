// The inline functions and templates of headers that the original's compiler wrote out for hknpPhysicsSceneData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpRefWorldCinfo;
class __declspec(dllexport) hknpPhysicsSceneData;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/extensions/physicssystem/hknpphysicsscenedata.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/extensions/physicssystem/hknpphysicssystem.h"

template void hkArrayUtil::construct<hkRefPtr<hknpPhysicsSystemData>>(hkRefPtr<hknpPhysicsSystemData> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefPtr<hknpPhysicsSystemData>>(hkRefPtr<hknpPhysicsSystemData> *, int, hkTrait::TraitBool<0>);
template hkArray<hkRefPtr<hknpPhysicsSystemData>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hknpPhysicsSystemData>, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkRefPtr<hknpPhysicsSystemData>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hknpPhysicsSystemData>>::hkArrayBase();
template hkArray<hkRefPtr<hknpPhysicsSystemData>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkRefPtr<hknpPhysicsSystemData>>::~hkArrayBase();
template void hkRefPtr<hknpPhysicsSystemData>::operator delete(void *, unsigned __int64);
template hkRefPtr<hknpPhysicsSystemData> & hkArrayBase<hkRefPtr<hknpPhysicsSystemData>>::operator[](int);
template hkRefPtr<hknpPhysicsSystemData> const & hkArrayBase<hkRefPtr<hknpPhysicsSystemData>>::operator[](int) const;
template void hkArrayBase<hkRefPtr<hknpPhysicsSystemData>>::_clearAndDeallocate(hkMemoryAllocator &);
template hkRefPtr<hknpPhysicsSystemData> & hkArrayBase<hkRefPtr<hknpPhysicsSystemData>>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hknpPhysicsSystemData>>::clear();
template void hkArray<hkRefPtr<hknpPhysicsSystemData>, hkContainerHeapAllocator>::clearAndDeallocate();
template hkRefPtr<hknpPhysicsSystemData> & hkArray<hkRefPtr<hknpPhysicsSystemData>, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkRefPtr<hknpPhysicsSystemData>>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hknpPhysicsSystemData>>::getSize() const;
template void hkArrayBase<hkRefPtr<hkReferencedObject const>>::removeAt(int);

#ifdef BETAVERSION
template hknpPhysicsSystemData * hkRefPtr<hknpPhysicsSystemData>::operator->() const;
#endif
