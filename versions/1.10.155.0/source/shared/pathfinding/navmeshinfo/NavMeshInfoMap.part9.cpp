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
