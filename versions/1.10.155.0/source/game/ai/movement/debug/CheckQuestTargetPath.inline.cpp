// The inline functions and templates of headers that the original's compiler wrote out for CheckQuestTargetPath.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BSNavmeshInfo;
#endif

#ifdef BETAVERSION
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/pathfinding/pathing/pathingdoor.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"
#endif

// A constructor that is a template, used for an object of the same type, cannot be named in an explicit instantiation.
template <class Object>
Object EmitCopy(const Object &aOther) {
    return aOther;
}

#ifdef BETAVERSION
template BSTSmartPointer<PathingDoor, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<PathingDoor, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<PathingDoor, BSTSmartPointerIntrusiveRefCount> &);
template unsigned int BSTArray<BSTSmartPointer<PathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Add<PathingDoor *>(PathingDoor *);
template void BSTArray<BSTSmartPointer<PathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<PathingDoor *>(unsigned int, unsigned int, PathingDoor *);
template BSTArray<BSTSmartPointer<PathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray();
#ifndef BETAVERSION
template BSTSingletonImplicit<CheckQuestTargetPath>::BSTSingletonImplicit();
#endif
template BSTArray<BSTSmartPointer<PathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray();
template BSTEventSink<TESActivateEvent>::~BSTEventSink();
#ifndef BETAVERSION
template BSTSingletonImplicit<CheckQuestTargetPath>::~BSTSingletonImplicit();
#endif
template BSTSmartPointer<PathingDoor, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<PathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int BSTArray<BSTSmartPointer<PathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTSmartPointer<PathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTSmartPointer<PathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTSmartPointer<PathingDoor, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<PathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::GetLast();
#endif
