// The inline functions and templates of headers that the original's compiler wrote out for CellHfCollision.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiQuaternion;
class __declspec(dllexport) NiRefObject;
class __declspec(dllexport) hkRefCountedProperties;
class __declspec(dllexport) hknpMaterial;
class __declspec(dllexport) hkHalf;
class __declspec(dllexport) NiCollisionObject;
struct __declspec(dllexport) hkContainerHeapAllocator;

#include "bscore/bstarray.h"
#include "bshavok/bhknpcollisionobject.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/base/types/properties/hkrefcountedproperties.h"
#include "havok/source/common/serialize/resource/hkobjectresource.h"
#include "havok/source/common/serialize/util/hkbuiltintyperegistry.h"
#include "havok/source/common/serialize/util/hkserializeutil.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionproperties.h"

template unsigned int BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::Add<bhkNPCollisionObject *>(bhkNPCollisionObject *);
template void BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::ConstructItems<bhkNPCollisionObject *>(unsigned int, unsigned int, bhkNPCollisionObject *);
template void hkArrayUtil::construct<hknpMaterial>(hknpMaterial *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkRefPtr<hkReferencedObject const>>(hkRefPtr<hkReferencedObject const> *, int, hkRefPtr<hkReferencedObject const> const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hknpMaterial>(hknpMaterial *, int, hknpMaterial const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<unsigned short>(unsigned short *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<unsigned int>(unsigned int *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkRefPtr<hkReferencedObject const>>(hkRefPtr<hkReferencedObject const> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpMaterial>(hknpMaterial *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpMotionProperties>(hknpMotionProperties *, int, hkTrait::TraitBool<0>);
template hkRefPtr<hkReferencedObject const> const * hkAddByteOffsetConst<hkRefPtr<hkReferencedObject const>>(hkRefPtr<hkReferencedObject const> const *, __int64);
template hknpMaterial const * hkAddByteOffsetConst<hknpMaterial>(hknpMaterial const *, __int64);
template void hkHalf::set<0>(float const &);
template BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<NiPointer<bhkNPCollisionObject>>::BSTArrayConstIterator(NiPointer<bhkNPCollisionObject> const *);
template BSTArrayIterator<NiPointer<bhkNPCollisionObject>>::BSTArrayIterator(NiPointer<bhkNPCollisionObject> *);
template NiPointer<bhkNPCollisionObject>::NiPointer(bhkNPCollisionObject *);
template hkArray<hkRefPtr<hkReferencedObject const>, hkContainerHeapAllocator>::hkArray<hkRefPtr<hkReferencedObject const>, hkContainerHeapAllocator>();
template hkArray<hknpMaterial, hkContainerHeapAllocator>::hkArray<hknpMaterial, hkContainerHeapAllocator>();
template hkArray<hknpMotionProperties, hkContainerHeapAllocator>::hkArray<hknpMotionProperties, hkContainerHeapAllocator>();
template hkArrayBase<hkRefPtr<hkReferencedObject const>>::hkArrayBase<hkRefPtr<hkReferencedObject const>>();
template hkArrayBase<hknpMaterial>::hkArrayBase<hknpMaterial>();
template hkArrayBase<hknpMotionProperties>::hkArrayBase<hknpMotionProperties>();
template hkFlags<hkSerializeUtil::LoadOptionBits, int>::hkFlags(int);
template hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>::hkHandle(int);
template hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>::hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>();
template hkRefPtr<hkReferencedObject const>::hkRefPtr(hkRefPtr<hkReferencedObject const> const &);
template hkRefPtr<hkReferencedObject const>::hkRefPtr(hkReferencedObject const *);
template hkRefPtr<hkObjectResource>::hkRefPtr<hkObjectResource>();
template BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::~BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<NiPointer<bhkNPCollisionObject>>::~BSTArrayConstIterator<NiPointer<bhkNPCollisionObject>>();
template BSTArrayIterator<NiPointer<bhkNPCollisionObject>>::~BSTArrayIterator<NiPointer<bhkNPCollisionObject>>();
template NiPointer<bhkNPCollisionObject>::~NiPointer<bhkNPCollisionObject>();
template hkArray<unsigned short, hkContainerHeapAllocator>::~hkArray<unsigned short, hkContainerHeapAllocator>();
template hkArray<unsigned int, hkContainerHeapAllocator>::~hkArray<unsigned int, hkContainerHeapAllocator>();
template hkArray<hkRefPtr<hkReferencedObject const>, hkContainerHeapAllocator>::~hkArray<hkRefPtr<hkReferencedObject const>, hkContainerHeapAllocator>();
template hkArray<hknpMaterial, hkContainerHeapAllocator>::~hkArray<hknpMaterial, hkContainerHeapAllocator>();
template hkArray<hknpMotionProperties, hkContainerHeapAllocator>::~hkArray<hknpMotionProperties, hkContainerHeapAllocator>();
template hkArrayBase<unsigned short>::~hkArrayBase<unsigned short>();
template hkArrayBase<unsigned int>::~hkArrayBase<unsigned int>();
template hkArrayBase<hkRefPtr<hkReferencedObject const>>::~hkArrayBase<hkRefPtr<hkReferencedObject const>>();
template hkArrayBase<hknpMaterial>::~hkArrayBase<hknpMaterial>();
template hkArrayBase<hknpMotionProperties>::~hkArrayBase<hknpMotionProperties>();
template hkRefPtr<hkReferencedObject const>::~hkRefPtr<hkReferencedObject const>();
template hkRefPtr<hkObjectResource>::~hkRefPtr<hkObjectResource>();
template void hkRefPtr<hkReferencedObject const>::operator delete(void *, unsigned __int64);
template NiPointer<NiCollisionObject> & NiPointer<NiCollisionObject>::operator=(NiCollisionObject *);
template hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant> & hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>::operator=(hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>);
template bool BSTArrayConstIterator<NiPointer<bhkNPCollisionObject>>::operator!=(BSTArrayConstIterator<NiPointer<bhkNPCollisionObject>> const &) const;
template NiCollisionObject * NiPointer<NiCollisionObject>::operator->() const;
template hkObjectResource * hkRefPtr<hkObjectResource>::operator->() const;
template NiPointer<bhkNPCollisionObject> const & BSTArrayConstIterator<NiPointer<bhkNPCollisionObject>>::operator*() const;
template NiPointer<bhkNPCollisionObject> & BSTArrayIterator<NiPointer<bhkNPCollisionObject>>::operator*() const;
template BSTArrayConstIterator<NiPointer<bhkNPCollisionObject>> & BSTArrayConstIterator<NiPointer<bhkNPCollisionObject>>::operator++();
template BSTArrayIterator<NiPointer<bhkNPCollisionObject>> & BSTArrayIterator<NiPointer<bhkNPCollisionObject>>::operator++();
template NiCollisionObject * NiPointer<NiCollisionObject>::Acquire(NiCollisionObject *);
template bhkNPCollisionObject * NiPointer<bhkNPCollisionObject>::Acquire(bhkNPCollisionObject *);
template unsigned int BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void NiPointer<NiCollisionObject>::Release(NiCollisionObject *);
template void NiPointer<bhkNPCollisionObject>::Release(bhkNPCollisionObject *);
template void hkArrayBase<unsigned short>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<unsigned int>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkReferencedObject const>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpMaterial>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpMotionProperties>::_clearAndDeallocate(hkMemoryAllocator &);
template hknpMaterial & hkArrayBase<hknpMaterial>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkReferencedObject const>>::_pushBack(hkMemoryAllocator &, hkRefPtr<hkReferencedObject const> const &);
template void hkArrayBase<hknpMaterial>::_pushBack(hkMemoryAllocator &, hknpMaterial const &);
template BSTArrayIterator<NiPointer<bhkNPCollisionObject>> BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<NiPointer<bhkNPCollisionObject>> BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::begin() const;
template void hkArrayBase<unsigned short>::clear();
template void hkArrayBase<unsigned int>::clear();
template void hkArrayBase<hkRefPtr<hkReferencedObject const>>::clear();
template void hkArrayBase<hknpMaterial>::clear();
template void hkArrayBase<hknpMotionProperties>::clear();
template void hkArray<unsigned short, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<unsigned int, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRefPtr<hkReferencedObject const>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpMaterial, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpMotionProperties, hkContainerHeapAllocator>::clearAndDeallocate();
template BSTArrayIterator<NiPointer<bhkNPCollisionObject>> BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<NiPointer<bhkNPCollisionObject>> BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::end() const;
template hknpMaterial & hkArray<hknpMaterial, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<unsigned short>::getCapacity() const;
template int hkArrayBase<unsigned int>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkReferencedObject const>>::getCapacity() const;
template int hkArrayBase<hknpMaterial>::getCapacity() const;
template int hkArrayBase<hknpMotionProperties>::getCapacity() const;
template hkBuiltinTypeRegistry & hkSingleton<hkBuiltinTypeRegistry>::getInstance();
template hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant> hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>::invalid();
template void hkArray<hkRefPtr<hkReferencedObject const>, hkContainerHeapAllocator>::pushBack(hkRefPtr<hkReferencedObject const> const &);
template void hkArray<hknpMaterial, hkContainerHeapAllocator>::pushBack(hknpMaterial const &);
template void hkRefPtr<hkObjectResource>::setAndDontIncrementRefCount(hkObjectResource *);
template hkObjectResource * hkRefPtr<hkObjectResource>::val() const;
template unsigned int hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>::valueUnchecked() const;
