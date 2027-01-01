#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include "BSTSingletonImplicit.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>

// @f4 0x14036df70
// BGSCombinedCellGeometryDB::CDX::Register   bgscombinedcellgeometrydb.cpp:549
namespace f4m_14036df80 {
// src: PC_PDB_2019 0x14036df80

class BSReadWriteLock {
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();

    unsigned int uiWriterThread;   // 00
    unsigned int uiLockValue;      // 04
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

namespace BSResource {

enum ErrorCode {
    RC_NONE = 0
};

class Stream {
public:
    virtual ~Stream() throw();
    virtual ErrorCode DoOpen() throw();
    virtual void vf02() throw();
    virtual void vf03() throw();
    virtual void vf04() throw();
    virtual void vf05() throw();
    virtual void vf06() throw();
    virtual ErrorCode DoRead(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiOffset, unsigned __int64& auiRead) throw();

    void IncRef()
    {
        unsigned int uiOld;
        do {
            uiOld = uiFlags;
        } while ((unsigned int)_InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiOld | 8, uiOld) != uiOld);
    }
    void DecRef()
    {
        unsigned int uiOld = uiFlags;
        unsigned int uiPrev;
        unsigned int uiNew;
        do {
            uiPrev = uiOld;
            uiNew = uiOld - 0x1000;
            uiOld = (unsigned int)_InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiNew, uiOld);
        } while (uiOld != uiPrev);
        if ((uiNew & 0xfffff000) == 0)
            delete this;
    }
    ErrorCode Open()
    {
        IncRef();
        return DoOpen();
    }
    ErrorCode Read(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiOffset, unsigned __int64& auiRead)
    {
        if (uiFlags & 1)
            return (ErrorCode)1;
        return DoRead(apBuffer, auiBytes, auiOffset, auiRead);
    }

    unsigned int uiSize;      // 08
    unsigned int uiFlags;     // 0c
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() { if (pObject) pObject->DecRef(); }
    T* operator->() const { return pObject; }

    T* pObject;
};

class Location {
public:
    virtual void vf00() throw();
    virtual void vf01() throw();
    virtual void vf02() throw();
    virtual ErrorCode DoCreateStream(const char* apName, BSTSmartPointer<Stream>& arStream, Location*& arLocation, bool abWritable, void* apExtra) throw();
};

void GetLocationRoot(Location*& arRoot, bool abCreate) throw();

}

namespace BGSCombinedCellGeometryDB {

class CDXInfoKey {
public:
    union {
        unsigned __int64 uiKey;   // 00
        struct {
            unsigned int uiCellID;    // 00
            unsigned short usX;       // 04
            unsigned char ucY;        // 06
            unsigned char ucFile;     // 07
        };
    };
    unsigned __int64 uiData;      // 08
};

}

namespace BSBTreeFile {

template <class K, class V, unsigned int PAGE>
struct PGFSEDL {
};

template <class PAGER, class FMT, unsigned int DEPTH>
class BPTree {
public:
    struct PageRef {
        PageRef() : uiPage(0), pData(0) {}
        unsigned __int64 uiPage;   // 00
        void* pData;               // 08
    };

    struct Cursor {
        Cursor() : uiDepth(0) { memset(uiIndex, 0, sizeof(uiIndex)); }
        void Clear()
        {
            if (uiDepth) {
                unsigned int i = uiDepth - 1;
                do {
                    kPath[i].pData = 0;
                    uiIndex[i] = 0;
                } while (i-- != 0);
            }
        }

        PageRef kPath[DEPTH];          // 00
        unsigned int uiIndex[DEPTH];   // 30
        unsigned int uiDepth;          // 3c
    };

    __declspec(noalias) bool CursorGoto(Cursor& arCursor, const BGSCombinedCellGeometryDB::CDXInfoKey& arKey) const throw();
    __declspec(noalias) bool CursorInsertAt(Cursor& arCursor, const BGSCombinedCellGeometryDB::CDXInfoKey& arKey, BGSCombinedCellGeometryDB::CDXInfoKey& arValue, bool abFound) throw();
};

}

namespace BGSCombinedCellGeometryDB {

class CDX {
public:
    class Pager {
    public:
        unsigned int unk00;
    };

    struct Header {
        unsigned int uiMagic;   // 00
        unsigned int uiCount;   // 04
    };

    void Register(const char* apNameText, unsigned __int64 aTESFileIndex);

    void* pSinkVtbl;                 // 00
    unsigned int unk08;              // 08
    BSReadWriteLock RWLock;          // 0c
    Pager Pg;                        // 14 (padded)
    BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<CDXInfoKey, CDXInfoKey, 4096>, 3> Tr;   // 18
};

void CDX::Register(const char* apNameText, unsigned __int64 aTESFileIndex)
{
    typedef BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<CDXInfoKey, CDXInfoKey, 4096>, 3> Tree;

    BSResource::BSTSmartPointer<BSResource::Stream> spstream;
    BSResource::Location* plocation = 0;
    BSResource::GetLocationRoot(plocation, false);
    if (apNameText && plocation->DoCreateStream(apNameText, spstream, plocation, false, 0) == BSResource::RC_NONE
        && spstream->Open() == BSResource::RC_NONE) {
        Header hdr;
        hdr.uiMagic = 0;
        hdr.uiCount = 0;
        Tree::Cursor cursor = Tree::Cursor();
        unsigned __int64 read = 0;
        if (spstream->Read(&hdr, sizeof(hdr), 0, read) == BSResource::RC_NONE && hdr.uiMagic == 'xdcb') {
            unsigned int uiMax = hdr.uiCount > 0x10000 ? 0x10000 : hdr.uiCount;
            MemoryManager::AutoScrapBuffer scratch(uiMax * sizeof(CDXInfoKey), 8);
            CDXInfoKey* buff = static_cast<CDXInfoKey*>(scratch.pPtr);
            BSAutoWriteLock kLock(&RWLock);
            unsigned __int64 uiOffset = read;
            unsigned __int64 uiFileBits = aTESFileIndex << 56;
            unsigned int uiLeft = hdr.uiCount;
            unsigned int uiCount = uiLeft < uiMax ? uiLeft : uiMax;
            while (uiLeft) {
                if (spstream->Read(buff, uiCount * sizeof(CDXInfoKey), uiOffset, read) == BSResource::RC_NONE) {
                    for (unsigned int i = 0; i < uiCount; ++i) {
                        if (buff[i].uiKey & 0xff00000000000000ull) {
                            buff[i].ucFile = 0;
                            buff[i].uiKey |= uiFileBits;
                        }
                    }
                    CDXInfoKey kValue;
                    for (unsigned int i = 0; i < uiCount; ++i) {
                        bool bFound = Tr.CursorGoto(cursor, buff[i]);
                        Tr.CursorInsertAt(cursor, buff[i], kValue, bFound);
                    }
                    uiOffset += read;
                } else {
                    uiLeft = uiCount;
                }
                uiLeft -= uiCount;
                uiCount = uiLeft < uiMax ? uiLeft : uiMax;
            }
            cursor.Clear();
        }
    }
}

}
}   // namespace f4m_14036df80
