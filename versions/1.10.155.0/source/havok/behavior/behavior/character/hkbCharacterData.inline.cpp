// The inline functions and templates of headers that the original's compiler wrote out for hkbCharacterData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkbCharacterControllerSetup;
struct __declspec(dllexport) hkbRigidBodySetup;
struct __declspec(dllexport) hkbShapeSetup;
class __declspec(dllexport) hkbCharacterData;
class __declspec(dllexport) hkMatrix4f;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/behavior/character/hkbcharacterdata.h"
#include "havok/source/behavior/behavior/character/hkbcharacterstringdata.h"
#include "havok/source/behavior/behavior/character/hkbmirroredskeletoninfo.h"
#include "havok/source/behavior/behavior/driver/footik/hkbfootikdriverinfo.h"
#include "havok/source/behavior/behavior/driver/handik/hkbhandikdriverinfo.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalueset.h"
#include "havok/source/behavior/utilities/physics/hkbphysicsbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template void hkArrayUtil::destruct<hkMatrix4f>(hkMatrix4f *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbVariableInfo>(hkbVariableInfo *, int, hkTrait::TraitBool<0>);
template hkArray<hkMatrix4f, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkMatrix4f, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbVariableInfo, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbVariableInfo, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkMatrix4f>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkMatrix4f>::hkArrayBase();
template hkArrayBase<hkbVariableInfo>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbVariableInfo>::hkArrayBase();
template hkEnum<hkbRoleAttribute::Role, short>::hkEnum();
template hkEnum<hkbRigidBodySetup::Type, signed char>::hkEnum(hkbRigidBodySetup::Type);
template hkEnum<hkbRigidBodySetup::Type, signed char>::hkEnum();
template hkEnum<hkbShapeSetup::Type, signed char>::hkEnum(hkbShapeSetup::Type);
template hkEnum<hkbShapeSetup::Type, signed char>::hkEnum();
template hkEnum<hkbVariableInfo::VariableType, signed char>::hkEnum();
template hkFlags<hkbRoleAttribute::RoleFlags, short>::hkFlags();
template hkRefPtr<hkbCharacterStringData>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbCharacterStringData>::hkRefPtr();
template hkRefPtr<hkbFootIkDriverInfo>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbFootIkDriverInfo>::hkRefPtr();
template hkRefPtr<hkbHandIkDriverInfo>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbHandIkDriverInfo>::hkRefPtr();
template hkRefPtr<hkbMirroredSkeletonInfo>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbMirroredSkeletonInfo>::hkRefPtr();
template hkRefPtr<hkbVariableValueSet>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbVariableValueSet>::hkRefPtr();
template hkArray<hkMatrix4f, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbVariableInfo, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkMatrix4f>::~hkArrayBase();
template hkArrayBase<hkbVariableInfo>::~hkArrayBase();
template hkRefPtr<hkbCharacterStringData>::~hkRefPtr();
template hkRefPtr<hkbHandIkDriverInfo>::~hkRefPtr();
template hkRefPtr<hkbMirroredSkeletonInfo>::~hkRefPtr();
template hkRefPtr<hkbVariableValueSet>::~hkRefPtr();
template void hkEnum<hkbRoleAttribute::Role, short>::operator=(hkbRoleAttribute::Role);
template void hkEnum<hkbVariableInfo::VariableType, signed char>::operator=(hkbVariableInfo::VariableType);
template void hkRefPtr<hkbCharacterStringData>::operator=(hkbCharacterStringData *);
template void hkRefPtr<hkbMirroredSkeletonInfo>::operator=(hkbMirroredSkeletonInfo *);
template hkbCharacterStringData::FileNameMeshNamePair & hkArrayBase<hkbCharacterStringData::FileNameMeshNamePair>::operator[](int);
template hkMatrix4f const & hkArrayBase<hkMatrix4f>::operator[](int) const;
template hkbCharacterStringData * hkRefPtr<hkbCharacterStringData>::operator->() const;
template hkbVariableValueSet * hkRefPtr<hkbVariableValueSet>::operator->() const;
template void hkArrayBase<hkMatrix4f>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbVariableInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkMatrix4f>::clear();
template void hkArrayBase<hkbVariableInfo>::clear();
template void hkArray<hkMatrix4f, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbVariableInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkMatrix4f>::getCapacity() const;
template int hkArrayBase<hkbCharacterStringData::FileNameMeshNamePair>::getSize() const;

template void hkArrayUtil::constructWithCopy<hkbVariableInfo>(hkbVariableInfo *, int, hkbVariableInfo const &, hkTrait::TraitBool<0>);
template hkbVariableInfo const * hkAddByteOffsetConst<hkbVariableInfo>(hkbVariableInfo const *, __int64);
template hkArray<short, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<short>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkFlags<hkbRoleAttribute::RoleFlags, short>::hkFlags(short);
template void hkArrayBase<hkbVariableInfo>::_pushBack(hkMemoryAllocator &, hkbVariableInfo const &);
template void hkArray<hkbVariableInfo, hkContainerHeapAllocator>::pushBack(hkbVariableInfo const &);
