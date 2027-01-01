#pragma once
#include "bscore/bsreadwritelock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bstexturearray.h"
#include "bsresource/bsresourceid.h"
#include "bssystem/bstbtreefile.h"

class BSTArrayHeapAllocator;
template <class T, template <class> class U> class BSAutoLock;
template <class T> class NiPointer;
template <class T> struct BSAutoLockDefaultPolicy;
template <class T> struct BSAutoLockReadLockPolicy;
template <class T> struct BSAutoLockWriteLockPolicy;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace BSBTreeFile { template <class T, class U, int V> struct PGFSEDL; }
namespace BSGraphics { class Texture; }
namespace BSTextureArray { class MasterTexture; class MasterTextureDB; class PagerType; }

namespace BSTextureArray {

class PagerType : public BSBTreeFile::MemoryPager {
public:
    PagerType();
    ~PagerType();
};

class MasterTexture : public BSTextureArray::Texture {
public:
    struct IDToVirtualEntry {
        IDToVirtualEntry(const BSResource::ID & arID, unsigned int auiVirtualIndex);
        IDToVirtualEntry(const BSTextureArray::MasterTexture::IDToVirtualEntry & arRhs);
        IDToVirtualEntry();
        ~IDToVirtualEntry();
        const BSTextureArray::MasterTexture::IDToVirtualEntry & operator=(const BSTextureArray::MasterTexture::IDToVirtualEntry & arRhs);
        const BSResource::ID & QKey() const;
        BSResource::ID ID;  // 0x0
        unsigned int uiVirtualIndex;  // 0xc
    };
    struct PhysicalEntry {
        BSTextureArray::MasterTexture::PhysicalEntry * pLeft;  // 0x0
        BSTextureArray::MasterTexture::PhysicalEntry * pRight;  // 0x8
        unsigned int uiPinCount;  // 0x10
        unsigned int uiVirtualIndex;  // 0x14
        volatile unsigned int uiReadComplete;  // 0x18
    };
    struct VirtualToPhysicalEntry {
        VirtualToPhysicalEntry(const BSResource::ID & arID);
        BSResource::ID ID;  // 0x0
        unsigned int uiRefCount;  // 0xc
        BSTextureArray::MasterTexture::PhysicalEntry * pEntry;  // 0x10
        unsigned int uiPriority;  // 0x18
        unsigned int uiLastPrefetchFrame;  // 0x1c
    };
    typedef BSReadWriteLock LockType;
    typedef BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> AutoWriteLockType;
    typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> AutoReadLockType;
    typedef BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048> PG;
    typedef BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7> TreeType;
    typedef BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::Cursor CursorType;
private:
    static unsigned int QEstimatedCount(unsigned int auiWidth, unsigned int auiHeight);
    unsigned short EntryToIndex(const BSTextureArray::MasterTexture::PhysicalEntry * apEntry) const;
    BSTextureArray::MasterTexture::PhysicalEntry * AllocateEntry();
    void DeallocateEntry(BSTextureArray::MasterTexture::PhysicalEntry * apEntry);
    void RemoveFromLRU(BSTextureArray::MasterTexture::PhysicalEntry * apEntry);
    void PushMRU(BSTextureArray::MasterTexture::PhysicalEntry * apEntry);
    void PushLRU(BSTextureArray::MasterTexture::PhysicalEntry * apEntry);
    BSTextureArray::MasterTexture::PhysicalEntry * GetFromLRU(unsigned int auiPriority);
    unsigned int GetVirtualIndex(const BSResource::ID & arID, bool abPrefetch);
    void RecycleVirtual(unsigned int auiIndex);
public:
    virtual unsigned int AddDataFromTexture(const BSResource::ID & arID, BSGraphics::Texture * apRendererTexture);
    virtual unsigned int AddDataFromTexture(const BSResource::ID & arID);
private:
    void Initialize();
    unsigned int AddDataToPhysicalEntry(const BSResource::ID & arID, BSTextureArray::MasterTexture::PhysicalEntry * apEntry);
public:
    MasterTexture(const BSTextureArray::Info & arInfo, unsigned int auiRequiredSliceCount);
    MasterTexture(const BSTextureArray::Info & arInfo);
    virtual ~MasterTexture();
    virtual unsigned int GetVirtualTextureIndex(const BSResource::ID & arID);
    virtual void PrefetchVirtualTextureIndex(unsigned int auiIndex, unsigned int auiPriority);
    virtual void UpdateVirtualPriority(unsigned int auiPriority, const unsigned int * apIndexArray, unsigned int auiCount);
    virtual void GetPhysicalIndexes(void * apIndexDest, unsigned int auiDestStride, const unsigned int * apIndexArray, unsigned int auiCount);
    virtual void UpdateMapping();
    virtual void ReleaseVirtualIndexes(const unsigned int * apIndexArray, unsigned int auiCount);
    virtual void RemoveDataFromTexture(unsigned int auiIndex);
    unsigned int QUsedSlices() const;
private:
    static const unsigned int uiInPriorityArrayC;
    static const unsigned int uiPriorityMaskC;
    BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::Cursor Cursor;  // 0x60
    BSTextureArray::Info CreationInfo;  // 0xf0
    BSTextureArray::PagerType Pg;  // 0x100
    BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7> IDToVirtualTree;  // 0x108
    BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry, BSTArrayHeapAllocator> VirtualToPhysicalA;  // 0x128
    BSTArray<unsigned int, BSTArrayHeapAllocator> VirtualPriorizedA;  // 0x140
    BSTArray<unsigned int, BSTArrayHeapAllocator> VirtualAvailableA;  // 0x158
    BSTextureArray::MasterTexture::PhysicalEntry * PhysicalEntryA;  // 0x170
    BSTextureArray::MasterTexture::PhysicalEntry * pFree;  // 0x178
    BSTextureArray::MasterTexture::PhysicalEntry * pLRU;  // 0x180
    BSTextureArray::MasterTexture * pNext;  // 0x188
    BSReadWriteLock Lock;  // 0x190
    unsigned int uiTotalEntry;  // 0x198
    unsigned int uiUsedSlices;  // 0x19c
    bool bMappingPending;  // 0x1a0
};

class MasterTextureDB : public BSTSingletonSDM<BSTextureArray::MasterTextureDB, BSTSingletonSDMOpStaticBuffer> {
public:
    struct Entry {
        Entry(const BSTextureArray::Info & arKey, BSTextureArray::MasterTexture * apValue);
        Entry(const BSTextureArray::MasterTextureDB::Entry & arRhs);
        Entry();
        ~Entry();
        const BSTextureArray::MasterTextureDB::Entry & operator=(const BSTextureArray::MasterTextureDB::Entry & arRhs);
        const BSTextureArray::Info & QKey() const;
        BSTextureArray::Info Key;  // 0x0
        BSTextureArray::MasterTexture * pValue;  // 0x10
    };
    typedef BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048> PG;
    typedef BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7> TreeType;
    typedef BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::Cursor CursorType;
    typedef BSSpinLock LockType;
    typedef BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> AutoLockType;
    MasterTextureDB();
    ~MasterTextureDB();
    BSTextureArray::MasterTexture * Create(const BSTextureArray::Info & arInfo, unsigned int auiRequiredSlices);
    BSTextureArray::MasterTexture * GetOrCreate(const BSTextureArray::Info & arInfo, unsigned int uiSliceCount);
    void RemoveAt(const BSTextureArray::Info & arInfo, BSTextureArray::MasterTexture * apTexture);
    void DumpContents();
    void AddToPendingMappings(BSTextureArray::MasterTexture * apTexture);
    void UpdateMappings();
private:
    BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::Cursor Cursor;  // 0x8
    BSTextureArray::MasterTextureDB::Entry LocalEntry;  // 0x98
    BSTextureArray::PagerType Pg;  // 0xb0
    BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7> Tr;  // 0xb8
    BSTArray<NiPointer<BSTextureArray::MasterTexture>, BSTArrayHeapAllocator> PermanentMasterA;  // 0xd8
    BSTArray<BSTextureArray::MasterTexture *, BSTArrayHeapAllocator> PendingMappingsA;  // 0xf0
    BSSpinLock Lock;  // 0x108
    unsigned int uiTotalTextures;  // 0x110
};

}  // namespace BSTextureArray
