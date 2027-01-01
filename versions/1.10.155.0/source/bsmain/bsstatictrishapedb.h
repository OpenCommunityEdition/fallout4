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
    unsigned int Offset;
    unsigned int VertexDescLow;
    unsigned int VertexDescHigh;
    unsigned int VertexCount;
    unsigned int IndexCount;
};

struct PsgHeader {
    unsigned int Magic;
    unsigned int EntryCount;
};

struct CsgPageEntry {
    unsigned int CompressedSize;
    unsigned int FileOffset;
};

struct CsgHeader {
    unsigned int Magic;
    unsigned int EntryCount;
    unsigned int PageCount;
};

struct ShapeID {
    unsigned int FileID;
    unsigned int Offset;
};

struct CpuBuffer {
private:
    CpuBuffer(const BSStaticTriShapeDB::CpuBuffer &apParent);
public:
    CpuBuffer(BSStaticTriShapeDB::CpuBuffer *apParent);
    CpuBuffer(unsigned __int64 aVertexDesc, unsigned int aVertexDataSize);
    ~CpuBuffer();
private:
    BSStaticTriShapeDB::CpuBuffer & operator=(const BSStaticTriShapeDB::CpuBuffer &);
public:
    unsigned char *pVertexData;
    unsigned short *pIndexData;
    BSStaticTriShapeDB::CpuBuffer *pParent;
    const unsigned __int64 uiVertexDesc;
    unsigned int RefCount;
};

struct DBTraits {
    struct ArgsType {
        ArgsType(unsigned int aOffset, unsigned __int64 aVertexDesc, unsigned int aVertexCount, unsigned int aIndexCount, bool abCreateSRV) :
            VertexDesc(aVertexDesc),
            Offset(aOffset),
            VertexCount(aVertexCount),
            IndexCount(aIndexCount),
            bCreateSRV(abCreateSRV) {
        }
        ArgsType(const BSStaticTriShapeDB::DBTraits::ArgsType &arRhs) :
            VertexDesc(arRhs.VertexDesc),
            Offset(arRhs.Offset),
            VertexCount(arRhs.VertexCount),
            IndexCount(arRhs.IndexCount),
            bCreateSRV(arRhs.bCreateSRV) {
        }
        ArgsType() {}
        ~ArgsType() {}
        const BSStaticTriShapeDB::DBTraits::ArgsType & operator=(const BSStaticTriShapeDB::DBTraits::ArgsType & arRhs) {
            VertexDesc = arRhs.VertexDesc;
            Offset = arRhs.Offset;
            VertexCount = arRhs.VertexCount;
            IndexCount = arRhs.IndexCount;
            bCreateSRV = arRhs.bCreateSRV;
            return *this;
        }
        unsigned __int64 VertexDesc;
        unsigned int Offset;
        unsigned int VertexCount;
        unsigned int IndexCount;
        bool bCreateSRV;
    };
    typedef BSStaticTriShapeDB::CpuBuffer *StorageType;
    static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &, const char *, const BSStaticTriShapeDB::DBTraits::ArgsType &, BSStaticTriShapeDB::CpuBuffer *&);
    static void Destroy(BSStaticTriShapeDB::CpuBuffer *&aStorage);
    static bool IsReleasable(const BSResource::ID &, BSStaticTriShapeDB::CpuBuffer *const &);
};

struct PSGRegisteredEvent {
private:
    PSGRegisteredEvent(const BSStaticTriShapeDB::PSGRegisteredEvent &);
public:
    PSGRegisteredEvent(const char *apNameText, const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &aspSource);
    ~PSGRegisteredEvent();
private:
    BSStaticTriShapeDB::PSGRegisteredEvent & operator=(const BSStaticTriShapeDB::PSGRegisteredEvent &);
public:
    const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spSource;
    const char *pNameText;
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
    QueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile *apParent);
    virtual ~QueuedHandles();
    void BatchRequest(BSStaticTriShapeDB::IBatchRequestIter &aIter, bool abCreateSRV);
    virtual bool GetDescription(char *apDescription, unsigned int aiSize) const;
private:
    BSStaticTriShapeDB::QueuedHandles & operator=(const BSStaticTriShapeDB::QueuedHandles &);
};

class Builder {
public:
    struct DataListElem {
        BSStaticTriShapeDB::Builder::DataListElem *pNext;
        BSStaticTriShapeDB::PsgEntry Psg;
        unsigned int FileOffset;
        unsigned int DataSize;
    };
    struct DataList {
        DataList(const BSStaticTriShapeDB::Builder::DataList &aRhs) : pList(aRhs.pList), Count(aRhs.Count) {}
        DataList() : pList(0), Count(0) {}
        const BSStaticTriShapeDB::Builder::DataList & operator=(const BSStaticTriShapeDB::Builder::DataList & aRhs) {
            pList = aRhs.pList;
            Count = aRhs.Count;
            return *this;
        }
        bool operator==(const BSStaticTriShapeDB::Builder::DataList &) const;
        BSStaticTriShapeDB::Builder::DataListElem *pList;
        unsigned int Count;
    };
    struct BTEntry {
        BTEntry(const BSStaticTriShapeDB::Builder::BTEntry &aRhs);
        BTEntry(const BSSHA1::Value &, const BSStaticTriShapeDB::Builder::DataList &);
        BTEntry() {}
        const BSStaticTriShapeDB::Builder::BTEntry & operator=(const BSStaticTriShapeDB::Builder::BTEntry & aRhs);
        void Set(const BSSHA1::Value &aKey, const BSStaticTriShapeDB::Builder::DataList &aValue);
        void SetKey(const BSSHA1::Value &);
        void SetValue(const BSStaticTriShapeDB::Builder::DataList &aValue) {
            Value.pList = aValue.pList;
            Value.Count = aValue.Count;
        }
        const BSSHA1::Value &QKey() const { return Key; }
        const BSStaticTriShapeDB::Builder::DataList &QValue() const { return Value; }
        BSSHA1::Value Key;
        BSStaticTriShapeDB::Builder::DataList Value;
    };
    typedef BSSHA1::Value ShapeKey;
    virtual ~Builder();
private:
    Builder(const BSStaticTriShapeDB::Builder &);
public:
    Builder(const BSResource::ID &aOutFileID, BSSystemFile &&amSourceFile, bool abLockRenderer);
    Builder(const BSResource::ID &aOutFileID, bool abLockRenderer);
private:
    bool AddShape(unsigned __int64 aVertexDesc, void *apSrc, unsigned int aDataSize, unsigned int aTotalVertexes, unsigned int aTotalIndexes, BSStaticTriShapeDB::ShapeID &aOutID);
public:
    bool AddShape(BSStaticTriShapeDB::CpuBuffer *apShape, unsigned int aTotalVertexes, unsigned int aTotalIndexes, BSStaticTriShapeDB::ShapeID &aOutID);
    bool AddShape(BSGraphics::TriShape *apShape, unsigned int aTotalVertexes, unsigned int aTotalIndexes, BSStaticTriShapeDB::ShapeID &aOutID);
    bool QReadOnly() const { return bReadOnly; }
private:
    BSStaticTriShapeDB::Builder & operator=(const BSStaticTriShapeDB::Builder &);
protected:
    BSTObjectArena<BSStaticTriShapeDB::Builder::DataListElem *, BSTObjectArenaHeapAlloc, 1024> OutputDataA;
private:
    BSTBTree<BSSHA1::Value, BSStaticTriShapeDB::Builder::DataList, BSStaticTriShapeDB::Builder::BTEntry, BSTObjectArenaHeapAlloc, 1024, 0> ShapeMap;
    BSResource::ID OutFileID;
    unsigned __int64 TotalBytes;
    unsigned int UniqueBytes;
    unsigned int TotalShapes;
    unsigned int UniqueShapes;
    unsigned int CurrOffset;
    bool bLockedRenderer;
    bool bReadOnly;
};

}  // namespace BSStaticTriShapeDB
