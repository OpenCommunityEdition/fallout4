// The inline functions and templates of headers that the original's compiler wrote out for hknpPhysicsSystem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkBitField;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintid.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterialid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionproperties.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"

template void hkArrayUtil::construct<hknpMaterialId>(hknpMaterialId *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithArray<hknpMaterial>(hknpMaterial *, int, hknpMaterial const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hknpMaterialId>(hknpMaterialId *, int, hknpMaterialId const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hknpMotionId>(hknpMotionId *, int, hknpMotionId const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hknpMotionPropertiesId>(hknpMotionPropertiesId *, int, hknpMotionPropertiesId const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpMaterialId>(hknpMaterialId *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpMotionId>(hknpMotionId *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpMotionPropertiesId>(hknpMotionPropertiesId *, int, hkTrait::TraitBool<0>);
template hknpMotionId const * hkAddByteOffsetConst<hknpMotionId>(hknpMotionId const *, __int64);
template hknpMotionPropertiesId const * hkAddByteOffsetConst<hknpMotionPropertiesId>(hknpMotionPropertiesId const *, __int64);
template hknpMotionProperties const * hkAddByteOffsetConst<hknpMotionProperties>(hknpMotionProperties const *, __int64);
template int * hkAllocateStack<int>(int, char const *);
template hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> * hkAllocateStack<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>(int, char const *);
template void hkDeallocateStack<int>(int *, int);
template void hkDeallocateStack<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> *, int);
template void hkMemUtil::memCpyOneAligned<24, 8>(void *, void const *);
template void hkMemUtil::memCpyOneAligned<64, 16>(void *, void const *);
template void hkMemUtil::memCpyOneAligned<80, 16>(void *, void const *);
template void hkMemUtil::memCpyOneAligned<96, 16>(void *, void const *);
template void hkMemUtil::memCpyOneAligned<112, 16>(void *, void const *);
template hkArray<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpMaterialId, hkContainerTempAllocator>::hkArray();
template hkArray<hknpMotionId, hkContainerTempAllocator>::hkArray();
template hkArray<hknpMotionPropertiesId, hkContainerTempAllocator>::hkArray();
template hkArray<hkRefPtr<hkReferencedObject const>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hknpMaterial, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::hkArrayBase();
template hkArrayBase<hknpMaterialId>::hkArrayBase();
template hkArrayBase<hknpMotionId>::hkArrayBase();
template hkArrayBase<hknpMotionPropertiesId>::hkArrayBase();
template hkArrayBase<hkRefPtr<hkReferencedObject const>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hknpMaterial>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::hkBitFieldBase(int, hkBitFieldValue::Initialized);
template hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>::hkBitFieldStorage(int, int);
template hkFlags<hknpMotionProperties::FlagsEnum, unsigned int>::hkFlags();
template hkLocalArray<int>::hkLocalArray(int);
template hkLocalArray<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::hkLocalArray(int);
template hkArray<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpMaterialId, hkContainerTempAllocator>::~hkArray();
template hkArray<hknpMotionId, hkContainerTempAllocator>::~hkArray();
template hkArray<hknpMotionPropertiesId, hkContainerTempAllocator>::~hkArray();
template hkArrayBase<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::~hkArrayBase();
template hkArrayBase<hknpMaterialId>::~hkArrayBase();
template hkArrayBase<hknpMotionId>::~hkArrayBase();
template hkArrayBase<hknpMotionPropertiesId>::~hkArrayBase();
template hkLocalArray<int>::~hkLocalArray();
template hkLocalArray<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::~hkLocalArray();
template bool hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>::operator==(hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>) const;
template hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> & hkArrayBase<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::operator[](int);
template hknpMaterialId & hkArrayBase<hknpMaterialId>::operator[](int);
template hknpMotionId & hkArrayBase<hknpMotionId>::operator[](int);
template hknpMaterial & hkArrayBase<hknpMaterial>::operator[](int);
template hknpMaterial const & hkArrayBase<hknpMaterial>::operator[](int) const;
template void hkArrayBase<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpMaterialId>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpMotionId>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpMotionPropertiesId>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpMaterialId>::_pushBack(hkMemoryAllocator &, hknpMaterialId const &);
template void hkArrayBase<hknpMotionId>::_pushBack(hkMemoryAllocator &, hknpMotionId const &);
template hkResult hkArrayBase<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hknpMaterialId>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hknpMotionId>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hknpMaterial>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hknpBodyId>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hknpMaterialId>::_setSize(hkMemoryAllocator &, int);
template unsigned int const * hkArrayBase<unsigned int>::begin() const;
template hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> * hkArrayBase<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::begin();
template void hkArrayBase<hknpMaterialId>::clear();
template void hkArrayBase<hknpMotionId>::clear();
template void hkArrayBase<hknpMotionPropertiesId>::clear();
template void hkArray<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpMaterialId, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hknpMotionId, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hknpMotionPropertiesId, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArrayBase<hknpMaterial>::copy(hknpMaterial *, hknpMaterial const *, int);
template int hkArrayBase<hknpMaterialId>::getCapacity() const;
template int hkArrayBase<hknpMotionId>::getCapacity() const;
template int hkArrayBase<hknpMotionPropertiesId>::getCapacity() const;
template int hkArrayBase<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::getSize() const;
template int hkArrayBase<hknpMotionProperties>::getSize() const;
template int hkArrayBase<hknpMotionPropertiesId>::indexOf(hknpMotionPropertiesId const &, int, int) const;
template int hkArrayBase<hkRefPtr<hkReferencedObject const>>::indexOf(hkRefPtr<hkReferencedObject const> const &, int, int) const;
template hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>::invalid();
template bool hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>::isValid() const;
template void hkArray<hknpMaterialId, hkContainerTempAllocator>::pushBack(hknpMaterialId const &);
template void hkArray<hknpMotionId, hkContainerTempAllocator>::pushBack(hknpMotionId const &);
template void hkArrayBase<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::pushBackUnchecked(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> const &);
template void hkArrayBase<hknpMaterial>::removeAt(int);
template hkResult hkArray<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, hkContainerHeapAllocator>::reserve(int);
template void hkArray<hknpBodyId, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hknpMaterialId, hkContainerTempAllocator>::setSize(int);
template hkBool hkLocalArray<int>::wasReallocated() const;
template hkBool hkLocalArray<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::wasReallocated() const;
