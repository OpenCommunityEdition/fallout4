// The inline functions and templates of headers that the original's compiler wrote out for BSResourceReloadManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstlist.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsresourcereloadmanager.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#ifdef BETAVERSION
#include "bsshader/bsdirectorymonitor.h"
#endif

template BSTList<NiAVObject *, ::BSTListHeapAllocator>::BSTList();
template BSTList<BSResourceReloadManager::MaterialReloadData, ::BSTListHeapAllocator>::BSTList();
template BSTList<BSFixedString, ::BSTListHeapAllocator>::BSTList();
template BSTListConstIterator<NiAVObject *>::BSTListConstIterator(BSTListNode<NiAVObject *> *);
template BSTListConstIterator<BSResourceReloadManager::MaterialReloadData>::BSTListConstIterator(BSTListNode<BSResourceReloadManager::MaterialReloadData> *);
template BSTListConstIterator<BSFixedString>::BSTListConstIterator(BSTListNode<BSFixedString> *);
template BSTListHeapAllocator<NiAVObject *>::BSTListHeapAllocator();
template BSTListHeapAllocator<BSResourceReloadManager::MaterialReloadData>::BSTListHeapAllocator();
template BSTListHeapAllocator<BSFixedString>::BSTListHeapAllocator();
template BSTListIterator<NiAVObject *>::BSTListIterator(BSTListNode<NiAVObject *> *);
template BSTListIterator<BSResourceReloadManager::MaterialReloadData>::BSTListIterator(BSTListNode<BSResourceReloadManager::MaterialReloadData> *);
template BSTListIterator<BSFixedString>::BSTListIterator(BSTListNode<BSFixedString> *);
template BSTSingletonSDM<BSResourceReloadManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSResourceReloadManager, BSTSingletonSDMOpStaticBuffer<BSResourceReloadManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSResourceReloadManager>::BSTSingletonSDMOpStaticBuffer();
template BSTList<NiAVObject *, ::BSTListHeapAllocator>::~BSTList();
template BSTList<BSResourceReloadManager::MaterialReloadData, ::BSTListHeapAllocator>::~BSTList();
template BSTList<BSFixedString, ::BSTListHeapAllocator>::~BSTList();
template BSTListConstIterator<NiAVObject *>::~BSTListConstIterator();
template BSTListConstIterator<BSResourceReloadManager::MaterialReloadData>::~BSTListConstIterator();
template BSTListConstIterator<BSFixedString>::~BSTListConstIterator();
template BSTListIterator<NiAVObject *>::~BSTListIterator();
template BSTListIterator<BSResourceReloadManager::MaterialReloadData>::~BSTListIterator();
template BSTListIterator<BSFixedString>::~BSTListIterator();
template BSTSingletonSDM<BSResourceReloadManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSResourceReloadManager, BSTSingletonSDMOpStaticBuffer<BSResourceReloadManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSResourceReloadManager>::~BSTSingletonSDMOpStaticBuffer();
template bool BSTListConstIterator<BSResourceReloadManager::MaterialReloadData>::operator!=(BSTListConstIterator<BSResourceReloadManager::MaterialReloadData> const &) const;
template bool BSTListConstIterator<BSFixedString>::operator!=(BSTListConstIterator<BSFixedString> const &) const;
template NiAVObject *& BSTListIterator<NiAVObject *>::operator*() const;
template BSResourceReloadManager::MaterialReloadData & BSTListIterator<BSResourceReloadManager::MaterialReloadData>::operator*() const;
template BSFixedString & BSTListIterator<BSFixedString>::operator*() const;
template BSTListIterator<BSResourceReloadManager::MaterialReloadData> & BSTListIterator<BSResourceReloadManager::MaterialReloadData>::operator++();
template BSTListIterator<BSFixedString> & BSTListIterator<BSFixedString>::operator++();
template void BSTList<BSResourceReloadManager::MaterialReloadData, ::BSTListHeapAllocator>::AddBack(BSTListNode<BSResourceReloadManager::MaterialReloadData> *);
template void BSTList<BSFixedString, ::BSTListHeapAllocator>::AddBack(BSTListNode<BSFixedString> *);
template void BSTList<NiAVObject *, ::BSTListHeapAllocator>::AddFront(BSTListNode<NiAVObject *> *);
template BSTListNode<NiAVObject *> * BSTListHeapAllocator<NiAVObject *>::Allocate();
template BSTListNode<BSResourceReloadManager::MaterialReloadData> * BSTListHeapAllocator<BSResourceReloadManager::MaterialReloadData>::Allocate();
template BSTListNode<BSFixedString> * BSTListHeapAllocator<BSFixedString>::Allocate();
template BSTListIterator<NiAVObject *> BSTList<NiAVObject *, ::BSTListHeapAllocator>::Begin();
template BSTListIterator<BSResourceReloadManager::MaterialReloadData> BSTList<BSResourceReloadManager::MaterialReloadData, ::BSTListHeapAllocator>::Begin();
template BSTListIterator<BSFixedString> BSTList<BSFixedString, ::BSTListHeapAllocator>::Begin();
template void BSTList<NiAVObject *, ::BSTListHeapAllocator>::Clear();
template void BSTList<BSResourceReloadManager::MaterialReloadData, ::BSTListHeapAllocator>::Clear();
template void BSTList<BSFixedString, ::BSTListHeapAllocator>::Clear();
template void BSTListNode<NiAVObject *>::ConstructT(NiAVObject *const &);
template void BSTListNode<BSResourceReloadManager::MaterialReloadData>::ConstructT(BSResourceReloadManager::MaterialReloadData const &);
template void BSTListNode<BSFixedString>::ConstructT(BSFixedString const &);
template bool BSTList<NiAVObject *, ::BSTListHeapAllocator>::CreateList();
template bool BSTList<BSResourceReloadManager::MaterialReloadData, ::BSTListHeapAllocator>::CreateList();
template bool BSTList<BSFixedString, ::BSTListHeapAllocator>::CreateList();
template BSTListNode<NiAVObject *> * BSTList<NiAVObject *, ::BSTListHeapAllocator>::CreateNode(NiAVObject *const &);
template BSTListNode<BSResourceReloadManager::MaterialReloadData> * BSTList<BSResourceReloadManager::MaterialReloadData, ::BSTListHeapAllocator>::CreateNode(BSResourceReloadManager::MaterialReloadData const &);
template BSTListNode<BSFixedString> * BSTList<BSFixedString, ::BSTListHeapAllocator>::CreateNode(BSFixedString const &);
template void BSTListHeapAllocator<NiAVObject *>::Deallocate(BSTListNode<NiAVObject *> *);
template void BSTListHeapAllocator<BSResourceReloadManager::MaterialReloadData>::Deallocate(BSTListNode<BSResourceReloadManager::MaterialReloadData> *);
template void BSTListHeapAllocator<BSFixedString>::Deallocate(BSTListNode<BSFixedString> *);
template void BSTList<NiAVObject *, ::BSTListHeapAllocator>::DestroyList();
template void BSTList<BSResourceReloadManager::MaterialReloadData, ::BSTListHeapAllocator>::DestroyList();
template void BSTList<BSFixedString, ::BSTListHeapAllocator>::DestroyList();
template void BSTListNode<NiAVObject *>::DestroyT();
template void BSTListNode<BSResourceReloadManager::MaterialReloadData>::DestroyT();
template void BSTListNode<BSFixedString>::DestroyT();
template BSTListIterator<BSResourceReloadManager::MaterialReloadData> BSTList<BSResourceReloadManager::MaterialReloadData, ::BSTListHeapAllocator>::End();
template BSTListIterator<BSFixedString> BSTList<BSFixedString, ::BSTListHeapAllocator>::End();
template bool BSTList<NiAVObject *, ::BSTListHeapAllocator>::QEmpty() const;
template void BSTList<NiAVObject *, ::BSTListHeapAllocator>::Remove(BSTListNode<NiAVObject *> *);
template void BSTList<NiAVObject *, ::BSTListHeapAllocator>::RemoveFirst();

#ifdef BETAVERSION
template BSTListConstIterator<BSFixedString>::BSTListConstIterator(BSTListConstIterator<BSFixedString> const &);
template BSTListIterator<BSFixedString>::BSTListIterator(BSTListIterator<BSFixedString> const &);
template BSTListConstIterator<BSFixedString> const & BSTListConstIterator<BSFixedString>::operator=(BSTListConstIterator<BSFixedString> const &);
template BSTListIterator<BSFixedString> const & BSTListIterator<BSFixedString>::operator=(BSTListIterator<BSFixedString> const &);
template bool BSTList<BSResourceReloadManager::MaterialReloadData, ::BSTListHeapAllocator>::QEmpty() const;
template void BSTList<BSFixedString, ::BSTListHeapAllocator>::Remove(BSTListNode<BSFixedString> *);
template BSTListIterator<BSFixedString> BSTList<BSFixedString, ::BSTListHeapAllocator>::RemoveAt(BSTListIterator<BSFixedString>);
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
#ifdef BETAVERSION
void EmitCall1(BSDirectoryMonitor::NotificationReceiver *p, const char * a0) { p->BSDirectoryMonitor::NotificationReceiver::OnFileChanged(a0); }
#endif
#pragma inline_depth()
