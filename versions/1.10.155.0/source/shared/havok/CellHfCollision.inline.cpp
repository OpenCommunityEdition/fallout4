// The inline functions and templates of headers that the original's compiler wrote out for CellHfCollision.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CFilter;
namespace hkSerializeUtil { struct __declspec(dllexport) LoadOptions; }
class __declspec(dllexport) NiQuaternion;
class __declspec(dllexport) NiRefObject;
class __declspec(dllexport) hkAabb;
struct __declspec(dllexport) hknpMotionId;
class __declspec(dllexport) hkRefCountedProperties;
class __declspec(dllexport) hknpCompressedHeightFieldShape;
class __declspec(dllexport) hknpPhysicsSystemData;
struct __declspec(dllexport) hknpBodyCinfo;
class __declspec(dllexport) hknpConstraintCinfo;
class __declspec(dllexport) hknpHeightFieldShape;
class __declspec(dllexport) hknpMaterial;
class __declspec(dllexport) hkHalf;
class __declspec(dllexport) NiCollisionObject;
class __declspec(dllexport) NiAVObject;
struct __declspec(dllexport) hkContainerHeapAllocator;
class __declspec(dllexport) hkBuiltinTypeRegistry;
class __declspec(dllexport) hknpBody;
class __declspec(dllexport) hkVector4f;
class __declspec(dllexport) hknpShape;

#include <xmmintrin.h>
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkcollisionfilter.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhknpcollisionobject.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/nimath.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/base/types/geometry/localframe/hklocalframe.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/base/types/properties/hkrefcountedproperties.h"
#include "havok/source/common/serialize/resource/hkobjectresource.h"
#include "havok/source/common/serialize/util/hkbuiltintyperegistry.h"
#include "havok/source/common/serialize/util/hkserializeutil.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/physics/collide/shape/composite/heightfield/compressed/hknpcompressedheightfieldshape.h"
#include "havok/source/physics/physics/collide/shape/composite/heightfield/hknpheightfieldshape.h"
#include "havok/source/physics/physics/collide/shape/composite/heightfield/hknpminmaxquadtree.h"
#include "havok/source/physics/physics/collide/shape/composite/hknpsparsecompactmap.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintcinfo.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotioncinfo.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionproperties.h"
#include "havok/source/physics/physics/extensions/physicssystem/hknpphysicssystem.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

int (*phkMath_clamp_int_int_int)(int, int, int) = &hkMath::clamp<int, int, int>;
template unsigned int BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::Add<bhkNPCollisionObject *>(bhkNPCollisionObject *);
template unsigned int BSTArray<hkRefPtr<hknpShape const>, BSTArrayHeapAllocator>::Add<hkRefPtr<hknpShape>>(hkRefPtr<hknpShape>);
template void BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::ConstructItems<bhkNPCollisionObject *>(unsigned int, unsigned int, bhkNPCollisionObject *);
template void BSTArray<hkRefPtr<hknpShape const>, BSTArrayHeapAllocator>::ConstructItems<hkRefPtr<hknpShape>>(unsigned int, unsigned int, hkRefPtr<hknpShape>);
template void hkArrayUtil::construct<hknpMaterial>(hknpMaterial *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hknpBodyCinfo>(hknpBodyCinfo *, int, hknpBodyCinfo const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkRefPtr<hkReferencedObject const>>(hkRefPtr<hkReferencedObject const> *, int, hkRefPtr<hkReferencedObject const> const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hknpMaterial>(hknpMaterial *, int, hknpMaterial const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<unsigned short>(unsigned short *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<unsigned int>(unsigned int *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpMinMaxQuadTree::MinMaxLevel>(hknpMinMaxQuadTree::MinMaxLevel *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpBodyCinfo>(hknpBodyCinfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpMotionCinfo>(hknpMotionCinfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefPtr<hkReferencedObject const>>(hkRefPtr<hkReferencedObject const> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpConstraintCinfo>(hknpConstraintCinfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpMaterial>(hknpMaterial *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpMotionProperties>(hknpMotionProperties *, int, hkTrait::TraitBool<0>);
template hknpBodyCinfo const * hkAddByteOffsetConst<hknpBodyCinfo>(hknpBodyCinfo const *, __int64);
template hkRefPtr<hkReferencedObject const> const * hkAddByteOffsetConst<hkRefPtr<hkReferencedObject const>>(hkRefPtr<hkReferencedObject const> const *, __int64);
template hknpMaterial const * hkAddByteOffsetConst<hknpMaterial>(hknpMaterial const *, __int64);
template void hkHalf::set<0>(float const &);
template BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<NiPointer<bhkNPCollisionObject>>::BSTArrayConstIterator(NiPointer<bhkNPCollisionObject> const *);
template BSTArrayIterator<NiPointer<bhkNPCollisionObject>>::BSTArrayIterator(NiPointer<bhkNPCollisionObject> *);
template NiPointer<bhkNPCollisionObject>::NiPointer(bhkNPCollisionObject *);
template hkArray<hknpBodyCinfo, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpMotionCinfo, hkContainerHeapAllocator>::hkArray();
template hkArray<hkRefPtr<hkReferencedObject const>, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpConstraintCinfo, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpMaterial, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpMotionProperties, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpBodyCinfo>::hkArrayBase();
template hkArrayBase<hknpMotionCinfo>::hkArrayBase();
template hkArrayBase<hkRefPtr<hkReferencedObject const>>::hkArrayBase();
template hkArrayBase<hknpConstraintCinfo>::hkArrayBase();
template hkArrayBase<hknpMaterial>::hkArrayBase();
template hkArrayBase<hknpMotionProperties>::hkArrayBase();
template hkFlags<hkSerializeUtil::LoadOptionBits, int>::hkFlags(int);
template hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>::hkHandle(int);
template hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>::hkHandle();
template hkRefPtr<hkReferencedObject const>::hkRefPtr(hkRefPtr<hkReferencedObject const> const &);
template hkRefPtr<hkReferencedObject const>::hkRefPtr(hkReferencedObject const *);
template hkRefPtr<hknpShape const>::hkRefPtr(hknpShape const *);
template hkRefPtr<hkLocalFrame>::hkRefPtr(hkRefPtr<hkLocalFrame> const &);
template hkRefPtr<hkObjectResource>::hkRefPtr();
template hkRefPtr<hknpShape>::hkRefPtr(hkRefPtr<hknpShape> const &);
template hkRefPtr<hknpShape>::hkRefPtr();
template BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<NiPointer<bhkNPCollisionObject>>::~BSTArrayConstIterator();
template BSTArrayIterator<NiPointer<bhkNPCollisionObject>>::~BSTArrayIterator();
template NiPointer<bhkNPCollisionObject>::~NiPointer();
template hkArray<unsigned short, hkContainerHeapAllocator>::~hkArray();
template hkArray<unsigned int, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpMinMaxQuadTree::MinMaxLevel, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpBodyCinfo, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpMotionCinfo, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkRefPtr<hkReferencedObject const>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpConstraintCinfo, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpMaterial, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpMotionProperties, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<unsigned short>::~hkArrayBase();
template hkArrayBase<unsigned int>::~hkArrayBase();
template hkArrayBase<hknpMinMaxQuadTree::MinMaxLevel>::~hkArrayBase();
template hkArrayBase<hknpBodyCinfo>::~hkArrayBase();
template hkArrayBase<hknpMotionCinfo>::~hkArrayBase();
template hkArrayBase<hkRefPtr<hkReferencedObject const>>::~hkArrayBase();
template hkArrayBase<hknpConstraintCinfo>::~hkArrayBase();
template hkArrayBase<hknpMaterial>::~hkArrayBase();
template hkArrayBase<hknpMotionProperties>::~hkArrayBase();
template hkRefPtr<hkReferencedObject const>::~hkRefPtr();
template hkRefPtr<hkLocalFrame>::~hkRefPtr();
template hkRefPtr<hkObjectResource>::~hkRefPtr();
template hkRefPtr<hknpShape>::~hkRefPtr();
template hkRefPtr<hkpConstraintData>::~hkRefPtr();
template hknpSparseCompactMap<unsigned short>::~hknpSparseCompactMap();
template void * hkRefPtr<hknpShape const>::operator new(unsigned __int64, void *);
template void hkRefPtr<hkReferencedObject const>::operator delete(void *, unsigned __int64);
template NiPointer<NiCollisionObject> & NiPointer<NiCollisionObject>::operator=(NiCollisionObject *);
template hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant> & hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>::operator=(hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>);
template bool BSTArrayConstIterator<NiPointer<bhkNPCollisionObject>>::operator!=(BSTArrayConstIterator<NiPointer<bhkNPCollisionObject>> const &) const;
template hkRefPtr<hknpShape const> & BSTArray<hkRefPtr<hknpShape const>, BSTArrayHeapAllocator>::operator[](unsigned int);
template hknpBodyCinfo & hkArrayBase<hknpBodyCinfo>::operator[](int);
template struct EmitConversion<NiPointer<bhkNPCollisionObject>, bhkNPCollisionObject *>;
template struct EmitConversion<hkRefPtr<hkObjectResource>, hkObjectResource *>;
template struct EmitConversion<hkRefPtr<hknpShape>, hknpShape *>;
template NiCollisionObject * NiPointer<NiCollisionObject>::operator->() const;
template hkObjectResource * hkRefPtr<hkObjectResource>::operator->() const;
template NiPointer<bhkNPCollisionObject> const & BSTArrayConstIterator<NiPointer<bhkNPCollisionObject>>::operator*() const;
template NiPointer<bhkNPCollisionObject> & BSTArrayIterator<NiPointer<bhkNPCollisionObject>>::operator*() const;
template BSTArrayConstIterator<NiPointer<bhkNPCollisionObject>> & BSTArrayConstIterator<NiPointer<bhkNPCollisionObject>>::operator++();
template BSTArrayIterator<NiPointer<bhkNPCollisionObject>> & BSTArrayIterator<NiPointer<bhkNPCollisionObject>>::operator++();
template NiCollisionObject * NiPointer<NiCollisionObject>::Acquire(NiCollisionObject *);
template bhkNPCollisionObject * NiPointer<bhkNPCollisionObject>::Acquire(bhkNPCollisionObject *);
template unsigned int BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<hkRefPtr<hknpShape const>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template struct Emit<__m128 (*)(const __m128 &), &NI2HK>;
template struct Emit<hkQuaternionf & (*)(hkQuaternionf &, const NiQuaternion &), &NI2HK>;
template struct Emit<hkVector4f & (*)(hkVector4f &, const NiPoint3A &), &NI2HK>;
template struct Emit<float (*)(float), &NiCos>;
template struct Emit<float (*)(float), &NiSin>;
template struct Emit<void (*)(float, float &, float &), &NiSinCos>;
template void NiPointer<NiCollisionObject>::Release(NiCollisionObject *);
template void NiPointer<bhkNPCollisionObject>::Release(bhkNPCollisionObject *);
template void hkArrayBase<unsigned short>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<unsigned int>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpMinMaxQuadTree::MinMaxLevel>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpBodyCinfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpMotionCinfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkReferencedObject const>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpConstraintCinfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpMaterial>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpMotionProperties>::_clearAndDeallocate(hkMemoryAllocator &);
template hknpMaterial & hkArrayBase<hknpMaterial>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hknpBodyCinfo>::_pushBack(hkMemoryAllocator &, hknpBodyCinfo const &);
template void hkArrayBase<hkRefPtr<hkReferencedObject const>>::_pushBack(hkMemoryAllocator &, hkRefPtr<hkReferencedObject const> const &);
template void hkArrayBase<hknpMaterial>::_pushBack(hkMemoryAllocator &, hknpMaterial const &);
template BSTArrayIterator<NiPointer<bhkNPCollisionObject>> BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<NiPointer<bhkNPCollisionObject>> BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::begin() const;
template void hkArrayBase<unsigned short>::clear();
template void hkArrayBase<unsigned int>::clear();
template void hkArrayBase<hknpMinMaxQuadTree::MinMaxLevel>::clear();
template void hkArrayBase<hknpBodyCinfo>::clear();
template void hkArrayBase<hknpMotionCinfo>::clear();
template void hkArrayBase<hkRefPtr<hkReferencedObject const>>::clear();
template void hkArrayBase<hknpConstraintCinfo>::clear();
template void hkArrayBase<hknpMaterial>::clear();
template void hkArrayBase<hknpMotionProperties>::clear();
template void hkArray<unsigned short, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<unsigned int, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpMinMaxQuadTree::MinMaxLevel, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpBodyCinfo, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpMotionCinfo, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRefPtr<hkReferencedObject const>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpConstraintCinfo, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpMaterial, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpMotionProperties, hkContainerHeapAllocator>::clearAndDeallocate();
template BSTArrayIterator<NiPointer<bhkNPCollisionObject>> BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<NiPointer<bhkNPCollisionObject>> BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::end() const;
template hknpMaterial & hkArray<hknpMaterial, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<unsigned short>::getCapacity() const;
template int hkArrayBase<unsigned int>::getCapacity() const;
template int hkArrayBase<hknpMinMaxQuadTree::MinMaxLevel>::getCapacity() const;
template int hkArrayBase<hknpBodyCinfo>::getCapacity() const;
template int hkArrayBase<hknpMotionCinfo>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkReferencedObject const>>::getCapacity() const;
template int hkArrayBase<hknpConstraintCinfo>::getCapacity() const;
template int hkArrayBase<hknpMaterial>::getCapacity() const;
template int hkArrayBase<hknpMotionProperties>::getCapacity() const;
template hkBuiltinTypeRegistry & hkSingleton<hkBuiltinTypeRegistry>::getInstance();
template hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant> hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>::invalid();
template void hkArray<hknpBodyCinfo, hkContainerHeapAllocator>::pushBack(hknpBodyCinfo const &);
template void hkArray<hkRefPtr<hkReferencedObject const>, hkContainerHeapAllocator>::pushBack(hkRefPtr<hkReferencedObject const> const &);
template void hkArray<hknpMaterial, hkContainerHeapAllocator>::pushBack(hknpMaterial const &);
template void hkRefPtr<hkObjectResource>::setAndDontIncrementRefCount(hkObjectResource *);
template void hkRefPtr<hknpShape>::setAndDontIncrementRefCount(hknpShape *);
template hknpShape const * hkRefPtr<hknpShape const>::val() const;
template hkObjectResource * hkRefPtr<hkObjectResource>::val() const;
template hknpShape * hkRefPtr<hknpShape>::val() const;
template unsigned int hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>::valueUnchecked() const;

#ifdef BETAVERSION
template void hkRefPtr<hknpShape const>::operator delete(void *, void *);
template int hkArrayBase<hknpBodyCinfo>::getSize() const;
#endif
