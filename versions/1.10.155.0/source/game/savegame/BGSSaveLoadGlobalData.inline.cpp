// The inline functions and templates of headers that the original's compiler wrote out for BGSSaveLoadGlobalData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BGSActorCellEvent;
struct __declspec(dllexport) BGSActorEvent;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) ImageSpaceModifierInstance;
class __declspec(dllexport) TES;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/bgsactorevents.h"
#include "game/savegame/bgsreconstructformsinallfilesmap.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/bgssaveloadglobaldata.local.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/fileio/tes.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/gameplay/tesglobal.h"
#include "shared/tesforms/world/imagespacemodifierinstance.h"
#include "shared/tesforms/world/tesimagespacemodifier.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSCRC32::CRC<TESGlobal *>(TESGlobal *const &, unsigned int);
template unsigned int BSCRC32::CRC<TESGlobal *>(TESGlobal *const &, unsigned int, BSIntToType<8>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESGlobal *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template void TESDataHandler::ForEachFormOfType<AddToGlobalsMapFunctor>(ENUM_FORM_ID, AddToGlobalsMapFunctor &);
template void BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (TESGlobal *const &, bool const &)>(void (&)(TESGlobal *const &, bool const &), bool);
template bool BGSLoadGameBuffer::LoadFormID<TESImageSpaceModifier>(TESImageSpaceModifier *&);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESGlobal *const &, bool const &, BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(TESGlobal *const &, bool const &, BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSTDefaultScrapScatterTable<TESGlobal *, bool>::BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<TESGlobal *, bool, BSTDefaultScrapScatterTable<TESGlobal *, bool>>>::BSTHashMapBase();
template BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<TESGlobal *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<TESGlobal *, bool>::BSTScatterTableDefaultKVStorage(TESGlobal *const &, bool const &);
template BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage> *, TESGlobal *const &, bool const &);
template BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScrapHashMap<TESGlobal *, bool>::BSTScrapHashMap();
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage> const *);
#endif
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::Iterator(BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage> const *);
#endif
template BSTDefaultScrapScatterTable<TESGlobal *, bool>::~BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<TESGlobal *, bool, BSTDefaultScrapScatterTable<TESGlobal *, bool>>>::~BSTHashMapBase();
template BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<TESGlobal *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScrapHashMap<TESGlobal *, bool>::~BSTScrapHashMap();
template BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::~Iterator();
template void BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(bool const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const & BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::operator++();
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(TESGlobal *const &, bool const &) const;
template BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<TESGlobal *, bool, BSTDefaultScrapScatterTable<TESGlobal *, bool>>>::Begin();
template BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl();
template void BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage> *, TESGlobal *const &, bool const &);
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<TESGlobal *, bool, BSTDefaultScrapScatterTable<TESGlobal *, bool>>>::End();
template BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl();
template void BSTHashMapBase<BSTHashMapTraits<TESGlobal *, bool, BSTDefaultScrapScatterTable<TESGlobal *, bool>>>::GetAt(BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, TESGlobal *&, bool &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, TESGlobal *&, bool &) const;
template BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage> *);
template struct Emit<unsigned int (TESDataHandler::*)(), &TESDataHandler::GetNextFormID>;
template BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage> const *);
template struct Emit<BGSReconstructFormsInAllFilesMap * (BGSSaveLoadGame::*)(), &BGSSaveLoadGame::GetReconstructFormsMap>;
template unsigned int BSTScatterTableDefaultHashPolicy<TESGlobal *>::Hash(TESGlobal *const &) const;
template BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(TESGlobal *const &, bool const &);
template TESGlobal *const & BSTScatterTableDefaultKVStorage<TESGlobal *, bool>::QKey() const;
template TESGlobal *const & BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template bool const & BSTScatterTableDefaultKVStorage<TESGlobal *, bool>::QValue() const;
template bool const & BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template bool BSTHashMapBase<BSTHashMapTraits<TESGlobal *, bool, BSTDefaultScrapScatterTable<TESGlobal *, bool>>>::Remove(TESGlobal *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESGlobal *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(TESGlobal *const &);
template bool BSTHashMapBase<BSTHashMapTraits<TESGlobal *, bool, BSTDefaultScrapScatterTable<TESGlobal *, bool>>>::SetAt(TESGlobal *const &, bool const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(TESGlobal *const &, bool const &);
template struct Emit<void (BGSSaveLoadGame::*)(bool), &BGSSaveLoadGame::SetPlayerLocationInvalid>;
template struct Emit<void (BGSSaveLoadGame::*)(bool), &BGSSaveLoadGame::SetPositioningPlayerCharacter>;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<TESGlobal *, bool>::SetValue(bool const &);
template void BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>::SetValue(bool const &);

#ifdef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESGlobal *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::Iterator(BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<TESGlobal *, bool, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
#endif
