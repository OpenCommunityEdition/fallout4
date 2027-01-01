#include "bsresource/bsresourcearchive2.h"
#include "bsresource/bsresourcearchive2.local.h"
#include "bsresource/bsresourceid.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstbtreefile.h"

namespace BSResource { namespace Archive2 {

void DataReader::DataLoader::Reset() {
    IOBufferPos = IOBufferEnd;
    Position = InitialPosition;
}

void DataReader::DataLoader::MarkCurrentInitial() {
    InitialPosition = Position;
}

unsigned int DataReader::StringLoader::QTotalStrings() const {
    return TotalStrings;
}

unsigned int DataReader::StringLoader::QCurrentStringLength() const {
    return CurrentStringLength;
}

const char *DataReader::StringLoader::QCurrentString() const {
    return CurrentString;
}

DataReader::~DataReader() {}

RegisteredEvent::~RegisteredEvent() {}

Index::EntryHeader::EntryHeader(unsigned short aChunkOffsetOrType) : DataFileIndex(0), ChunkCount(0), ChunkOffsetOrType(aChunkOffsetOrType) {}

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

Index::Pager::~Pager() {}

bool Index::CursorGoto(BSBTreeFile::BPTree<Index::Pager, BSBTreeFile::PGFSEDL<Index::Entry, ID, 4096>, 16>::Cursor &arCursor, const ID &arID) const {
    return Tr.CursorGoto(arCursor, arID);
}

bool Index::CursorNext(Index::CursorWithEntry &arCursor) const {
    return Tr.CursorNext(arCursor, arCursor.E);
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

Manager::MemoryCacheLocation::~MemoryCacheLocation() {}

}}  // namespace BSResource::Archive2

namespace BSResource { namespace SDirectory2 {

const ID &QID(Cursor &arCursor) {
    return arCursor.E.NameID;
}

}}  // namespace BSResource::SDirectory2
