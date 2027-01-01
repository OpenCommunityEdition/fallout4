// The inline functions and templates of headers that the original's compiler wrote out for BGSOpenCloseForm.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiControllerManager;
class __declspec(dllexport) NiControllerSequence;
class __declspec(dllexport) NiObjectNET;
class __declspec(dllexport) NiTimeController;
class __declspec(dllexport) Main;
class __declspec(dllexport) TESObjectDOOR;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/misc/main.h"
#include "gamebryo/corelibs/nianimation/nicontrollermanager.h"
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/tesforms/objects/tesobjectdoor.h"
#include "shared/tesforms/world/tesobjectrefr.h"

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

template unsigned int BSCRC32::CRC<TESObjectREFR const *>(TESObjectREFR const *const &, unsigned int);
template unsigned int BSCRC32::CRC<TESObjectREFR const *>(TESObjectREFR const *const &, unsigned int, BSIntToType<8>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESObjectREFR const *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<bool>(BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESObjectREFR const *const &, bool &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (TESObjectREFR const *const &, bool const &)>(void (&)(TESObjectREFR const *const &, bool const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESObjectREFR const *const &, bool const &, BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(TESObjectREFR const *const &, bool const &, BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSTDefaultScatterTable<TESObjectREFR const *, bool>::BSTDefaultScatterTable();
template BSTHashMap<TESObjectREFR const *, bool, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<TESObjectREFR const *, bool, BSTDefaultScatterTable<TESObjectREFR const *, bool>>>::BSTHashMapBase();
template BSTScatterTable<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<TESObjectREFR const *, bool>::BSTScatterTableDefaultKVStorage(TESObjectREFR const *const &, bool const &);
template BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage> *, TESObjectREFR const *const &, bool const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTDefaultScatterTable<TESObjectREFR const *, bool>::~BSTDefaultScatterTable();
template BSTHashMap<TESObjectREFR const *, bool, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<TESObjectREFR const *, bool, BSTDefaultScatterTable<TESObjectREFR const *, bool>>>::~BSTHashMapBase();
template BSTScatterTable<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template NiPointer<NiTimeController> & NiPointer<NiTimeController>::operator=(NiTimeController *);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(bool const &);
template struct EmitConversion<NiPointer<NiControllerSequence>, NiControllerSequence *>;
template struct EmitConversion<NiPointer<NiTimeController>, NiTimeController *>;
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(TESObjectREFR const *const &, bool const &) const;
template NiTimeController * NiPointer<NiTimeController>::Acquire(NiTimeController *);
template BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage> *, TESObjectREFR const *const &, bool const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTHashMapBase<BSTHashMapTraits<TESObjectREFR const *, bool, BSTDefaultScatterTable<TESObjectREFR const *, bool>>>::GetAt(TESObjectREFR const *const &, bool &) const;
template BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESObjectREFR const *const &) const;
template NiPointer<NiControllerSequence> const & NiTArray<NiPointer<NiControllerSequence>, NiTNewInterface<NiPointer<NiControllerSequence>>>::GetAt(unsigned int) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(TESObjectREFR const *const &, bool &) const;
template struct Emit<TESObjectREFR * (*)(), &TESObjectREFR::GetBackgroundLoadingRef>;
template BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage> *);
template unsigned int NiTArray<NiPointer<NiControllerSequence>, NiTNewInterface<NiPointer<NiControllerSequence>>>::GetSize() const;
template unsigned int BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>::Hash(TESObjectREFR const *const &) const;
template BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(TESObjectREFR const *const &, bool const &);
template TESObjectREFR const *const & BSTScatterTableDefaultKVStorage<TESObjectREFR const *, bool>::QKey() const;
template TESObjectREFR const *const & BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template bool const & BSTScatterTableDefaultKVStorage<TESObjectREFR const *, bool>::QValue() const;
template bool const & BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void NiPointer<NiTimeController>::Release(NiTimeController *);
template bool BSTHashMapBase<BSTHashMapTraits<TESObjectREFR const *, bool, BSTDefaultScatterTable<TESObjectREFR const *, bool>>>::Remove(TESObjectREFR const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESObjectREFR const *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(TESObjectREFR const *const &);
template bool BSTHashMapBase<BSTHashMapTraits<TESObjectREFR const *, bool, BSTDefaultScatterTable<TESObjectREFR const *, bool>>>::SetAt(TESObjectREFR const *const &, bool const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(TESObjectREFR const *const &, bool const &);
template struct Emit<void (LOADED_REF_DATA::*)(unsigned int, bool), &LOADED_REF_DATA::SetFlag>;
template struct Emit<void (TESObjectREFR::*)(unsigned int, bool), &TESObjectREFR::SetLoadedDataFlag>;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<TESObjectREFR const *, bool>::SetValue(bool const &);
template void BSTScatterTableEntry<TESObjectREFR const *, bool, ::BSTScatterTableDefaultKVStorage>::SetValue(bool const &);
