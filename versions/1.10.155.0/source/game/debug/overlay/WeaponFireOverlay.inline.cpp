// The inline functions and templates of headers that the original's compiler wrote out for WeaponFireOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) ProjectileBeginUpdateEvent;
#endif

#ifdef BETAVERSION
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/projectile.h"
#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/lipsynchanimdb.h"
#endif

#ifdef BETAVERSION
template unsigned int ArrayPartitionRecursive<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, TupleUtils::SecondObjectSortingFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>(BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator> &, TupleUtils::SecondObjectSortingFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float> const &, unsigned int, unsigned int);
template void ArrayQuickSortRecursive<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, TupleUtils::SecondObjectSortingFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>(BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator> &, TupleUtils::SecondObjectSortingFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float> const &, unsigned int, unsigned int);
template void QuickSort<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, TupleUtils::SecondObjectSortingFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>(BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator> &, TupleUtils::SecondObjectSortingFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float> const &);
template BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> && std::move<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> &>(BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> &);
template BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>::BSPointerHandle(BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> const &);
template BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>::BSPointerHandle(BSUntypedPointerHandle<21, 5> const &);
template BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>::BSPointerHandle();
template BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>::BSPointerHandleSmartPointer(BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> &);
template BSScrapArray<BSTPoint2<float, BSTPointDefaultOps<float>>>::BSScrapArray(unsigned int, unsigned int);
template BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> *, BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTEventSink<ProjectileBeginUpdateEvent>::~BSTEventSink();
template BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> const & BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>::operator=(BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> const &);
template bool BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float> & BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> & BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template unsigned int BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Add(BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> &&);
template BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> BSPointerHandleManagerInterface<Projectile, HandleManager>::CreateHandle(Projectile *);
template BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> BSPointerHandleManagerInterface<Projectile, HandleManager>::GetCurrentHandle(Projectile const *);
template BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> BSPointerHandleManagerInterface<Projectile, HandleManager>::GetHandle(Projectile *);
template bool BSPointerHandleManagerInterface<Projectile, HandleManager>::GetSmartPointer(BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> &, NiPointer<Projectile> &);
template bool BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
template char const * BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> const * BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template unsigned int BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template void BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, 8>::Swap(BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float> *, BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float> *);
template BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::end() const;
#endif
