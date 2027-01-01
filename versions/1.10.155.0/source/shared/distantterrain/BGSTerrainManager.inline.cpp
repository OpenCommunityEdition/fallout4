// The inline functions and templates of headers that the original's compiler wrote out for BGSTerrainManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSSceneGraph;
class __declspec(dllexport) TES;
class __declspec(dllexport) BGSTerrainManager;
class __declspec(dllexport) BGSTerrainNode;
class __declspec(dllexport) BGSTerrainUtils;
class __declspec(dllexport) BGSTerrainUpdateManager;
class __declspec(dllexport) BSSubIndexTriShape;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsscenegraph.h"
#include "bsmain/bssubindextrishape.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceentryqueue.h"
#include "shared/distantterrain/bgsterrainmanager.h"
#include "shared/distantterrain/bgsterrainnode.h"
#include "shared/distantterrain/bgsterrainupdatemanager.h"
#include "shared/distantterrain/bgsterrainutils.h"
#include "shared/fileio/tes.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/bstrishape.h"
#endif

template void BSTArray<BGSTerrainNode *, BSTArrayHeapAllocator>::ConstructItems<BGSTerrainNode *const &>(unsigned int, unsigned int, BGSTerrainNode *const &);
template unsigned int Find<BGSTerrainNode *, ArrayEqualFunctor<BGSTerrainNode *, BGSTerrainNode *>, BSTArrayHeapAllocator, BGSTerrainNode *>(BSTArray<BGSTerrainNode *, BSTArrayHeapAllocator> const &, BGSTerrainNode *const &, unsigned int, ArrayEqualFunctor<BGSTerrainNode *, BGSTerrainNode *> const &);
template unsigned int Find<BGSTerrainNode *, BSTArrayHeapAllocator, BGSTerrainNode *>(BSTArray<BGSTerrainNode *, BSTArrayHeapAllocator> const &, BGSTerrainNode *const &);
template BSTArray<BGSQueuedTerrainUpdate *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSTerrainNode *, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BGSTerrainNode *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BGSTerrainNode *>::BSTArrayConstIterator(BGSTerrainNode *const *);
template BSTArrayConstIterator<BGSTerrainNode *>::BSTArrayConstIterator(BSTArrayConstIterator<BGSTerrainNode *> const &);
template BSTArrayIterator<BGSTerrainNode *>::BSTArrayIterator(BGSTerrainNode **);
template BSTArrayIterator<BGSTerrainNode *>::BSTArrayIterator(BSTArrayIterator<BGSTerrainNode *> const &);
template BSTArray<BGSQueuedTerrainUpdate *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSTerrainNode *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BGSTerrainNode *>::~BSTArrayConstIterator();
template BSTArrayIterator<BGSTerrainNode *>::~BSTArrayIterator();
template BSTArrayIterator<BGSTerrainNode *> const & BSTArrayIterator<BGSTerrainNode *>::operator=(BSTArrayIterator<BGSTerrainNode *> const &);
template bool BSTArrayConstIterator<BGSTerrainNode *>::operator!=(BSTArrayConstIterator<BGSTerrainNode *> const &) const;
template BGSTerrainNode *& BSTArray<BGSTerrainNode *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSTerrainNode *const & BSTArray<BGSTerrainNode *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSTerrainNode *& BSTArrayIterator<BGSTerrainNode *>::operator*() const;
template BSTArrayIterator<BGSTerrainNode *> & BSTArrayIterator<BGSTerrainNode *>::operator++();
template bool ArrayEqualFunctor<BGSTerrainNode *, BGSTerrainNode *>::operator()(BGSTerrainNode *const &, BGSTerrainNode *const &) const;
template unsigned int BSTArray<BGSTerrainNode *, BSTArrayHeapAllocator>::Add(BGSTerrainNode *const &);
template unsigned int BSTArray<BGSTerrainNode *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BGSQueuedTerrainUpdate *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSTerrainNode *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSQueuedTerrainUpdate *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSTerrainNode *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<BGSTerrainNode *, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BGSTerrainNode *>);
template bool BSTArray<BGSTerrainNode *, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTArray<BGSTerrainNode *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BGSTerrainNode *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BGSTerrainNode *> BSTArray<BGSTerrainNode *, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BGSTerrainNode *>);
template BSTArrayIterator<BGSTerrainNode *> BSTArray<BGSTerrainNode *, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BGSTerrainNode *>);
template void BSTArray<BGSTerrainNode *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<BGSTerrainNode *> BSTArray<BGSTerrainNode *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSTerrainNode *> BSTArray<BGSTerrainNode *, BSTArrayHeapAllocator>::end();
