// The inline functions and templates of headers that the original's compiler wrote out for BGSSceneActionPackage.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSSceneActionPackage;
class __declspec(dllexport) ActorValue;
class __declspec(dllexport) Actor;

#include <new>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/package.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgssceneactionpackage.h"

template void AllocateSufficient<TESPackage *, BSTArrayHeapAllocator>(BSTArray<TESPackage *, BSTArrayHeapAllocator> &, unsigned int);
template void BSTArray<TESPackage *, BSTArrayHeapAllocator>::ConstructItems<TESPackage *const &>(unsigned int, unsigned int, TESPackage *const &);
template BSContainer::ForEachResult BSTArray<TESPackage *, BSTArrayHeapAllocator>::ForEach<BGSSceneActionPackage::CalculateCurrentScenePackageFunctor>(BGSSceneActionPackage::CalculateCurrentScenePackageFunctor &);
template BSTArrayIterator<TESPackage *>::BSTArrayIterator(TESPackage **);
template BSTArrayIterator<TESPackage *>::~BSTArrayIterator();
template TESPackage *& BSTArray<TESPackage *, BSTArrayHeapAllocator>::operator[](unsigned int);
template TESPackage *const & BSTArray<TESPackage *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template TESPackage *& BSTArrayIterator<TESPackage *>::operator*() const;
template BSTArrayIterator<TESPackage *> & BSTArrayIterator<TESPackage *>::operator++();
template unsigned int BSTArray<TESPackage *, BSTArrayHeapAllocator>::Add(TESPackage *const &);
template unsigned int BSTArray<TESPackage *, BSTArrayHeapAllocator>::QAllocSize() const;
template bool BSTArray<TESPackage *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template BSTArrayIterator<TESPackage *> BSTArray<TESPackage *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<TESPackage *> BSTArray<TESPackage *, BSTArrayHeapAllocator>::end();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BGSSceneActionPackage::CalculateCurrentScenePackageFunctor(); }
#pragma inline_depth()
