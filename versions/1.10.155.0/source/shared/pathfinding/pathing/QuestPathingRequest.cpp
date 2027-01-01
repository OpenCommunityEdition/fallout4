#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <stdlib.h>
#include "BSSimpleList.h"
#include <stdint.h>

// @f4 0x140288910
// QuestPathingRequest::QuestPathingRequest   questpathingrequest.cpp:33
namespace f4m_140288920 {
extern "C" void BSPathingRequest_ctor(void* self);
extern "C" void TeleportPath_ctor(void* self);
extern "C" void TeleportPath_Clear(void* self);
extern "C" void* DAT_142c69cb8;

extern "C" void* QuestPathingRequest_ctor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSPathingRequest_ctor(p);
    *reinterpret_cast<void**>(p) = &DAT_142c69cb8;
    TeleportPath_ctor(p + 0x140);
    TeleportPath_Clear(p + 0x140);
    return p;
}
}   // namespace f4m_140288920

// @f4 0x140288960
// QuestPathingRequest::~QuestPathingRequest   questpathingrequest.cpp:39
namespace f4m_140288970 {
struct Member140
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x138];
	Member140 k140;
};
extern void* DAT_142c69cb8[];
void TeleportPath_dtor(void* apThis);
void BSPathingRequest_dtor(Object* apThis);

void QuestPathingRequest_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142c69cb8;
	TeleportPath_dtor(&apThis->k140);
	BSPathingRequest_dtor(apThis);
}
}   // namespace f4m_140288970

// @f4 0x1402889a0
// QuestPathingRequest::GetType   questpathingrequest.cpp:44
namespace f4m_1402889b0 {
extern int crc_f;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int QuestPathingRequest_GetType()
{
    if (crc_f == 0)
    {
        BSCRC32_GenerateCRC(&crc_f, "QuestPathingRequest", 0, 0);
    }
    return crc_f;
}
}   // namespace f4m_1402889b0

// @f4 0x1402889e0
// QuestPathingRequest::GetClassType   questpathingrequest.cpp:51
namespace f4m_1402889f0 {
extern int crc_f;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int QuestPathingRequest_GetClassType()
{
    if (crc_f == 0)
    {
        BSCRC32_GenerateCRC(&crc_f, "QuestPathingRequest", 0, 0);
    }
    return crc_f;
}
}   // namespace f4m_1402889f0

// @f4 0x140288a20
// QuestPathingRequest::SetStraightLinePath   questpathingrequest.cpp:61
namespace f4m_140288a30 {
struct Obj {
    char m_pad[0x139];
    unsigned char m_value;
};

void QuestPathingRequest_SetStraightLinePath(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140288a30

// @f4 0x140288a30
// QuestPathingRequest::GetStraightLinePath   questpathingrequest.cpp:68
namespace f4m_140288a40 {
// movzx eax, byte ptr [rcx + 0x139]. // src: reasoned name

unsigned char QuestPathingRequest_GetStraightLinePath(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x139);
}
}   // namespace f4m_140288a40

// @f4 0x140288a40
// QuestPathingRequest::AddOptionalStart   questpathingrequest.cpp:74
namespace f4m_140288a50 {
// Does nothing (an empty override or callback).
void QuestPathingRequest_AddOptionalStart()
{
}
}   // namespace f4m_140288a50

// @f4 0x140288a50
// QuestPathingRequest::SetFallbackStartAndEnd   questpathingrequest.cpp:85
namespace f4m_140288a60 {
extern "C" void BSPathingRequest_AddOptionalStart(void* self, void* a, uint32_t b, float c, uint8_t d);
extern "C" float DAT_142c4b1f0;

extern "C" void QuestPathingRequest_SetFallbackStartAndEnd(void* self, void* a, void* b)
{
    BSPathingRequest_AddOptionalStart(self, a, 0, DAT_142c4b1f0, 0);
    BSPathingRequest_AddOptionalStart(self, b, 0, DAT_142c4b1f0, 0);
}
}   // namespace f4m_140288a60

// @f4 0x140288ab0
// QuestPathingRequest::Write   questpathingrequest.cpp:93
namespace f4m_140288ac0 {
extern "C" void BSPathingRequest_Write(void* self, void* stream);
// src: PC_PDB_2019 0x140288ac0
void QuestPathingRequest_Write(void* self, void* stream) { BSPathingRequest_Write(self, stream); }
}   // namespace f4m_140288ac0

// @f4 0x140288ac0
// QuestPathingRequest::Read   questpathingrequest.cpp:100
namespace f4m_140288ad0 {
void BSPathingRequest_Read();

void QuestPathingRequest_Read(void)
{
    BSPathingRequest_Read();
    return;
}
}   // namespace f4m_140288ad0

// @f4 0x140288ad0
// QuestPathingRequestBuilder::BuildPath   questpathingrequest.cpp:109
namespace f4m_140288ae0 {
struct BSPathingLocation { uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; };
struct BSPathingNodeEntry : BSPathingLocation { uint64_t unk30; };

struct QuestPathingRequest {
    uint64_t unk00;
    uint64_t unk08;
    BSPathingLocation kStart;
    uint64_t unk40[3];
    BSPathingLocation kEnd;
    uint64_t unk88[0x13];
    BSPathingNodeEntry* pEntries;
    uint64_t unk128;
    uint32_t uiCount;
    uint32_t unk134;
    bool unk138;
    bool bFlag139;
    uint8_t unk13a[0x4e];
    bool bResult;
};

struct BSVirtualPathingNodeArray {
    uint64_t unk00;
};
void BSTArray_Add(BSVirtualPathingNodeArray* apArray, const BSPathingLocation* apValue);

struct BSPathingSolution {
    uint64_t unk00;
    BSVirtualPathingNodeArray kNodes;
    uint8_t unk10[0x9c];
    bool bFlag;
};

template <class T> struct BSTSmartPointer { T* pPtr; };
struct BSTSmartPointerIntrusiveRefCount;

typedef BSTSmartPointer<QuestPathingRequest> ReqPtr;
typedef BSTSmartPointer<BSPathingSolution> SolPtr;

class QuestPathingRequestBuilder {
public:
    bool BuildPath(const ReqPtr& arspRequest, const SolPtr& arspSolution) const;
};

bool QuestPathingRequestBuilder_BuildPathInternal(const QuestPathingRequestBuilder* apBuilder, const ReqPtr& arspRequest, BSPathingLocation& arStart, BSPathingLocation& arEnd, bool abFlag);
BSPathingLocation* BSPathingLocation_ctor(BSPathingLocation* apThis, const BSPathingLocation& arSource);


// src: PC_PDB_2019 0x140288ae0
bool QuestPathingRequestBuilder::BuildPath(const ReqPtr& arspRequest, const SolPtr& arspSolution) const
{
    bool bFlag = arspRequest.pPtr->bFlag139;
    BSPathingLocation* pStart = &arspRequest.pPtr->kStart;
    BSPathingLocation* pEnd = &arspRequest.pPtr->kEnd;
    bool bResult = false;
    if (QuestPathingRequestBuilder_BuildPathInternal(this, arspRequest, *pStart, *pEnd, bFlag)) {
        bResult = true;
        arspRequest.pPtr->bResult = false;
    } else if (arspRequest.pPtr->uiCount >= 2) {
        bResult = QuestPathingRequestBuilder_BuildPathInternal(this, arspRequest, *arspRequest.pPtr->pEntries, *pEnd, bFlag);
        if (!bResult)
            bResult = QuestPathingRequestBuilder_BuildPathInternal(this, arspRequest, *pStart, arspRequest.pPtr->pEntries[arspRequest.pPtr->uiCount - 1], bFlag);
        arspRequest.pPtr->bResult = bResult;
    }
    if (bResult) {
        BSPathingLocation kTemp;
        BSPathingSolution* pSolution = arspSolution.pPtr;
        BSTArray_Add(&pSolution->kNodes, BSPathingLocation_ctor(&kTemp, arspRequest.pPtr->kStart));
        pSolution = arspSolution.pPtr;
        BSTArray_Add(&pSolution->kNodes, BSPathingLocation_ctor(&kTemp, arspRequest.pPtr->kStart));
    }
    arspSolution.pPtr->bFlag = false;
    return bResult;
}
}   // namespace f4m_140288ae0

// @f4 0x140288c20
// QuestPathingRequestBuilder::BuildPathInternal   questpathingrequest.cpp:170
namespace f4m_140288c30 {
// src: PC_PDB_2019 0x140288c30

class BSPathingLocation;
class BSPathingCell;
class TeleportPath;
class BSPathingLockData;
namespace BSPathing { enum DOOR_LOCK_DISPOSITION; }

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Traits>
class BSTSmartPointer {
public:
    T* pPtr;
};

typedef BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> BSPathingCellPtr;

class TeleportPath {
public:
    void Clear();
};

class QuestPathingRequest {
public:
    char pad000[0xd0];
    void* pLockData;
    unsigned int flags;
    bool IsLocked() const { return (flags & 0xc) == 4; }
    char pad0dc[0x64];
    TeleportPath teleportPath;
};

class BSPathingLocation {
public:
    float Location[3];
    void const* pNavMesh;
    void const* pNavMeshes;
    char pad020[0x10];
    BSPathingCellPtr spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;

    BSPathingCellPtr const& GetCell() const;
};

class BSPathingCell {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual bool CanPathTo(BSPathingCellPtr const&);
};

extern void* DAT_1458cd038;

bool Pathing_BuildLowStraightLinePath(void*, BSPathingLocation&, BSPathingLocation&, TeleportPath*);
bool Pathing_BuildLowPath(void*, BSPathingLocation&, BSPathingLocation&, TeleportPath*,
                   BSPathingLockData*, BSPathing::DOOR_LOCK_DISPOSITION, bool);

class QuestPathingRequestBuilder {
public:
    bool BuildPathInternal(
        BSTSmartPointer<QuestPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest,
        BSPathingLocation& arPathingStart,
        BSPathingLocation& arPathingEnd,
        bool aUseStraightLinePath) const;
};

bool QuestPathingRequestBuilder::BuildPathInternal(
    BSTSmartPointer<QuestPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest,
    BSPathingLocation& arPathingStart,
    BSPathingLocation& arPathingEnd,
    bool aUseStraightLinePath) const {
    arspRequest.pPtr->teleportPath.Clear();

    if (aUseStraightLinePath) {
        if (arPathingStart.GetCell().pPtr != 0 && arPathingEnd.GetCell().pPtr != 0) {
            if (arPathingStart.GetCell().pPtr->CanPathTo(arPathingEnd.GetCell())) {
                return Pathing_BuildLowStraightLinePath(
                    DAT_1458cd038, arPathingStart, arPathingEnd, &arspRequest.pPtr->teleportPath);
            }
        }
    }

    void* lockData = arspRequest.pPtr->pLockData;
   return Pathing_BuildLowPath(
        DAT_1458cd038, arPathingStart, arPathingEnd, &arspRequest.pPtr->teleportPath,
        (BSPathingLockData*)lockData, (BSPathing::DOOR_LOCK_DISPOSITION)(arspRequest.pPtr->IsLocked() ? 1 : 2), true);
}
}   // namespace f4m_140288c30

// @f4 0x140288df0
// BSTArray<BSVirtualPathingNode,BSTSmallArrayHeapAllocator<112> >::ConstructItems<BSPathingLocation>   bstarray.inl:1352
namespace f4m_140288e00 {
class BSPathingLocation;

extern void BSPathingLocation_dtor(BSPathingLocation*) throw();

class BSPathingLocation {
public:
    ~BSPathingLocation() { BSPathingLocation_dtor(this); }

    float position[3];
    void* world;
    void* cell;
    void* navmesh;
    unsigned short triangle;
    unsigned char locationType;
    unsigned char flags;
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        unsigned char local[N];
        void* heap;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

class BSVirtualPathingNode;
extern void BSVirtualPathingNode_ctor(BSVirtualPathingNode*, const BSPathingLocation&) throw();
class BSVirtualPathingNode {
    BSPathingLocation location;
    unsigned char nodeData[8];
public:
    explicit BSVirtualPathingNode(const BSPathingLocation& source) throw() {
        BSVirtualPathingNode_ctor(this, source);
    }
};

template<> template<>
// src: PC_PDB_2019 0x140288e00
void BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> >::ConstructItems<BSPathingLocation>(
    unsigned aiStartIndex, unsigned aiCount, BSPathingLocation aP0)
{
    void* storage = capacityAndFlags & 0x80000000u ? local : heap;
    BSVirtualPathingNode* next = static_cast<BSVirtualPathingNode*>(storage) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSVirtualPathingNode(aP0);
}
}   // namespace f4m_140288e00

// @f4 0x140288e60
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingRequest> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigne   bstscattertable.h:962
namespace f4m_140288e70 {
struct Entry {
    uint64_t header;
    void* payload;
    void* handle;
};

struct Owner {
    uint32_t unk00;
    uint32_t count;
    uint32_t countMirrorA;
    uint32_t countMirrorB;
    uint8_t unk10[0x608];
    Entry* entries;
};

void BSTScatterTableBase_KillTable(Owner* self, void (*destroy)(void*, void*), bool releaseStorage) {
    Entry* entries = self->entries;
    if (entries != nullptr) {
        uint32_t remaining = self->count;
        while (remaining != 0) {
            --remaining;
            if (entries->handle != nullptr) {
                destroy(entries, &entries->payload);
                entries->handle = nullptr;
            }
            ++entries;
        }
        if (releaseStorage) {
            self->count = 0;
            self->entries = nullptr;
        }
    } else {
        self->count = 0;
    }
    self->countMirrorA = self->count;
    self->countMirrorB = self->count;
}
}   // namespace f4m_140288e70

// @f4 0x140288ef0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IPathBuilderFactoryBase const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned int,   bstscattertable.h:962
namespace f4m_140288f00 {
typedef void (*VisitFn)(void* key, void* val);

void BSTScatterTableBase_KillTable_2(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0x618);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 4) = 0;
            *reinterpret_cast<void**>(base + 0x618) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 4);
    *reinterpret_cast<uint32_t*>(base + 8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}
}   // namespace f4m_140288f00

// @f4 0x140288f80
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingRequest> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsig   bstscattertable.h:438
namespace f4m_140288f90 {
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
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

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
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace f4m_140288f90

// @f4 0x1402890f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IPathBuilderFactoryBase const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned in   bstscattertable.h:438
namespace f4m_140289100 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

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
bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace f4m_140289100

// @f4 0x140289260
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingRequest> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigne   bstscattertable.h:1058
namespace f4m_140289270 {
// BSTScatterTableBase_SetAtImpl: inserts a key and its value into a scatter table keyed by 32-bit values, growing the table until the
// insertion succeeds; the caller's out flag is passed on to each attempt.

typedef unsigned int uint32_t;

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

class TableValue;  // the value type, passed through by reference only

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag.
    bool BSTScatterTableKernel_SetAt(Entry* table, uint32_t hash, const uint32_t& key, const TableValue& value, bool& flag);
    void BSTScatterTableBase_Rehash();  // grows the table
    void BSTScatterTableBase_SetAtImpl(const uint32_t& key, const TableValue& value, bool& flag);

    unsigned char unknown000[0x618];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl(const uint32_t& key, const TableValue& value, bool& flag)
{
    uint32_t hash = HashKey(key);
    while (!BSTScatterTableKernel_SetAt(entries, hash, key, value, flag))
        BSTScatterTableBase_Rehash();
}
}   // namespace f4m_140289270

// @f4 0x140289300
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IPathBuilderFactoryBase const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned int,   bstscattertable.h:1058
namespace f4m_140289310 {
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_2(char* map, void* entries, unsigned int hash, unsigned int* key, void* value, bool* inserted);
void BSTScatterTableBase_Rehash_2(char* map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(char* map, unsigned int* key, void* value, bool* inserted)
{
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, *key, 0);
    const unsigned int hash = hashOut;
    while (!BSTScatterTableKernel_SetAt_2(map, *(void**)(map + 0x618), hash, key, value, inserted))
    {
        BSTScatterTableBase_Rehash_2(map);
    }
}
}   // namespace f4m_140289310

// @f4 0x1402893a0
// AutoRegisterCreator<QuestPathingRequest,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterCreator<QuestPathingRequest,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >   bstcreatefactory.h:124
namespace f4m_1402893b0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<QuestPathingRequest, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
extern const void* const DAT_142c69d58;
// vtable of AutoRegisterCreator<QuestPathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
extern const void* const DAT_142c69d78;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl_3(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<QuestPathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the BSPathingRequest
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_QuestPathingRequest(const void** creator, const unsigned int& key)
{
    *creator = &DAT_142c69d58;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_3(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    *creator = &DAT_142c69d78;
    return creator;
}
}   // namespace f4m_1402893b0

// @f4 0x1402893f0
// AutoRegisterFactory<BSTDerivedCreator<QuestPathingRequest,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterFactory<BSTDerivedCreator<QuestPathingRequest,BSPat   bstfactory.h:205
namespace f4m_140289400 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<QuestPathingRequest, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
extern const void* const DAT_142c69d58;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl_3(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<QuestPathingRequest, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// (constructor): registers the creator under its key with the BSPathingRequest factory manager.
const void** AutoRegisterFactory_QuestPathingRequest(const void** creator, const unsigned int& key)
{
    *creator = &DAT_142c69d58;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_3(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_140289400

// @f4 0x140289440
// AutoRegisterPathBuilderFactory<QuestPathingRequest,QuestPathingRequestBuilder>::AutoRegisterPathBuilderFactory<QuestPathingRequest,QuestPathingRequestBuilder>   bspathfind.h:553
namespace f4m_140289450 {
class QuestPathingRequest;
class QuestPathingRequestBuilder;

char* BSTSingletonImplicit_QInstance_2();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_2(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<QuestPathingRequest, QuestPathingRequestBuilder>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance_2() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_2(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash_2(registry);
    }
}

template AutoRegisterPathBuilderFactory<QuestPathingRequest, QuestPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_140289450

// @f4 0x140289500
// AutoRegisterSmartPtrDerivedPathingType<QuestPathingRequest,BSPathingRequest,64>::AutoRegisterSmartPtrDerivedPathingType<QuestPathingRequest,BSPathingRequest,64>   bstpathingfactory.h:127
namespace f4m_140289510 {
extern const uint8_t DAT_142c69d58;
extern const uint8_t DAT_142c69d98;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142c69d58;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash(manager);
    }
    factory->vtable = &DAT_142c69d98;
    return factory;
}
}   // namespace f4m_140289510

// @f4 0x140289960
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingRequest> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigne   bstscattertable.h:1024
namespace f4m_140289970 {
void BSTScatterTableKernel_NoOpFunctor(char* entry, void** value);

// Destroys every occupied entry and resets the hash map to empty.
void BSTScatterTableBase_dtor(char* map)
{
    char* entry = *(char**)(map + 0x618);
    if (entry)
    {
        unsigned int count = *(unsigned int*)(map + 4);
        while (count)
        {
            --count;
            if (*(void**)(entry + 0x10))
            {
                BSTScatterTableKernel_NoOpFunctor(entry, (void**)(entry + 8));
                *(void**)(entry + 0x10) = 0;
            }
            entry += 0x18;
        }
        *(unsigned int*)(map + 4) = 0;
        *(unsigned int*)(map + 8) = 0;
        *(char**)(map + 0x618) = 0;
        *(unsigned int*)(map + 0xc) = 0;
    }
    else
    {
        *(unsigned int*)(map + 4) = 0;
        *(unsigned int*)(map + 8) = 0;
        *(unsigned int*)(map + 0xc) = 0;
    }
}
}   // namespace f4m_140289970

// @f4 0x1402899f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IPathBuilderFactoryBase const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned int,   bstscattertable.h:1024
namespace f4m_140289a00 {
void BSTScatterTableKernel_NoOpFunctor_2(char* entry, void** value);

// Destroys every occupied entry and resets the hash map to empty.
void BSTScatterTableBase_dtor_2(char* map)
{
    char* entry = *(char**)(map + 0x618);
    if (entry)
    {
        unsigned int count = *(unsigned int*)(map + 4);
        while (count)
        {
            --count;
            if (*(void**)(entry + 0x10))
            {
                BSTScatterTableKernel_NoOpFunctor_2(entry, (void**)(entry + 8));
                *(void**)(entry + 0x10) = 0;
            }
            entry += 0x18;
        }
        *(unsigned int*)(map + 4) = 0;
        *(unsigned int*)(map + 8) = 0;
        *(char**)(map + 0x618) = 0;
        *(unsigned int*)(map + 0xc) = 0;
    }
    else
    {
        *(unsigned int*)(map + 4) = 0;
        *(unsigned int*)(map + 8) = 0;
        *(unsigned int*)(map + 0xc) = 0;
    }
}
}   // namespace f4m_140289a00

// @f4 0x140289bd0
// AutoRegisterCreator<QuestPathingRequest,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_140289be0 {
class BSPathingRequest;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<QuestPathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* AutoRegisterCreator_QuestPathingRequest_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140289be0

// @f4 0x140289c20
// AutoRegisterFactory<BSTDerivedCreator<QuestPathingRequest,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_140289c30 {
class BSPathingRequest;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<QuestPathingRequest, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* AutoRegisterFactory_BSTDerivedCreator_QuestPathingRequest_BSPathingRequest_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* object, uint32_t flags)
{
    object->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140289c30

// @f4 0x140289c70
// AutoRegisterPathBuilderFactory<QuestPathingRequest,QuestPathingRequestBuilder>::`scalar deleting destructor'
namespace f4m_140289c80 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterPathBuilderFactory_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d00;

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
}   // namespace f4m_140289c80

// @f4 0x140289cc0
// AutoRegisterSmartPtrDerivedPathingType<QuestPathingRequest,BSPathingRequest,64>::`scalar deleting destructor'
namespace f4m_140289cd0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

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
}   // namespace f4m_140289cd0

// @f4 0x140289d10
// BSTDerivedCreator<QuestPathingRequest,BSPathingRequest>::`scalar deleting destructor'
namespace f4m_140289d20 {
class BSPathingRequest;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<QuestPathingRequest, BSPathingRequest> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_QuestPathingRequest_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140289d20

// @f4 0x140289d60
// BSTScatterTableEntry<unsigned int,IBSTCreator<BSPathingRequest> const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140289d70 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, IBSTCreator<BSPathingRequest>*>: one slot of the hash table.
struct UintIBSTCreatorBSPathingRequestEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorBSPathingRequestEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorBSPathingRequestEntry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintIBSTCreatorBSPathingRequestEntry* UintIBSTCreatorBSPathingRequestEntry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140289d70

// @f4 0x140289db0
// BSTScatterTableEntry<unsigned int,IPathBuilderFactoryBase const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140289dc0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, IPathBuilderFactoryBase*>: one slot of the hash table.
struct UintIPathBuilderFactoryBaseEntry {
    uint32_t key;
    void* value;
    UintIPathBuilderFactoryBaseEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintIPathBuilderFactoryBaseEntry* BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintIPathBuilderFactoryBaseEntry* UintIPathBuilderFactoryBaseEntry::BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140289dc0

// @f4 0x140289e00
// IBSTCreator<BSPathingRequest>::`scalar deleting destructor'
namespace f4m_140289e10 {
class BSPathingRequest;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (IBSTCreator<BSPathingRequest> vtable slot 0, the scalar deleting destructor)
IBSTCreator<BSPathingRequest>* IBSTCreator_BSPathingRequest_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140289e10

// @f4 0x140289e50
// IPathBuilderFactoryBase::`scalar deleting destructor'
namespace f4m_140289e60 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IPathBuilderFactoryBase_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d00;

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
}   // namespace f4m_140289e60

// @f4 0x140289ea0
// QuestPathingRequest::`scalar deleting destructor'
namespace f4m_140289eb0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c69cb8[];
void TeleportPath_dtor(void* ptr);
void BSPathingRequest_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* QuestPathingRequest_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_142c69cb8;
    TeleportPath_dtor(reinterpret_cast<uint8_t*>(self) + 0x140);
    BSPathingRequest_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140289eb0

// @f4 0x140289f30
// BSTArray<BSVirtualPathingNode,BSTSmallArrayHeapAllocator<112> >::AddUninitialized   bstarray.inl:731
namespace f4m_140289f40 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x70>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x70> > functor(this);
    return AddUninitialized(functor, oldCapacity, 56);
}
}   // namespace f4m_140289f40

// @f4 0x140289f70
// BSPathingSolution::AddVirtualPathingNode   bspathingsolution.h:311
namespace f4m_140289f80 {
struct Localm38;
struct Object;

struct Localm38
{
	char pad00[0x30];
};

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
};

unsigned __int64 BSPathingLocation_ctor(void*);
void BSTArray_Add(void*, unsigned __int64);

void BSPathingSolution_AddVirtualPathingNode(Object* apThis)
{
	Localm38 kLocalm38;
	unsigned __int64 r0 = BSPathingLocation_ctor(&kLocalm38);
	BSTArray_Add(&apThis->k8, r0);
}
}   // namespace f4m_140289f80

// @f4 0x140289fc0
// AutoRegisterPathBuilderFactory<QuestPathingRequest,QuestPathingRequestBuilder>::BuildPath   bspathfind.h:563
namespace f4m_140289fd0 {
typedef uint64_t vfunc_t(...);

class MemoryManager;
namespace BSCRC32 {
enum ForceCaseMode {};
}
namespace BSCRC32 { unsigned int GenerateCRC(unsigned int &, char const *__restrict, BSCRC32::ForceCaseMode, unsigned int); }
bool AutoRegisterPathBuilderFactory_BuildPath(uint8_t *self,int64_t *a1, uint8_t *a3);
class MemoryManager {
    friend bool AutoRegisterPathBuilderFactory_BuildPath(uint8_t *self,int64_t *a1, uint8_t *a3);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint32_t crc_f;
bool QuestPathingRequestBuilder_BuildPath(uint8_t *, uint8_t *, uint8_t *);

void BSPathingSolution_dtor(uint8_t *);

bool AutoRegisterPathBuilderFactory_BuildPath(uint8_t *self,int64_t *a1, uint8_t *a3)
{
    int *v1;
    int64_t *v2;
    uint64_t *v3;
    uint8_t *this_00;
    int v4;
    bool v5;
    int v6;
    uint64_t *home_10;

    v2 = (int64_t *)*a1;
    if (v2 != (int64_t *)0x0) {
        if (crc_f == 0) {
            BSCRC32::GenerateCRC(*(unsigned int *)((uint32_t *)&crc_f), (char const *__restrict)("QuestPathingRequest"), (BSCRC32::ForceCaseMode)(0), 0);
        }
        v4 = crc_f;
        v6 = (int)((*(vfunc_t *)(*(vfunc_t **)(*v2 + 8)))(v2));
        if (v6 == v4) {
            v3 = (uint64_t *)*a1;
            home_10 = v3;
            if (v3 != (uint64_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v3 + 1));
            }
            v5 = QuestPathingRequestBuilder_BuildPath((uint8_t *)(self + 8), (uint8_t *)&home_10,a3);
            if (v3 != (uint64_t *)0x0) {
                v1 = (int *)(v3 + 1);
                if (_InterlockedDecrement((long *)&*v1) == 0) {
                    (*(vfunc_t *)(*(vfunc_t **)*v3))(v3,1);
                }
            }
            goto LAB_1407905c2;
        }
    }
    v5 = false;
LAB_1407905c2:
    this_00 = *(uint8_t **)a3;
    if (this_00 != (uint8_t *)0x0) {
        if (_InterlockedDecrement((long *)&*(int *)this_00) == 0) {
            BSPathingSolution_dtor(this_00);
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(this_00), false);
        }
    }
    return v5;
}
}   // namespace f4m_140289fd0

// @f4 0x14028a110
// BSTDerivedCreator<QuestPathingRequest,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_14028a120 {
struct Result1;

struct Member140_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	char pad08[0x138];
	Member140_Result1 k140;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c69cb8[];
void MemoryManager_UpdateInitState(void*, void*);
void BSPathingRequest_ctor(Result1*);
void TeleportPath_ctor(void*);
void TeleportPath_Clear(void*);

Result1* BSTDerivedCreator_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x190, 0, false));
	if (r1)
	{
	BSPathingRequest_ctor(r1);
	r1->pVtable = DAT_142c69cb8;
	TeleportPath_ctor(&r1->k140);
	TeleportPath_Clear(&r1->k140);
	return r1;
	}
	return r1;
}
}   // namespace f4m_14028a120

// @f4 0x14028a1c0
// BSTDerivedCreator<QuestPathingRequest,BSPathingRequest>::Destroy   bstcreatefactory.h:111
namespace f4m_14028a1d0 {
class QuestPathingRequest
{
public:
    virtual ~QuestPathingRequest();
};

class QuestPathingRequestCreator
{
public:
    void BSTDerivedCreator_Destroy(QuestPathingRequest* item);
};

void QuestPathingRequestCreator::BSTDerivedCreator_Destroy(QuestPathingRequest* item)
{
    delete item;
}
}   // namespace f4m_14028a1d0

// @f4 0x14028a1e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingRequest> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsig   bstscattertable.h:211
namespace f4m_14028a1f0 {
void BSTScatterTableKernel_DestructEntry(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_14028a1f0

// @f4 0x14028a1f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IPathBuilderFactoryBase const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned in   bstscattertable.h:211
namespace f4m_14028a200 {
void BSTScatterTableKernel_DestructEntry_2(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_14028a200

// @f4 0x14028a200
// BSPathingRequest::GetActorLockData   bspathingrequest.h:164
namespace f4m_14028a210 {
struct Obj { char m_pad[1]; };
Obj* BSPathingRequest_GetActorLockData(Obj* self) { return (Obj*)((char*)self + 0xd0); }
}   // namespace f4m_14028a210

// @f4 0x14028a210
// BSTArray<BSPathingStart,BSTArrayHeapAllocator>::GetFirst   bstarray.inl:519
namespace f4m_14028a220 {
void *BSTArray_GetFirst(void **self)
{
    return *self;
}
}   // namespace f4m_14028a220

// @f4 0x14028a220
// BSPathingRequest::GetIgnoreLocks   bspathingrequest.h:247
namespace f4m_14028a230 {
// Reasoned: whether the 2-bit state in bits 2-3 of the flags at 0xd8 is 1.
struct FUN_14028a230_Object
{
    bool BSPathingRequest_GetIgnoreLocks() const;

    uint8_t           unk00[0xd8];
    volatile uint32_t flags; // 0xd8, updated by other threads
};

bool FUN_14028a230_Object::BSPathingRequest_GetIgnoreLocks() const
{
    return (flags & 0xC) == 4;
}
}   // namespace f4m_14028a230

// @f4 0x14028a230
// BSTArray<BSPathingStart,BSTArrayHeapAllocator>::GetLast   bstarray.inl:546
namespace f4m_14028a240 {
struct FUN_14028a240_Entry
{
    uint8_t data[0x38];
};

// Reasoned: a BSTArray (data at 0x00, size at 0x10); its last entry.
struct FUN_14028a240_Array
{
    FUN_14028a240_Entry* BSTArray_GetLast();

    FUN_14028a240_Entry* data;     // 0x00
    uint64_t      capacity; // 0x08
    uint32_t      size;     // 0x10
};

FUN_14028a240_Entry* FUN_14028a240_Array::BSTArray_GetLast()
{
    return &data[size - 1];
}
}   // namespace f4m_14028a240

// @f4 0x14028a240
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingRequest> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsig   bstscattertable.h:236
namespace f4m_14028a250 {
// BSTScatterTableEntry<uint, IBSTCreator<BSPathingRequest>*>: one slot of the hash table.
struct UintIBSTCreatorBSPathingRequestEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorBSPathingRequestEntry* next;
};

// BSTScatterTableKernel for keys uint and values IBSTCreator<BSPathingRequest>*: the counts of a hash table.
struct UintIBSTCreatorBSPathingRequestEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorBSPathingRequestEntry* BSTScatterTableKernel_GetNewEntry(UintIBSTCreatorBSPathingRequestEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintIBSTCreatorBSPathingRequestEntry* UintIBSTCreatorBSPathingRequestEntryKernel::BSTScatterTableKernel_GetNewEntry(UintIBSTCreatorBSPathingRequestEntry* entries)
{
    UintIBSTCreatorBSPathingRequestEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14028a250

// @f4 0x14028a2a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IPathBuilderFactoryBase const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned in   bstscattertable.h:236
namespace f4m_14028a2b0 {
// BSTScatterTableEntry<uint, IPathBuilderFactoryBase*>: one slot of the hash table.
struct UintIPathBuilderFactoryBaseEntry {
    uint32_t key;
    void* value;
    UintIPathBuilderFactoryBaseEntry* next;
};

// BSTScatterTableKernel for keys uint and values IPathBuilderFactoryBase*: the counts of a hash table.
struct UintIPathBuilderFactoryBaseEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintIPathBuilderFactoryBaseEntry* BSTScatterTableKernel_GetNewEntry_2(UintIPathBuilderFactoryBaseEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintIPathBuilderFactoryBaseEntry* UintIPathBuilderFactoryBaseEntryKernel::BSTScatterTableKernel_GetNewEntry_2(UintIPathBuilderFactoryBaseEntry* entries)
{
    UintIPathBuilderFactoryBaseEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14028a2b0

// @f4 0x14028a3e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingRequest> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsig   bstscattertable.h:148
namespace f4m_14028a3f0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14028a3f0

// @f4 0x14028a3f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IPathBuilderFactoryBase const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned in   bstscattertable.h:148
namespace f4m_14028a400 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_14028a400

// @f4 0x14028a400
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSPathingRequest>,64,BSTSingletonImplicit> >::QInstance   bstsingleton.h:412
namespace f4m_14028a410 {
// src: PC_PDB_2019 0x14028a410
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSPathingRequest>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSPathingRequest;
// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_1436df220;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_1436df220), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<BSPathingRequest>, 64, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_1458e222c;
extern uint32_t DAT_1458e2858;
extern FactoryInstance DAT_1458e2230;
void QInstance_10_destroy_instance();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_1458e222c;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_1458e222c, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_1458e222c;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_1458e2858 & 1))
    {
        DAT_1458e2858 |= 1;
        new (&DAT_1458e2230) FactoryInstance;
        atexit(QInstance_10_destroy_instance);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_1458e222c = 2;
    }
    return DAT_1458e2230;
}
}   // namespace f4m_14028a410

// @f4 0x14028a4e0
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IPathBuilderFactoryBase,48,BSTSingletonImplicit> >::QInstance   bstsingleton.h:412
namespace f4m_14028a4f0 {
// src: PC_PDB_2019 0x14028a4f0
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IPathBuilderFactoryBase,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class IPathBuilderFactoryBase;
// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_1436df21c;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_1436df21c), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=1?1:N<=2?2:N<=4?4:N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IPathBuilderFactoryBase, 48, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_1458e1bfc;
extern uint32_t DAT_1458e2228;
extern FactoryInstance DAT_1458e1c00;
void QInstance_10_destroy_instance_2();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_1458e1bfc;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_1458e1bfc, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_1458e1bfc;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_1458e2228 & 1))
    {
        DAT_1458e2228 |= 1;
        new (&DAT_1458e1c00) FactoryInstance;
        atexit(QInstance_10_destroy_instance_2);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_1458e1bfc = 2;
    }
    return DAT_1458e1c00;
}
}   // namespace f4m_14028a4f0

// @f4 0x14028a680
// BSTFactoryManager<unsigned int,IBSTCreator<BSPathingRequest>,64,BSTSingletonImplicit>::RegisterFactory   bstfactory.h:100
namespace f4m_14028a690 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_3(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory(Arg* first, Arg* second)
{
    BSTScatterTableBase_SetAtImpl_3(&member, first, &second);
    return true;
}
}   // namespace f4m_14028a690

// @f4 0x14028a6a0
// BSTFactoryManager<unsigned int,IPathBuilderFactoryBase,48,BSTSingletonImplicit>::RegisterFactory   bstfactory.h:100
namespace f4m_14028a6b0 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory_2(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_4(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory_2(Arg* first, Arg* second)
{
    BSTScatterTableBase_SetAtImpl_4(&member, first, &second);
    return true;
}
}   // namespace f4m_14028a6b0

// @f4 0x14028a6c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingRequest> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigne   bstscattertable.h:916
namespace f4m_14028a6d0 {
// A bucket in the hash table: a 32-bit key, an associated value and the next bucket in the chain.
// src: reasoned from the table layout in the binary (0x18-byte stride).
struct Bucket {
    uint32_t key;
    uint32_t unk04;
    uint64_t unk08;
    Bucket* next;
};

// The table keeps an inline array of 64 buckets and a pointer to the bucket array in use.
// src: reasoned from the 0x600-byte inline array and the pointer at offset 0x618.
struct HashTable {
    uint32_t unk00;
    uint32_t count;
    uint32_t capacity8;
    uint32_t capacityC;
    uint64_t unk10;
    Bucket inlineBuckets[64];
    Bucket* buckets;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t value, uint32_t seed);
void BSTScatterTableKernel_SetAt_3(HashTable* self, Bucket* table, uint32_t hash, Bucket* item);

void BSTScatterTableBase_Rehash(HashTable* self) {
    uint32_t oldCount = self->count;
    Bucket* oldBuckets = self->buckets;

    uint32_t newCap = oldCount ? oldCount + oldCount : 0x40;

    Bucket* base = self->inlineBuckets;
    self->count = newCap;
    self->capacity8 = newCap;
    self->buckets = base;
    self->capacityC = newCap;

    uint32_t n;
    if (self->buckets && newCap) {
        n = newCap;
        Bucket* p = base;
        while (n--) {
            p->next = nullptr;
            ++p;
        }
    }

    if (oldBuckets) {
        n = oldCount;
        Bucket* b = oldBuckets;
        while (n--) {
            if (b->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, b->key, 0);
                BSTScatterTableKernel_SetAt_3(self, self->buckets, hash, b);
            }
            ++b;
        }
    }
}
}   // namespace f4m_14028a6d0

// @f4 0x14028a770
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IPathBuilderFactoryBase const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned int,   bstscattertable.h:916
namespace f4m_14028a780 {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_4(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_2(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x618);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x40;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x618) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, *reinterpret_cast<uint32_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_4(self, *reinterpret_cast<void**>(base + 0x618), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_14028a780

// @f4 0x14028a860
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingRequest> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsig   bstscattertable.h:370
namespace f4m_14028a870 {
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
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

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
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace f4m_14028a870

// @f4 0x14028a9b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IPathBuilderFactoryBase const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned in   bstscattertable.h:370
namespace f4m_14028a9c0 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace f4m_14028a9c0

// @f4 0x14028ab00
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingRequest> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigne   bstscattertable.h:1077
namespace f4m_14028ab10 {
void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_value, uint32_t a_seed);
bool BSTScatterTableKernel_SetAt(char* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, void* a_value, bool* a_inserted);
void BSTScatterTableBase_Rehash(char* a_map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void BSTScatterTableBase_SetAtImpl_3(char* a_map, const uint32_t* a_key, void* a_value)
{
	uint32_t hashOut;
	BSCRC32_GenerateCRC_2(&hashOut, *a_key, 0);
	const uint32_t hash = hashOut;
	bool inserted;
	while (!BSTScatterTableKernel_SetAt(a_map, *reinterpret_cast<void**>(a_map + 0x618), hash, a_key, a_value, &inserted)) {
		BSTScatterTableBase_Rehash(a_map);
	}
}
}   // namespace f4m_14028ab10

// @f4 0x14028ab90
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IPathBuilderFactoryBase const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned int,   bstscattertable.h:1077
namespace f4m_14028aba0 {
void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_value, uint32_t a_seed);
bool BSTScatterTableKernel_SetAt_2(char* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, void* a_value, bool* a_inserted);
void BSTScatterTableBase_Rehash_2(char* a_map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void BSTScatterTableBase_SetAtImpl_4(char* a_map, const uint32_t* a_key, void* a_value)
{
	uint32_t hashOut;
	BSCRC32_GenerateCRC_2(&hashOut, *a_key, 0);
	const uint32_t hash = hashOut;
	bool inserted;
	while (!BSTScatterTableKernel_SetAt_2(a_map, *reinterpret_cast<void**>(a_map + 0x618), hash, a_key, a_value, &inserted)) {
		BSTScatterTableBase_Rehash_2(a_map);
	}
}
}   // namespace f4m_14028aba0

// @f4 0x1429bf4a0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429bf4b0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429bf4b0

// @f4 0x1429bf4c0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429bf4d0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429bf4d0

// @f4 0x1429bf4e0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterQuestPathBuilder''   questpathingrequest.cpp:27
namespace f4m_1429bf4f0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void BSCRC32_GenerateCRC(uint32_t* object, const char* name, void* context, void* reserved);
void AutoRegisterPathBuilderFactory_ctor(unsigned char* object, uint32_t value);
int atexit_f(void* destructor);

extern uint32_t crc_f;
extern unsigned char DAT_1458e1bf0[];
extern unsigned char destroy_autoRegisterQuestPathBuilder[];

void init_autoRegisterQuestPathBuilder()
{
    if (crc_f == 0)
        BSCRC32_GenerateCRC(&crc_f, "QuestPathingRequest", nullptr, nullptr);
    AutoRegisterPathBuilderFactory_ctor(DAT_1458e1bf0, crc_f);
    atexit_f(destroy_autoRegisterQuestPathBuilder);
}
}   // namespace f4m_1429bf4f0

// @f4 0x1429bf530
// `anonymous namespace'::`dynamic initializer for 'autoRegisterQuestPathingRequest''   questpathingrequest.cpp:24
namespace f4m_1429bf540 {
extern int crc_f;
extern unsigned char DAT_1458e1be8[];
void AutoRegisterSmartPtrDerivedPathingType_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterQuestPathingRequest();

void init_autoRegisterQuestPathingRequest()
{
    if (crc_f == 0)
    {
        BSCRC32_GenerateCRC(&crc_f, "QuestPathingRequest", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor(DAT_1458e1be8, crc_f);
    atexit_f(destroy_autoRegisterQuestPathingRequest);
}
}   // namespace f4m_1429bf540

// @f4 0x1429bf580
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429bf590 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429bf590

// @f4 0x1429bf5a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429bf5b0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429bf5b0

// @f4 0x1429bf5c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429bf5d0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429bf5d0

// @f4 0x142b61bf0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterQuestPathBuilder''
namespace f4m_142b61c00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_1458e1bf0;

void destroy_autoRegisterQuestPathBuilder_2()
{
    DAT_1458e1bf0 = &DAT_142c69d00;
}
}   // namespace f4m_142b61c00

// @f4 0x142b61c00
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterQuestPathingRequest''
namespace f4m_142b61c10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_1458e1be8;

void destroy_autoRegisterQuestPathingRequest()
{
    DAT_1458e1be8 = &DAT_142c69d18;
}
}   // namespace f4m_142b61c10

// @f4 0x142b61c10
// `BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSPathingRequest>,64,BSTSingletonImplicit> >::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142b61c20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e2238;
void BSTScatterTableBase_dtor(void *object);

void QInstance_10_destroy_instance() { BSTScatterTableBase_dtor(&DAT_1458e2238); }
}   // namespace f4m_142b61c20

// @f4 0x142b61c20
// `BSTSingletonImplicit<BSTFactoryManager<unsigned int,IPathBuilderFactoryBase,48,BSTSingletonImplicit> >::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142b61c30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e1c08;
void BSTScatterTableBase_dtor_2(void *object);

void QInstance_10_destroy_instance_2() { BSTScatterTableBase_dtor_2(&DAT_1458e1c08); }
}   // namespace f4m_142b61c30
