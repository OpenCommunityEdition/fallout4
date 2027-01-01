#include <intrin.h>
#include <utility>
#include "bscore/bsassert.h"
#include "bscore/bstevent.h"
#include "bscore/bstsmallindexscattertable.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bscore/win32/bscoremath_win32.inl"
#include "bsresource/bsresourcearchive2.h"
#include "bsresource/bsresourcearchive2.local.h"
#include "bsresource/bsresourceasyncstream.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcesdirectory.h"
#include "bsresource/bsresourcestream.h"
#include "bsresource/bsresourcestreambase.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstbtreefile.h"
#include "bssystem/bstsmartpointer.h"
#include "sdk/zlib/zlib127/zlib.h"

#undef BS_FILE
#define BS_FILE "BSResourceArchive2.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;
extern "C" int inflateEnd(z_stream_s *apStream);

namespace BSResource { namespace Archive2 {

DataReader::DataLoader::DataLoader(unsigned __int64 aInitialPosition) : Buffer(0x100000, 8), InitialPosition(aInitialPosition),
                                   Position(aInitialPosition), IOBufferPos(0), IOBufferEnd(0) {}

DataReader::DataLoader::~DataLoader() {}

void DataReader::DataLoader::Reset() {
    IOBufferPos = IOBufferEnd;
    Position = InitialPosition;
}

void DataReader::DataLoader::MarkCurrentInitial() {
    InitialPosition = Position;
}

DataReader::StringLoader::~StringLoader() {}

unsigned int DataReader::StringLoader::QTotalStrings() const {
    return TotalStrings;
}

}}  // namespace BSResource::Archive2

BSResource::ErrorCode BSResource::Archive2::DataReader::StringLoader::NextString(const BSTSmartPointer<BSResource::Stream> &arspStream) {
    ErrorCode eresult = EC_NONE;
    unsigned short zero = 0;
    if (NextStringIndex < TotalStrings) {
        eresult = GetData(arspStream, &CurrentStringLength, 2);
        if (!eresult) {
            eresult = GetData(arspStream, CurrentString, CurrentStringLength);
            if (eresult)
                CurrentStringLength = zero;
        } else {
            CurrentStringLength = zero;
        }
        ++NextStringIndex;
    } else {
        CurrentStringLength = zero;
    }
    CurrentString[CurrentStringLength] = zero;
    return eresult;
}

namespace BSResource { namespace Archive2 {

unsigned int DataReader::StringLoader::QCurrentStringLength() const {
    return CurrentStringLength;
}

const char *DataReader::StringLoader::QCurrentString() const {
    return CurrentString;
}

ErrorCode DataReader::StringLoader::Reset(const BSTSmartPointer<Stream> &arspStream) {
    DataLoader::Reset();
    NextStringIndex = 0;
    CurrentStringLength = 0;
    return NextString(arspStream);
}

BSALoader::~BSALoader() {}

DataReader::DataReader(const BSTSmartPointer<Stream> &arspStream, DataLoader *apDataLoader, StringLoader *apStringLoader, unsigned int aTotalFiles) :
    spStream(arspStream), pDataLoader(apDataLoader), pStringLoader(apStringLoader), TotalFiles(aTotalFiles) {
}

DataReader::DataReader(DataReader &&amRhs) :
    spStream(std::move(amRhs.spStream)), pDataLoader(amRhs.pDataLoader), pStringLoader(amRhs.pStringLoader), TotalFiles(amRhs.TotalFiles) {
    amRhs.pDataLoader = nullptr;
    amRhs.pStringLoader = nullptr;
    amRhs.TotalFiles = 0;
}

DataReader::~DataReader() {}

DataReader &DataReader::operator=(DataReader &&amRhs) {
    spStream = std::move(amRhs.spStream);
    BSSwap(pDataLoader, amRhs.pDataLoader);
    BSSwap(pStringLoader, amRhs.pStringLoader);
    BSSwap(TotalFiles, amRhs.TotalFiles);
    return *this;
}

ErrorCode DataReader::GetData(void *apBuffer, unsigned __int64 aSize) const {
    BSASSERT(387, pDataLoader != 0, "Should have data loader.");
    return pDataLoader->GetData(spStream, apBuffer, aSize);
}

ErrorCode DataReader::NextString() const {
    if (pStringLoader)
        return pStringLoader->NextString(spStream);
    return EC_UNSUPPORTED;
}

RegisteredEvent::~RegisteredEvent() {}

Index::EntryHeader::EntryHeader(unsigned short aChunkOffsetOrType) : DataFileIndex(0), ChunkCount(0),
                                ChunkOffsetOrType(aChunkOffsetOrType) {}

Index::EntryHeader::EntryHeader(const ID &arNameID, unsigned char aDataFileIndex, unsigned char aChunkCount,
                                unsigned short aChunkOffsetOrType) : NameID(arNameID), DataFileIndex(aDataFileIndex),
                                ChunkCount(aChunkCount), ChunkOffsetOrType(aChunkOffsetOrType) {}

Index::Loose::Loose(Location *apLocation, const BSFixedString &arNameText) : pLocation(apLocation), NameText(arNameText) {}

Index::Loose::Loose(const Index::Loose &amRhs) : pLocation(amRhs.pLocation), NameText(amRhs.NameText) {}

const Index::Loose &Index::Loose::operator=(const Index::Loose &arRhs) {
    pLocation = arRhs.pLocation;
    NameText = arRhs.NameText;
    return *this;
}

bool Index::Entry::QIsChunk() const {
    return ChunkOffsetOrType != 0;
}

const Index::Chunk *Index::Entry::QChunk() const {
    BSASSERT(515, QIsChunk(), "QIsChunk()");
    return reinterpret_cast<const Chunk *>(Buffer);
}

Index::Chunk *Index::Entry::QChunk() {
    BSASSERT(518, QIsChunk(), "QIsChunk()");
    return reinterpret_cast<Chunk *>(Buffer);
}

bool Index::Entry::QIsLoose() const {
    return ChunkOffsetOrType == 0;
}

const Index::Loose *Index::Entry::QLoose() const {
    BSASSERT(524, QIsLoose(), "QIsLoose()");
    return reinterpret_cast<const Loose *>(Buffer);
}

Index::Loose *Index::Entry::QLoose() {
    BSASSERT(527, QIsLoose(), "QIsLoose()");
    return reinterpret_cast<Loose *>(Buffer);
}

const ID &Index::Entry::QKey() const {
    return NameID;
}

const BSFixedString &Index::Entry::QStringName() const {
    return StringName;
}

void Index::Entry::SetStringName(const char *apNameText) {
    StringName << apNameText;
}

Index::Pager::Pager(unsigned int aPageCount) : BSBTreeFile::MemoryPager(aPageCount, 0x1000) {}

Index::Pager::~Pager() {}

}}  // namespace BSResource::Archive2

BSResource::Archive2::Index::Index(BSResource::Archive2::Index::Pager *apPager) : NameTable(512), DataFileCount(0), Tr(apPager) {
}

namespace BSResource { namespace Archive2 {

bool Index::CursorGoto(BSBTreeFile::BPTree<Index::Pager, BSBTreeFile::PGFSEDL<Index::Entry, ID, 4096>, 16>::Cursor &arCursor,
                       const ID &arID) const {
    return Tr.CursorGoto(arCursor, arID);
}

}}  // namespace BSResource::Archive2

bool BSResource::Archive2::Index::CursorGetAt(BSResource::Archive2::Index::CursorWithEntry &arCursor) const {
    return Tr.CursorGetAt(arCursor, arCursor.E);
}

namespace BSResource { namespace Archive2 {

bool Index::CursorNext(Index::CursorWithEntry &arCursor) const {
    return Tr.CursorNext(arCursor, arCursor.E);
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

unsigned int Index::QDataFileCount() const {
    return DataFileCount;
}

}}  // namespace BSResource::Archive2

unsigned int BSResource::Archive2::Index::GetDataFileIndex(const BSResource::ID &aID) {
    unsigned int result = NameTable.GetFirst(aID.QFile());
    unsigned int chain = DataFileCount;
    if (BSTSmallIndexScatterTableUtil::QValidIndex(result)) {
        unsigned int index = result >> 16;
        if (DataFileNameIDA[index] == aID) {
            chain = index;
        } else {
            unsigned int uiNotFound = DataFileCount;
            while (chain == uiNotFound && BSTSmallIndexScatterTableUtil::QValidNext(result)) {
                result = NameTable.GetNext(result);
                unsigned int uiFile = result >> 16;
                if (DataFileNameIDA[uiFile] == aID)
                    chain = uiFile;
            }
        }
    }
    return chain;
}

namespace BSResource { namespace Archive2 {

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

unsigned int Index::NameIDAccess::QKeyHash(const ID *apIDA, unsigned int auiIndex) {
    return apIDA[auiIndex].QFile();
}

Manager::MemoryCacheLocation::MemoryCacheLocation() : MemoryFileLocation("MemoryCacheLocation") {}

Manager::MemoryCacheLocation::~MemoryCacheLocation() {}

AsyncReaderStream::~AsyncReaderStream() {}

void AsyncReaderStream::DoClone(BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount> &arspResult) const {
    AutoMemContext memContext(MC_FILE_SYSTEM, true, BS_FILE, 1236);
    arspResult = new AsyncReaderStream(*this);
}

ErrorCode AsyncReaderStream::DoStartWrite(const void *apBuffer, unsigned __int64 aiValue, unsigned __int64 aiValue2) const {
    return EC_UNSUPPORTED;
}

ErrorCode AsyncReaderStream::DoTruncate(unsigned __int64 aiValue) const {
    return EC_UNSUPPORTED;
}

}}  // namespace BSResource::Archive2

BSResource::ErrorCode BSResource::Archive2::AsyncReaderStream::DoWait(unsigned __int64 &arTransferred, bool abBlock) {
    ErrorCode eerror = spSource->Wait(arTransferred, abBlock);
    if (!eerror && pCurrentBuffer)
        pCurrentBuffer->uiResultOffset -= StartOffset;
    pCurrentBuffer = 0;
    return eerror;
}

void BSResource::Archive2::AsyncReaderStream::DoClose() {
    AsyncStream *stream = spSource.GetPtr();
    stream->Close();
}

namespace BSResource { namespace Archive2 {

void *scrapAlloc(void *apBuffer, unsigned int auiValue, unsigned int auiValue2) {
    return MemoryManager::Instance().GetThreadScrapHeap()->Allocate(auiValue * auiValue2, 8);
}

void scrapFree(void *apBuffer, void *apBuffer2) {
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(apBuffer2);
}

ReaderStream::StandardContext::~StandardContext() { inflateEnd(&ZStream); }

}}  // namespace BSResource::Archive2

BSResource::ErrorCode BSResource::Archive2::ReaderStream::StandardContext::UpdateInput(const BSTSmartPointer<BSResource::Stream> &arspSource, unsigned __int64 aStartOffset, unsigned int &arPos, unsigned int aMultiplexedFlag) {
    ErrorCode eresult = EC_NONE;
    if (!ZStream.avail_in) {
        if (aMultiplexedFlag) {
            if (RemainFetch) {
                unsigned int tofetch = BSMIN(RemainFetch, InputSize);
                WhichFetch ^= 1;
                TagVals[WhichFetch] = 0;
                Tags[WhichFetch] = 0;
                eresult = arspSource->StartTaggedPrioritizedRead(pInputBufferA[WhichFetch], tofetch, aStartOffset + arPos, 0,
                    &Tags[WhichFetch], TagVals[WhichFetch], pEventFlag);
                RemainFetch -= tofetch;
                arPos += tofetch;
            }
            if (RemainIn) {
                eresult = arspSource->WaitTags(&Tags[WhichWait], TagVals[WhichWait], pEventFlag);
                TagVals[WhichWait] = 0;
                Tags[WhichWait] = 0;
                unsigned int toread = RemainIn;
                unsigned int uiIn = BSMIN(toread, InputSize);
                RemainIn = toread - uiIn;
                ZStream.avail_in = uiIn;
                ZStream.next_in = static_cast<unsigned char *>(pInputBufferA[WhichWait]);
                WhichWait ^= 1;
            }
        } else if (RemainFetch) {
            unsigned int uiFetch = BSMIN(RemainFetch, InputSize);
            unsigned __int64 fetched = 0;
            eresult = arspSource->ReadAt(pInputBufferA[0], uiFetch, aStartOffset + arPos, fetched);
            if (!eresult) {
                ZStream.avail_in = uiFetch;
                ZStream.next_in = static_cast<unsigned char *>(pInputBufferA[0]);
                RemainFetch -= uiFetch;
                arPos += uiFetch;
            }
        }
    }
    return eresult;
}

namespace BSResource { namespace Archive2 {

ReaderStream::~ReaderStream() {
    BSASSERT(1459, !pStandardCtx, "Stream destructing without being closed.");
}

void ReaderStream::DoClone(BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> &arspResult) const {
    arspResult = new ReaderStream(*this);
}

void ReaderStream::DoClose() {
    if ((Flags & 0x100) != 0)
        DestroyStandardContext();
    else if ((Flags & 0x200) != 0)
        DestroyPlatformContext();
    Flags &= ~0x300;
}

}}  // namespace BSResource::Archive2

BSResource::ErrorCode BSResource::Archive2::ReaderStream::StandardSeek(unsigned __int64 aBytes, unsigned __int64 &arPos) const {
    unsigned __int64 readb = 0;
    ErrorCode eresult = const_cast<ReaderStream *>(this)->StandardRead(0, aBytes, readb);
    pStandardCtx->OffsetInDecompressed += static_cast<unsigned int>(readb);
    arPos = pStandardCtx->OffsetInDecompressed;
    return eresult;
}

namespace BSResource { namespace Archive2 {

ErrorCode ReaderStream::DoWrite(const void *apBuffer, unsigned __int64 aiValue, unsigned __int64 &arValue) const {
    arValue = 0;
    return EC_UNSUPPORTED;
}

bool ReaderStream::DoGetName(BSFixedString &arResult) const {
    arResult = Name;
    return Name.QLength() != 0;
}

}}  // namespace BSResource::Archive2

unsigned __int64 BSResource::Archive2::ReaderStream::DoGetKey() const {
    return spSource->GetKey() | StartOffset;
}

namespace BSResource { namespace Archive2 {

bool ReaderStream::DoGetIsFromArchive() const {
    return true;
}

StreamOpenedEvent::~StreamOpenedEvent() {}

}}  // namespace BSResource::Archive2

namespace BSResource { namespace SDirectory2 {

void KillSDM() {
    ThreadCursor::KillSDM();
}

bool Next(Cursor &arCursor, BSResource::ID &arID, BSTSmartPointer<BSResource::Stream> &arspStream) {
    bool bresult = arCursor.pIndex->CursorNext(arCursor);
    if (bresult) {
        arID = arCursor.E.NameID;
        Retrieve(arCursor, arspStream);
    }
    return bresult;
}

const ID &QID(Cursor &arCursor) {
    return arCursor.E.NameID;
}

}}  // namespace BSResource::SDirectory2

namespace BSResource {

void RegisterArchive2RegisteredEvent(BSTEventSink<Archive2::RegisteredEvent> *apSink) {
    Archive2::Manager::QInstance().RegisteredSource.RegisterSink(apSink);
}

void UnregisterArchive2RegisteredEvent(BSTEventSink<Archive2::RegisteredEvent> *apSink) {
    Archive2::Manager::QInstance().RegisteredSource.UnregisterSink(apSink);
}

void RegisterArchiveRegisteredEventSink(BSTEventSink<ArchiveRegisteredEvent> *apSink) {
    AutoMemContext memContext(MC_FILE_SYSTEM, true, BS_FILE, 2395);
    Archive2::Manager::QInstance().BSARegisteredEventSource.RegisterSink(apSink);
}

void UnregisterArchiveRegisteredEventSink(BSTEventSink<ArchiveRegisteredEvent> *apSink) {
    Archive2::Manager::QInstance().BSARegisteredEventSource.UnregisterSink(apSink);
}

void RegisterArchiveStreamOpenedEventSink(BSTEventSink<Archive2::StreamOpenedEvent> *apSink) {
    Archive2::Manager::QInstance().StreamOpenedEventSource.RegisterSink(apSink);
}

void UnregisterArchiveStreamOpenedEventSink(BSTEventSink<Archive2::StreamOpenedEvent> *apSink) {
    Archive2::Manager::QInstance().StreamOpenedEventSource.UnregisterSink(apSink);
}

void NotifyExternalStreamOpened(const Archive2::StreamOpenedEvent &arEvt) {}

void RegisterClearArchiveRegistryEventSink(BSTEventSink<Archive2::ClearRegistryEvent> *apSink) {
    Archive2::Manager::QInstance().ClearRegistryEventSource.RegisterSink(apSink);
}

void UnregisterClearArchiveRegistryEventSink(BSTEventSink<Archive2::ClearRegistryEvent> *apSink) {
    Archive2::Manager::QInstance().ClearRegistryEventSource.UnregisterSink(apSink);
}

void NotifyClearArchiveRegistry(const Archive2::ClearRegistryEvent &aEvt) {
    Archive2::Manager::QInstance().ClearRegistryEventSource.Notify(aEvt);
}

}  // namespace BSResource

void UnitTestBSResourceArchive() {}
