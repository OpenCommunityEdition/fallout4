// The inline functions and templates of headers that the original's compiler wrote out for MemoryLevelManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) MemoryManager;
class __declspec(dllexport) ModelLoader;

#include "bscore/bstsingleton.h"
#include "bscore/memorymanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceentryqueue.h"
#include "bsshader/visibility/bsprecomputedvisibility.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/misc/memorylevelmanager.h"
#include "shared/fileio/modelloader.h"
#include "shared/fileio/tesdatahandler.h"

template BSTSingletonImplicit<MemoryLevelManager>::BSTSingletonImplicit();
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>>::FlushReleaseQueue();
template void BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>::FlushReleases(bool);
template bool BSResource::EntryQueue<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, ::BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>::CArgs>>::Pop(BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, ::BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>::CArgs> *&);
template unsigned int BSResource::EntryBucketQueue<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, ::BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>::CArgs>, 32>::UpdateStep();
