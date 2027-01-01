// The inline functions and templates of headers that the original's compiler wrote out for hkpPhysicsMigrationUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/serialize/resourcedatabase/hkresourcehandle.h"
#include "havok/geometry/collide/shapes/hkcdshape.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/serialize/util/hkrootlevelcontainer.h"
#endif

#ifdef BETAVERSION
template void hkArrayUtil::constructWithCopy<hkResourceHandle *>(hkResourceHandle **, int, hkResourceHandle *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkResourceContainer *>(hkResourceContainer **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkResourceHandle *>(hkResourceHandle **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkRootLevelContainer::NamedVariant>(hkRootLevelContainer::NamedVariant *, int, hkTrait::TraitBool<0>);
template hkArray<char, hkContainerHeapAllocator>::hkArray<char, hkContainerHeapAllocator>();
template hkArray<hkResourceContainer *, hkContainerHeapAllocator>::hkArray<hkResourceContainer *, hkContainerHeapAllocator>();
template hkArray<hkResourceHandle *, hkContainerHeapAllocator>::hkArray<hkResourceHandle *, hkContainerHeapAllocator>();
template hkArrayBase<char>::hkArrayBase<char>();
template hkArrayBase<hkResourceContainer *>::hkArrayBase<hkResourceContainer *>();
template hkArrayBase<hkResourceHandle *>::hkArrayBase<hkResourceHandle *>();
template hkRefPtr<hkReferencedObject>::hkRefPtr(hkRefPtr<hkReferencedObject> const &);
template hkArray<char, hkContainerHeapAllocator>::~hkArray<char, hkContainerHeapAllocator>();
template hkArray<hkResourceContainer *, hkContainerHeapAllocator>::~hkArray<hkResourceContainer *, hkContainerHeapAllocator>();
template hkArray<hkResourceHandle *, hkContainerHeapAllocator>::~hkArray<hkResourceHandle *, hkContainerHeapAllocator>();
template hkArrayBase<hkResourceContainer *>::~hkArrayBase<hkResourceContainer *>();
template hkArrayBase<hkResourceHandle *>::~hkArrayBase<hkResourceHandle *>();
template hkBool hkEnum<hkcdShapeType::ShapeTypeEnum, unsigned char>::operator!=(hkcdShapeType::ShapeTypeEnum) const;
template hkResourceContainer *& hkArrayBase<hkResourceContainer *>::operator[](int);
template hkResourceHandle *& hkArrayBase<hkResourceHandle *>::operator[](int);
template hkRootLevelContainer::NamedVariant & hkArrayBase<hkRootLevelContainer::NamedVariant>::operator[](int);
template hkRootLevelContainer::NamedVariant const & hkArrayBase<hkRootLevelContainer::NamedVariant>::operator[](int) const;
template hkRefPtr<hkReferencedObject>::operator hkReferencedObject *() const;
template void hkArrayBase<hkResourceContainer *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkResourceHandle *>::_clearAndDeallocate(hkMemoryAllocator &);
template char * hkArrayBase<char>::begin();
template void hkArrayBase<hkResourceContainer *>::clear();
template void hkArrayBase<hkResourceHandle *>::clear();
template void hkArray<char, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkResourceContainer *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkResourceHandle *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkResourceContainer *>::getCapacity() const;
template int hkArrayBase<hkResourceHandle *>::getCapacity() const;
template int hkArrayBase<hkRootLevelContainer::NamedVariant>::getCapacity() const;
template int hkArrayBase<char>::getSize() const;
template int hkArrayBase<hkResourceContainer *>::getSize() const;
template int hkArrayBase<hkResourceHandle *>::getSize() const;
template int hkArrayBase<hkRootLevelContainer::NamedVariant>::getSize() const;
template void hkArray<hkResourceHandle *, hkContainerHeapAllocator>::pushBack(hkResourceHandle *const &);
template void hkArrayBase<hkRootLevelContainer::NamedVariant>::removeAt(int);
template hkReferencedObject * hkRefPtr<hkReferencedObject>::val() const;
#endif
