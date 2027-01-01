// The inline functions and templates of headers that the original's compiler wrote out for PipboyMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PipboyMenu;
namespace Interface3D { class __declspec(dllexport) Renderer; }
class __declspec(dllexport) PipboyRadioMenu;
class __declspec(dllexport) PipboyMapMenu;

#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "game/interface/bsidleinputwatcher.h"
#include "game/interface/interface3drenderer.h"
#include "game/interface/menus/pipboymapmenu.h"
#include "game/interface/menus/pipboymenu.h"
#include "game/interface/menus/pipboyradiomenu.h"

template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<char const *>(BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned short const &, char const *&) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned short, char const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned short const &, char const *const &)>(void (&)(unsigned short const &, char const *const &), bool);
template BSTDefaultScatterTable<unsigned short, char const *>::BSTDefaultScatterTable();
template BSTEventSink<IdleInputEvent>::BSTEventSink();
template BSTHashMap<unsigned short, char const *, BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned short, char const *, BSTDefaultScatterTable<unsigned short, char const *>>>::BSTHashMapBase<BSTHashMapTraits<unsigned short, char const *, BSTDefaultScatterTable<unsigned short, char const *>>>();
template BSTScatterTable<unsigned short, char const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned short, char const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<unsigned short, char const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTDefaultScatterTable<unsigned short, char const *>::~BSTDefaultScatterTable();
template BSTEventSink<IdleInputEvent>::~BSTEventSink();
template BSTHashMap<unsigned short, char const *, BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned short, char const *, BSTDefaultScatterTable<unsigned short, char const *>>>::~BSTHashMapBase<BSTHashMapTraits<unsigned short, char const *, BSTDefaultScatterTable<unsigned short, char const *>>>();
template BSTScatterTable<unsigned short, char const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned short, char const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<unsigned short, char const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage> *);
template unsigned short const & BSTScatterTableDefaultKVStorage<unsigned short, char const *>::QKey() const;
template unsigned short const & BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<unsigned short, char const *, BSTDefaultScatterTable<unsigned short, char const *>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<unsigned short, char const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template char const *const & BSTScatterTableDefaultKVStorage<unsigned short, char const *>::QValue() const;
template char const *const & BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTEventSource<IdleInputEvent>::RegisterSink(BSTEventSink<IdleInputEvent> *);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned short, char const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned short, char const *>::SetValue(char const *const &);
template void BSTScatterTableEntry<unsigned short, char const *, BSTScatterTableDefaultKVStorage>::SetValue(char const *const &);
template void BSTEventSource<IdleInputEvent>::UnregisterSink(BSTEventSink<IdleInputEvent> *);
