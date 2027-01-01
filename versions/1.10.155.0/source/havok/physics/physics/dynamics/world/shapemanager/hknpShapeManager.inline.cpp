// The inline functions and templates of headers that the original's compiler wrote out for hknpShapeManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/shape/hknpshapesignals.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/world/shapemanager/hknpshapemanager.h"

template void hkArrayUtil::constructWithCopy<hknpShapeManager::MutableShapeInfo *>(hknpShapeManager::MutableShapeInfo **, int, hknpShapeManager::MutableShapeInfo *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpShapeManager::MutableShapeInfo *>(hknpShapeManager::MutableShapeInfo **, int, hkTrait::TraitBool<1>);
template hkArray<hknpShapeManager::MutableShapeInfo *, hkContainerHeapAllocator>::hkArray<hknpShapeManager::MutableShapeInfo *, hkContainerHeapAllocator>();
template hkArrayBase<hknpShapeManager::MutableShapeInfo *>::hkArrayBase<hknpShapeManager::MutableShapeInfo *>();
template hkFlags<hknpShapeSignals::MutationFlagsEnum, unsigned char>::hkFlags<hknpShapeSignals::MutationFlagsEnum, unsigned char>();
template hkArray<hknpShapeManager::MutableShapeInfo *, hkContainerHeapAllocator>::~hkArray<hknpShapeManager::MutableShapeInfo *, hkContainerHeapAllocator>();
template hkArrayBase<hknpShapeManager::MutableShapeInfo *>::~hkArrayBase<hknpShapeManager::MutableShapeInfo *>();
template hknpShapeManager::MutableShapeInfo *& hkArrayBase<hknpShapeManager::MutableShapeInfo *>::operator[](int);
template void hkArrayBase<hknpShapeManager::MutableShapeInfo *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpShapeManager::MutableShapeInfo *>::_pushBack(hkMemoryAllocator &, hknpShapeManager::MutableShapeInfo *const &);
template unsigned int hkFlags<hknpShapeSignals::MutationFlagsEnum, unsigned char>::anyIsSet(unsigned char) const;
template hknpShapeManager::MutableShapeInfo *& hkArrayBase<hknpShapeManager::MutableShapeInfo *>::back();
template void hkArrayBase<hknpShapeManager::MutableShapeInfo *>::clear();
template void hkFlags<hknpShapeSignals::MutationFlagsEnum, unsigned char>::clear();
template void hkArray<hknpShapeManager::MutableShapeInfo *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hknpShapeManager::MutableShapeInfo *>::getCapacity() const;
template int hkArrayBase<hknpShapeManager::MutableShapeInfo *>::getSize() const;
template hkBool hkArrayBase<hknpShapeManager::MutableShapeInfo *>::isEmpty() const;
template void hkArrayBase<hknpShapeManager::MutableShapeInfo *>::popBack(int);
template void hkArray<hknpShapeManager::MutableShapeInfo *, hkContainerHeapAllocator>::pushBack(hknpShapeManager::MutableShapeInfo *const &);
template void hkArrayBase<hknpShapeManager::MutableShapeInfo *>::removeAt(int);
template void hkArrayBase<hknpBodyId>::removeAt(int);
