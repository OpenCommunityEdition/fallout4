// The inline functions and templates of headers that the original's compiler wrote out for BGSGameScriptTrackedStatsEventHandler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/bstscrapstlallocator.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/eventhandlers/bgsgamescripttrackedstatseventhandler.h"

template BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int> && std::move<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int> &>(BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int> &);
template BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> && std::move<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> &>(BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> &);
template BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>>::BSTArrayConstIterator(BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int> const *);
template BSTArrayConstIterator<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>>::BSTArrayConstIterator(BSTArrayConstIterator<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>> const &);
template BSTArrayIterator<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>>::BSTArrayIterator(BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int> *);
template BSTArrayIterator<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>>::BSTArrayIterator(BSTArrayIterator<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>> const &);
template BSTSingletonSDM<GameScript::TrackedStatsEventHandler, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<GameScript::TrackedStatsEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::TrackedStatsEventHandler>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<GameScript::TrackedStatsEventHandler>::BSTSingletonSDMOpStaticBuffer();
template BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>::BSTTuple(BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int> &&);
template BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>::BSTTuple(BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const &, int const &);
template BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>>::~BSTArrayIterator();
template BSTSingletonSDM<GameScript::TrackedStatsEventHandler, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<GameScript::TrackedStatsEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::TrackedStatsEventHandler>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<GameScript::TrackedStatsEventHandler>::~BSTSingletonSDMOpStaticBuffer();
template BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>::~BSTTuple();
template BSTArrayIterator<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>> const & BSTArrayIterator<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>>::operator=(BSTArrayIterator<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>> const &);
template bool BSTArrayConstIterator<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>>::operator!=(BSTArrayConstIterator<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>> const &) const;
template BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int> & BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int> const & BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int> const & BSTArrayConstIterator<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>>::operator*() const;
template BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int> & BSTArrayIterator<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>>::operator*() const;
template BSTArrayConstIterator<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>> & BSTArrayConstIterator<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>>::operator++();
template BSTArrayIterator<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>> & BSTArrayIterator<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>>::operator++();
template unsigned int BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>, BSTArrayHeapAllocator>::Add(BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int> &&);
template unsigned int BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>>);
template void BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template BSTArrayIterator<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>> BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>>);
template void BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>> BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>> BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>> BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>> BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template void BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>> BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTTuple<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, int>>);
#endif
