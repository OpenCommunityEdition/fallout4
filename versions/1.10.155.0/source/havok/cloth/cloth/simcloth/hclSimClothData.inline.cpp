// The inline functions and templates of headers that the original's compiler wrote out for hclSimClothData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclSimClothInstance;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothdata.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothpose.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::construct<hclSimClothData::ParticleData>(hclSimClothData::ParticleData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hclSimClothData::CollidablePinchingData>(hclSimClothData::CollidablePinchingData *, int, hclSimClothData::CollidablePinchingData const &, hkTrait::TraitBool<0>);
template hclSimClothData::CollidablePinchingData const * hkAddByteOffsetConst<hclSimClothData::CollidablePinchingData>(hclSimClothData::CollidablePinchingData const *, __int64);
template hkArray<hclConstraintSet const *, hkContainerHeapAllocator>::hkArray();
template hkArray<hclSimClothPose const *, hkContainerHeapAllocator>::hkArray();
template hkArray<hclSimClothData::CollidablePinchingData, hkContainerHeapAllocator>::hkArray();
template hkArray<hclSimClothData::ParticleData, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclConstraintSet const *>::hkArrayBase();
template hkArrayBase<hclSimClothPose const *>::hkArrayBase();
template hkArrayBase<hclSimClothData::CollidablePinchingData>::hkArrayBase();
template hkArrayBase<hclSimClothData::ParticleData>::hkArrayBase();
template hclConstraintSet const *& hkArrayBase<hclConstraintSet const *>::operator[](int);
template hclSimClothPose const *& hkArrayBase<hclSimClothPose const *>::operator[](int);
template hclSimClothData::ParticleData & hkArrayBase<hclSimClothData::ParticleData>::operator[](int);
template void hkArrayBase<hclSimClothData::CollidablePinchingData>::_pushBack(hkMemoryAllocator &, hclSimClothData::CollidablePinchingData const &);
template hkResult hkArrayBase<hclSimClothData::ParticleData>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hclSimClothData::ParticleData>::_setSize(hkMemoryAllocator &, int);
template int hkArrayBase<hclSimClothPose const *>::getSize() const;
template void hkArray<hclSimClothData::CollidablePinchingData, hkContainerHeapAllocator>::pushBack(hclSimClothData::CollidablePinchingData const &);
template void hkArray<hclSimClothData::ParticleData, hkContainerHeapAllocator>::setSize(int);
