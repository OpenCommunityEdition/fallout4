// The inline functions and templates of headers that the original's compiler wrote out for BGSTerrainUpdateManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSQueuedTerrainUpdate;
class __declspec(dllexport) BGSQueuedObjectInitialLoad;
class __declspec(dllexport) BGSQueuedTerrainInitialLoad;
class __declspec(dllexport) BGSQueuedObjectDowngrade;
class __declspec(dllexport) BGSQueuedTerrainDowngrade;
class __declspec(dllexport) BGSQueuedObjectUpgrade;
class __declspec(dllexport) BGSQueuedTerrainUpgrade;
class __declspec(dllexport) BGSTerrainNode;

#include "bscore/bstarray.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceentryqueue.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/distantterrain/bgsdistantobjectblock.h"
#include "shared/distantterrain/bgsdistanttreeblock.h"
#include "shared/distantterrain/bgsterrainchunk.h"
#include "shared/distantterrain/bgsterrainnode.h"
#include "shared/distantterrain/bgsterrainupdatemanager.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSTArray<BGSQueuedTerrainUpdate *, BSTArrayHeapAllocator>::Add<BGSQueuedObjectDowngrade *>(BGSQueuedObjectDowngrade *);
template unsigned int BSTArray<BGSQueuedTerrainUpdate *, BSTArrayHeapAllocator>::Add<BGSQueuedObjectInitialLoad *>(BGSQueuedObjectInitialLoad *);
template unsigned int BSTArray<BGSQueuedTerrainUpdate *, BSTArrayHeapAllocator>::Add<BGSQueuedObjectUpgrade *>(BGSQueuedObjectUpgrade *);
template unsigned int BSTArray<BGSQueuedTerrainUpdate *, BSTArrayHeapAllocator>::Add<BGSQueuedTerrainDowngrade *>(BGSQueuedTerrainDowngrade *);
template unsigned int BSTArray<BGSQueuedTerrainUpdate *, BSTArrayHeapAllocator>::Add<BGSQueuedTerrainInitialLoad *>(BGSQueuedTerrainInitialLoad *);
template unsigned int BSTArray<BGSQueuedTerrainUpdate *, BSTArrayHeapAllocator>::Add<BGSQueuedTerrainUpgrade *>(BGSQueuedTerrainUpgrade *);
template void BSTArray<BGSQueuedTerrainUpdate *, BSTArrayHeapAllocator>::ConstructItems<BGSQueuedObjectDowngrade *>(unsigned int, unsigned int, BGSQueuedObjectDowngrade *);
template void BSTArray<BGSQueuedTerrainUpdate *, BSTArrayHeapAllocator>::ConstructItems<BGSQueuedObjectInitialLoad *>(unsigned int, unsigned int, BGSQueuedObjectInitialLoad *);
template void BSTArray<BGSQueuedTerrainUpdate *, BSTArrayHeapAllocator>::ConstructItems<BGSQueuedObjectUpgrade *>(unsigned int, unsigned int, BGSQueuedObjectUpgrade *);
template void BSTArray<BGSQueuedTerrainUpdate *, BSTArrayHeapAllocator>::ConstructItems<BGSQueuedTerrainDowngrade *>(unsigned int, unsigned int, BGSQueuedTerrainDowngrade *);
template void BSTArray<BGSQueuedTerrainUpdate *, BSTArrayHeapAllocator>::ConstructItems<BGSQueuedTerrainInitialLoad *>(unsigned int, unsigned int, BGSQueuedTerrainInitialLoad *);
template void BSTArray<BGSQueuedTerrainUpdate *, BSTArrayHeapAllocator>::ConstructItems<BGSQueuedTerrainUpgrade *>(unsigned int, unsigned int, BGSQueuedTerrainUpgrade *);
template BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits>>::CArgs>, BSResource::EntryDB<BGSBtoDB::DBTraits>> & BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits>>::CArgs>, BSResource::EntryDB<BGSBtoDB::DBTraits>>::operator=(BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits>>::CArgs>, BSResource::EntryDB<BGSBtoDB::DBTraits>> const &);
template BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits>>::CArgs>, BSResource::EntryDB<BGSBtrDB::DBTraits>> & BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits>>::CArgs>, BSResource::EntryDB<BGSBtrDB::DBTraits>>::operator=(BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits>>::CArgs>, BSResource::EntryDB<BGSBtrDB::DBTraits>> const &);
template BGSQueuedTerrainUpdate *& BSTArray<BGSQueuedTerrainUpdate *, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int BSTArray<BGSQueuedTerrainUpdate *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BGSQueuedTerrainUpdate *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template struct Emit<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtoDB::DBTraits> > & (BGSTerrainNode::*)(), &BGSTerrainNode::QBlock>;
template struct Emit<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtrDB::DBTraits> > & (BGSTerrainNode::*)(), &BGSTerrainNode::QChunk>;
template void BSTArray<BGSQueuedTerrainUpdate *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
