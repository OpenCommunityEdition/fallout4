// The inline functions and templates of headers that the original's compiler wrote out for hknpPhysicsSystem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/bitfield/hkbitfield.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/memory/util/hkmemutil.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualitylibrary.h"
#include "havok/physics/physics/dynamics/constraint/hknpconstraintcinfo.h"
#include "havok/physics/physics/dynamics/material/hknpmaterialid.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionproperties.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"
#include "havok/physics/physics/dynamics/world/commands/hknpinternalcommands.h"
#include "havok/physics/physics/dynamics/world/hknpworld.h"
#include "havok/physics/physics/extensions/physicssystem/hknpphysicssystem.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/container/commandstream/hkcommandstream.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraint.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintcinfo.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintid.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterialid.h"
#include "havok/source/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotioncinfo.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionproperties.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/extensions/physicssystem/hknpphysicssystem.h"

int (*phkMath_countBitsSet)(unsigned int) = &hkMath::countBitsSet;
template void hkArrayUtil::construct<hknpBodyId>(hknpBodyId *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hknpMaterialId>(hknpMaterialId *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hknpMotionId>(hknpMotionId *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hknpMotionCinfo>(hknpMotionCinfo *, int, hknpMotionCinfo const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hknpMaterial>(hknpMaterial *, int, hknpMaterial const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hknpMaterialId>(hknpMaterialId *, int, hknpMaterialId const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hknpMotionCinfo>(hknpMotionCinfo *, int, hknpMotionCinfo const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hknpMotionId>(hknpMotionId *, int, hknpMotionId const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hknpMotionPropertiesId>(hknpMotionPropertiesId *, int, hknpMotionPropertiesId const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpMaterialId>(hknpMaterialId *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpMotionId>(hknpMotionId *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpMotionPropertiesId>(hknpMotionPropertiesId *, int, hkTrait::TraitBool<0>);
template hknpMotionCinfo const * hkAddByteOffsetConst<hknpMotionCinfo>(hknpMotionCinfo const *, __int64);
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
template hkArray<hknpBodyCinfo, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hknpMaterialId, hkContainerTempAllocator>::hkArray();
template hkArray<hknpMotionCinfo, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hknpMotionId, hkContainerTempAllocator>::hkArray();
template hkArray<hknpMotionPropertiesId, hkContainerTempAllocator>::hkArray();
template hkArray<hkRefPtr<hkReferencedObject const>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hknpConstraintCinfo, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hknpMaterial, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hknpMotionProperties, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::hkArrayBase();
template hkArrayBase<hknpBodyCinfo>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hknpMaterialId>::hkArrayBase();
template hkArrayBase<hknpMotionCinfo>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hknpMotionId>::hkArrayBase();
template hkArrayBase<hknpMotionPropertiesId>::hkArrayBase();
template hkArrayBase<hkRefPtr<hkReferencedObject const>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hknpConstraintCinfo>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hknpMaterial>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hknpMotionProperties>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::hkBitFieldBase(int, hkBitFieldValue::Initialized);
template hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>::hkBitFieldStorage(int, int);
template hkFlags<hknpConstraint::FlagsEnum, unsigned char>::hkFlags(unsigned char);
template hkFlags<hknpMotionProperties::FlagsEnum, unsigned int>::hkFlags();
template hkLocalArray<int>::hkLocalArray(int);
template hkLocalArray<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::hkLocalArray(int);
template hkRefPtr<hknpPhysicsSystemData const>::hkRefPtr(hknpPhysicsSystemData const *);
template hkRefPtr<hknpWorld>::hkRefPtr(hknpWorld *);
template hkRefPtr<hkpConstraintData>::hkRefPtr(hkpConstraintData *);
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
template hkRefPtr<hknpPhysicsSystemData const>::~hkRefPtr();
template hkRefPtr<hknpWorld>::~hkRefPtr();
template hkArray<hknpMotionCinfo, hkContainerHeapAllocator> & hkArray<hknpMotionCinfo, hkContainerHeapAllocator>::operator=(hkArray<hknpMotionCinfo, hkContainerHeapAllocator> const &);
template hkArray<hknpMaterial, hkContainerHeapAllocator> & hkArray<hknpMaterial, hkContainerHeapAllocator>::operator=(hkArray<hknpMaterial, hkContainerHeapAllocator> const &);
template void hkRefPtr<hkpConstraintData>::operator=(hkRefPtr<hkpConstraintData> const &);
template void hkRefPtr<hkpConstraintData>::operator=(hkpConstraintData *);
template bool hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>::operator==(hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>) const;
template hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> & hkArrayBase<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::operator[](int);
template hknpBodyCinfo const & hkArrayBase<hknpBodyCinfo>::operator[](int) const;
template hknpMaterialId & hkArrayBase<hknpMaterialId>::operator[](int);
template hknpMotionCinfo & hkArrayBase<hknpMotionCinfo>::operator[](int);
template hknpMotionCinfo const & hkArrayBase<hknpMotionCinfo>::operator[](int) const;
template hknpMotionId & hkArrayBase<hknpMotionId>::operator[](int);
template hknpConstraintCinfo & hkArrayBase<hknpConstraintCinfo>::operator[](int);
