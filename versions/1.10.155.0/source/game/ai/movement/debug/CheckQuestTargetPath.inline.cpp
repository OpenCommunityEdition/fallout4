// The inline functions and templates of headers that the original's compiler wrote out for CheckQuestTargetPath.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bspathfinding/bspathingcell.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/pathing/pathingdoor.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"
#endif

#ifdef BETAVERSION
template unsigned int BSTArray<BSTSmartPointer<PathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Add<PathingDoor *>(PathingDoor *);
template void BSTArray<BSTSmartPointer<PathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<PathingDoor *>(unsigned int, unsigned int, PathingDoor *);
template BSTArray<BSTSmartPointer<PathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTSmartPointer<PathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray();
template BSTEventSink<TESActivateEvent>::~BSTEventSink();
template BSTSmartPointer<PathingDoor, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<PathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int BSTArray<BSTSmartPointer<PathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTSmartPointer<PathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTSmartPointer<PathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTSmartPointer<PathingDoor, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<PathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::GetLast();
#endif
