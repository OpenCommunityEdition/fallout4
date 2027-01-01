// The inline functions and templates of headers that the original's compiler wrote out for BSShaderAccumulator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) SunOcclusionTest;
class __declspec(dllexport) BSBatchRenderer;
class __declspec(dllexport) BSShaderAccumulator;
class __declspec(dllexport) NiAlphaAccumulator;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) ImageSpaceManager;
class __declspec(dllexport) ImageSpaceEffectRefraction;
class __declspec(dllexport) BSShaderProperty;
class __declspec(dllexport) BSShaderPropertyLightData;
#ifdef BETAVERSION
class __declspec(dllexport) BSSystemUtility;
#endif

#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsbatchrenderer.h"
#include "bsshader/bsmultiindextrishape.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/bsshaderpropertylightdata.h"
#include "bsshader/imagespaceeffectrefraction.h"
#include "bsshader/imagespacemanager.h"
#include "gamebryo/corelibs/nimain/nialphaaccumulator.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#ifdef BETAVERSION
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsshader/bsfadenode.h"
#include "bssystemutilities/bssystemutility.h"
#endif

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

template struct EmitConversion<NiPointer<BSShaderProperty>, BSShaderProperty *>;
template struct Emit<BSBatchRenderer * (BSBatchRenderer::GeometryGroup::*)(), &BSBatchRenderer::GeometryGroup::GetBatchRenderer>;
template struct Emit<bool (BSBatchRenderer::GeometryGroup::*)(unsigned int), &BSBatchRenderer::GeometryGroup::GetFlag>;
template struct Emit<const NiPointer<BSShaderProperty> & (BSMultiIndexTriShape::*)() const, &BSMultiIndexTriShape::QAdditionalShaderProperty>;

#ifdef BETAVERSION
template void BSTScatterTableBase<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFadeNode const *const &, unsigned int const &)>(void (&)(BSFadeNode const *const &, unsigned int const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFadeNode const *const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSFadeNode const *const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSTDefaultScatterTable<BSFadeNode const *, unsigned int>::BSTDefaultScatterTable();
template BSTHashMap<BSFadeNode const *, unsigned int, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSFadeNode const *, unsigned int, BSTDefaultScatterTable<BSFadeNode const *, unsigned int>>>::BSTHashMapBase();
template BSTScatterTable<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BSFadeNode const *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<BSFadeNode const *, unsigned int>::BSTScatterTableDefaultKVStorage(BSFadeNode const *const &, unsigned int const &);
template BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSFadeNode const *const &, unsigned int const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTDefaultScatterTable<BSFadeNode const *, unsigned int>::~BSTDefaultScatterTable();
template BSTHashMap<BSFadeNode const *, unsigned int, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSFadeNode const *, unsigned int, BSTDefaultScatterTable<BSFadeNode const *, unsigned int>>>::~BSTHashMapBase();
template BSTScatterTable<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BSFadeNode const *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(unsigned int const &);
template BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTHashMapBase<BSTHashMapTraits<BSFadeNode const *, unsigned int, BSTDefaultScatterTable<BSFadeNode const *, unsigned int>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSFadeNode const *const &, unsigned int const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFadeNode const *const &, unsigned int const &);
template BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template void BSTScatterTableBase<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template bool BSTHashMapBase<BSTHashMapTraits<BSFadeNode const *, unsigned int, BSTDefaultScatterTable<BSFadeNode const *, unsigned int>>>::SetAt(BSFadeNode const *const &, unsigned int const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFadeNode const *const &, unsigned int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSFadeNode const *, unsigned int>::SetValue(unsigned int const &);
template void BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>::SetValue(unsigned int const &);
#endif
