#pragma once
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallindexscattertable.h"
#include "bscore/memorymanager.h"
#include "bsresource/bsresourceasyncstream.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcememoryfiles.h"
#include "bssystem/bsarchive.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstbtreefile.h"
#include "bssystem/bstsmartpointer.h"

class BSFileEntry;
class BSFixedString;
class BSTArrayHeapAllocator;
template <class T, class U> struct BSTSmallIndexScatterTableTraits;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSTEventSource;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSBTreeFile { template <class T, class U, int V> struct PGFSEDL; }
namespace BSResource { class ArchiveFoundStreamCB; class AsyncStream; class Location; class Stream; struct ArchiveRegisteredEvent; struct ID; }
namespace BSResource { namespace Archive2 { class AsyncReaderStream; class BSALoader; class DataReader; class Index; class Manager; class RegisteredEvent; class StreamOpenedEvent; struct ClearRegistryEvent; }}
namespace BSResource { namespace SDirectory2 { class Cursor; class ThreadCursor; }}
namespace BSThreadEvent { struct ThreadEvent; }

namespace BSResource {

namespace Archive2 {

struct Header {
    unsigned int Magic;
    unsigned int Version;
    unsigned int ContentsFormat;
    unsigned int FileCount;
    unsigned __int64 StringTableOffset;
};

class BSALoader : public BSArchive {
public:
    struct DirectoryEntryTranslate {
        unsigned char cLast;
        unsigned char cLast2;
        unsigned char cLength;
        unsigned char cFirst;
        unsigned int CRC;
        unsigned int iFiles;
        unsigned int pFiles;
    };
private:
    BSALoader(const BSResource::Archive2::BSALoader &);
public:
    BSALoader(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arspStream, bool abStringsOnly);
    ~BSALoader();
private:
    BSResource::Archive2::BSALoader & operator=(const BSResource::Archive2::BSALoader &);
    MemoryManager::AutoScrapBuffer EntryBuffer;
    MemoryManager::AutoScrapBuffer DataBuffer;
public:
    BSResource::Archive2::BSALoader::DirectoryEntryTranslate *pDirA;
    char *pDirStrings;
    char *pFileStrings;
    BSFileEntry *pFileEntryA;
    BSResource::ErrorCode eLastError;
};

class Index : public BSTEventSink<BSResource::Archive2::RegisteredEvent>, public BSTEventSink<BSResource::Archive2::ClearRegistryEvent> {
public:
    struct EntryHeader {
        EntryHeader(const BSResource::ID &arNameID, unsigned char aDataFileIndex, unsigned char aChunkCount, unsigned short aChunkOffsetOrType);
        EntryHeader(unsigned short aChunkOffsetOrType);
        BSResource::ID NameID;
        unsigned char DataFileIndex;
        unsigned char ChunkCount;
        unsigned short ChunkOffsetOrType;
    };
    struct Chunk {
        unsigned __int64 DataFileOffset;
        unsigned int CompressedSize;
        unsigned int UncompressedSize;
    };
    struct Loose {
        Loose(BSResource::Archive2::Index::Loose &&amRhs);
        Loose(const BSResource::Archive2::Index::Loose &amRhs);
        Loose(BSResource::Location *apLocation, const BSFixedString &arNameText);
        Loose();
        BSResource::Archive2::Index::Loose & operator=(BSResource::Archive2::Index::Loose && arRhs);
        const BSResource::Archive2::Index::Loose & operator=(const BSResource::Archive2::Index::Loose & arRhs);
        BSResource::Location *pLocation;
        BSFixedString NameText;
    };
    class Entry : public BSResource::Archive2::Index::EntryHeader {
    public:
        bool QIsChunk() const;
        BSResource::Archive2::Index::Chunk *QChunk();
        const BSResource::Archive2::Index::Chunk *QChunk() const;
        bool QIsLoose() const;
        BSResource::Archive2::Index::Loose *QLoose();
        const BSResource::Archive2::Index::Loose *QLoose() const;
        Entry(BSResource::Archive2::Index::Entry &&arRhs);
        Entry(const BSResource::Archive2::Index::Entry &arRhs);
        Entry(const BSResource::ID &arNameID, BSResource::Archive2::Index::Loose &&amLoose);
        Entry();
        ~Entry();
        BSResource::Archive2::Index::Entry & operator=(BSResource::Archive2::Index::Entry && arRhs);
        const BSResource::Archive2::Index::Entry & operator=(const BSResource::Archive2::Index::Entry & arRhs);
        const BSResource::ID &QKey() const;
        const BSFixedString &QStringName() const;
        void SetStringName(const char *apNameText);
    private:
        char Buffer[16];
        BSFixedString StringName;
    };
    class Pager : public BSBTreeFile::MemoryPager {
    public:
        Pager(unsigned int aPageCount);
        ~Pager();
    };
    class CursorWithEntry : public BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::Cursor {
    public:
        CursorWithEntry();
        ~CursorWithEntry();
        BSResource::Archive2::Index::Entry E;
    };
    struct NameIDAccess {
        static unsigned int QKeyHash(const BSResource::ID *apIDA, unsigned int auiIndex);
    };
    typedef BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16> TreeType;
    typedef BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::Cursor CursorType;
    Index(BSResource::Archive2::Index::Pager *apPager);
    bool CursorGoto(BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::Cursor &arCursor, const BSResource::ID &arID) const;
    bool CursorGetAt(BSResource::Archive2::Index::CursorWithEntry &arCursor) const;
    bool CursorNext(BSResource::Archive2::Index::CursorWithEntry &arCursor) const;
    bool CursorInsertAt(BSResource::Archive2::Index::CursorWithEntry &arCursor, const BSResource::Archive2::Index::Entry &arEntry, bool abKeyFound);
    bool CursorInsert(BSResource::Archive2::Index::CursorWithEntry &arCursor, const BSResource::Archive2::Index::Entry &arEntry);
    bool CursorRemoveAt(BSResource::Archive2::Index::CursorWithEntry &);
    void CursorRelease(BSResource::Archive2::Index::CursorWithEntry &arCursor);
    unsigned int QTotalEntries() const;
    unsigned int QDataFileCount() const;
    bool GetDataFileAt(BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> &arspStream, unsigned int aIndex);
    bool GetDataFileAt(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arspStream, unsigned int aIndex);
    unsigned int GetDataFileIndex(const BSResource::ID &aID);
    void AddDataFile(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arspStream, const BSResource::ID &aNameID, unsigned int aDataFileIndex);
    BSResource::ErrorCode AddDataFromReader(const BSResource::Archive2::DataReader &arReader, unsigned int aDataFileIndex);
    virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::ClearRegistryEvent &, BSTEventSource<BSResource::Archive2::ClearRegistryEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::RegisteredEvent &, BSTEventSource<BSResource::Archive2::RegisteredEvent> *);
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();
private:
    static const unsigned int MaxDataFilesC;
public:
    static const unsigned short PageBits;
    static const unsigned short PageSize;
private:
    BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSResource::ID *, BSResource::Archive2::Index::NameIDAccess> > NameTable;
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> DataFileA[256];
    BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> AsyncDataFileA[256];
    BSResource::ID DataFileNameIDA[256];
    unsigned int DataFileCount;
    BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16> Tr;
    BSReadWriteLock Lock;
};

class Manager : public BSTSingletonSDM<BSResource::Archive2::Manager, BSTSingletonSDMOpStaticBuffer> {
public:
    class MemoryCacheLocation : public BSResource::MemoryFileLocation {
    public:
        MemoryCacheLocation();
        virtual ~MemoryCacheLocation();
    };
    Manager();
    ~Manager();
    BSResource::ErrorCode RegisterBSA(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arspStream, const BSResource::ID &aNameID, BSResource::ArchiveFoundStreamCB *apCB);
private:
    BSResource::Archive2::Index::Pager Pg;
public:
    BSResource::Archive2::Index Registry;
    BSTEventSource<BSResource::Archive2::RegisteredEvent> RegisteredSource;
    BSTEventSource<BSResource::ArchiveRegisteredEvent> BSARegisteredEventSource;
    BSTEventSource<BSResource::Archive2::StreamOpenedEvent> StreamOpenedEventSource;
    BSTEventSource<BSResource::Archive2::ClearRegistryEvent> ClearRegistryEventSource;
    BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> MemoryCacheArchives;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> RetainFileNames;
    BSResource::Archive2::Manager::MemoryCacheLocation MemoryCache;
};

}  // namespace Archive2

namespace SDirectory2 {

class Cursor : public BSResource::Archive2::Index::CursorWithEntry {
public:
    typedef BSResource::Archive2::Index::CursorWithEntry BaseType;
    Cursor(BSResource::Archive2::Index *apIndex);
    BSResource::Archive2::Index *pIndex;
};

}  // namespace SDirectory2

namespace Archive2 {

class AsyncReaderStream : public BSResource::AsyncStream {
    AsyncReaderStream();
protected:
    AsyncReaderStream(const BSResource::Archive2::AsyncReaderStream &arRhs);
public:
    AsyncReaderStream(const BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> &arspSource, unsigned __int64 aStartOffset, unsigned int aSizeInArchive, const BSFixedString &arNameText);
    virtual ~AsyncReaderStream();
private:
    virtual BSResource::ErrorCode DoOpen();
    virtual void DoClone(BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> &arspResult) const;
    virtual BSResource::ErrorCode DoStartRead(void *apBuffer, unsigned __int64 aBytes, unsigned __int64 aOffset) const;
    virtual BSResource::ErrorCode DoStartPacketAlignedBufferedRead(BSResource::AsyncStream::PacketAlignedBuffer *apBuffer, unsigned __int64 aBytes, unsigned __int64 aOffset) const;
    virtual BSResource::ErrorCode DoStartWrite(const void *, unsigned __int64, unsigned __int64) const;
    virtual BSResource::ErrorCode DoTruncate(unsigned __int64) const;
    virtual BSResource::ErrorCode DoWait(unsigned __int64 &arTransferred, bool abBlock);
    virtual void DoClose();
    BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> spSource;
    unsigned __int64 StartOffset;
    BSResource::AsyncStream::PacketAlignedBuffer *pCurrentBuffer;
    BSFixedString NameText;
};

}  // namespace Archive2

namespace SDirectory2 {

class ThreadCursor : public BSTEventSink<BSThreadEvent::ThreadEvent>, public BSTSingletonSDM<BSResource::SDirectory2::ThreadCursor, BSTSingletonSDMOpStaticBuffer> {
    ThreadCursor(const BSResource::SDirectory2::ThreadCursor &);
public:
    ThreadCursor();
    virtual ~ThreadCursor();
    virtual BSEventNotifyControl ProcessEvent(const BSThreadEvent::ThreadEvent &, BSTEventSource<BSThreadEvent::ThreadEvent> *);
    BSResource::SDirectory2::Cursor *GetCursor();
private:
    BSResource::SDirectory2::ThreadCursor & operator=(const BSResource::SDirectory2::ThreadCursor &);
    BSNonReentrantSpinLock Lock;
    BSTArray<BSResource::SDirectory2::Cursor *, BSTArrayHeapAllocator> CursorA;
    unsigned int TlsSlot;
};

}  // namespace SDirectory2

}  // namespace BSResource
