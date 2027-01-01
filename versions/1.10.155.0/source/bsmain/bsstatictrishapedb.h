#pragma once
#include "bscore/bssha1.h"
#include "bscore/bstbtree.h"
#include "bscore/bstobjectarena.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/iomanagerdef.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bssystem/bstsmartpointer.h"

namespace BSStaticTriShapeDB { struct DBTraits; }

namespace BSResource {
template <> struct FactoryRequestQueueSize<BSStaticTriShapeDB::DBTraits> {
    enum { Value = 16384 };
};
template <> struct FactoryReleaseSteps<BSStaticTriShapeDB::DBTraits> {
    enum { Value = 512 };
};
}

class BSSystemFile;
class QueuedFile;
struct BSTObjectArenaHeapAlloc;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSGraphics { class TriShape; }
namespace BSResource { class Stream; struct ID; template <class T, class U> class Entry; template <class T, class U> class RHandleType; template <class T> class EntryDB; }
namespace BSStaticTriShapeDB { class Builder; class IBatchRequestIter; class QueuedHandles; struct CpuBuffer; struct DBTraits; struct PSGRegisteredEvent; struct ShapeID; }

namespace BSStaticTriShapeDB {

struct PsgEntry {
    unsigned int Offset;  // 0x0
    unsigned int VertexDescLow;  // 0x4
    unsigned int VertexDescHigh;  // 0x8
    unsigned int VertexCount;  // 0xc
    unsigned int IndexCount;  // 0x10
};

struct PsgHeader {
    unsigned int Magic;  // 0x0
    unsigned int EntryCount;  // 0x4
};

struct CsgPageEntry {
    unsigned int CompressedSize;  // 0x0
    unsigned int FileOffset;  // 0x4
};

struct CsgHeader {
    unsigned int Magic;  // 0x0
    unsigned int EntryCount;  // 0x4
    unsigned int PageCount;  // 0x8
};

struct ShapeID {
    unsigned int FileID;  // 0x0
    unsigned int Offset;  // 0x4
};

struct CpuBuffer {
private:
    CpuBuffer(const BSStaticTriShapeDB::CpuBuffer & apParent);
public:
    CpuBuffer(BSStaticTriShapeDB::CpuBuffer * apParent);
    CpuBuffer(unsigned __int64 aVertexDesc, unsigned int aVertexDataSize);
    ~CpuBuffer();
private:
    BSStaticTriShapeDB::CpuBuffer & operator=(const BSStaticTriShapeDB::CpuBuffer &);
public:
    unsigned char * pVertexData;  // 0x0
    unsigned short * pIndexData;  // 0x8
    BSStaticTriShapeDB::CpuBuffer * pParent;  // 0x10
    const unsigned __int64 uiVertexDesc;  // 0x18
    unsigned int RefCount;  // 0x20
};

struct DBTraits {
    struct ArgsType {
        ArgsType(unsigned int aOffset, unsigned __int64 aVertexDesc, unsigned int aVertexCount, unsigned int aIndexCount, bool abCreateSRV);
        ArgsType(const BSStaticTriShapeDB::DBTraits::ArgsType & arRhs);
        ArgsType();
        ~ArgsType();
        const BSStaticTriShapeDB::DBTraits::ArgsType & operator=(const BSStaticTriShapeDB::DBTraits::ArgsType & arRhs);
        unsigned __int64 VertexDesc;  // 0x0
        unsigned int Offset;  // 0x8
        unsigned int VertexCount;  // 0xc
        unsigned int IndexCount;  // 0x10
        bool bCreateSRV;  // 0x14
    };
    typedef BSStaticTriShapeDB::CpuBuffer * StorageType;
    static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &, const char *, const BSStaticTriShapeDB::DBTraits::ArgsType &, BSStaticTriShapeDB::CpuBuffer *&);
    static void Destroy(BSStaticTriShapeDB::CpuBuffer *& aStorage);
    static bool IsReleasable(const BSResource::ID &, BSStaticTriShapeDB::CpuBuffer * const &);
};

struct PSGRegisteredEvent {
private:
    PSGRegisteredEvent(const BSStaticTriShapeDB::PSGRegisteredEvent &);
public:
    PSGRegisteredEvent(const char * apNameText, const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & aspSource);
    ~PSGRegisteredEvent();
private:
    BSStaticTriShapeDB::PSGRegisteredEvent & operator=(const BSStaticTriShapeDB::PSGRegisteredEvent &);
public:
    const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spSource;  // 0x0
    const char * pNameText;  // 0x8
};

class IBatchRequestIter {
public:
    virtual bool Next(BSResource::ID &) = 0;
};

class QueuedHandles : public BSQueuedResourceCollection<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>, 2> {
public:
    typedef BSQueuedResourceCollection<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>, 2> MyBase;
    typedef BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *, BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits, BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> > HandleType;
private:
    QueuedHandles(const BSStaticTriShapeDB::QueuedHandles &);
public:
    QueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile * apParent);
    virtual ~QueuedHandles();
    void BatchRequest(BSStaticTriShapeDB::IBatchRequestIter & aIter, bool abCreateSRV);
    virtual bool GetDescription(char * apDescription, unsigned int aiSize) const;
private:
    BSStaticTriShapeDB::QueuedHandles & operator=(const BSStaticTriShapeDB::QueuedHandles &);
};

class Builder {
public:
    struct DataListElem {
        BSStaticTriShapeDB::Builder::DataListElem * pNext;  // 0x0
        BSStaticTriShapeDB::PsgEntry Psg;  // 0x8
        unsigned int FileOffset;  // 0x1c
        unsigned int DataSize;  // 0x20
    };
    struct DataList {
        DataList(const BSStaticTriShapeDB::Builder::DataList & aRhs);
        DataList();
        const BSStaticTriShapeDB::Builder::DataList & operator=(const BSStaticTriShapeDB::Builder::DataList & aRhs);
        bool operator==(const BSStaticTriShapeDB::Builder::DataList &) const;
        BSStaticTriShapeDB::Builder::DataListElem * pList;  // 0x0
        unsigned int Count;  // 0x8
    };
    struct BTEntry {
        BTEntry(const BSStaticTriShapeDB::Builder::BTEntry & aRhs);
        BTEntry(const BSSHA1::Value &, const BSStaticTriShapeDB::Builder::DataList &);
        BTEntry();
        const BSStaticTriShapeDB::Builder::BTEntry & operator=(const BSStaticTriShapeDB::Builder::BTEntry & aRhs);
        void Set(const BSSHA1::Value & aKey, const BSStaticTriShapeDB::Builder::DataList & aValue);
        void SetKey(const BSSHA1::Value &);
        void SetValue(const BSStaticTriShapeDB::Builder::DataList & aValue);
        const BSSHA1::Value & QKey() const;
        const BSStaticTriShapeDB::Builder::DataList & QValue() const;
        BSSHA1::Value Key;  // 0x0
        BSStaticTriShapeDB::Builder::DataList Value;  // 0x18
    };
    typedef BSSHA1::Value ShapeKey;
    virtual ~Builder();
private:
    Builder(const BSStaticTriShapeDB::Builder &);
public:
    Builder(const BSResource::ID & aOutFileID, BSSystemFile && amSourceFile, bool abLockRenderer);
    Builder(const BSResource::ID & aOutFileID, bool abLockRenderer);
private:
    bool AddShape(unsigned __int64 aVertexDesc, void * apSrc, unsigned int aDataSize, unsigned int aTotalVertexes, unsigned int aTotalIndexes, BSStaticTriShapeDB::ShapeID & aOutID);
public:
    bool AddShape(BSStaticTriShapeDB::CpuBuffer * apShape, unsigned int aTotalVertexes, unsigned int aTotalIndexes, BSStaticTriShapeDB::ShapeID & aOutID);
    bool AddShape(BSGraphics::TriShape * apShape, unsigned int aTotalVertexes, unsigned int aTotalIndexes, BSStaticTriShapeDB::ShapeID & aOutID);
    bool QReadOnly() const;
private:
    BSStaticTriShapeDB::Builder & operator=(const BSStaticTriShapeDB::Builder &);
protected:
    BSTObjectArena<BSStaticTriShapeDB::Builder::DataListElem *, BSTObjectArenaHeapAlloc, 1024> OutputDataA;  // 0x8
private:
    BSTBTree<BSSHA1::Value, BSStaticTriShapeDB::Builder::DataList, BSStaticTriShapeDB::Builder::BTEntry, BSTObjectArenaHeapAlloc, 1024, 0> ShapeMap;  // 0x40
    BSResource::ID OutFileID;  // 0x60
    unsigned __int64 TotalBytes;  // 0x70
    unsigned int UniqueBytes;  // 0x78
    unsigned int TotalShapes;  // 0x7c
    unsigned int UniqueShapes;  // 0x80
    unsigned int CurrOffset;  // 0x84
    bool bLockedRenderer;  // 0x88
    bool bReadOnly;  // 0x89
};

}  // namespace BSStaticTriShapeDB
