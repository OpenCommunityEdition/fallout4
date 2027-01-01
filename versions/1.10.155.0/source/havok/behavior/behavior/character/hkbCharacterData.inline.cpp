// The inline functions and templates of headers that the original's compiler wrote out for hkbCharacterData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkbCharacterControllerSetup;
struct __declspec(dllexport) hkbRigidBodySetup;
struct __declspec(dllexport) hkbShapeSetup;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/behavior/character/hkbcharacterstringdata.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "havok/source/behavior/utilities/physics/hkbphysicsbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

template void hkArrayUtil::destruct<hkbVariableInfo>(hkbVariableInfo *, int, hkTrait::TraitBool<0>);
template hkArray<hkbVariableInfo, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbVariableInfo, hkContainerHeapAllocator>::hkArray();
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
template hkArray<hkbVariableInfo, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbVariableInfo>::~hkArrayBase();
template hkRefPtr<hkbCharacterStringData>::~hkRefPtr();
template void hkEnum<hkbRoleAttribute::Role, short>::operator=(hkbRoleAttribute::Role);
template void hkEnum<hkbVariableInfo::VariableType, signed char>::operator=(hkbVariableInfo::VariableType);
template void hkRefPtr<hkbCharacterStringData>::operator=(hkbCharacterStringData *);
template hkbCharacterStringData::FileNameMeshNamePair & hkArrayBase<hkbCharacterStringData::FileNameMeshNamePair>::operator[](int);
template void hkArrayBase<hkbVariableInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbVariableInfo>::clear();
template void hkArray<hkbVariableInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbCharacterStringData::FileNameMeshNamePair>::getSize() const;

#ifdef BETAVERSION
template void hkArrayUtil::constructWithCopy<hkbVariableInfo>(hkbVariableInfo *, int, hkbVariableInfo const &, hkTrait::TraitBool<0>);
template hkbVariableInfo const * hkAddByteOffsetConst<hkbVariableInfo>(hkbVariableInfo const *, __int64);
template hkArray<short, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<short>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkFlags<hkbRoleAttribute::RoleFlags, short>::hkFlags(short);
template void hkArrayBase<hkbVariableInfo>::_pushBack(hkMemoryAllocator &, hkbVariableInfo const &);
template void hkArray<hkbVariableInfo, hkContainerHeapAllocator>::pushBack(hkbVariableInfo const &);
#endif
