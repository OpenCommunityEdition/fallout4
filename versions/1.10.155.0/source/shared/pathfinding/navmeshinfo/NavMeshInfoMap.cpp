#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>

// @f4 0x14074da70
// NavMeshInfoMap::~NavMeshInfoMap   navmeshinfomap.cpp:98
namespace f4m_14074da80 {
extern uint8_t DAT_142cfeb48[];
extern uint8_t DAT_142cfeda0[];
extern void TESForm_dtor(uint64_t);
extern void NavMeshInfoMap_Clear(void);
extern void BSTScatterTableBase_dtor(uint64_t);
extern void BSTScatterTableBase_dtor_2(uint64_t);
extern void PrecomputedNavmeshInfoPathMap_dtor(uint64_t);
extern void BSTArrayBase_dtor(uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void BSTArrayHeapAllocator_dtor(uint64_t);
extern void BSNavmeshInfoMap_dtor(uint64_t);

void NavMeshInfoMap_dtor(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142cfeb48);
  argument1[4] = reinterpret_cast<uint64_t>(DAT_142cfeda0);
  NavMeshInfoMap_Clear();
  BSTScatterTableBase_dtor_2((uint64_t)(argument1 + 0x1a));
  BSTScatterTableBase_dtor((uint64_t)(argument1 + 0x14));
  if (argument1[0x10] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1 + 0x10));
    *(uint32_t *)(argument1 + 0x12) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 0x12));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1 + 0x10));
  PrecomputedNavmeshInfoPathMap_dtor((uint64_t)(argument1 + 6));
  BSNavmeshInfoMap_dtor((uint64_t)(argument1 + 4));
  TESForm_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_14074da80

// @f4 0x14074df80
// NavMeshInfoMap::SetAltered   navmeshinfomap.cpp:650
namespace f4m_14074df90 {
class BSReadWriteLock
{
public:
    void UnlockWrite();
    uint64_t unk00;
};

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
void NavMeshInfo_SetAltered(void* item, int flag);

struct Slot {
    uint64_t key;
    void* value;
    void* link;
};

struct LockGuard {
    explicit LockGuard(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForWrite(lock); }
    void Release() { if (lock) lock->UnlockWrite(); }
    BSReadWriteLock* lock;
};

struct Owner {
    uint8_t pad[0xa4];
    uint32_t count;
    uint8_t pad2[0x18];
    Slot* slots;
    uint8_t pad3[0x30];
    BSReadWriteLock lock;
};

void TESForm_SetAltered(Owner* o, bool b);

inline bool IsEmpty(const Slot* cur, const Slot* end)
{
    return cur < end && cur->link == 0;
}

void NavMeshInfoMap_SetAltered(Owner* self, bool b)
{
    TESForm_SetAltered(self, b);
    if (!b) {
        LockGuard guard(&self->lock);
        Slot* it = 0;
        Slot* end = 0;
        if (self->slots) {
            it = self->slots;
            end = self->slots + self->count;
            while (IsEmpty(it, end)) ++it;
        }
        void* item;
        for (;;) {
            Slot* cur = self->slots ? self->slots + self->count : 0;
            if (it == cur) break;
            if (it) item = it->value;
            do ++it;
            while (IsEmpty(it, end));
            NavMeshInfo_SetAltered(item, 0);
        }
        guard.Release();
    }
}
}   // namespace f4m_14074df90

// @f4 0x14074ec40
// NavMeshInfoMap::GetNavMeshInfoFixID   navmeshinfomap.cpp:108
namespace f4m_14074ec50 {
class TESFile;
class BSNavmeshInfo {
public:
    uint32_t NavMeshID;   // 0x00
};

class NavMeshInfo : public BSNavmeshInfo {
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint32_t value, uint32_t seed);
}

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t writerThread;
    volatile uint32_t lockValue;
};

// Read lock held through a pointer (released only when set).
struct ReadLockScope {
    BSReadWriteLock* lock;
};

class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    void* unk08;
    void* unk10;
    void* unk18;
};

class BSNavmeshInfoMap {
public:
    virtual ~BSNavmeshInfoMap();
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(unsigned int auiNavMeshID) = 0;

    void* unk08;
};

class PrecomputedNavmeshInfoPathMap {
public:
    virtual ~PrecomputedNavmeshInfoPathMap();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};

struct NavInfoEntry {
    uint32_t key;          // 0x00
    NavMeshInfo* value;    // 0x08
    NavInfoEntry* next;    // 0x10
};

struct NavInfoIterator {
    NavInfoEntry* entry;

    NavInfoIterator(NavInfoEntry* found) : entry(found) {}
};

// BSTHashMap<unsigned int, NavMeshInfo*> (scatter table).
struct NavInfoHashMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;        // 0x0C
    uint32_t free;            // 0x10
    uint32_t lastFree;        // 0x14
    NavInfoEntry* sentinel;   // 0x18
    uint64_t unk20;
    NavInfoEntry* entries;    // 0x28

    NavInfoIterator Find(const uint32_t& key)
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        NavInfoEntry* found = 0;
        if (entries) {
            NavInfoEntry* entry = &entries[crc & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return NavInfoIterator(found);
    }
};

// BSTArray<BSNavmeshInfo*>.
struct NavmeshInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// BSTHashMap<unsigned __int64, BSTArray<BSNavmeshInfo*>*> (scatter table).
struct CKNavmeshInfoHashMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;   // 0x0C
    uint32_t free;       // 0x10
    uint32_t lastFree;   // 0x14
    void* sentinel;      // 0x18
    uint64_t unk20;
    void* entries;       // 0x28
};

class NavMeshInfoMap : public TESForm, public BSNavmeshInfoMap, public PrecomputedNavmeshInfoPathMap {
public:
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(unsigned int auiNavMeshID);

    bool bUpdateAll;               // 0x78
    NavmeshInfoArray StaleNavmeshInfos;   // 0x80
    NavInfoHashMap InfoMap;        // 0x98
    CKNavmeshInfoHashMap CKNavMeshInfoMap;   // 0xC8
    BSReadWriteLock MapLock;       // 0xF8
    bool bInit;                    // 0x100
};

// src: PC_PDB_2019 0x14074ec50
// Looks up the navmesh info for an id from this form's file (the id is fixed up by the file's compile index).
BSNavmeshInfo* NavMeshInfoMap::GetNavMeshInfoFixID(unsigned int auiNavMeshID)
{
    ReadLockScope scope = { &MapLock };
    scope.lock->LockForRead();
    uint32_t iID = auiNavMeshID;
    TESForm::AddCompileIndex(iID, GetFile(-1));
    BSNavmeshInfo* result = 0;
    NavInfoIterator it = InfoMap.Find(iID);
    if (it.entry)
        result = it.entry->value;
    if (scope.lock)
        scope.lock->UnlockRead();
    return result;
}
}   // namespace f4m_14074ec50

// @f4 0x14074ed10
// NavMeshInfoMap::GetNavmeshInfo   navmeshinfomap.cpp:124
namespace f4m_14074ed20 {
class NavMeshInfo;

struct BSReadWriteLock {
    uint32_t threadID;
    uint32_t lockValue;
    void BSReadWriteLock_LockForRead();
    void BSReadWriteLock_UnlockRead();
};

void BSCRC32_GenerateCRC(uint32_t& crc, uint32_t key, uint32_t seed);

struct NavMeshInfoEntry {
    uint32_t key;
    NavMeshInfo* value;
    NavMeshInfoEntry* next;
};

struct NavMeshInfoIterator {
    NavMeshInfoEntry* entry;
    NavMeshInfoIterator(NavMeshInfoEntry* e) : entry(e) {}
};

struct NavMeshInfoTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    NavMeshInfoEntry* sentinel;
    uint64_t unk18;
    NavMeshInfoEntry* entries;

    NavMeshInfoIterator Find(const uint32_t& key)
    {
        uint32_t crc;
        BSCRC32_GenerateCRC(crc, key, 0);
        NavMeshInfoEntry* found = 0;
        if (entries) {
            NavMeshInfoEntry* entry = &entries[crc & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return NavMeshInfoIterator(found);
    }
};

struct ReadLockScope {
    BSReadWriteLock* lock;
};

struct NavMeshInfoMap {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    NavMeshInfoTable infoMap;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    BSReadWriteLock lock;
    NavMeshInfo* NavMeshInfoMap_GetNavmeshInfo(uint32_t formID);
};

// Looks up the navmesh info registered for a form id under the map's read lock.
NavMeshInfo* NavMeshInfoMap::NavMeshInfoMap_GetNavmeshInfo(uint32_t formID)
{
    ReadLockScope scope = { &lock };
    scope.lock->BSReadWriteLock_LockForRead();
    NavMeshInfo* result = 0;
    NavMeshInfoIterator it = infoMap.Find(formID);
    if (it.entry)
        result = it.entry->value;
    if (scope.lock)
        scope.lock->BSReadWriteLock_UnlockRead();
    return result;
}
}   // namespace f4m_14074ed20

// @f4 0x14074edd0
// NavMeshInfoMap::GetNavmeshInfo   navmeshinfomap.cpp:138
namespace f4m_14074ede0 {
// Key-to-value map (contents opaque here).
struct HandleMap
{
    uint8_t data[0x58];
};

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
bool BSTScatterTableBase_GetAtImpl(HandleMap* map, const uint32_t* key, void* result) throw();

// Holds a spin lock for the lifetime of the scope.
struct BSAutoLock
{
    BSSpinLock* lock;

    explicit BSAutoLock(BSSpinLock* lockToHold) : lock(lockToHold) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoLock()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// Map guarded by a spin lock.
struct LockedMapOwner
{
    uint8_t pad00[0xa0];
    HandleMap map;      // 0xa0
    BSSpinLock lock;    // 0xf8

    bool NavMeshInfoMap_GetNavmeshInfo_2(uint32_t key, void* result);
};

// Looks up key under the lock.
bool LockedMapOwner::NavMeshInfoMap_GetNavmeshInfo_2(uint32_t key, void* result)
{
    BSAutoLock locker(&lock);
    return BSTScatterTableBase_GetAtImpl(&map, &key, result);
}
}   // namespace f4m_14074ede0

// @f4 0x14074fa30
// NavMeshInfoMap::OnNavmeshDeleted   navmeshinfomap.cpp:1848
namespace f4m_14074fa40 {
// Handles the object returned by the sub-object's accessor.
// src: reasoned name
extern "C" void NavMeshInfoMap_RemoveNavMeshInfo(void* object, int32_t type);

// Adds a value to the set stored at 0x80.
// src: reasoned name
extern "C" void AddUnique_f(void* set, void** value);

// The embedded sub-object whose vtable lives at 0x20.
// src: reasoned name
class SubObject {
public:
    virtual void unknown00();
    virtual void unknown08();
    virtual void* Acquire(int32_t type);  // 0x10
};

// The owner: a sub-object at 0x20 and a collection at 0x80.
// src: reasoned name
struct Owner {
    uint8_t pad00[0x20];
    SubObject sub;      // 0x20
    uint8_t pad28[0x58];
    uint8_t set80[1];   // 0x80
};

// Acquires a value from the sub-object and registers it with the collection.
// src: reasoned name
void Owner_AcquireAndRegister(Owner* self, int32_t type)
{
    void* value = self->sub.Acquire(type);
    if (value != NULL) {
        NavMeshInfoMap_RemoveNavMeshInfo(self, type);
        AddUnique_f(self->set80, &value);
    }
}
}   // namespace f4m_14074fa40

// @f4 0x140750920
// NavMeshInfoMap::CheckAllNavmeshBoundingBoxes   navmeshinfomap.cpp:1298
namespace f4m_140750930 {
struct BSNavmeshInfo
{
    uint64_t unk00[9];
    class BSCompressedNavmeshBounds* pBounds;

    // Reasoned name: the exclusion predicate is constant in this build.
    bool SkipsBoundsCheck() const { return false; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

template <class K, class V>
struct BSTHashMap
{
    struct Entry
    {
        K key;
        V value;
        Entry* pNext;
    };

    struct iterator
    {
        Entry* pCur;
        Entry* pEnd;

        iterator() : pCur(0), pEnd(0) {}

        bool operator!=(const iterator& other) const { return pCur != other.pCur; }

        iterator operator++(int)
        {
            iterator prior = *this;
            ++*this;
            return prior;
        }
        iterator& operator++()
        {
            do {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }
    };

    uint64_t unk00;
    uint32_t uiUnk08;
    uint32_t uiCapacity;
    uint64_t unk10[3];
    Entry* pEntries;

    void GetAt(const iterator& it, K& key, V& value) const
    {
        if (it.pCur) {
            key = it.pCur->key;
            value = it.pCur->value;
        }
    }
    iterator begin() const
    {
        iterator it;
        if (pEntries)
        {
            it.pCur = pEntries;
            it.pEnd = pEntries + uiCapacity;
            // Q14: the conditional keeps the end check at the head of the scan.
            while (it.pCur < it.pEnd ? !it.pCur->pNext : false)
                ++it.pCur;
        }
        return it;
    }

    iterator end() const
    {
        iterator it;
        it.pCur = pEntries ? pEntries + uiCapacity : 0;
        it.pEnd = it.pCur;
        return it;
    }
};

class NavMeshInfoMap
{
public:
    bool CheckAllNavmeshBoundingBoxes();

    uint64_t unk00[25];
    BSTHashMap<uint64_t, BSTArray<BSNavmeshInfo*>*> CKNavMeshInfoMap;
};

// src: PC_PDB_2019 0x140750930
bool NavMeshInfoMap::CheckAllNavmeshBoundingBoxes()
{
    bool bAllValid = true;
    for (BSTHashMap<uint64_t, BSTArray<BSNavmeshInfo*>*>::iterator it = CKNavMeshInfoMap.begin();
         it != CKNavMeshInfoMap.end();)
    {
        BSTArray<BSNavmeshInfo*>* pArray = 0;
        uint64_t key;
        CKNavMeshInfoMap.GetAt(it, key, pArray);
        it++;
        uint32_t uiCount = pArray->size;
        if (uiCount > 1)
        {
            uint32_t uiWithBounds = 0;
            bool bSkip = false;
            for (uint32_t i = 0; !bSkip && i < uiCount; ++i)
            {
                BSNavmeshInfo* pInfo = (*pArray)[i];
                bSkip = bSkip || pInfo->SkipsBoundsCheck();
                if (pInfo->pBounds != 0)
                {
                    ++uiWithBounds;
                }
            }
            if (!bSkip && uiWithBounds < uiCount - 1)
            {
                bAllValid = false;
            }
        }
    }
    return bAllValid;
}
}   // namespace f4m_140750930

// @f4 0x140750a20
// NavMeshInfoMap::ClearAllPrecomputedPathFlags   navmeshinfomap.cpp:1841
namespace f4m_140750a30 {
class DispatchInterface140750a30_1c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char DAT_142cfee30[];

uint64_t NavMeshInfoMap_ClearAllPrecomputedPathFlags(uint64_t arg1)
{
    uint64_t outputValue1;
    outputValue1 = reinterpret_cast<uintptr_t>(DAT_142cfee30);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140750a30_1c*>((arg1 + 0x20))->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace f4m_140750a30

// @f4 0x140750a50
// NavMeshInfoMap::FindNavMeshInfoForCell   navmeshinfomap.cpp:1056
namespace f4m_140750a60 {
struct TESWorldSpace;
struct NavMeshInfoArray;

// src: PDB 1.10.155
struct TESObjectCELL {
    char pad00[0x40];
    unsigned short sCellFlags;
    char pad42[0xC8 - 0x42];
    TESWorldSpace* pWorldSpace;
};

extern "C" {
void TESObjectCELL_GetDataXandY(TESObjectCELL* apCell, int* apX, int* apY);  // TESObjectCELL::GetDataXandY
NavMeshInfoArray* NavMeshInfoMap_FindNavMeshInfoForCellKey(void* apMap, TESWorldSpace* apWorldSpace, unsigned int auiKey);  // NavMeshInfoMap::FindNavMeshInfoForCellKey
NavMeshInfoArray* NavMeshInfoMap_FindNavMeshInfoForInteriorCell(void* apMap, TESObjectCELL* apCell);  // NavMeshInfoMap::FindNavMeshInfoForInteriorCell
}

// NavMeshInfoMap::FindNavMeshInfoForCell  // src: PDB 1.10.155
extern "C" NavMeshInfoArray* NavMeshInfoMap_FindNavMeshInfoForCell(void* apMap, TESObjectCELL* apCell)
{
    NavMeshInfoArray* pResult = nullptr;
    TESWorldSpace* pWorldSpace = nullptr;
    if (apCell != nullptr)
    {
        if ((apCell->sCellFlags & 1) != 0)
            pResult = NavMeshInfoMap_FindNavMeshInfoForInteriorCell(apMap, apCell);
        else
        {
            int ix;
            int iy;
            TESObjectCELL_GetDataXandY(apCell, &ix, &iy);
            unsigned int key = (unsigned int)(((short)ix << 16) | (unsigned short)iy);
            if ((apCell->sCellFlags & 1) == 0)
                pWorldSpace = apCell->pWorldSpace;
            pResult = NavMeshInfoMap_FindNavMeshInfoForCellKey(apMap, pWorldSpace, key);
        }
    }
    return pResult;
}
}   // namespace f4m_140750a60

// @f4 0x140750af0
// NavMeshInfoMap::FindNavMeshInfoForCellKey   navmeshinfomap.cpp:1079
namespace f4m_140750b00 {
// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& arResult, unsigned __int64 aulData, unsigned int auiSeed) throw();
}

template <class T, class Allocator> class BSTArray;
class BSNavmeshInfo;
class TESWorldSpace;
typedef BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> NavmeshInfoArray;

// src: PC_PDB_2019 (class BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();

    unsigned int uiWriterThread;  // 00
    long iLock;                   // 04
};

// src: PC_PDB_2019 (BSAutoReadLock: read-locks a non-null lock for its scope)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock)
    {
        pLock->LockForRead();
    }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<unsigned __int64, BSTArray<BSNavmeshInfo*>*>)
struct CellKeyNavmeshEntry
{
    unsigned __int64 key;          // 00
    NavmeshInfoArray* value;       // 08
    CellKeyNavmeshEntry* pNext;    // 10
};

// src: PC_PDB_2019 (BSTHashMap<unsigned __int64, BSTArray<BSNavmeshInfo*>*>, reduced)
struct CellKeyNavmeshMap
{
    __forceinline CellKeyNavmeshEntry* find(unsigned __int64 aulKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulKey, 0);
        CellKeyNavmeshEntry* pResult = 0;
        if (pEntries)
        {
            CellKeyNavmeshEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aulKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    __forceinline bool GetAt(unsigned __int64 aulKey, NavmeshInfoArray*& arValue) const
    {
        CellKeyNavmeshEntry* pEntry = find(aulKey);
        if (pEntry) {
            arValue = pEntry->value;
            return true;
        }
        return false;
    }

    char unk00[0x0c];
    unsigned int uiCapacity;           // 0c
    unsigned int uiFree;               // 10
    unsigned int uiLastFree;           // 14
    CellKeyNavmeshEntry* pSentinel;    // 18
    void* pAllocatorData;              // 20
    CellKeyNavmeshEntry* pEntries;     // 28
};

class TESWorldSpace
{
public:
    char unk00[0x14];
    unsigned int formID;  // 14
};

// src: PC_PDB_2019 (class NavMeshInfoMap, 264 bytes)
class NavMeshInfoMap
{
public:
    const NavmeshInfoArray* FindNavMeshInfoForCellKey(TESWorldSpace* apWorldSpace, int aiCellKey);

    char unk00[0xc8];
    CellKeyNavmeshMap CKNavMeshInfoMap;  // c8
    BSReadWriteLock MapLock;             // f8
};

// src: PC_PDB_2019 0x140750b00
const NavmeshInfoArray* NavMeshInfoMap::FindNavMeshInfoForCellKey(TESWorldSpace* apWorldSpace, int aiCellKey)
{
    BSAutoReadLock locker(&MapLock);
    NavmeshInfoArray* pResult = 0;
    if (apWorldSpace) {
        unsigned __int64 ulKey = ((unsigned __int64)apWorldSpace->formID << 32) | (unsigned int)aiCellKey;
        CKNavMeshInfoMap.GetAt(ulKey, pResult);
    }
    return pResult;
}
}   // namespace f4m_140750b00

// @f4 0x140750bc0
// NavMeshInfoMap::FindNavMeshInfoForInteriorCell   navmeshinfomap.cpp:1098
namespace f4m_140750bd0 {
class BSNavmeshInfo;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray;

class TESObjectCELL {
public:
    uint64_t vtable;
    uint64_t formFlags;
    uint32_t formTypePad;
    uint32_t formID;
};

class BSReadWriteLock {
public:
    uint32_t uiWriterThread;
    volatile uint32_t uiLock;

    void LockForRead();
    void UnlockRead();
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

struct NavMeshInteriorCellEntry {
    uint64_t key;
    BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>* value;
    NavMeshInteriorCellEntry* next;
};

struct NavMeshInteriorCellMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint64_t unk10;
    NavMeshInteriorCellEntry* pSentinel;
    uint64_t unk20;
    NavMeshInteriorCellEntry* pEntries;

    NavMeshInteriorCellEntry* FindBucket(uint64_t key, unsigned int hash) const {
        if (!pEntries) {
            return 0;
        }
        NavMeshInteriorCellEntry* entry = &pEntries[(uiSize - 1) & hash];
        if (!entry || !entry->next) {
            return 0;
        }
        NavMeshInteriorCellEntry* found = 0;
        do {
            if (entry->key == key) {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != pSentinel);
        return found;
    }
};

class NavMeshInfoMap {
public:
    uint64_t unk00[25];
    NavMeshInteriorCellMap CKNavMeshInfoMap;
    BSReadWriteLock MapLock;

    // src: PC_PDB_2019 0x140750bd0
    BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> const* FindNavMeshInfoForInteriorCell(TESObjectCELL* apCell);
};

struct BSAutoReadLock {
    BSReadWriteLock* pLock;

    void Enter(BSReadWriteLock& arLock) {
        pLock = &arLock;
        pLock->LockForRead();
    }

    void Leave() {
        if (pLock) {
            pLock->UnlockRead();
        }
    }
};

// src: PC_PDB_2019 0x140750bd0
BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> const* NavMeshInfoMap::FindNavMeshInfoForInteriorCell(TESObjectCELL* apCell)
{
    BSAutoReadLock autoLock;
    autoLock.Enter(MapLock);

    BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> const* result = 0;
    if (apCell) {
        uint64_t key = apCell->formID;
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        NavMeshInteriorCellEntry* found = CKNavMeshInfoMap.FindBucket(key, hash);
        if (found) {
            result = found->value;
        }
    }

    autoLock.Leave();
    return result;
}
}   // namespace f4m_140750bd0

// @f4 0x1407511b0
// <lambda_dbe785816c4abd6aa02ac62bd974c78e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407511c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_dbe78581_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407511c0

// @f4 0x140751230
// <lambda_03ce4f7bef8202b4ff2005579bab6d61>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140751240 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_03ce4f7b_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140751240

// @f4 0x1407512e0
// <lambda_a0bb50615db2ef358705d93e883e2889>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407512f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a0bb5061_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407512f0

// @f4 0x140751330
// <lambda_a0bb50615db2ef358705d93e883e2889>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140751340 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a0bb5061(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140751340

// @f4 0x1407513b0
// <lambda_dcb0157e52fb6d3ee40c4e0e790fa721>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407513c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_dcb0157e_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407513c0

// @f4 0x1407513d0
// <lambda_dcb0157e52fb6d3ee40c4e0e790fa721>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407513e0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_dcb0157e(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407513e0

// @f4 0x140751460
// BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator>::Add<NavMeshInfo *>   bstarray.inl:629
namespace f4m_140751470 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140751470

// @f4 0x1407514c0
// AddUnique<BSNavmeshInfo *,BSTArrayHeapAllocator>   bstarrayalg.h:351
namespace f4m_1407514d0 {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t AddUnique_f(ElementArray* array, Element* const& element)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(array->allocator.data)[i] == element) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        uint32_t slot = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(array->allocator.data)[slot];
            if (entry) {
                *entry = element;
            }
        }
        result = slot;
    }
    return result;
}
}   // namespace f4m_1407514d0

// @f4 0x140751570
// ClearArray<BSNavmeshInfo,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_140751580 {
struct Element;

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element** begin() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data); }
    Element** end() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data) + base.size; }
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSNavmeshInfo_dtor(Element* element);
void MemoryManager_UpdateInitState(char* heap, int* state);
void MemoryManager_Deallocate(char* heap, void* memory, bool aligned);

// Destroys and frees every element, then optionally releases the array's storage.
void ClearArray_f(ElementList* list, bool freeStorage)
{
    for (Element* element : *list) {
        if (element) {
            BSNavmeshInfo_dtor(element);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, element, false);
        }
    }
    if (list->allocator.data) {
        if (freeStorage)
            list->allocator.Deallocate();
        list->base.size = 0;
    }
}
}   // namespace f4m_140751580

// @f4 0x140751640
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NavMeshInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:606
namespace f4m_140751650 {
struct ScatterTableEntry140751650
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140751650* next;
};

struct ScatterTable140751650
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140751650* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_140751650(ScatterTable140751650* table, ScatterTableEntry140751650* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140751650* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140751650* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry140751650* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140751650

// @f4 0x140751710
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTSca   bstscattertable.h:606
namespace f4m_140751720 {
struct ScatterTableEntry140751720
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry140751720* next;
};

struct ScatterTable140751720
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140751720* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_140751720(ScatterTable140751720* table, ScatterTableEntry140751720* entries, uint32_t hash, const uint64_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140751720* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140751720* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry140751720* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140751720

// @f4 0x140751910
// Find<BSNavmeshInfo *,ArrayEqualFunctor<BSNavmeshInfo *,BSNavmeshInfo *>,BSScrapArrayAllocator,BSNavmeshInfo *>   bstarrayalg.h:197
namespace f4m_140751920 {
int32_t Find_f(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_140751920

// @f4 0x140751960
// Find<BSNavmeshInfo *,ArrayEqualFunctor<BSNavmeshInfo *,BSNavmeshInfo *>,BSTArrayHeapAllocator,BSNavmeshInfo *>   bstarrayalg.h:197
namespace f4m_140751970 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_2(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140751970

// @f4 0x1407519b0
// Find<BSNavmeshInfo *,BSScrapArrayAllocator,BSNavmeshInfo *>   bstarrayalg.h:220
namespace f4m_1407519c0 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_3(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_1407519c0

// @f4 0x140751a00
// Find<BSNavmeshInfo *,BSTArrayHeapAllocator,BSNavmeshInfo *>   bstarrayalg.h:220
namespace f4m_140751a10 {
struct Resource;
struct ResourceArray
{
    Resource** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    int32_t Find_4(Resource* const& resource) const;
};

int32_t ResourceArray::Find_4(Resource* const& resource) const
{
    int32_t found = -1;
    for (uint32_t index = 0; index < count && found == -1; ++index)
    {
        if (entries[index] == resource)
            found = index;
    }
    return found;
}
}   // namespace f4m_140751a10

// @f4 0x140751a50
// BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BSNavmeshInfo> >   bstarray.h:676
namespace f4m_140751a60 {
// BSTArray_ForEach: destroys every item an array points to with BSNavmeshInfo_dtor and returns its memory to the heap;
// empty slots are passed over. Returns 1. The array and its items are private stand-ins; MemoryManager::Deallocate is
// bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class Item;

void BSNavmeshInfo_dtor(Item* item);

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_ForEach(ItemArray* items)
{
    for (Item* item : *items)
    {
        if (item)
        {
            BSNavmeshInfo_dtor(item);
            GetMemoryManager().Deallocate(item, false);
        }
    }
    return 1;
}
}   // namespace f4m_140751a60

// @f4 0x140751ae0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTSca   bstscattertable.h:342
namespace f4m_140751af0 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_140751af0

// @f4 0x140751b50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NavMeshInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:342
namespace f4m_140751b60 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_2(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140751b60

// @f4 0x140751bc0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NavMeshInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:962
namespace f4m_140751bd0 {
// Releases one tracked element and, when requested, frees the element array.
extern "C" void MemoryManager_UpdateInitState(void* a1, void* a2);
extern "C" void MemoryManager_Deallocate(void* a1, void* a2, uint32_t a3);

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];

struct TrackedElement {
    uint32_t field00;
    uint32_t field04;
    void* field08;
    void* field10;
};

struct ElementContainer {
    uint32_t field00;
    uint32_t count;
    uint32_t field08;
    uint32_t field0c;
    uint64_t field10;
    uint64_t field18;
    TrackedElement* elements;
};

void BSTScatterTableBase_KillTable(ElementContainer* self, void (*release)(TrackedElement*, void*), bool clearAll)
{
    TrackedElement* elements = self->elements;
    if (elements) {
        uint32_t remaining = self->count;
        if (remaining) {
            TrackedElement* element = elements;
            do {
                --remaining;
                if (!element->field10) {
                    ++element;
                    continue;
                }
                release(element, &element->field08);
                element->field10 = 0;
                ++element;
            } while (remaining);
        }
        if (clearAll) {
            TrackedElement* block = self->elements;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            self->count = 0;
            self->elements = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t count = self->count;
    self->field08 = count;
    self->field0c = count;
}
}   // namespace f4m_140751bd0

// @f4 0x140751c80
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatt   bstscattertable.h:962
namespace f4m_140751c90 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_2(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140751c90

// @f4 0x140751d40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NavMeshInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:438
namespace f4m_140751d50 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140751d50

// @f4 0x140751eb0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTSca   bstscattertable.h:438
namespace f4m_140751ec0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_2(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_2(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_2(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140751ec0

// @f4 0x140752020
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NavMeshInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1058
namespace f4m_140752030 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_140752030

// @f4 0x1407520b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatt   bstscattertable.h:1058
namespace f4m_1407520c0 {
struct ScatterTableEntry;

struct FUN_1407520c0_Table {
    uint8_t base[0x20];
    ScatterTableEntry* entries;
};

struct FUN_1407520c0_Hash {
    uint32_t value;
};

void BSCRC32_GenerateCRC_2(FUN_1407520c0_Hash* result, uint64_t key, int seed);
bool BSTScatterTableKernel_SetAt_2(FUN_1407520c0_Table* table, ScatterTableEntry* entries, uint32_t hash, const uint64_t* key, const uint64_t* value, const uint64_t* extra);
void BSTScatterTableBase_Rehash_2(FUN_1407520c0_Table* table);

// Hashes the key and inserts it into the scatter table, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(FUN_1407520c0_Table* table, const uint64_t* key, const uint64_t* value, const uint64_t* extra)
{
    FUN_1407520c0_Hash result;
    BSCRC32_GenerateCRC_2(&result, *key, 0);
    uint32_t hash = result.value;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, hash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_1407520c0

// @f4 0x140752150
// BSScrapArray<BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *>::BSScrapArray<BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *>   bsscraparray.inl:48
namespace f4m_140752160 {
void BSTArray_ctor(void*);

void* BSScrapArray_ctor(void* apArg1)
{
    BSTArray_ctor(apArg1);
    return apArg1;
}
}   // namespace f4m_140752160

// @f4 0x140752170
// BSScrapArray<BSNavmeshInfo *>::BSScrapArray<BSNavmeshInfo *>   bsscraparray.inl:48
namespace f4m_140752180 {
void BSTArray_ctor_2(void* apThis);

void* BSScrapArray_ctor_2(void* apThis)
{
	BSTArray_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_140752180

// @f4 0x140752190
// BSScrapArray<NavMeshInfo *>::BSScrapArray<NavMeshInfo *>   bsscraparray.inl:48
namespace f4m_1407521a0 {
void BSTArray_ctor_3(void* apThis);

void* BSScrapArray_ctor_3(void* apThis)
{
	BSTArray_ctor_3(apThis);
	return apThis;
}
}   // namespace f4m_1407521a0

// @f4 0x1407521b0
// BSScrapArray<NavMeshInfo *>::BSScrapArray<NavMeshInfo *>   bsscraparray.inl:23
namespace f4m_1407521c0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1407521c0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1407521c0* BSScrapArray_ctor_4();
};

extern void BSTArrayBase_ctor(void*);

Cls1407521c0* Cls1407521c0::BSScrapArray_ctor_4()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1407521c0

// @f4 0x1407521e0
// BSScrapArray<unsigned __int64>::BSScrapArray<unsigned __int64>   bsscraparray.inl:48
namespace f4m_1407521f0 {
void BSTArray_ctor_4(void* apThis);

void* BSScrapArray_ctor_5(void* apThis)
{
	BSTArray_ctor_4(apThis);
	return apThis;
}
}   // namespace f4m_1407521f0

// @f4 0x140752200
// BSTArray<BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSScrapArrayAllocator>::BSTArray<BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_140752210 {
// The scrap-heap block of a BSScrapArray.  src: RTTI (BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(NULL), data(NULL), capacity(0) {}

    void* heap;
    void* data;
    uint32_t capacity;
};

// BSTArrayBase constructor (not declared in BSTArray.h yet).
void BSTArrayBase_ctor(BSTArrayBase* array);
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
class ScrapPointerArray {
public:
    ScrapPointerArray(uint32_t capacity, uint32_t count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

// Reserve room for at least `capacity` pointers and start with `count` of them.
ScrapPointerArray::ScrapPointerArray(uint32_t capacity, uint32_t count)
{
    BSTArrayBase_ctor(&base);
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    if (BSTArrayBase_InitialReserve(&base, functor, capacity > count ? capacity : count, sizeof(void*)) && count != 0)
    {
        base.size = count;
    }
}
}   // namespace f4m_140752210

// @f4 0x140752290
// BSTArray<BSNavmeshInfo *,BSScrapArrayAllocator>::BSTArray<BSNavmeshInfo *,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_1407522a0 {
struct ArrayCount
{
    uint32_t size;
};

struct BSScrapArrayAllocator
{
    void* heap;
    void* entries;
    uint32_t capacity;

    BSScrapArrayAllocator() : heap(0), entries(0), capacity(0) {}
};

struct ArrayAllocatorFunctor
{
    const void* dispatch;
    BSScrapArrayAllocator* allocator;
};

void BSTArrayBase_ctor(ArrayCount* count);
bool BSTArrayBase_InitialReserve(ArrayCount* count, ArrayAllocatorFunctor* allocator, uint32_t capacity, uint32_t elementSize);

struct ScrapPointerArray : BSScrapArrayAllocator
{
    ArrayCount count;

    ScrapPointerArray* BSTArray_ctor_2(uint32_t capacity, uint32_t size);
};

extern const char DAT_142c49db8[];

ScrapPointerArray* ScrapPointerArray::BSTArray_ctor_2(uint32_t capacity, uint32_t size)
{
    this->BSScrapArrayAllocator::BSScrapArrayAllocator();
    BSTArrayBase_ctor(&count);
    ArrayAllocatorFunctor allocator;
    allocator.dispatch = DAT_142c49db8;
    count.size = 0;
    allocator.allocator = this;
    if (BSTArrayBase_InitialReserve(&count, &allocator, capacity > size ? capacity : size, sizeof(void*)) && size)
    {
        count.size = size;
    }
    return this;
}
}   // namespace f4m_1407522a0

// @f4 0x140752320
// BSTArray<NavMeshInfo *,BSScrapArrayAllocator>::BSTArray<NavMeshInfo *,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_140752330 {
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSTArray of 8-byte items on the scrap heap.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    ScrapPointerArray* Construct(uint32_t capacity, uint32_t count);
};

ScrapPointerArray* ScrapPointerArray::Construct(uint32_t capacity, uint32_t count)
{
    allocator.heap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    if (BSTArrayBase_InitialReserve(&base, functor, capacity > count ? capacity : count, 8) && count != 0) {
        base.size = count;
    }
    return this;
}
}   // namespace f4m_140752330

// @f4 0x1407523b0
// BSTArray<NavMeshInfo *,BSScrapArrayAllocator>::BSTArray<NavMeshInfo *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1407523c0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1407523c0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1407523c0* BSTArray_ctor_5();
};

extern void BSTArrayBase_ctor(void*);

Cls1407523c0* Cls1407523c0::BSTArray_ctor_5()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1407523c0

// @f4 0x1407523e0
// BSTArray<unsigned __int64,BSScrapArrayAllocator>::BSTArray<unsigned __int64,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_1407523f0 {
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSTArray of 8-byte items on the scrap heap.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    ScrapPointerArray* BSTArray_ctor_4(uint32_t capacity, uint32_t count);
};

ScrapPointerArray* ScrapPointerArray::BSTArray_ctor_4(uint32_t capacity, uint32_t count)
{
    allocator.heap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    if (BSTArrayBase_InitialReserve(&base, functor, capacity > count ? capacity : count, 8) && count != 0) {
        base.size = count;
    }
    return this;
}
}   // namespace f4m_1407523f0

// @f4 0x140752740
// BSScrapArray<BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *>::~BSScrapArray<BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *>
namespace f4m_140752750 {
struct BSTArrayBSNavmeshInfoBSTArrayHeapAllocator;  // BSTArray<BSNavmeshInfo*,BSTArrayHeapAllocator>*
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTArray<BSNavmeshInfo*,BSTArrayHeapAllocator>*, BSScrapArrayAllocator>
struct BSTArrayBSNavmeshInfoBSTArrayHeapAllocatorArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTArrayBSNavmeshInfoBSTArrayHeapAllocatorArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140752750

// @f4 0x140752770
// BSScrapArray<BSNavmeshInfo *>::~BSScrapArray<BSNavmeshInfo *>
namespace f4m_140752780 {
struct BSNavmeshInfo;  // BSNavmeshInfo
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>
struct BSNavmeshInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_2();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSNavmeshInfoPtrArrayScrap::BSScrapArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140752780

// @f4 0x1407527a0
// BSScrapArray<NavMeshInfo *>::~BSScrapArray<NavMeshInfo *>
namespace f4m_1407527b0 {
struct NavMeshInfo;  // NavMeshInfo
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<NavMeshInfo*, BSScrapArrayAllocator>
struct NavMeshInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_3();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void NavMeshInfoPtrArrayScrap::BSScrapArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1407527b0

// @f4 0x1407527d0
// BSScrapArray<unsigned __int64>::~BSScrapArray<unsigned __int64>
namespace f4m_1407527e0 {
struct UInt64;  // unsigned___int64
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<unsigned___int64, BSScrapArrayAllocator>
struct UInt64ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_4();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void UInt64ArrayScrap::BSScrapArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1407527e0

// @f4 0x140752800
// BSTArray<BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSScrapArrayAllocator>::~BSTArray<BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140752810 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140752810

// @f4 0x140752830
// BSTArray<BSNavmeshInfo *,BSScrapArrayAllocator>::~BSTArray<BSNavmeshInfo *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140752840 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140752840

// @f4 0x140752860
// BSTArray<NavMeshInfo *,BSScrapArrayAllocator>::~BSTArray<NavMeshInfo *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140752870 {
void BSScrapArrayAllocator_Deallocate(void* array);
void BSTArrayBase_dtor(void* base);

// src: REASONED; Releases the small array storage and base.
void BSTArray_dtor_3(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        BSScrapArrayAllocator_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x18);
}
}   // namespace f4m_140752870

// @f4 0x140752890
// BSTArray<unsigned __int64,BSScrapArrayAllocator>::~BSTArray<unsigned __int64,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1407528a0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_4();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_4()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1407528a0

// @f4 0x140752960
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NavMeshInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1024
namespace f4m_140752970 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140752970

// @f4 0x140752a20
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatt   bstscattertable.h:1024
namespace f4m_140752a30 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_2(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140752a30

// @f4 0x140752d50
// BSContainer::ArrayElementDeleter<BSNavmeshInfo>::operator()   bstarrayalg.h:114
namespace f4m_140752d60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSNavmeshInfo_dtor(void*, void*);

int BSContainer_ArrayElementDeleter_op_call(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        BSNavmeshInfo_dtor(apArg2, apArg2);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
    }
    return 1;
}
}   // namespace f4m_140752d60

// @f4 0x140752de0
// BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_140752df0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_destructor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140752df0

// @f4 0x140752e60
// BSTScatterTableEntry<unsigned int,NavMeshInfo *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140752e70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140752e70

// @f4 0x140752eb0
// BSTScatterTableEntry<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140752ec0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor_2(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140752ec0

// @f4 0x140752f00
// BSNavmeshInfo::`scalar deleting destructor'
namespace f4m_140752f10 {
struct MemoryManager;
struct ManagedObject;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSNavmeshInfo_dtor(ManagedObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

ManagedObject* BSNavmeshInfo_scalar_deleting_destructor(ManagedObject* object, uint32_t deleteFlags)
{
    BSNavmeshInfo_dtor(object);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140752f10

// @f4 0x140752f60
// `anonymous namespace'::ClearPrecomputedPathFlag::`scalar deleting destructor'
namespace f4m_140752f70 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cfeb28;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ClearPrecomputedPathFlag_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cfeb28;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140752f70

// @f4 0x140752fb0
// BSNavmeshInfoMap::IVisitor::`scalar deleting destructor'
namespace f4m_140752fc0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cfeb28;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSNavmeshInfoMap_IVisitor_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cfeb28;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140752fc0

// @f4 0x140753000
// NavMeshInfo::`scalar deleting destructor'
namespace f4m_140753010 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void NavMeshInfo_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NavMeshInfo_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NavMeshInfo_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140753010

// @f4 0x140753060
// NavMeshInfoMap::`scalar deleting destructor'
namespace f4m_140753070 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void NavMeshInfoMap_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NavMeshInfoMap_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NavMeshInfoMap_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140753070

// @f4 0x1407530c0
// BSTArray<BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1407530d0 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add_2(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_1407530d0

// @f4 0x140753120
// BSTArray<BSNavmeshInfo *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140753130 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add_3(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_140753130

// @f4 0x140753180
// BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140753190 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_4(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140753190

// @f4 0x1407531e0
// BSTArray<NavMeshInfo *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1407531f0 {
class ScrapHeap;    // src: PDB 1.10.155
class NavMeshInfo;  // src: PDB 1.10.155

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct BSScrapArrayAllocator
{
    ScrapHeap* pScrapHeap;
    NavMeshInfo** pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142c49db8[];

// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, ScrapAllocatorFunctor* functor, uint32_t allocSize, uint32_t itemSize);

// BSTArray<NavMeshInfo *, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct NavMeshInfoScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<NavMeshInfo *, BSScrapArrayAllocator>::Add  // src: PDB 1.10.155
uint32_t BSTArray_Add_5(NavMeshInfoScrapArray* array, NavMeshInfo* const* value)
{
    ScrapAllocatorFunctor functor;
    functor.vftable = DAT_142c49db8;
    functor.pAllocator = &array->allocator;
    uint32_t index = BSTArrayBase_AddUninitialized(&array->base, &functor, array->allocator.uiAllocSize, 8u);
    if (index != 0xFFFFFFFFu)
    {
        NavMeshInfo** dest = &array->allocator.pBuffer[index];
        if (dest != nullptr)
        {
            *dest = *value;
        }
    }
    return index;
}
}   // namespace f4m_1407531f0

// @f4 0x140753240
// BSTArray<unsigned __int64,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140753250 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add_6(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_140753250

// @f4 0x1407532a0
// BSTArray<BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407532b0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_1407532b0

// @f4 0x1407532e0
// BSTArray<BSNavmeshInfo *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407532f0 {
struct BSNavmeshInfo;  // BSNavmeshInfo
class ScrapHeap;

// BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>
struct BSNavmeshInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshInfoPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSNavmeshInfo*));
}
}   // namespace f4m_1407532f0

// @f4 0x140753320
// BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140753330 {
struct BSNavmeshInfo;  // BSNavmeshInfo

// BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>
struct BSNavmeshInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshInfoPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSNavmeshInfo*));
}
}   // namespace f4m_140753330

// @f4 0x140753360
// BSTArray<NavMeshInfo *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140753370 {
struct NavMeshInfo;  // NavMeshInfo
class ScrapHeap;

// BSTArray<NavMeshInfo*, BSScrapArrayAllocator>
struct NavMeshInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NavMeshInfoPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NavMeshInfo*));
}
}   // namespace f4m_140753370

// @f4 0x1407533a0
// BSTArray<unsigned __int64,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407533b0 {
struct UInt64;  // unsigned___int64
class ScrapHeap;

// BSTArray<unsigned___int64, BSScrapArrayAllocator>
struct UInt64ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t UInt64ArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(unsigned___int64) */);
}
}   // namespace f4m_1407533b0

// @f4 0x1407533e0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,NavMeshInfo *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1407533f0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1407533f0

// @f4 0x140753430
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140753440 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140753440

// @f4 0x140753580
// BSTArray<BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140753590 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140753590

// @f4 0x1407535b0
// BSTArray<BSNavmeshInfo *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1407535c0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1407535c0

// @f4 0x1407535e0
// BSTArray<NavMeshInfo *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1407535f0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_3(bool enable);
};

void NiCamera::BSTArray_Clear_3(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1407535f0

// @f4 0x140753610
// BSTArray<unsigned __int64,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140753620 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_4(bool enable);
};

void NiCamera::BSTArray_Clear_4(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140753620

// @f4 0x140753730
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,NavMeshInfo *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140753740 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140753740

// @f4 0x140753770
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140753780 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140753780

// @f4 0x140753950
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NavMeshInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:301
namespace f4m_140753960 {
// One entry of the hash map: key, value, chain link.
struct Entry140753960 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry140753960* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable140753960 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry140753960* sentinel;   // 10 (end of chain)

    Entry140753960* BSTScatterTableKernel_GetAt_3(Entry140753960* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry140753960* ScatterTable140753960::BSTScatterTableKernel_GetAt_3(Entry140753960* entries, uint32_t hash, const uint32_t& key)
{
    Entry140753960* result = NULL;
    if (entries != NULL)
    {
        Entry140753960* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140753960

// @f4 0x1407539b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTSca   bstscattertable.h:301
namespace f4m_1407539c0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_4(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1407539c0

// @f4 0x140753a30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NavMeshInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1133
namespace f4m_140753a40 {
void BSCRC32_GenerateCRC(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140753a40
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140753a40* next;
};

struct HashMap_140753a40
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140753a40* sentinel;
    uint64_t unk18;
    HashMapEntry_140753a40* entries;
};

bool BSTScatterTableBase_GetAtImpl(const HashMap_140753a40* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, a_key, 0);

    const HashMapEntry_140753a40* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140753a40* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_140753a40

// @f4 0x140753ae0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatt   bstscattertable.h:1133
namespace f4m_140753af0 {
void BSCRC32_GenerateCRC_2(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_2(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_140753af0

// @f4 0x140753b90
// `anonymous namespace'::GetKeyForNavMeshInfo   navmeshinfomap.cpp:73
namespace f4m_140753ba0 {
uint64_t PathingCell_GetInteriorCell(uint64_t);

uint32_t GetKeyForNavMeshInfo_f(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    const uint64_t callResult1 = PathingCell_GetInteriorCell(value1);
    if (callResult1 != 0) {
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x14);
        return value3;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + 0x14);
    return value4;
}
}   // namespace f4m_140753ba0

// @f4 0x140753bc0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NavMeshInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:236
namespace f4m_140753bd0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140753bd0

// @f4 0x140753c20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTSca   bstscattertable.h:236
namespace f4m_140753c30 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_2(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140753c30

// @f4 0x140753d90
// BSTArray<BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140753da0 {
struct DispatchView140753da0 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView140753da0* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve(void* self, uint32_t index)
{
    DispatchView140753da0 view = { DAT_142c49db8, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}
}   // namespace f4m_140753da0

// @f4 0x140753dd0
// BSTArray<BSNavmeshInfo *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140753de0 {
struct DispatchView140753de0 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView140753de0* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve_2(void* self, uint32_t index)
{
    DispatchView140753de0 view = { DAT_142c49db8, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}
}   // namespace f4m_140753de0

// @f4 0x140753e10
// BSTArray<NavMeshInfo *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140753e20 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140753e20 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_3(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140753e20::BSTArray_InitialReserve_3(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140753e20

// @f4 0x140753e50
// BSTArray<unsigned __int64,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140753e60 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140753e60 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_4(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140753e60::BSTArray_InitialReserve_4(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140753e60

// @f4 0x140753e90
// BSTArray<BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_140753ea0 {
class ScrapHeap;

// src: PDB 1.10.155
struct BSTArrayAllocatorFunctor_BSScrapArrayAllocator
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142c49db8[];

// BSTArrayBase::InitialReserve  // src: PDB 1.10.155
bool BSTArrayBase_InitialReserve(BSTArrayBase* apBase, BSTArrayAllocatorFunctor_BSScrapArrayAllocator* arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize);

// BSTArray<BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct BSTArray_NavmeshInfoArray_BSScrapArrayAllocator
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSScrapArrayAllocator>::InitialSetup  // src: PDB 1.10.155
bool BSTArray_InitialSetup(BSTArray_NavmeshInfoArray_BSScrapArrayAllocator* this_, unsigned int aiReserveSize, unsigned int aiInitialSize)
{
    BSTArrayBase* base = &this_->base;
    unsigned int initialSize = aiInitialSize;
    if (aiReserveSize > aiInitialSize)
        aiInitialSize = aiReserveSize;

    BSTArrayAllocatorFunctor_BSScrapArrayAllocator arFunctor;
    arFunctor.pAllocator = &this_->allocator;
    base->size = 0;
    arFunctor.__vftable = (const void*)DAT_142c49db8;

    bool result = BSTArrayBase_InitialReserve(base, &arFunctor, aiInitialSize, 8);
    if (result && initialSize != 0)
        base->size = initialSize;
    return result;
}
}   // namespace f4m_140753ea0

// @f4 0x140753ef0
// BSTArray<BSNavmeshInfo *,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_140753f00 {
struct ScrapHeap;

bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// BSScrapArray<T*>.
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
    void BSTArray_InitialSetup_2(uint32_t capacity, uint32_t count);
};

// Empties the array and allocates room for at least count pointers; then takes count as the size.
void ScrapPointerArray::BSTArray_InitialSetup_2(uint32_t capacity, uint32_t count)
{
    size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    if (BSTArrayBase_InitialReserve(this, allocator, capacity > count ? capacity : count, sizeof(void*)) && count)
        size = count;
}
}   // namespace f4m_140753f00

// @f4 0x140753f50
// BSTArray<NavMeshInfo *,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_140753f60 {
extern const void* const DAT_142c49db8[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayFor8ByteEntries_140753f60(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {DAT_142c49db8, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0x8) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_140753f60

// @f4 0x140753fb0
// BSTArray<unsigned __int64,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_140753fc0 {
extern const void* const DAT_142c49db8[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayFor8ByteEntries_140753fc0(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {DAT_142c49db8, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0x8) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_140753fc0

// @f4 0x140754050
// BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140754060 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_140754060

// @f4 0x140754080
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NavMeshInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:148
namespace f4m_140754090 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140754090

// @f4 0x140754090
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTSca   bstscattertable.h:148
namespace f4m_1407540a0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_1407540a0

// @f4 0x1407540a0
// BSNavmeshInfo::QCell   bsnavmeshinfo.h:284
namespace f4m_1407540b0 {
// An object whose word at 0x50 is handed out by address.
struct Word50Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
    uint64_t unk30; // 030
    uint64_t unk38; // 038
    uint64_t unk40; // 040
    uint64_t unk48; // 048
    uint64_t unk50; // 050
};

uint64_t* BSNavmeshInfo_QCell(Word50Holder* object)
{
    return &object->unk50;
}
}   // namespace f4m_1407540b0

// @f4 0x1407540b0
// NavMeshInfo::QCell   navmeshinfo.h:112
namespace f4m_1407540c0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* unk50;
};

void* NavMeshInfo_QCell(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_1407540c0

// @f4 0x1407540c0
// PathingCellInfo::QCellKey   pathingcellinfo.h:56
namespace f4m_1407540d0 {
// An object with a 32-bit field at 0x04; the words above it are not read here.
struct Word04Holder
{
    uint32_t unk00;
    uint32_t word04;   // 0x04
};

// Reads the object's 32-bit field at 0x04.
uint32_t PathingCellInfo_QCellKey(Word04Holder* target)
{
    return target->word04;
}
}   // namespace f4m_1407540d0

// @f4 0x1407540d0
// BSNavmeshInfo::QConnectedDoor   bsnavmeshinfo.h:144
namespace f4m_1407540e0 {
struct FUN_1407540e0_Entry
{
    uint64_t data;
};

// Reasoned: the entry at a 16-bit index (entries at 0x10).
struct FUN_1407540e0_Table
{
    FUN_1407540e0_Entry* BSNavmeshInfo_QConnectedDoor(uint16_t index);

    uint8_t              unk00[0x10];
    FUN_1407540e0_Entry* entries; // 0x10
};

FUN_1407540e0_Entry* FUN_1407540e0_Table::BSNavmeshInfo_QConnectedDoor(uint16_t index)
{
    return &entries[index];
}
}   // namespace f4m_1407540e0

// @f4 0x1407540e0
// BSNavmeshInfo::QHasPrecomputedPaths   bsnavmeshinfo.h:178
namespace f4m_1407540f0 {
struct Object_1407540f0
{
    uint32_t BSNavmeshInfo_QHasPrecomputedPaths() const;

    uint8_t unk00[0x5A];
    uint8_t unkBits : 6; // 0x5A
    uint8_t flag : 1;    // bit 6
};

// Returns flag bit 6.
uint32_t Object_1407540f0::BSNavmeshInfo_QHasPrecomputedPaths() const
{
    return flag;
}
}   // namespace f4m_1407540f0

// @f4 0x1407540f0
// BSTScatterTableDefaultKVStorage<unsigned int,NavMeshInfo *>::QKey   bstscattertable.h:1615
namespace f4m_140754100 {
// Returns the object it was given.
void* BSTScatterTableDefaultKVStorage_QKey(void* self)
{
    return self;
}
}   // namespace f4m_140754100

// @f4 0x140754100
// BSTScatterTableDefaultKVStorage<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *>::QKey   bstscattertable.h:1615
namespace f4m_140754110 {
// Returns the object it was given.
void* BSTScatterTableDefaultKVStorage_QKey_2(void* self)
{
    return self;
}
}   // namespace f4m_140754110

// @f4 0x140754110
// BSTScatterTableEntry<unsigned int,NavMeshInfo *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140754120 {
// Returns the object it was given.
void* BSTScatterTableEntry_QKey(void* self)
{
    return self;
}
}   // namespace f4m_140754120

// @f4 0x140754120
// BSTScatterTableEntry<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140754130 {
// Returns the object it was given.
void* BSTScatterTableEntry_QKey_2(void* self)
{
    return self;
}
}   // namespace f4m_140754130

// @f4 0x140754130
// BSTHashMapBase<BSTHashMapTraits<unsigned int,NavMeshInfo *,BSTDefaultScatterTable<unsigned int,NavMeshInfo *> > >::QSize   bsthashmap.h:309
namespace f4m_140754140 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_140754140

// @f4 0x140754140
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSTDefaultScatterTable<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *> > >::QSize   bsthashmap.h:309
namespace f4m_140754150 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_2(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_140754150

// @f4 0x140754150
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NavMeshInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1243
namespace f4m_140754160 {
// Stand-in for the pair of counters whose difference is reported.
struct CounterPair_140754160
{
    uint32_t unk00;                 // 0x00
    int32_t unk04;                  // 0x04
    int32_t unk08;                  // 0x08
};

// Returns the difference between the two counters.
int32_t BSTScatterTableBase_QSizeImpl(const CounterPair_140754160* self)
{
    return self->unk04 - self->unk08;
}
}   // namespace f4m_140754160

// @f4 0x140754160
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatt   bstscattertable.h:1243
namespace f4m_140754170 {
// Stand-in for the pair of counters whose difference is reported.
struct CounterPair_140754170
{
    uint32_t unk00;                 // 0x00
    int32_t unk04;                  // 0x04
    int32_t unk08;                  // 0x08
};

// Returns the difference between the two counters.
int32_t BSTScatterTableBase_QSizeImpl_2(const CounterPair_140754170* self)
{
    return self->unk04 - self->unk08;
}
}   // namespace f4m_140754170

// @f4 0x140754170
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NavMeshInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:163
namespace f4m_140754180 {
// src: reasoned name

extern unsigned char DAT_143744060[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_143744060;
}
}   // namespace f4m_140754180

// @f4 0x140754180
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTSca   bstscattertable.h:163
namespace f4m_140754190 {
// src: reasoned name

extern unsigned char DAT_143744064[];

void* BSTScatterTableKernel_QTerminatorAddr_2()
{
    return DAT_143744064;
}
}   // namespace f4m_140754190

// @f4 0x140754190
// BSTScatterTableDefaultKVStorage<unsigned int,NavMeshInfo *>::QValue   bstscattertable.h:1616
namespace f4m_1407541a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1407541a0

// @f4 0x1407541a0
// BSTScatterTableDefaultKVStorage<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *>::QValue   bstscattertable.h:1616
namespace f4m_1407541b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1407541b0

// @f4 0x1407541b0
// BSTScatterTableEntry<unsigned int,NavMeshInfo *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1407541c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1407541c0

// @f4 0x1407541c0
// BSTScatterTableEntry<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1407541d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1407541d0

// @f4 0x1407541d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NavMeshInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:916
namespace f4m_1407541e0 {
struct MemoryManager;
extern "C" void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager DAT_1438cc980;
extern "C" uint32_t      DAT_1438cce00;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, 8-byte value> (24-byte entry)  // src: modding community
struct ScatterTableEntry {
    uint32_t           key;
    uint64_t           value;
    ScatterTableEntry* next;
};

struct BSTScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_3(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash();
};

void BSTScatterTable::BSTScatterTableBase_Rehash() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(MemoryManager_Allocate(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_3(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1407541e0

// @f4 0x1407542e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatt   bstscattertable.h:916
namespace f4m_1407542f0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_4(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_2();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_2() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_4(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1407542f0

// @f4 0x1407543f0
// BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140754400 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140754400

// @f4 0x140754450
// BSTHashMapBase<BSTHashMapTraits<unsigned int,NavMeshInfo *,BSTDefaultScatterTable<unsigned int,NavMeshInfo *> > >::RemoveAt   bsthashmap.h:410
namespace f4m_140754460 {
void BSTScatterTableBase_RemoveAtImpl(void*, void*);

void* BSTHashMapBase_RemoveAt(void* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_140754460

// @f4 0x140754470
// BSTHashMapBase<BSTHashMapTraits<unsigned int,NavMeshInfo *,BSTDefaultScatterTable<unsigned int,NavMeshInfo *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_140754480 {
// BSTHashMapBase_RemoveAt_2: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_140754480
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_140754480
{
	void*           vtbl;   // 00
	Table_140754480 table;  // 08

	void BSTHashMapBase_RemoveAt_2(const uint32_t& a_key, void* a_value);
};
void Owner_140754480::BSTHashMapBase_RemoveAt_2(const uint32_t& a_key, void* a_value)
{
	Table_140754480* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_140754480

// @f4 0x1407544d0
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSTDefaultScatterTable<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *> > >::Remov   bsthashmap.h:410
namespace f4m_1407544e0 {
void BSTScatterTableBase_RemoveAtImpl_2(void*, void*);

void* BSTHashMapBase_RemoveAt_3(void* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl_2(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_1407544e0

// @f4 0x1407544f0
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSTDefaultScatterTable<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *> > >::Remov   bsthashmap.h:228
namespace f4m_140754500 {
// BSTHashMapBase_RemoveAt_4: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140754500
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_2(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_140754500
{
	void*           vtbl;   // 00
	Table_140754500 table;  // 08

	void BSTHashMapBase_RemoveAt_4(void* const& a_key, void* a_value);
};
void Owner_140754500::BSTHashMapBase_RemoveAt_4(void* const& a_key, void* a_value)
{
	Table_140754500* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_2(t->entries, hash, a_key, value);
}
}   // namespace f4m_140754500

// @f4 0x140754550
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NavMeshInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:681
namespace f4m_140754560 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_140754560

// @f4 0x140754580
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTSca   bstscattertable.h:681
namespace f4m_140754590 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_2(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_2(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_2(a, b, c, d, &value);
}
}   // namespace f4m_140754590

// @f4 0x1407545b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NavMeshInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1442
namespace f4m_1407545c0 {
struct HashEntry {
    uint32_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t field_0c;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

struct HashIterator {
    HashEntry* current;
    HashEntry* end;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, int flags);

static bool IsEmpty(const HashEntry* current, const HashEntry* end)
{
    return current < end && current->next == 0;
}

// Removes the entry at a position of a chained hash table and returns the next occupied position.
HashIterator* BSTScatterTableBase_RemoveAtImpl(HashTable* table, HashIterator* result, HashIterator* position)
{
    HashEntry* entry = position->current;
    if (entry) {
        HashEntry* link = entry->next;
        if (link) {
            if (link == table->sentinel) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                HashEntry* slot = &table->entries[(table->capacity - 1) & hash];
                if (slot != entry) {
                    while (slot->next != entry)
                        slot = slot->next;
                    slot->next = table->sentinel;
                }
                link = entry;
                ++entry;
            } else {
                entry->key = link->key;
                entry->value = link->value;
                entry->next = link->next;
                if (link < entry)
                    ++entry;
            }
            link->next = 0;
            ++table->freeCount;
        }
        while (IsEmpty(entry, position->end))
            ++entry;
    }
    HashEntry* end = position->end;
    result->current = entry;
    result->end = end;
    return result;
}
}   // namespace f4m_1407545c0

// @f4 0x1407546b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NavMeshInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1150
namespace f4m_1407546c0 {
// BSTScatterTableBase_RemoveAtImpl_3: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_1407546c0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_3(const uint32_t& a_key, void* a_value);
};

void Table_1407546c0::BSTScatterTableBase_RemoveAtImpl_3(const uint32_t& a_key, void* a_value)
{
	Table_1407546c0* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_1407546c0

// @f4 0x140754710
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatt   bstscattertable.h:1442
namespace f4m_140754720 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry
{
    uint64_t key;
    void* value;
    Entry* next;
};

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->next == nullptr;
}

struct Iterator
{
    Entry* current;
    Entry* end;

    Iterator(Entry* currentEntry, Entry* endEntry) : current(currentEntry), end(endEntry) {}
};

struct ScatterTable
{
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    Iterator BSTScatterTableBase_RemoveAtImpl_2(const Iterator& position);
};

Iterator ScatterTable::BSTScatterTableBase_RemoveAtImpl_2(const Iterator& position) // src: PC_PDB_2019 0x140754720
{
    Entry* current = position.current;
    if (current)
    {
        Entry* successor = current->next;
        if (successor)
        {
            if (successor == chainEnd)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, current->key, 0);
                Entry* bucket = &entries[(capacity - 1) & hash];
                if (bucket != current)
                {
                    while (bucket->next != current)
                        bucket = bucket->next;
                    bucket->next = chainEnd;
                }
                successor = current;
                ++current;
            }
            else
            {
                current->key = successor->key;
                current->value = successor->value;
                current->next = successor->next;
                if (successor < current)
                    ++current;
            }
            successor->next = nullptr;
            ++freeCount;
        }

        while (IsEmpty(current, position.end))
            ++current;
    }
    return Iterator(current, position.end);
}
}   // namespace f4m_140754720

// @f4 0x140754810
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatt   bstscattertable.h:1150
namespace f4m_140754820 {
// BSTScatterTableBase_RemoveAtImpl_4: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140754820
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_2(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_4(void* const& a_key, void* a_value);
};

void Table_140754820::BSTScatterTableBase_RemoveAtImpl_4(void* const& a_key, void* a_value)
{
	Table_140754820* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_2(t->entries, hash, a_key, value);
}
}   // namespace f4m_140754820

// @f4 0x1407548b0
// BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1407548c0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_1407548c0

// @f4 0x140754910
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NavMeshInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:370
namespace f4m_140754920 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140754920

// @f4 0x140754a60
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTSca   bstscattertable.h:370
namespace f4m_140754a70 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_4(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_140754a70

// @f4 0x140754bb0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NavMeshInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1077
namespace f4m_140754bc0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140754bc0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140754bc0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_140754bc0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_3(HashMap_140754bc0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_140754bc0

// @f4 0x140754c40
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatt   bstscattertable.h:1077
namespace f4m_140754c50 {
struct HashMap_140754c50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_140754c50* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_140754c50* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_140754c50* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_140754c50

// @f4 0x140754ce0
// BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140754cf0 {
struct Entry;

struct EntryArray
{
    Entry** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t size;
};

bool BSTArrayHeapAllocator_Allocate(EntryArray* array, uint32_t capacity, uint32_t entrySize);
bool BSTArrayHeapAllocator_Reallocate(EntryArray* array, uint32_t capacity, uint32_t size,
                   uint32_t start, uint32_t offset, uint32_t entrySize);

bool BSTArray_SetSize(EntryArray* array, uint32_t requestedSize)
{
    const uint32_t entrySize = sizeof(*array->entries);
    bool success = true;
    if (!requestedSize)
    {
        if (array->entries)
        {
            array->size = requestedSize;
        }
    }
    else
    {
        const uint32_t size = array->size;
        if (requestedSize == size)
        {
            success = requestedSize == size;
        }
        else if (requestedSize > array->capacity)
        {
            if (!array->capacity)
            {
                success = BSTArrayHeapAllocator_Allocate(array, requestedSize, entrySize);
            }
            else
            {
                success = BSTArrayHeapAllocator_Reallocate(array, requestedSize, size, 0, 0, entrySize);
            }
        }
    }
    if (success)
    {
        array->size = requestedSize;
    }
    return success;
}
}   // namespace f4m_140754cf0

// @f4 0x142a64b80
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a64b90 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a64b90

// @f4 0x142a64bb0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a64bc0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a64bc0

// @f4 0x142a64bc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a64bd0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a64bd0

// @f4 0x142a64bd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a64be0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a64be0

// @f4 0x142a64be0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a64bf0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a64bf0

// @f4 0x142a64bf0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a64c00 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a64c00

// @f4 0x142a64c00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a64c10 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a64c10

// @f4 0x142a64c10
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a64c20 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a64c20

// @f4 0x142a64c20
// `anonymous namespace'::`dynamic initializer for 'bFixNavmeshInfosOnLoadSC''   navmeshinfomap.cpp:43
namespace f4m_142a64c30 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_143744030;   // INISetting "bFixNavmeshInfosOnLoad:Pathfinding"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bFixNavmeshInfosOnLoadSC();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bFixNavmeshInfosOnLoad:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bFixNavmeshInfosOnLoad:Pathfinding" (the key of the setting at DAT_143744030)
void InitINISetting_bFixNavmeshInfosOnLoad_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143744030);
    etMemContextS = uiSaved;
    atexit_f(destroy_bFixNavmeshInfosOnLoadSC);
}
}   // namespace f4m_142a64c30

// @f4 0x142a64c80
// `anonymous namespace'::`dynamic initializer for 'bUseTaskletsToRecomputeBoundsSC''   navmeshinfomap.cpp:44
namespace f4m_142a64c90 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_143744048;   // INISetting "bUseTaskletsToRecomputeBounds:Pathfinding"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bUseTaskletsToRecomputeBoundsSC();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseTaskletsToRecomputeBounds:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bUseTaskletsToRecomputeBounds:Pathfinding" (the key of the setting at DAT_143744048)
void InitINISetting_bUseTaskletsToRecomputeBounds_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143744048);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUseTaskletsToRecomputeBoundsSC);
}
}   // namespace f4m_142a64c90

// @f4 0x142bbdb50
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbdb60 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bbdb60

// @f4 0x142bbdbb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbdbc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbdbc0

// @f4 0x142bbdbc0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bbdbd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbdbd0

// @f4 0x142bbdbd0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbdbe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbdbe0

// @f4 0x142bbdbe0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bbdbf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbdbf0

// @f4 0x142bbdbf0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bbdc00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bbdc00

// @f4 0x142bbdc00
// `anonymous namespace'::`dynamic atexit destructor for 'bFixNavmeshInfosOnLoadSC''
namespace f4m_142bbdc10 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bFixNavmeshInfosOnLoad:Pathfinding".
extern SettingT<INISettingCollection> DAT_143744030;

// Exit-time destructor of the INI setting "bFixNavmeshInfosOnLoad:Pathfinding".  src: STRING "bFixNavmeshInfosOnLoad:Pathfinding" (the setting's key)
void DestroyINISetting_bFixNavmeshInfosOnLoad_Pathfinding()
{
    DAT_143744030.~SettingT();
}
}   // namespace f4m_142bbdc10

// @f4 0x142bbdc40
// `anonymous namespace'::`dynamic atexit destructor for 'bUseTaskletsToRecomputeBoundsSC''
namespace f4m_142bbdc50 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseTaskletsToRecomputeBounds:Pathfinding".
extern SettingT<INISettingCollection> DAT_143744048;

// Exit-time destructor of the INI setting "bUseTaskletsToRecomputeBounds:Pathfinding".  src: STRING "bUseTaskletsToRecomputeBounds:Pathfinding" (the setting's key)
void DestroyINISetting_bUseTaskletsToRecomputeBounds_Pathfinding()
{
    DAT_143744048.~SettingT();
}
}   // namespace f4m_142bbdc50
