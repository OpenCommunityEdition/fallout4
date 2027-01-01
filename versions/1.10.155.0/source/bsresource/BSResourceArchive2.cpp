#include "bscore/bstevent.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bsresource/bsresourcearchive2.h"
#include "bsresource/bsresourcearchive2.local.h"
#include "bsresource/bsresourceasyncstream.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestream.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstbtreefile.h"
#include "bssystem/bstsmartpointer.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

namespace BSResource { namespace Archive2 {

DataReader::DataLoader::DataLoader(unsigned __int64 aInitialPosition) : Buffer(0x100000, 8) {
    spStream = 0;
    InitialPosition = aInitialPosition;
    Position = aInitialPosition;
    IOBufferPos = 0;
    IOBufferEnd = 0;
}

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

unsigned int DataReader::StringLoader::QCurrentStringLength() const {
    return CurrentStringLength;
}

const char *DataReader::StringLoader::QCurrentString() const {
    return CurrentString;
}

BSALoader::~BSALoader() {}

DataReader::~DataReader() {}

ErrorCode DataReader::GetData(void *apBuffer, unsigned __int64 aSize) const {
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

bool Index::Entry::QIsLoose() const {
    return ChunkOffsetOrType == 0;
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

bool Index::CursorGoto(BSBTreeFile::BPTree<Index::Pager, BSBTreeFile::PGFSEDL<Index::Entry, ID, 4096>, 16>::Cursor &arCursor,
                       const ID &arID) const {
    return Tr.CursorGoto(arCursor, arID);
}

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
    AutoMemContext memContext(MC_FILE_SYSTEM, true, __FILE__, __LINE__);
    arspResult = new AsyncReaderStream(*this);
}

ErrorCode AsyncReaderStream::DoStartWrite(const void *apBuffer, unsigned __int64 aiValue, unsigned __int64 aiValue2) const {
    return EC_UNSUPPORTED;
}

ErrorCode AsyncReaderStream::DoTruncate(unsigned __int64 aiValue) const {
    return EC_UNSUPPORTED;
}

void *scrapAlloc(void *apBuffer, unsigned int auiValue, unsigned int auiValue2) {
    return MemoryManager::Instance().GetThreadScrapHeap()->Allocate(auiValue * auiValue2, 8);
}

void scrapFree(void *apBuffer, void *apBuffer2) {
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(apBuffer2);
}

ReaderStream::~ReaderStream() {}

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

ErrorCode ReaderStream::DoWrite(const void *apBuffer, unsigned __int64 aiValue, unsigned __int64 &arValue) const {
    arValue = 0;
    return EC_UNSUPPORTED;
}

bool ReaderStream::DoGetName(BSFixedString &arResult) const {
    arResult = Name;
    return Name.QLength() != 0;
}

bool ReaderStream::DoGetIsFromArchive() const {
    return true;
}

StreamOpenedEvent::~StreamOpenedEvent() {}

}}  // namespace BSResource::Archive2

namespace BSResource { namespace SDirectory2 {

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
    AutoMemContext memContext(MC_FILE_SYSTEM, true, __FILE__, __LINE__);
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
