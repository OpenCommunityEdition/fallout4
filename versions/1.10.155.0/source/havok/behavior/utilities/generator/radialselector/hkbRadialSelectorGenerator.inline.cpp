// The inline functions and templates of headers that the original's compiler wrote out for hkbRadialSelectorGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbRadialSelectorGenerator;

#include "havok/behavior/utilities/generator/radialselector/hkbradialselectorgenerator.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::constructWithArray<hkbRadialSelectorGenerator::GeneratorPair>(hkbRadialSelectorGenerator::GeneratorPair *, int, hkbRadialSelectorGenerator::GeneratorPair const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbRadialSelectorGenerator::GeneratorPair>(hkbRadialSelectorGenerator::GeneratorPair *, int, hkTrait::TraitBool<0>);
template hkArray<hkbRadialSelectorGenerator::GeneratorPair, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbRadialSelectorGenerator::GeneratorPair, hkContainerHeapAllocator>::hkArray<hkbRadialSelectorGenerator::GeneratorPair, hkContainerHeapAllocator>();
template hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>::hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>();
template hkFixedArray<hkbGeneratorSyncInfo *>::hkFixedArray<hkbGeneratorSyncInfo *>();
template hkLocalBuffer<hkbGeneratorSyncInfo *>::hkLocalBuffer(int, char const *);
template hkPadSpu<hkbGeneratorSyncInfo **>::hkPadSpu<hkbGeneratorSyncInfo **>();
template hkArray<hkbRadialSelectorGenerator::GeneratorPair, hkContainerHeapAllocator>::~hkArray<hkbRadialSelectorGenerator::GeneratorPair, hkContainerHeapAllocator>();
template hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>::~hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>();
template hkLocalBuffer<hkbGeneratorSyncInfo *>::~hkLocalBuffer<hkbGeneratorSyncInfo *>();
template hkArray<hkbRadialSelectorGenerator::GeneratorPair, hkContainerHeapAllocator> & hkArray<hkbRadialSelectorGenerator::GeneratorPair, hkContainerHeapAllocator>::operator=(hkArray<hkbRadialSelectorGenerator::GeneratorPair, hkContainerHeapAllocator> const &);
template void hkPadSpu<hkbGeneratorSyncInfo **>::operator=(hkbGeneratorSyncInfo **);
template hkbRadialSelectorGenerator::GeneratorPair & hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>::operator[](int);
template hkbRadialSelectorGenerator::GeneratorPair const & hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>::operator[](int) const;
template hkbGeneratorSyncInfo *& hkFixedArray<hkbGeneratorSyncInfo *>::operator[](int);
template hkPadSpu<hkbGeneratorSyncInfo **>::operator hkbGeneratorSyncInfo **() const;
template void hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>::_reserve(hkMemoryAllocator &, int);
template hkbGeneratorSyncInfo ** hkFixedArray<hkbGeneratorSyncInfo *>::begin();
template void hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>::clear();
template void hkArray<hkbRadialSelectorGenerator::GeneratorPair, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>::copy(hkbRadialSelectorGenerator::GeneratorPair *, hkbRadialSelectorGenerator::GeneratorPair const *, int);
template hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair> & hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair> const &, hkTrait::TraitBool<0>);
template int hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>::getCapacity() const;
template int hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>::getSize() const;
template hkbGeneratorSyncInfo ** hkPadSpu<hkbGeneratorSyncInfo **>::val() const;
