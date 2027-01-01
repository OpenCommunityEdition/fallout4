#pragma once
#include "bscore/bscriticalsection.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestream.h"
#include "bssystem/bstbtreefile.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSBTreeFile { template <class T, class U, int V> struct PGFSEDL; }
namespace BSResource { class Stream; }
namespace BSResource { namespace Archive2 { struct ClearRegistryEvent; }}
namespace BSStaticTriShapeDB { class Index; class Manager; struct CsgPageEntry; struct PSGRegisteredEvent; }

namespace BSStaticTriShapeDB {

class Index {
public:
    struct Entry {
        Entry(const BSResource::ID & aNameID, unsigned int aBaseOffset, const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arStream, unsigned __int64 aVertexDesc, unsigned int aVertexCount, unsigned int aIndexCount);
        Entry(BSStaticTriShapeDB::Index::Entry && arRhs);
        Entry(const BSStaticTriShapeDB::Index::Entry & arRhs);
        Entry();
        ~Entry();
        BSStaticTriShapeDB::Index::Entry & operator=(BSStaticTriShapeDB::Index::Entry && arRhs);
        const BSStaticTriShapeDB::Index::Entry & operator=(const BSStaticTriShapeDB::Index::Entry & arRhs);
        const BSResource::ID & QKey() const;
        BSResource::ID NameID;  // 0x0
        unsigned int BaseOffset;  // 0xc
        BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> Stream;  // 0x10
        unsigned __int64 VertexDesc;  // 0x18
        unsigned int VertexCount;  // 0x20
        unsigned int IndexCount;  // 0x24
    };
    class Pager : public BSBTreeFile::MemoryPager {
    public:
        Pager(unsigned int aPageCount);
        ~Pager();
    };
    class CursorWithEntry : public BSBTreeFile::BPTree<BSStaticTriShapeDB::Index::Pager, BSBTreeFile::PGFSEDL<BSStaticTriShapeDB::Index::Entry, BSResource::ID, 4096>, 3>::Cursor {
    public:
        CursorWithEntry();
        ~CursorWithEntry();
        BSStaticTriShapeDB::Index::Entry E;  // 0x40
    };
    typedef BSBTreeFile::BPTree<BSStaticTriShapeDB::Index::Pager, BSBTreeFile::PGFSEDL<BSStaticTriShapeDB::Index::Entry, BSResource::ID, 4096>, 3> TreeType;
    typedef BSBTreeFile::BPTree<BSStaticTriShapeDB::Index::Pager, BSBTreeFile::PGFSEDL<BSStaticTriShapeDB::Index::Entry, BSResource::ID, 4096>, 3>::Cursor CursorType;
    Index(BSStaticTriShapeDB::Index::Pager * apPager);
    bool CursorGoto(BSBTreeFile::BPTree<BSStaticTriShapeDB::Index::Pager, BSBTreeFile::PGFSEDL<BSStaticTriShapeDB::Index::Entry, BSResource::ID, 4096>, 3>::Cursor & arCursor, const BSResource::ID & arID) const;
    bool CursorGetAt(BSStaticTriShapeDB::Index::CursorWithEntry & arCursor) const;
    bool CursorNext(BSStaticTriShapeDB::Index::CursorWithEntry &) const;
    bool CursorInsertAt(BSStaticTriShapeDB::Index::CursorWithEntry & arCursor, const BSStaticTriShapeDB::Index::Entry & arEntry, bool abKeyFound);
    bool CursorInsert(BSStaticTriShapeDB::Index::CursorWithEntry & arCursor, const BSStaticTriShapeDB::Index::Entry & arEntry);
    bool CursorRemoveAt(BSStaticTriShapeDB::Index::CursorWithEntry &);
    void CursorRelease(BSStaticTriShapeDB::Index::CursorWithEntry & arCursor);
    unsigned int QTotalEntries() const;
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();
    void OnClearRegistry();
    static const unsigned short PageBits;
    static const unsigned short PageSize;
private:
    BSBTreeFile::BPTree<BSStaticTriShapeDB::Index::Pager, BSBTreeFile::PGFSEDL<BSStaticTriShapeDB::Index::Entry, BSResource::ID, 4096>, 3> Tr;  // 0x0
    BSReadWriteLock Lock;  // 0x20
};

class Manager : public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>, public BSTSingletonSDM<BSStaticTriShapeDB::Manager, BSTSingletonSDMOpStaticBuffer> {
public:
    Manager();
    virtual ~Manager();
    virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::ClearRegistryEvent &, BSTEventSource<BSResource::Archive2::ClearRegistryEvent> *);
private:
    BSStaticTriShapeDB::Index::Pager Pg;  // 0xc
public:
    BSStaticTriShapeDB::Index Registry;  // 0x10
    BSTEventSource<BSStaticTriShapeDB::PSGRegisteredEvent> PSGRegisteredSource;  // 0x38
};

class Reader : public BSStaticTriShapeDB::Index::CursorWithEntry {
public:
    Reader();
    ~Reader();
    BSStaticTriShapeDB::Index * pIndex;  // 0x68
};

class Writer : public BSStaticTriShapeDB::Index::CursorWithEntry {
public:
    Writer();
    ~Writer();
    BSStaticTriShapeDB::Index * pIndex;  // 0x68
};

class CsgStream : public BSResource::Stream {
public:
    typedef BSBTreeFile::PageCache<16> PageCacheType;
private:
    static void * zscrapAllocate(void * apHeap, unsigned int auiNumItems, unsigned int auiSize);
    static void zscrapDeallocate(void * apHeap, void * apPtr);
    static unsigned int MkPageCount(unsigned int aCount);
    static unsigned int MkPageBufferSize(unsigned int aCount);
public:
    CsgStream(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & aSource, BSStaticTriShapeDB::CsgPageEntry *&& apEntries, unsigned int aEntryCount);
    virtual ~CsgStream();
private:
    virtual BSResource::ErrorCode DoOpen();
    virtual BSResource::ErrorCode DoReadAt(void * apBuffer, unsigned __int64 aBytes, unsigned __int64 aOffset, unsigned __int64 & arRead) const;
    virtual BSResource::ErrorCode DoRead(void * apBuffer, unsigned __int64 aBytes, unsigned __int64 & arRead) const;
    virtual BSResource::ErrorCode DoSeek(__int64 aOffset, BSResource::SeekMode aeWhence, unsigned __int64 & arPos) const;
    virtual BSResource::ErrorCode DoWrite(const void *, unsigned __int64, unsigned __int64 &) const;
    virtual BSResource::ErrorCode DoPrefetchAt(unsigned __int64 aBytes, unsigned __int64 aOffset, unsigned int aPriority) const;
    virtual void DoClose();
    virtual bool DoGetName(BSFixedString & arResult) const;
    virtual void DoClone(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &) const;
    static const unsigned int PageBitsC;
    static const unsigned int PageSizeC;
    static const unsigned int MaxCachedPagesC;
    static const unsigned int MaxReadBufferSizeC;
    BSCriticalSection CacheProt;  // 0x10
    const unsigned int EntryCount;  // 0x38
    const unsigned int TableSize;  // 0x3c
    char * pMemoryRoot;  // 0x40
    BSBTreeFile::PageCache<16> PageCache;  // 0x48
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> Source;  // 0x88
    BSStaticTriShapeDB::CsgPageEntry * pEntries;  // 0x90
    unsigned __int64 CurrentOffset;  // 0x98
};

}  // namespace BSStaticTriShapeDB
