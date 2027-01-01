#include "bscore/bstevent.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bsstatictrishapedb.local.h"
#include "bsresource/bsresourcearchive2.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestream.h"
#include "bssystem/bstbtreefile.h"
#include "bssystem/bstsmartpointer.h"

namespace BSStaticTriShapeDB { void DecRef(CpuBuffer *); }

namespace BSStaticTriShapeDB {

CpuBuffer::~CpuBuffer() {
    if (pParent)
        DecRef(pParent);
}

Index::Entry::Entry() {
    Stream = 0;
}

Index::Entry::~Entry() {}

const BSResource::ID &Index::Entry::QKey() const {
    return NameID;
}

Index::Pager::Pager(unsigned int aPageCount) : BSBTreeFile::MemoryPager(aPageCount, 0x1000) {}

Index::Pager::~Pager() {}

Index::CursorWithEntry::CursorWithEntry() {}

Index::CursorWithEntry::~CursorWithEntry() {}

bool Index::CursorGoto(BSBTreeFile::BPTree<Index::Pager, BSBTreeFile::PGFSEDL<Index::Entry, BSResource::ID, 4096>, 3>::Cursor &arCursor,
                       const BSResource::ID &arID) const {
    return Tr.CursorGoto(arCursor, arID);
}

bool Index::CursorInsertAt(Index::CursorWithEntry &arCursor, const Index::Entry &arEntry, bool abKeyFound) {
    return Tr.CursorInsertAt(arCursor, arEntry, arCursor.E, abKeyFound);
}

bool Index::CursorInsert(Index::CursorWithEntry &arCursor, const Index::Entry &arEntry) {
    return Tr.CursorInsertAt(arCursor, arEntry, arCursor.E, Tr.CursorGoto(arCursor, arEntry.NameID));
}

void Index::CursorRelease(Index::CursorWithEntry &arCursor) {
    Tr.CursorRelease(arCursor);
}

void Index::LockForRead() {
    Lock.LockForRead();
}

void Index::UnlockRead() {
    Lock.UnlockRead();
}

void Index::LockForWrite() {
    Lock.LockForWrite();
}

void Index::UnlockWrite() {
    Lock.UnlockWrite();
}

PSGRegisteredEvent::~PSGRegisteredEvent() {}

Manager::~Manager() {}

BSEventNotifyControl Manager::ProcessEvent(const BSResource::Archive2::ClearRegistryEvent &arClearRegistryEvent,
                                           BSTEventSource<BSResource::Archive2::ClearRegistryEvent> *apTEventSource) {
    Registry.OnClearRegistry();
    return Continue;
}

void *CsgStream::zscrapAllocate(void *apHeap, unsigned int auiNumItems, unsigned int auiSize) {
    return MemoryManager::Instance().GetThreadScrapHeap()->Allocate(auiNumItems * auiSize, 8);
}

void CsgStream::zscrapDeallocate(void *apHeap, void *apPtr) {
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(apPtr);
}

unsigned int CsgStream::MkPageCount(unsigned int aCount) {
    return aCount < 256 ? aCount : 256;
}

unsigned int CsgStream::MkPageBufferSize(unsigned int aCount) {
    return (aCount < 256 ? aCount : 256) << 16;
}

BSResource::ErrorCode CsgStream::DoOpen() {
    return BSResource::EC_NONE;
}

BSResource::ErrorCode CsgStream::DoWrite(const void *apBuffer, unsigned __int64 aiValue, unsigned __int64 &arValue) const {
    arValue = 0;
    return BSResource::EC_UNSUPPORTED;
}

void CsgStream::DoClose() {}

void CsgStream::DoClone(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) const {}

void RegisterPSGRegisteredEvent(BSTEventSink<PSGRegisteredEvent> *apSink) {
    Manager::QInstance().PSGRegisteredSource.RegisterSink(apSink);
}

void UnregisterPSGRegisteredEvent(BSTEventSink<PSGRegisteredEvent> *apSink) {
    Manager::QInstance().PSGRegisteredSource.UnregisterSink(apSink);
}

void FlushReleases(bool abMemoryPass) {
    BSResource::EntryDB<DBTraits>::QInstance().FlushReleases(abMemoryPass);
}

QueuedHandles::~QueuedHandles() {}

}  // namespace BSStaticTriShapeDB
