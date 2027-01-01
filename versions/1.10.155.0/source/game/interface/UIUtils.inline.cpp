// The inline functions and templates of headers that the original's compiler wrote out for UIUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace DirectX { struct __declspec(dllexport) XMFLOAT4; }
class __declspec(dllexport) NiPick;

#include <iosfwd>
#include <xmemory0>
#include <xstring>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/interface/uiutils.local.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magictarget.h"
#include "gamebryo/corelibs/nicollision/nipick.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/objects/tesobjectdoor.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>::Add<TESObjectREFR *>(TESObjectREFR *);
template void BSTArray<NiPointer<Actor>, BSTArrayHeapAllocator>::ConstructItems<NiPointer<Actor> const &>(unsigned int, unsigned int, NiPointer<Actor> const &);
template void BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>::ConstructItems<TESObjectREFR *>(unsigned int, unsigned int, TESObjectREFR *);
template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<UpdateHPGainFunctor>(UpdateHPGainFunctor &);
template void ActiveEffectList::ForEach<UpdateHPGainFunctor>(UpdateHPGainFunctor &);
template void MagicTarget::ForEachActiveEffect<UpdateHPGainFunctor>(UpdateHPGainFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<char>(BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedStringCS const &, char &) const;
template TESObjectDOOR * GetFormAsTypeChecked<TESObjectDOOR>(TESForm *);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedStringCS const &, char const &)>(void (&)(BSFixedStringCS const &, char const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedStringCS const &, char const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSFixedStringCS const &, char const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSTArray<NiPointer<Actor>, BSTArrayHeapAllocator>::BSTArray();
template BSTDefaultScatterTable<BSFixedStringCS, char>::BSTDefaultScatterTable();
template BSTHashMap<BSFixedStringCS, char, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSFixedStringCS, char, BSTDefaultScatterTable<BSFixedStringCS, char>>>::BSTHashMapBase();
template BSTScatterTable<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<BSFixedStringCS, char>::BSTScatterTableDefaultKVStorage(BSFixedStringCS const &, char const &);
template BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage> *, BSFixedStringCS const &, char const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template std::basic_string<char, std::char_traits<char>, std::allocator<char>>::basic_string(std::basic_string<char, std::char_traits<char>, std::allocator<char>> const &, unsigned __int64, unsigned __int64, std::allocator<char> const &);
template BSTArray<NiPointer<Actor>, BSTArrayHeapAllocator>::~BSTArray();
template BSTDefaultScatterTable<BSFixedStringCS, char>::~BSTDefaultScatterTable();
template BSTHashMap<BSFixedStringCS, char, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSFixedStringCS, char, BSTDefaultScatterTable<BSFixedStringCS, char>>>::~BSTHashMapBase();
template BSTScatterTable<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<BSFixedStringCS, char>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(char const &);
template unsigned int BSTArray<NiPointer<Actor>, BSTArrayHeapAllocator>::Add(NiPointer<Actor> const &);
template unsigned int BSTArray<NiPointer<Actor>, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTArray<NiPointer<Actor>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage> *, BSFixedStringCS const &, char const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<NiPointer<Actor>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template NiPointer<Actor> const & BSTArray<NiPointer<Actor>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedStringCS, char, BSTDefaultScatterTable<BSFixedStringCS, char>>>::GetAt(BSFixedStringCS const &, char &) const;
template BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedStringCS const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSFixedStringCS const &, char &) const;
template struct Emit<const NiPoint3 & (NiPick::Record::*)() const, &NiPick::Record::GetIntersection>;
template BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage> *);
template struct Emit<const NiPoint3 & (NiPick::Record::*)() const, &NiPick::Record::GetNormal>;
template BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedStringCS const &, char const &);
template BSFixedStringCS const & BSTScatterTableDefaultKVStorage<BSFixedStringCS, char>::QKey() const;
template BSFixedStringCS const & BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<BSFixedStringCS, char, BSTDefaultScatterTable<BSFixedStringCS, char>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template char const & BSTScatterTableDefaultKVStorage<BSFixedStringCS, char>::QValue() const;
template char const & BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedStringCS, char, BSTDefaultScatterTable<BSFixedStringCS, char>>>::SetAt(BSFixedStringCS const &, char const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedStringCS const &, char const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSFixedStringCS, char>::SetValue(char const &);
template void BSTScatterTableEntry<BSFixedStringCS, char, ::BSTScatterTableDefaultKVStorage>::SetValue(char const &);
template unsigned __int64 std::basic_string<char, std::char_traits<char>, std::allocator<char>>::find(char const *, unsigned __int64, unsigned __int64) const;
template struct Emit<const char * (*)(const char *, unsigned __int64, const char &), &std::char_traits<char>::find>;
template unsigned __int64 std::basic_string<char, std::char_traits<char>, std::allocator<char>>::find_first_of(char, unsigned __int64) const;
template std::allocator<char> std::basic_string<char, std::char_traits<char>, std::allocator<char>>::get_allocator() const;
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> std::basic_string<char, std::char_traits<char>, std::allocator<char>>::substr(unsigned __int64, unsigned __int64) const;
