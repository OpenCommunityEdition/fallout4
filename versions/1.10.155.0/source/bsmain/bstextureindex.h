#pragma once
#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallindexscattertable.h"
#include "bsmain/bstexturestreamertypes.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestream.h"
#include "bssystem/bstbtreefile.h"
#include "bssystem/bstsmartpointer.h"

// The index of the textures: a B+ tree in memory pages from the names to the descriptions, and the files that have the data.
namespace BSTextureIndex {

namespace BTree {

template <class T, class U>
struct BTTraits {
    typedef T PagerType;
    typedef BSTextureStreamer::NativeDesc<U> EntryType;
    typedef BSBTreeFile::PGFSEDL<EntryType, BSResource::ID, 4096> PG;
    typedef BSBTreeFile::BPTree<T, PG, 16> TreeType;
    typedef typename TreeType::Cursor CursorType;
};

}  // namespace BTree

template <class T, class U>
class Index {
public:
    typedef Index<T, U> MyType;
    typedef BTree::BTTraits<T, U> Traits;
    typedef T PagerType;
    typedef typename Traits::TreeType TreeType;
    typedef typename Traits::CursorType CursorType;
    typedef BSTextureStreamer::NativeDesc<U> EntryType;

    class CursorWithEntry : public Traits::CursorType {
    public:
        CursorWithEntry() {}
        ~CursorWithEntry() {}

        EntryType E;
    };

    // A cursor that keeps the index locked, for changes or for reading.
    class Writer : public CursorWithEntry {
        friend class Index<T, U>;

    public:
        Writer(Index<T, U> &arIndex) : Lock(arIndex.RWLock), rIndex(arIndex) {}
        ~Writer() { rIndex.Tr.CursorRelease(*this); }

    private:
        Writer(const Writer &);
        Writer &operator=(const Writer &);

        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> Lock;
        Index<T, U> &rIndex;
    };

    class Reader : public CursorWithEntry {
        friend class Index<T, U>;

    public:
        Reader(Index<T, U> &arIndex) : Lock(arIndex.RWLock), rIndex(arIndex) {}
        ~Reader() { rIndex.Tr.CursorRelease(*this); }

    private:
        Reader(const Reader &);
        Reader &operator=(const Reader &);

        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> Lock;
        Index<T, U> &rIndex;
    };

    struct NameIDAccess {
        static unsigned int QKeyHash(const BSResource::ID *apIDA, unsigned int auiIndex) { return apIDA[auiIndex].QFile(); }
    };

    Index(T *apPager) : Tr(apPager) {}
    ~Index() {}

    bool CursorGoto(CursorType &arCursor, const BSResource::ID &arID) { return Tr.CursorGoto(arCursor, arID); }
    bool CursorGetAt(CursorWithEntry &arCursor) { return Tr.CursorGetAt(arCursor, arCursor.E); }
    bool CursorNext(CursorWithEntry &arCursor) { return Tr.CursorNext(arCursor, arCursor.E); }

    bool CursorInsertAt(Writer &arCursor, const EntryType &arEntry, bool abKeyFound) {
        return Tr.CursorInsertAt(arCursor, arEntry, arCursor.E, abKeyFound);
    }
    bool CursorInsert(Writer &arCursor, const EntryType &arEntry) { return Tr.CursorInsert(arCursor, arEntry, arCursor.E); }
    bool CursorRemoveAt(Writer &arCursor, EntryType &arPrev) { return Tr.CursorRemoveAt(arCursor, arPrev); }

    unsigned int QTotalEntries() const { return Tr.QSize(); }
    unsigned int QDataFileCount() const { return DataFileA.QSize(); }

    bool GetDataFileAt(BSTSmartPointer<BSResource::Stream> &arspResult, unsigned int auiIndex) const {
        bool bresult = auiIndex < DataFileA.QSize();
        if (bresult)
            arspResult = DataFileA[auiIndex];
        return bresult;
    }

    // The index of the file with the name, or else the number of files.
    unsigned int GetDataFileIndex(const BSResource::ID &arID) {
        unsigned int uicount = DataFileA.QSize();
        unsigned int uiresult = uicount;
        unsigned int uichain = NameTable.GetFirst(arID.QFile());
        bool bvalid = NameTableType::QValidIndex(uichain);
        while (bvalid) {
            unsigned int uiindex = NameTableType::QIndex(uichain);
            if (DataFileNameIDA[uiindex] == arID)
                uiresult = uiindex;
            bvalid = uiresult == uicount && NameTableType::QValidNext(uichain);
            if (bvalid)
                uichain = NameTable.GetNext(uichain);
        }
        return uiresult;
    }

    void AddDataFile(const BSTSmartPointer<BSResource::Stream> &arspStream, const BSResource::ID &arID, unsigned int auiIndex) {
        if (auiIndex == DataFileA.QSize()) {
            DataFileA.Add(arspStream);
            DataFileNameIDA[auiIndex] = arID;
        } else {
            DataFileA[auiIndex] = arspStream;
        }
    }

    void OnClearRegistry() {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(RWLock);
        CursorType cursor;
        Tr.CursorClear(cursor);
        Tr.CursorRelease(cursor);
        DataFileA.Clear(false);
        NameTable.Clear(false);
    }

private:
    static const unsigned int MaxDataFilesC = 256;
    typedef BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSResource::ID *, NameIDAccess> > NameTableType;

    NameTableType NameTable;
    BSTArray<BSTSmartPointer<BSResource::Stream> > DataFileA;
    BSResource::ID DataFileNameIDA[MaxDataFilesC];
    TreeType Tr;
    BSReadWriteLock RWLock;
};

}  // namespace BSTextureIndex
