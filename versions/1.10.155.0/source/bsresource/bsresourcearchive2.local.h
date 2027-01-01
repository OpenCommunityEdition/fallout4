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
    unsigned int Magic;  // 0x0
    unsigned int Version;  // 0x4
    unsigned int ContentsFormat;  // 0x8
    unsigned int FileCount;  // 0xc
    unsigned __int64 StringTableOffset;  // 0x10
};

class BSALoader : public BSArchive {
public:
    struct DirectoryEntryTranslate {
        unsigned char cLast;  // 0x0
        unsigned char cLast2;  // 0x1
        unsigned char cLength;  // 0x2
        unsigned char cFirst;  // 0x3
        unsigned int CRC;  // 0x4
        unsigned int iFiles;  // 0x8
        unsigned int pFiles;  // 0xc
    };
private:
    BSALoader(const BSResource::Archive2::BSALoader &);
public:
    BSALoader(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arspStream, bool abStringsOnly);
    ~BSALoader();
private:
    BSResource::Archive2::BSALoader & operator=(const BSResource::Archive2::BSALoader &);
    MemoryManager::AutoScrapBuffer EntryBuffer;  // 0x30
    MemoryManager::AutoScrapBuffer DataBuffer;  // 0x38
public:
    BSResource::Archive2::BSALoader::DirectoryEntryTranslate * pDirA;  // 0x40
    char * pDirStrings;  // 0x48
    char * pFileStrings;  // 0x50
    BSFileEntry * pFileEntryA;  // 0x58
    BSResource::ErrorCode eLastError;  // 0x60
};

class Index : public BSTEventSink<BSResource::Archive2::RegisteredEvent>, public BSTEventSink<BSResource::Archive2::ClearRegistryEvent> {
public:
    struct EntryHeader {
        EntryHeader(const BSResource::ID & arNameID, unsigned char aDataFileIndex, unsigned char aChunkCount, unsigned short aChunkOffsetOrType);
        EntryHeader(unsigned short aChunkOffsetOrType);
        BSResource::ID NameID;  // 0x0
        unsigned char DataFileIndex;  // 0xc
        unsigned char ChunkCount;  // 0xd
        unsigned short ChunkOffsetOrType;  // 0xe
    };
    struct Chunk {
        unsigned __int64 DataFileOffset;  // 0x0
        unsigned int CompressedSize;  // 0x8
        unsigned int UncompressedSize;  // 0xc
    };
    struct Loose {
        Loose(BSResource::Archive2::Index::Loose && amRhs);
        Loose(const BSResource::Archive2::Index::Loose & amRhs);
        Loose(BSResource::Location * apLocation, const BSFixedString & arNameText);
        Loose();
        BSResource::Archive2::Index::Loose & operator=(BSResource::Archive2::Index::Loose && arRhs);
        const BSResource::Archive2::Index::Loose & operator=(const BSResource::Archive2::Index::Loose & arRhs);
        BSResource::Location * pLocation;  // 0x0
        BSFixedString NameText;  // 0x8
    };
    class Entry : public BSResource::Archive2::Index::EntryHeader {
    public:
        bool QIsChunk() const;
        BSResource::Archive2::Index::Chunk * QChunk();
        const BSResource::Archive2::Index::Chunk * QChunk() const;
        bool QIsLoose() const;
        BSResource::Archive2::Index::Loose * QLoose();
        const BSResource::Archive2::Index::Loose * QLoose() const;
        Entry(BSResource::Archive2::Index::Entry && arRhs);
        Entry(const BSResource::Archive2::Index::Entry & arRhs);
        Entry(const BSResource::ID & arNameID, BSResource::Archive2::Index::Loose && amLoose);
        Entry();
        ~Entry();
        BSResource::Archive2::Index::Entry & operator=(BSResource::Archive2::Index::Entry && arRhs);
        const BSResource::Archive2::Index::Entry & operator=(const BSResource::Archive2::Index::Entry & arRhs);
        const BSResource::ID & QKey() const;
        const BSFixedString & QStringName() const;
        void SetStringName(const char * apNameText);
    private:
        char Buffer[16];  // 0x10
        BSFixedString StringName;  // 0x20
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
        BSResource::Archive2::Index::Entry E;  // 0x148
    };
    struct NameIDAccess {
        static unsigned int QKeyHash(const BSResource::ID * apIDA, unsigned int auiIndex);
    };
    typedef BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16> TreeType;
    typedef BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::Cursor CursorType;
    Index(BSResource::Archive2::Index::Pager * apPager);
    bool CursorGoto(BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::Cursor & arCursor, const BSResource::ID & arID) const;
    bool CursorGetAt(BSResource::Archive2::Index::CursorWithEntry & arCursor) const;
    bool CursorNext(BSResource::Archive2::Index::CursorWithEntry & arCursor) const;
    bool CursorInsertAt(BSResource::Archive2::Index::CursorWithEntry & arCursor, const BSResource::Archive2::Index::Entry & arEntry, bool abKeyFound);
    bool CursorInsert(BSResource::Archive2::Index::CursorWithEntry & arCursor, const BSResource::Archive2::Index::Entry & arEntry);
    bool CursorRemoveAt(BSResource::Archive2::Index::CursorWithEntry &);
    void CursorRelease(BSResource::Archive2::Index::CursorWithEntry & arCursor);
    unsigned int QTotalEntries() const;
    unsigned int QDataFileCount() const;
    bool GetDataFileAt(BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> & arspStream, unsigned int aIndex);
    bool GetDataFileAt(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arspStream, unsigned int aIndex);
    unsigned int GetDataFileIndex(const BSResource::ID & aID);
    void AddDataFile(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arspStream, const BSResource::ID & aNameID, unsigned int aDataFileIndex);
    BSResource::ErrorCode AddDataFromReader(const BSResource::Archive2::DataReader & arReader, unsigned int aDataFileIndex);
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
    BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSResource::ID *, BSResource::Archive2::Index::NameIDAccess> > NameTable;  // 0x10
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> DataFileA[256];  // 0x30
    BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> AsyncDataFileA[256];  // 0x830
    BSResource::ID DataFileNameIDA[256];  // 0x1030
    unsigned int DataFileCount;  // 0x1c30
    BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16> Tr;  // 0x1c38
    BSReadWriteLock Lock;  // 0x1c58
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
    BSResource::ErrorCode RegisterBSA(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arspStream, const BSResource::ID & aNameID, BSResource::ArchiveFoundStreamCB * apCB);
private:
    BSResource::Archive2::Index::Pager Pg;  // 0x4
public:
    BSResource::Archive2::Index Registry;  // 0x8
    BSTEventSource<BSResource::Archive2::RegisteredEvent> RegisteredSource;  // 0x1c68
    BSTEventSource<BSResource::ArchiveRegisteredEvent> BSARegisteredEventSource;  // 0x1cc0
    BSTEventSource<BSResource::Archive2::StreamOpenedEvent> StreamOpenedEventSource;  // 0x1d18
    BSTEventSource<BSResource::Archive2::ClearRegistryEvent> ClearRegistryEventSource;  // 0x1d70
    BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> MemoryCacheArchives;  // 0x1dc8
    BSTArray<BSFixedString, BSTArrayHeapAllocator> RetainFileNames;  // 0x1df8
    BSResource::Archive2::Manager::MemoryCacheLocation MemoryCache;  // 0x1e10
};

}  // namespace Archive2

namespace SDirectory2 {

class Cursor : public BSResource::Archive2::Index::CursorWithEntry {
public:
    typedef BSResource::Archive2::Index::CursorWithEntry BaseType;
    Cursor(BSResource::Archive2::Index * apIndex);
    BSResource::Archive2::Index * pIndex;  // 0x170
};

}  // namespace SDirectory2

namespace Archive2 {

class AsyncReaderStream : public BSResource::AsyncStream {
    AsyncReaderStream();
protected:
    AsyncReaderStream(const BSResource::Archive2::AsyncReaderStream & arRhs);
public:
    AsyncReaderStream(const BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> & arspSource, unsigned __int64 aStartOffset, unsigned int aSizeInArchive, const BSFixedString & arNameText);
    virtual ~AsyncReaderStream();
private:
    virtual BSResource::ErrorCode DoOpen();
    virtual void DoClone(BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> & arspResult) const;
    virtual BSResource::ErrorCode DoStartRead(void * apBuffer, unsigned __int64 aBytes, unsigned __int64 aOffset) const;
    virtual BSResource::ErrorCode DoStartPacketAlignedBufferedRead(BSResource::AsyncStream::PacketAlignedBuffer * apBuffer, unsigned __int64 aBytes, unsigned __int64 aOffset) const;
    virtual BSResource::ErrorCode DoStartWrite(const void *, unsigned __int64, unsigned __int64) const;
    virtual BSResource::ErrorCode DoTruncate(unsigned __int64) const;
    virtual BSResource::ErrorCode DoWait(unsigned __int64 & arTransferred, bool abBlock);
    virtual void DoClose();
    BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> spSource;  // 0x18
    unsigned __int64 StartOffset;  // 0x20
    BSResource::AsyncStream::PacketAlignedBuffer * pCurrentBuffer;  // 0x28
    BSFixedString NameText;  // 0x30
};

}  // namespace Archive2

namespace SDirectory2 {

class ThreadCursor : public BSTEventSink<BSThreadEvent::ThreadEvent>, public BSTSingletonSDM<BSResource::SDirectory2::ThreadCursor, BSTSingletonSDMOpStaticBuffer> {
    ThreadCursor(const BSResource::SDirectory2::ThreadCursor &);
public:
    ThreadCursor();
    virtual ~ThreadCursor();
    virtual BSEventNotifyControl ProcessEvent(const BSThreadEvent::ThreadEvent &, BSTEventSource<BSThreadEvent::ThreadEvent> *);
    BSResource::SDirectory2::Cursor * GetCursor();
private:
    BSResource::SDirectory2::ThreadCursor & operator=(const BSResource::SDirectory2::ThreadCursor &);
    BSNonReentrantSpinLock Lock;  // 0xc
    BSTArray<BSResource::SDirectory2::Cursor *, BSTArrayHeapAllocator> CursorA;  // 0x10
    unsigned int TlsSlot;  // 0x28
};

}  // namespace SDirectory2

}  // namespace BSResource
