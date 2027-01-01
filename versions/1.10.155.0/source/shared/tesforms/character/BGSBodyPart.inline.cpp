// The inline functions and templates of headers that the original's compiler wrote out for BGSBodyPart.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSBodyPart;
class __declspec(dllexport) ModelReferenceEffect;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraplist.h"
#include "bscore/bstarray.h"
#include "bscore/bstlist.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsattachtechniques.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/processlists.h"
#include "game/magic/modelreferenceeffect.h"
#include "shared/fileio/tesfile.h"
#include "shared/tesforms/character/bgsbodypart.h"
#include "shared/tesforms/character/bgsbodypart.local.h"

template bool TESFile::GetChunkDataStructStream<OLD_PART_DATA>(OLD_PART_DATA &);
template bool TESFile::GetChunkDataStructStream<PART_DATA>(PART_DATA &);
template BSScrapList<ModelReferenceEffect *>::BSScrapList();
template BSTList<ModelReferenceEffect *, ::BSTListScrapAllocator>::BSTList();
template BSTListConstIterator<ModelReferenceEffect *>::BSTListConstIterator(BSTListNode<ModelReferenceEffect *> *);
template BSTListIterator<ModelReferenceEffect *>::BSTListIterator(BSTListNode<ModelReferenceEffect *> *);
template BSTListScrapAllocator<ModelReferenceEffect *>::BSTListScrapAllocator();
template BSTList<ModelReferenceEffect *, ::BSTListScrapAllocator>::~BSTList();
template BSTListConstIterator<ModelReferenceEffect *>::~BSTListConstIterator();
template BSTListIterator<ModelReferenceEffect *>::~BSTListIterator();
template bool BSTListConstIterator<ModelReferenceEffect *>::operator!=(BSTListConstIterator<ModelReferenceEffect *> const &) const;
template ModelReferenceEffect *& BSTListIterator<ModelReferenceEffect *>::operator*() const;
template BSTListIterator<ModelReferenceEffect *> & BSTListIterator<ModelReferenceEffect *>::operator++();
template void BSTList<ModelReferenceEffect *, ::BSTListScrapAllocator>::AddFront(BSTListNode<ModelReferenceEffect *> *);
template BSTListNode<ModelReferenceEffect *> * BSTListScrapAllocator<ModelReferenceEffect *>::Allocate();
template BSTListIterator<ModelReferenceEffect *> BSTList<ModelReferenceEffect *, ::BSTListScrapAllocator>::Begin();
template void BSTList<ModelReferenceEffect *, ::BSTListScrapAllocator>::Clear();
template void BSTListNode<ModelReferenceEffect *>::ConstructT(ModelReferenceEffect *const &);
template bool BSTList<ModelReferenceEffect *, ::BSTListScrapAllocator>::CreateList();
template BSTListNode<ModelReferenceEffect *> * BSTList<ModelReferenceEffect *, ::BSTListScrapAllocator>::CreateNode(ModelReferenceEffect *const &);
template void BSTListScrapAllocator<ModelReferenceEffect *>::Deallocate(BSTListNode<ModelReferenceEffect *> *);
template void BSTList<ModelReferenceEffect *, ::BSTListScrapAllocator>::DestroyList();
template void BSTListNode<ModelReferenceEffect *>::DestroyT();
template BSTListIterator<ModelReferenceEffect *> BSTList<ModelReferenceEffect *, ::BSTListScrapAllocator>::End();
