#include <intrin.h>
#include <string.h>
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bsstatictrishapedb.local.h"
#include "bsresource/bsresourcearchive2.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestream.h"
#include "bsresource/bsresourceutil.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstbtreefile.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

namespace BSStaticTriShapeDB { BSStaticTriShapeDB::CpuBuffer *CreateCpuBuffer(unsigned __int64 aVertexDesc, unsigned int aVertexDataSize, unsigned int aIndexDataSize); }
namespace BSStaticTriShapeDB { void DecRef(BSStaticTriShapeDB::CpuBuffer *apShape); }
namespace BSStaticTriShapeDB { void Register(const char *apNameText); }
namespace BSStaticTriShapeDB { void DecRef(CpuBuffer *); }

namespace BSStaticTriShapeDB {

const BSResource::ID ExtC(".psg");
BSResource::ID CExtC(".csg");

CpuBuffer::~CpuBuffer() {
    if (pParent)
        DecRef(pParent);
}

CpuBuffer *CreateShape(NiStream &arStream, unsigned __int64 aVertexDesc, unsigned int aVertexCount,
    unsigned int aIndexCount) {
    unsigned int vertexDataSize = (static_cast<unsigned int>(aVertexDesc << 2) & 0x3C) * aVertexCount;
    unsigned int indexBufferSize = aIndexCount * 2;
    CpuBuffer *presult = CreateCpuBuffer(aVertexDesc, vertexDataSize, indexBufferSize);
    NiStreamLoadBinary(arStream, presult->pVertexData, vertexDataSize);
    arStream.Istr().Read(presult->pIndexData, indexBufferSize);
    return presult;
}

void DecRef(CpuBuffer *apShape) {
    if (!BSAtomicDecrement(apShape->RefCount)) {
        if (apShape->pParent)
            DecRef(apShape->pParent);
        MemoryManager::Instance().DeallocateAligned(apShape);
    }
}

}  // namespace BSStaticTriShapeDB

void BSStaticTriShapeDB::DBTraits::Create(BSTSmartPointer<BSResource::Stream> &aStream, const char *,
    const BSStaticTriShapeDB::DBTraits::ArgsType &aArgs, BSStaticTriShapeDB::CpuBuffer *&aOutStorage) {
    AutoMemContext tempMemContext(MC_RESOURCE_GEOMETRY, false, __FILE__, __LINE__);
    unsigned int vertexDataSize = static_cast<unsigned int>(aArgs.VertexDesc << 2 & 0x3C) * aArgs.VertexCount;
    unsigned int indexBufferSize = aArgs.IndexCount * 2;
    unsigned int totalBytes = vertexDataSize + indexBufferSize;
    MemoryManager::AutoScrapBuffer b(totalBytes, 8);
    unsigned __int64 read = 0;
    if (!aStream->ReadAt(b.QPtr(), totalBytes, aArgs.Offset, read)) {
        CpuBuffer *presult = BSStaticTriShapeDB::CreateCpuBuffer(aArgs.VertexDesc, vertexDataSize, indexBufferSize);
        BSmemcpy(presult->pVertexData, vertexDataSize, b.QPtr(), vertexDataSize);
        BSmemcpy(presult->pIndexData, indexBufferSize, &static_cast<DBTraits *>(b.QPtr())[vertexDataSize], indexBufferSize);
        aOutStorage = presult;
    } else {
        aOutStorage = 0;
    }
}

void BSStaticTriShapeDB::DBTraits::Destroy(BSStaticTriShapeDB::CpuBuffer *&aStorage) {
    CpuBuffer *obj = aStorage;
    if (!BSAtomicDecrement(obj->RefCount)) {
        if (obj->pParent)
            BSStaticTriShapeDB::DecRef(obj->pParent);
        MemoryManager::Instance().DeallocateAligned(obj);
        aStorage = 0;
        return;
    }
    aStorage = 0;
}

namespace BSStaticTriShapeDB {

Index::Entry::Entry() {}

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

}  // namespace BSStaticTriShapeDB

BSStaticTriShapeDB::PSGRegisteredEvent::PSGRegisteredEvent(const char *apNameText, const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &aspSource) : spSource(aspSource), pNameText(apNameText) {}

namespace BSStaticTriShapeDB {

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

}  // namespace BSStaticTriShapeDB

BSResource::ErrorCode BSStaticTriShapeDB::CsgStream::DoPrefetchAt(unsigned __int64 aBytes, unsigned __int64 aOffset,
    unsigned int aPriority) const {
    BSResource::ErrorCode eResult = BSResource::EC_UNSUPPORTED;
    unsigned __int64 startPage = aOffset >> 16;
    unsigned __int64 endPage = aBytes + aOffset >> 16;
    if (startPage < endPage && endPage < EntryCount) {
        unsigned __int64 bytes = pEntries[endPage].FileOffset - pEntries[startPage].FileOffset + pEntries[endPage].CompressedSize;
        eResult = Source->PrefetchAt(bytes, pEntries[startPage].FileOffset, aPriority);
    }
    return eResult;
}

namespace BSStaticTriShapeDB {

void CsgStream::DoClose() {}

}  // namespace BSStaticTriShapeDB

bool BSStaticTriShapeDB::CsgStream::DoGetName(BSFixedString &arResult) const {
    return Source->GetName(arResult);
}

namespace BSStaticTriShapeDB {

void CsgStream::DoClone(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) const {}

void RegisterList(const char *apNameTextList) {
    BSResource::TraverseNameTextList<void __cdecl(char const *)>(apNameTextList, Register);
}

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

bool BSStaticTriShapeDB::QueuedHandles::GetDescription(char *apDescription, unsigned int aiSize) const {
    BSsprintf(apDescription, aiSize, "Queued %u static tri shapes.", QRequestedHandles().QSize());
    return true;
}
