// The inline functions and templates of headers that the original's compiler wrote out for PipboyMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) Viewport; } }
class __declspec(dllexport) Inventory3DManager;
class __declspec(dllexport) UI;
class __declspec(dllexport) PipboyMenu;
namespace Interface3D { class __declspec(dllexport) Renderer; }
class __declspec(dllexport) PipboyManager;
class __declspec(dllexport) PipboyRadioMenu;
class __declspec(dllexport) PipboyMapMenu;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsmenu/imenu.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/ui.h"
#include "bsmenu/uimessage.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/playercharacter.h"
#include "game/interface/bsidleinputwatcher.h"
#include "game/interface/interface3drenderer.h"
#include "game/interface/inventory3dmanager.h"
#include "game/interface/menus/pipboymapmenu.h"
#include "game/interface/menus/pipboymenu.h"
#include "game/interface/menus/pipboyradiomenu.h"
#include "game/interface/pipboymanager.h"
#include "scaleform/render/render_viewport.h"
#include "shared/tesforms/character/bgsbasealias.h"

template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<char const *>(BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned short const &, char const *&) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned short const &, char const *const &)>(void (&)(unsigned short const &, char const *const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned short const &, char const *const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned short const &, char const *const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSTDefaultScatterTable<unsigned short, char const *>::BSTDefaultScatterTable();
template BSTEventSink<IdleInputEvent>::BSTEventSink();
template BSTHashMap<unsigned short, char const *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned short, char const *, BSTDefaultScatterTable<unsigned short, char const *>>>::BSTHashMapBase();
template BSTScatterTable<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<unsigned short, char const *>::BSTScatterTableDefaultKVStorage(unsigned short const &, char const *const &);
template BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage> *, unsigned short const &, char const *const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template TMenuFactory<PipboyMenu, g_pPipboyMenuNameA>::TMenuFactory(void (*)());
template BSTDefaultScatterTable<unsigned short, char const *>::~BSTDefaultScatterTable();
template BSTEventSink<IdleInputEvent>::~BSTEventSink();
template BSTHashMap<unsigned short, char const *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned short, char const *, BSTDefaultScatterTable<unsigned short, char const *>>>::~BSTHashMapBase();
template BSTScatterTable<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(char const *const &);
template BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage> *, unsigned short const &, char const *const &);
template IMenu * TMenuFactory<PipboyMenu, g_pPipboyMenuNameA>::CreateMenu(UIMessage const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned short, char const *, BSTDefaultScatterTable<unsigned short, char const *>>>::GetAt(unsigned short const &, char const *&) const;
template BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned short const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned short const &, char const *&) const;
template BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned short const &, char const *const &);
template unsigned short const & BSTScatterTableDefaultKVStorage<unsigned short, char const *>::QKey() const;
template unsigned short const & BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<unsigned short, char const *, BSTDefaultScatterTable<unsigned short, char const *>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template char const *const & BSTScatterTableDefaultKVStorage<unsigned short, char const *>::QValue() const;
template char const *const & BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTEventSource<IdleInputEvent>::RegisterSink(BSTEventSink<IdleInputEvent> *);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template bool BSTHashMapBase<BSTHashMapTraits<unsigned short, char const *, BSTDefaultScatterTable<unsigned short, char const *>>>::SetAt(unsigned short const &, char const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned short const &, char const *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned short, char const *>::SetValue(char const *const &);
template void BSTScatterTableEntry<unsigned short, char const *, ::BSTScatterTableDefaultKVStorage>::SetValue(char const *const &);
template void BSTEventSource<IdleInputEvent>::UnregisterSink(BSTEventSink<IdleInputEvent> *);
