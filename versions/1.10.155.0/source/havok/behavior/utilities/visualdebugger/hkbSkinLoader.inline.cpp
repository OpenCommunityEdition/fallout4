// The inline functions and templates of headers that the original's compiler wrote out for hkbSkinLoader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/character/hkbcharacterstringdata.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
template void hkArrayUtil::constructWithArray<hkbCharacterStringData::FileNameMeshNamePair>(hkbCharacterStringData::FileNameMeshNamePair *, int, hkbCharacterStringData::FileNameMeshNamePair const *, hkTrait::TraitBool<0>);
template hkArray<hkbCharacterStringData::FileNameMeshNamePair, hkContainerHeapAllocator>::hkArray<hkbCharacterStringData::FileNameMeshNamePair, hkContainerHeapAllocator>();
template hkArrayBase<hkbCharacterStringData::FileNameMeshNamePair>::hkArrayBase<hkbCharacterStringData::FileNameMeshNamePair>();
template hkArray<hkbCharacterStringData::FileNameMeshNamePair, hkContainerHeapAllocator> & hkArray<hkbCharacterStringData::FileNameMeshNamePair, hkContainerHeapAllocator>::operator=(hkArray<hkbCharacterStringData::FileNameMeshNamePair, hkContainerHeapAllocator> const &);
template hkResult hkArrayBase<hkbCharacterStringData::FileNameMeshNamePair>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkbCharacterStringData::FileNameMeshNamePair>::copy(hkbCharacterStringData::FileNameMeshNamePair *, hkbCharacterStringData::FileNameMeshNamePair const *, int);
template hkArrayBase<hkbCharacterStringData::FileNameMeshNamePair> & hkArrayBase<hkbCharacterStringData::FileNameMeshNamePair>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkbCharacterStringData::FileNameMeshNamePair> const &, hkTrait::TraitBool<0>);
#endif
