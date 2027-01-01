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

// @f4 0x14028a200
// BSPathingRequest::GetActorLockData   bspathingrequest.h:164
namespace f4m_14028a210 {
struct Obj { char m_pad[1]; };
Obj* BSPathingRequest_GetActorLockData(Obj* self) { return (Obj*)((char*)self + 0xd0); }
}   // namespace f4m_14028a210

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
