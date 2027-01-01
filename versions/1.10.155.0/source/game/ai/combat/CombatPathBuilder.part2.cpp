#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x1411e3c10
// CombatPathBuilder::FindCloseLocation   combatpathbuilder.cpp:601
namespace f4m_1411e3c20 {
// src: reasoned name unknown; kept as the placeholder.
// Collects candidates into a scrap array (CombatPathBuilder_FindCloseEdges) and, when there are any, lets CombatPathBuilder_FindCloseLocation pick from them.

void BSTArrayBase_ctor(BSTArrayBase* base);   // BSTArrayBase's constructor
void BSTArrayBase_dtor(BSTArrayBase* base);   // BSTArrayBase's destructor

class ScrapHeap;

// The block of a BSScrapArray: the scrap heap it came from, the data and its capacity.
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

struct ScrapArray1411e3c20
{
    ScrapArray1411e3c20() { BSTArrayBase_ctor(&base); }
    ~ScrapArray1411e3c20()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

bool CombatPathBuilder_FindCloseEdges(void* owner, void* source, float radius, ScrapArray1411e3c20* candidates);
bool CombatPathBuilder_FindCloseLocation(void* owner, void* source, float radius, void* filter, ScrapArray1411e3c20* candidates,
                   void* result);

bool CombatPathBuilder_FindCloseLocation_2(void* owner, void* source, float radius, void* filter, void* result)
{
    bool found = false;
    ScrapArray1411e3c20 candidates;
    if (CombatPathBuilder_FindCloseEdges(owner, source, radius, &candidates))
        found = CombatPathBuilder_FindCloseLocation(owner, source, radius, filter, &candidates, result);
    return found;
}
}   // namespace f4m_1411e3c20

// @f4 0x1411e5550
// CombatPathBuilderStandard::BuildHighLevelPath   combatpathbuilder.cpp:1026
namespace f4m_1411e5560 {
// src: PC_PDB_2019 0x1411e5560

// Builds the navmesh-info level path from the start to the goal location. When
// the goal cannot be reached directly, retries through close edges around it;
// then trims the virtual path at the first node outside a loaded cell.

class BSNavmeshInfo;
class BSPathingLockData;
class BSPathingDoor;

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

class BSPathingCell
{
public:
    virtual ~BSPathingCell();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool IsLoaded() const;
};

struct FindTriangleForLocationFilter
{
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool Unk08();
};

struct FindTriangleForLocationWaterFilter : public FindTriangleForLocationFilter
{
    FindTriangleForLocationWaterFilter(float afWaterHeight, uint8_t aucTraversalType, float afMinZ, float afMaxZ);
    virtual bool Unk08();

    uint64_t unk08[2];
};

class BSPathingLocation
{
public:
    BSPathingLocation(const BSPathingLocation& arLocation);
    BSPathingLocation(const NiPoint3& arLocation, const BSNavmeshInfo* apNavmeshInfo, uint16_t ausTriangle);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arLocation);

    const BSNavmeshInfo* GetBestNavMeshInfo() const;
    const BSTSmartPointer<BSPathingCell>& GetCell() const;
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& arFilter);

    NiPoint3 Location;
    uint8_t unk0c[0x24];
};

class BSVirtualPathingNode : public BSPathingLocation
{
public:
    bool IsVirtualTeleportDoorNode() const;

    uint64_t unk30;
};

class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pAllocator(0), pBuffer(0), uiCapacity(0) {}
    void Deallocate();

    void* pAllocator;
    void* pBuffer;
    uint32_t uiCapacity;
};

void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() { BSTArrayBase_ctor(this); }
    ~BSScrapArray()
    {
        if (pBuffer) {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    T& operator[](uint32_t auiIndex) { return ((T*)pBuffer)[auiIndex]; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();
    template <class U>
    uint32_t Add(U aItem);
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t uiCapacity;
    union
    {
        void* pHeap;
        char LocalBuffer[N];
    };
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> >
{
public:
    T& operator[](uint32_t auiIndex)
    {
        T* pdata = (this->uiCapacity & 0x80000000) ? (T*)this->LocalBuffer : (T*)this->pHeap;
        return pdata[auiIndex];
    }
};

class BSIntrusiveRefCounted
{
public:
    uint32_t uiRefCount;
};

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    void SetLoadedVirtualNodeIndices(int aiFirst, int aiLast);


    BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
};

class BSPathingRequest
{
public:
    uint8_t unk00[0xd0];
    BSPathingLockData* pLockData;     // +0xd0
    BSPathingLockData* GetLockData() const { return pLockData; }
    uint32_t unkd8;
    uint8_t ucTraversalType;          // +0xdc
    uint8_t unkdd[0x67];
    int iFlags;                       // +0x144
};

struct BSNavmeshEdgeLocation
{
    const BSNavmeshInfo* pNavmeshInfo;
    uint16_t usTriangle;
    uint8_t unk0a[0xe];
    NiPoint3 Location;
    uint32_t unk24;
};

struct BSScrapNavmeshInfoPath
{
public:
    BSScrapNavmeshInfoPath();

    BSScrapArray<const BSNavmeshInfo*> NavmeshInfos;
    BSTArray<BSTSmartPointer<BSPathingDoor>, BSScrapArrayAllocator> Doors;
};

namespace BSPathing
{
    enum DOOR_LOCK_DISPOSITION
    {
        DLD_NONE = 0
    };
}

template <class T, class U, uint32_t N>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    void ClearSearchData();
};

class BSNavmeshInfoSearch : public AStarSearch<const BSNavmeshInfo*, BSTSmartPointer<BSPathingDoor>, 22>
{
public:
    BSNavmeshInfoSearch();
    virtual ~BSNavmeshInfoSearch();

    bool Pathfind(BSPathingLockData* apLockData, const NiPoint3& arStart, const BSNavmeshInfo* apStartInfo, const NiPoint3& arGoal, const BSNavmeshInfo* apGoalInfo, BSScrapNavmeshInfoPath& arPath, BSPathing::DOOR_LOCK_DISPOSITION aeDisposition, bool abFlag);

    uint8_t unk08[0x236];
    bool bAllowLockedDoors;      // +0x23e
    uint8_t unk23f;
};

class PathingWaterInterface
{
public:
    virtual ~PathingWaterInterface();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual float GetWaterHeight(const BSPathingLocation& arLocation);
};

class Pathing
{
public:
    uint64_t unk00[7];
    PathingWaterInterface Water;      // +0x38
};

extern Pathing* DAT_1458cd038;

class CombatPathBuilder
{
public:
    virtual ~CombatPathBuilder();
    virtual void Unk08();
    virtual void Unk10();
    virtual float GetCloseEdgeRadius();

    bool FindCloseEdges(BSPathingLocation& arLocation, float afRadius, BSScrapArray<BSNavmeshEdgeLocation>& arEdges) const;
    bool CheckPathingDistance(const NiPoint3& arStart, const NiPoint3& arGoal, float afDistance) const;

protected:
    bool ConstructVirtualPath(const BSScrapNavmeshInfoPath& arPath, const BSPathingLocation& arGoal);

public:
    BSPathingRequest* pRequest;       // +0x08
    BSPathingSolution* pSolution;     // +0x10
    BSPathingLocation StartLocation;  // +0x18
    int iStatus;                      // +0x48
    uint8_t unk4c[0x34];
};

class CombatPathBuilderStandard : public CombatPathBuilder
{
public:
    BSPathingLocation GoalLocation;   // +0x80
    NiPoint3 GoalRadiusLocation;      // +0xb0
    float fGoalRadiusOverride;        // +0xbc
    uint8_t RayCastPathArray[0x110];  // +0xc0

protected:
    void BuildHighLevelPath();
};

void CombatPathBuilderStandard::BuildHighLevelPath()
{
    const BSNavmeshInfo* pstartInfo = StartLocation.GetBestNavMeshInfo();
    const BSNavmeshInfo* pgoalInfo = GoalLocation.GetBestNavMeshInfo();
    if (pstartInfo && pgoalInfo) {
        if (!((pRequest->iFlags >> 30) & 3)) {
            bool bfound = false;
            BSPathingSolution* psolution = pSolution;
            psolution->VirtualPathingNodes.Add(BSPathingLocation(StartLocation));
            if (pstartInfo == pgoalInfo) {
                BSPathingSolution* psolution = pSolution;
                psolution->VirtualPathingNodes.Add(BSPathingLocation(GoalLocation));
                bfound = true;
            } else {
                BSScrapNavmeshInfoPath infoPath;
                BSNavmeshInfoSearch infoSearch;
                infoSearch.bAllowLockedDoors = ((uint32_t)pRequest->iFlags >> 23) & 1;
                if (infoSearch.Pathfind(pRequest->GetLockData(), StartLocation.Location, pstartInfo, GoalLocation.Location, pgoalInfo, infoPath, BSPathing::DLD_NONE, false)
                    && ConstructVirtualPath(infoPath, GoalLocation)) {
                    bfound = true;
                } else {
                    BSScrapArray<BSNavmeshEdgeLocation> edgeArray;
                    float fradius = GetCloseEdgeRadius();
                    if (FindCloseEdges(GoalLocation, fradius, edgeArray)) {
                        for (uint32_t i = 0; i < edgeArray.size; ++i) {
                            if (CheckPathingDistance(edgeArray[i].Location, GoalLocation.Location, fradius)) {
                                infoSearch.ClearSearchData();
                                BSPathingLockData* plockData = pRequest->GetLockData();
                                if (infoSearch.Pathfind(plockData, StartLocation.Location, pstartInfo, edgeArray[i].Location, edgeArray[i].pNavmeshInfo, infoPath, BSPathing::DLD_NONE, false)
                                    && ConstructVirtualPath(infoPath, GoalLocation)) {
                                    GoalLocation = BSPathingLocation(edgeArray[i].Location, edgeArray[i].pNavmeshInfo, edgeArray[i].usTriangle);
                                    bfound = true;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            if (bfound) {
                const BSTSmartPointer<BSPathingCell>& spstartCell = StartLocation.GetCell();
                if (spstartCell.pObject && spstartCell.pObject->IsLoaded()) {
                    uint32_t ulastIndex = pSolution->VirtualPathingNodes.size - 1;
                    for (uint32_t i = 1; i < pSolution->VirtualPathingNodes.size; ++i) {
                        BSVirtualPathingNode& rnode = pSolution->VirtualPathingNodes[i];
                        const BSTSmartPointer<BSPathingCell>& spcell = rnode.GetCell();
                        if (!spcell.pObject || !spcell.pObject->IsLoaded() || rnode.IsVirtualTeleportDoorNode()) {
                            ulastIndex = i;
                            GoalLocation = rnode;
                            uint8_t uctraversalType = pRequest->ucTraversalType;
                            FindTriangleForLocationWaterFilter filter(DAT_1458cd038->Water.GetWaterHeight(GoalLocation), uctraversalType, 0.0f, 64.0f);
                            GoalLocation.ResolveNavMeshInfo(filter);
                            GoalRadiusLocation = GoalLocation.Location;
                            if (rnode.IsVirtualTeleportDoorNode())
                                fGoalRadiusOverride = 80.0f;
                            break;
                        }
                    }
                    pSolution->SetLoadedVirtualNodeIndices(0, ulastIndex);
                } else {
                    iStatus = 4;
                }
            } else {
                iStatus = 5;
            }
        }
    } else {
        iStatus = 5;
    }
}
}   // namespace f4m_1411e5560

// @f4 0x1411e8b70
// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::ConditionalRemove<<lambda_d0701c5c0bb3d527b728174819210830> >   bstarray.h:614
namespace f4m_1411e8b80 {
struct BSNavmesh {
    virtual ~BSNavmesh();
    volatile long refCount;
};

struct NavmeshPtr_1411e8b80 {
    BSNavmesh* pPtr;

    ~NavmeshPtr_1411e8b80() {
        BSNavmesh* p = pPtr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                delete p;
            }
        }
    }
};

struct Array_1411e8b80;

extern "C" {
uint32_t SortedFind(const Array_1411e8b80* arr, const NavmeshPtr_1411e8b80* val);
void BSTArray_Remove(Array_1411e8b80* arr, uint32_t idx, uint32_t count);
}

struct Ctx_1411e8b80 {
    const Array_1411e8b80* other;
};

struct Iter_1411e8b80 {
    NavmeshPtr_1411e8b80* ptr;
    Iter_1411e8b80() : ptr(0) {}
    Iter_1411e8b80(NavmeshPtr_1411e8b80* p) : ptr(p) {}
};

struct EndIter_1411e8b80 {
    NavmeshPtr_1411e8b80* ptr;
    EndIter_1411e8b80(NavmeshPtr_1411e8b80* p) : ptr(p) {}
    ~EndIter_1411e8b80() {}
};

struct Array_1411e8b80 : public BSScrapArrayAllocator, public BSTArrayBase {
    NavmeshPtr_1411e8b80* Data() const { return static_cast<NavmeshPtr_1411e8b80*>(data); }

    Iter_1411e8b80 Begin() const {
        if (size == 0) {
            return Iter_1411e8b80(0);
        }
        return Iter_1411e8b80(Data());
    }

    EndIter_1411e8b80 End(uint32_t sz) const {
        return EndIter_1411e8b80(!sz ? 0 : (Data() + sz));
    }

    Iter_1411e8b80 RemoveFastAt(Iter_1411e8b80 it, uint32_t curSize) {
        uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
        uint32_t count = 1;
        uint32_t remain = curSize - idx - 1;
        if (remain < count) {
            count = remain;
        }
        Data()[idx].~NavmeshPtr_1411e8b80();
        MoveItems(data, idx, size - count, count, sizeof(NavmeshPtr_1411e8b80));
        if (--size == 0) {
            return Iter_1411e8b80(0);
        }
        return Iter_1411e8b80(Data() + idx);
    }

    Iter_1411e8b80 RemoveOrderedAt(Iter_1411e8b80 it) {
        uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
        BSTArray_Remove(this, idx, 1);
        if (size == 0) {
            return Iter_1411e8b80(0);
        }
        return Iter_1411e8b80(Data() + idx);
    }

    void BSTArray_ConditionalRemove(Ctx_1411e8b80* ctx, bool fastRemove);
};

// Iterates navmesh smart pointers and removes entries absent from the sorted target array.
// src: PC_PDB_2019 0x1411e8b80
void Array_1411e8b80::BSTArray_ConditionalRemove(Ctx_1411e8b80* ctx, bool fastRemove) {
    Iter_1411e8b80 it = Begin();
    int result = 1;
    uint32_t curSize;
    while (it.ptr != End(curSize = size).ptr && result == 1) {
        Iter_1411e8b80& ref = it;
        if (SortedFind(ctx->other, ref.ptr) == 0xFFFFFFFFu) {
            if (fastRemove) {
                it = RemoveFastAt(ref, curSize);
            } else {
                it = RemoveOrderedAt(ref);
            }
        } else {
            ++ref.ptr;
        }
    }
}
}   // namespace f4m_1411e8b80

// @f4 0x1411e9d20
// CombatEventSource::IsRegistered<CombatPathTeleportEvent const >   combatevent.inl:140
namespace f4m_1411e9d30 {
// Takes the spin lock, spinning with the given pause count.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
// Computes the hash of a 32-bit key.
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
// Forwards the request to the stored object.
bool IsInArray(void* object, void* argument);

extern uint32_t CombatEventT_uiEventID;

// Holds a spin lock for the lifetime of a scope.
struct ScopedSpinLock_1411e9d30 {
    ScopedSpinLock_1411e9d30(BSSpinLock* lock) : lock(lock)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~ScopedSpinLock_1411e9d30()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// One bucket of the hash table: key, value and the next entry of the chain.
struct HashEntry {
    uint32_t key;
    void* value;
    HashEntry* next;
};

// A hash table keyed by a 32-bit value, guarded by a spin lock.
struct LockedHashTable_1411e9d30 {
    uint64_t header;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    HashEntry* endOfChain;
    uint64_t unk20;
    HashEntry* entries;
    BSSpinLock lock;

    bool GetAt(uint32_t key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        HashEntry* result = 0;
        if (entries) {
            HashEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        bool found = result != 0;
        if (found) {
            value = result->value;
        }
        return found;
    }
};

bool CombatEventSource_IsRegistered(LockedHashTable_1411e9d30* table, void* argument)
{
    ScopedSpinLock_1411e9d30 guard(&table->lock);
    uint32_t key = CombatEventT_uiEventID;
    bool result = false;
    void* value;
    if (table->GetAt(key, value)) {
        result = IsInArray(value, argument);
    }
    return result;
}
}   // namespace f4m_1411e9d30

// @f4 0x1411e9e20
// CombatEventSource::NotifyInternal<CombatPathTeleportEvent const >   combatevent.inl:157
namespace f4m_1411e9e30 {
struct Callback;
struct CallbackTable;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
void BSTArray_CopyTo(void* list, void* array);
bool CombatEventSource_IsRegistered(CallbackTable* table, Callback* callback);

extern uint32_t CombatEventT_uiEventID;

// Holds a spin lock for the life of the object.
struct ScopedLock {
    ScopedLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, NULL); }

    ~ScopedLock()
    {
        if (lock) {
            uint32_t lockCount = lock->lockCount;
            if (lockCount - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// One registered callback: two words of context and the function to call.
struct Callback {
    void* field_00;
    void* field_08;
    void (*function)(Callback* callback, void* argument);
};

// An array of callbacks with room for 16 in place before it uses the heap.
struct CallbackArray {
    struct Allocator {
        Allocator() : capacity(0), local(1) {}

        uint32_t capacity : 31;
        uint32_t local : 1;
        union {
            Callback* heap;
            Callback buffer[16];
        };
    };

    CallbackArray() { BSTArrayBase_ctor(&base); }

    ~CallbackArray()
    {
        if (data()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    Callback* data() { return allocator.local ? allocator.buffer : allocator.heap; }

    Allocator allocator;
    BSTArrayBase base;
};

// One bucket entry of the key-to-list table.
struct TableEntry {
    uint32_t key;
    void* value;
    TableEntry* next;
};

// The result of a lookup: the entry and whether there was one.
struct TableLookup {
    TableEntry* entry;
    bool found;
};

struct CallbackTable {
    uint8_t field_00[0xc];
    uint32_t capacity;
    uint8_t field_10[0x8];
    TableEntry* sentinel;
    uint8_t field_20[0x8];
    TableEntry* entries;
    BSSpinLock lock;
    uint32_t enabledMask;
    uint32_t stamp;

    TableEntry* entryFor(uint32_t key, uint32_t hash)
    {
        TableEntry* result = NULL;
        if (entries) {
            TableEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    TableLookup find(uint32_t key, uint32_t hash)
    {
        TableLookup result;
        result.entry = entryFor(key, hash);
        result.found = result.entry != NULL;
        return result;
    }
};

// Calls every callback registered under the current key, under the table's lock.
bool CombatEventSource_NotifyInternal(CallbackTable* table, void* argument)
{
    bool called = false;
    if ((table->enabledMask & (1 << CombatEventT_uiEventID)) > 0) {
        ScopedLock guard(&table->lock);

        uint32_t key = CombatEventT_uiEventID;
        uint32_t stamp = table->stamp;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);

        TableLookup found = table->find(key, hash);
        if (found.found) {
            void* list = found.entry->value;
            CallbackArray callbacks;
            BSTArray_CopyTo(list, &callbacks);

            for (uint32_t i = 0; i < callbacks.base.size; ++i) {
                Callback* callback = &callbacks.data()[i];
                if (table->stamp == stamp || CombatEventSource_IsRegistered(table, callback)) {
                    callback->function(callback, argument);
                    called = true;
                }
            }
        }
    }
    return called;
}
}   // namespace f4m_1411e9e30

// @f4 0x142ac0430
// `dynamic initializer for 'bCombatPathSmoothing''   combatpathbuilder.cpp:42
namespace f4m_142ac0440 {
// src: PC_PDB_2019 0x142ac0440: bCombatPathSmoothing. One definition, two functions: its dynamic initializer 0x142ac0440 and its atexit
// destructor 0x142bed8d0.
SettingT<INISettingCollection> bCombatPathSmoothing("bCombatPathSmoothing:Combat", true);
}   // namespace f4m_142ac0440

// @f4 0x142bed8c0
// `dynamic atexit destructor for 'bCombatPathSmoothing''
namespace f4m_142bed8d0 {
// src: PC_PDB_2019 0x142ac0440: bCombatPathSmoothing. One definition, two functions: its dynamic initializer 0x142ac0440 and its atexit
// destructor 0x142bed8d0.
SettingT<INISettingCollection> bCombatPathSmoothing("bCombatPathSmoothing:Combat", true);
}   // namespace f4m_142bed8d0
