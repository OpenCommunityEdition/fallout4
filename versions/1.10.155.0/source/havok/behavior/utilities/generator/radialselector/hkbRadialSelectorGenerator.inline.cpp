// The inline functions and templates of headers that the original's compiler wrote out for hkbRadialSelectorGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbRadialSelectorGenerator;

#include <xmmintrin.h>
#include "havok/behavior/utilities/generator/radialselector/hkbradialselectorgenerator.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
template void hkArrayUtil::constructWithArray<hkbRadialSelectorGenerator::GeneratorPair>(hkbRadialSelectorGenerator::GeneratorPair *, int, hkbRadialSelectorGenerator::GeneratorPair const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbRadialSelectorGenerator::GeneratorPair>(hkbRadialSelectorGenerator::GeneratorPair *, int, hkTrait::TraitBool<0>);
template hkArray<hkbRadialSelectorGenerator::GeneratorPair, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbRadialSelectorGenerator::GeneratorPair, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>::hkArrayBase();
template hkFixedArray<hkbGeneratorSyncInfo *>::hkFixedArray();
template hkLocalBuffer<hkbGeneratorSyncInfo *>::hkLocalBuffer(int, char const *);
template hkPadSpu<hkbGeneratorSyncInfo **>::hkPadSpu();
template hkArray<hkbRadialSelectorGenerator::GeneratorPair, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>::~hkArrayBase();
template hkLocalBuffer<hkbGeneratorSyncInfo *>::~hkLocalBuffer();
template hkArray<hkbRadialSelectorGenerator::GeneratorPair, hkContainerHeapAllocator> & hkArray<hkbRadialSelectorGenerator::GeneratorPair, hkContainerHeapAllocator>::operator=(hkArray<hkbRadialSelectorGenerator::GeneratorPair, hkContainerHeapAllocator> const &);
template void hkPadSpu<hkbGeneratorSyncInfo **>::operator=(hkbGeneratorSyncInfo **);
template hkbRadialSelectorGenerator::GeneratorPair & hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>::operator[](int);
template hkbRadialSelectorGenerator::GeneratorPair const & hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>::operator[](int) const;
template hkbGeneratorSyncInfo *& hkFixedArray<hkbGeneratorSyncInfo *>::operator[](int);
template struct EmitConversion<hkPadSpu<hkbGeneratorSyncInfo **>, hkbGeneratorSyncInfo **>;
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
