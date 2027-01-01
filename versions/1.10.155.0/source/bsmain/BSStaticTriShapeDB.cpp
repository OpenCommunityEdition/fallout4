#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bsstatictrishapedb.local.h"
#include "bsresource/bsresourceid.h"

namespace BSStaticTriShapeDB {

Index::Entry::~Entry() {}

const BSResource::ID &Index::Entry::QKey() const {
    return NameID;
}

Index::Pager::~Pager() {}

Index::CursorWithEntry::~CursorWithEntry() {}

bool Index::CursorGoto(BSBTreeFile::BPTree<Index::Pager, BSBTreeFile::PGFSEDL<Index::Entry, BSResource::ID, 4096>, 3>::Cursor &arCursor, const BSResource::ID &arID) const {
    return Tr.CursorGoto(arCursor, arID);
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

unsigned int CsgStream::MkPageCount(unsigned int aCount) {
    return aCount < 256 ? aCount : 256;
}

unsigned int CsgStream::MkPageBufferSize(unsigned int aCount) {
    return (aCount < 256 ? aCount : 256) << 16;
}

}  // namespace BSStaticTriShapeDB
