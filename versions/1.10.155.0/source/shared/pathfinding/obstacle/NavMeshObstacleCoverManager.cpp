#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <string.h>
#include <stdint.h>

// @f4 0x140286930
// NavMeshObstacleCoverManager::~NavMeshObstacleCoverManager   navmeshobstaclecovermanager.cpp:33
namespace f4m_140286940 {
extern "C" void* DAT_142c698d8;
extern "C" float BSTScatterTableKernel_NoOpFunctor;
extern "C" void BSTScatterTableBase_KillTable(void* self, float* value, bool flag);
extern "C" void TESForm_dtor(void* self);

struct NavMeshObstacleCoverManager_140286940 {
    void* vtable;
    uint8_t unk08[0x20];
    uint8_t unk28[0x28];
};

extern "C" void NavMeshObstacleCoverManager_dtor(NavMeshObstacleCoverManager_140286940* self)
{
    self->vtable = &DAT_142c698d8;
    BSTScatterTableBase_KillTable(&self->unk28[0], &BSTScatterTableKernel_NoOpFunctor, false);
    BSTScatterTableBase_KillTable(&self->unk28[0], &BSTScatterTableKernel_NoOpFunctor, true);
    TESForm_dtor(self);
}
}   // namespace f4m_140286940

// @f4 0x140286990
// NavMeshObstacleCoverManager::IsObstacle   navmeshobstaclecovermanager.cpp:114
namespace f4m_1402869a0 {
// src: PC_PDB_2019 0x1402869a0 (NavMeshObstacleCoverManager::IsObstacle, Shared/Pathfinding/Obstacle/NavMeshObstacleCoverManager.cpp)
// An object is an obstacle if its form says so (virtual slot 34), or if it carries the "cut navmesh when landed"
// keyword or the power armor keyword.

class BGSKeyword;
class TBO_InstanceData;

// src: RTTI (IKeywordFormBase)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class TESForm;

// src: RTTI (BGSKeywordForm: BaseFormComponent, IKeywordFormBase at +8)
class BGSKeywordForm
{
public:
    static const BGSKeywordForm* GetFormAsKeywordFormConst(const TESForm* apForm);

    void* BaseFormComponentVtable;   // 00
    IKeywordFormBase KeywordFormBase;  // 08
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual bool Unk34() const;   // 34: name unknown; the shared TESForm implementation
};

class TESBoundObject : public TESForm
{
};

// InteractionUtils::GetCutNavmeshWhenLandedKeyword and PowerArmor::GetPipboyLightOverrideKeyword (src: PC_PDB_2019);
// not in the shared symbol map yet, so called by placeholder.
const BGSKeyword* InteractionUtils_GetCutNavmeshWhenLandedKeyword();
const BGSKeyword* PowerArmor_GetFurnitureKeyword();

// src: PC_PDB_2019 (NavMeshObstacleCoverManager)
class NavMeshObstacleCoverManager
{
public:
    bool IsObstacle(const TESBoundObject& arBoundObject);
};

bool NavMeshObstacleCoverManager::IsObstacle(const TESBoundObject& arBoundObject)
{
    bool bResult = arBoundObject.Unk34();
    if (!bResult)
    {
        const BGSKeywordForm* pKeywordForm = BGSKeywordForm::GetFormAsKeywordFormConst(&arBoundObject);
        if (pKeywordForm)
        {
            if (pKeywordForm->KeywordFormBase.HasKeyword(InteractionUtils_GetCutNavmeshWhenLandedKeyword(), 0)
                || pKeywordForm->KeywordFormBase.HasKeyword(PowerArmor_GetFurnitureKeyword(), 0))
                return true;
        }
        return false;
    }
    return bResult;
}
}   // namespace f4m_1402869a0

// @f4 0x140286e60
// NavMeshObstacleCoverManager::ClearData   navmeshobstaclecovermanager.cpp:106
namespace f4m_140286e70 {
extern char BSTScatterTableKernel_NoOpFunctor[];
void BSTScatterTableBase_KillTable(unsigned __int64, void*, unsigned int);

void NavMeshObstacleCoverManager_ClearData(unsigned __int64 auiArg0)
{
	BSTScatterTableBase_KillTable(auiArg0 + 0x28, BSTScatterTableKernel_NoOpFunctor, 0);
}
}   // namespace f4m_140286e70

// @f4 0x140287000
// <lambda_0401de1cfb035cbb4b94790573d51615>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140287010 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_0401de1c_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140287010

// @f4 0x140287080
// <lambda_250d9c2825a5b6d909d9761c11b9187a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140287090 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_250d9c28_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140287090

// @f4 0x140287110
// <lambda_2a5fec15fe52230fcc76ce891f13cb9b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140287120 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2a5fec15_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140287120

// @f4 0x140287160
// <lambda_2a5fec15fe52230fcc76ce891f13cb9b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140287170 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2a5fec15(ManagedObject* const& object)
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
}   // namespace f4m_140287170

// @f4 0x1402871e0
// <lambda_231ed38337ca247876b3cfbad72d5c8e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402871f0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_231ed383_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402871f0

// @f4 0x140287200
// <lambda_231ed38337ca247876b3cfbad72d5c8e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140287210 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_231ed383(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140287210

// @f4 0x140287230
// BSTArray<NiPointer<BSNavmeshObstacleCoverData>,BSTArrayHeapAllocator>::Add<BSNavmeshObstacleCoverData *>   bstarray.inl:629
namespace f4m_140287240 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_140287240

// @f4 0x1402872d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPointer<BSNavmeshObstacleCoverDataArray>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeap   bstscattertable.h:342
namespace f4m_1402872e0 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void NiPointer_op_assign(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        NiPointer_op_assign(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_1402872e0

// @f4 0x140287340
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiPointer<BSNavmeshObstacleCoverDataArray>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAl   bstscattertable.h:962
namespace f4m_140287350 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void Free(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

void BSFixedString_dtor(BSFixedString* string);

// Shared value stored in the table; released when its last reference goes away.
struct SharedValue
{
    void* unknown00;
    void* unknown08;
    void* unknown10;
    volatile long refCount;
};

void BSTArrayRefCounted_dtor(SharedValue* value);

struct TableEntry
{
    BSFixedString key;
    SharedValue* value;
    TableEntry* next;
};

typedef void (*EntryVisitor)(BSFixedString* key, SharedValue** value);

struct NamedValueTable
{
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    TableEntry* sentinel;
    void* allocator;
    TableEntry* entries;

    void BSTScatterTableBase_KillTable(EntryVisitor visitor, bool releaseStorage);
};

// Passes every used entry to the visitor, then releases its value and key. Frees the entry storage on request.
void NamedValueTable::BSTScatterTableBase_KillTable(EntryVisitor visitor, bool releaseStorage)
{
    TableEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                visitor(&entry->key, &entry->value);
                SharedValue* value = entry->value;
                entry->next = 0;
                if (value && _InterlockedDecrement(&value->refCount) == 0)
                {
                    BSTArrayRefCounted_dtor(value);
                    Free(value);
                }
                BSFixedString_dtor(&entry->key);
            }
            ++entry;
        }
        if (releaseStorage)
        {
            Free(entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeOffset = capacity;
}
}   // namespace f4m_140287350

// @f4 0x140287460
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPointer<BSNavmeshObstacleCoverDataArray>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeap   bstscattertable.h:438
namespace f4m_140287470 {
struct FixedStr_140287470;
extern "C" void BSFixedString_ctor(FixedStr_140287470* dst, const FixedStr_140287470* src);

struct FixedStr_140287470 {
    void* pData;
    __forceinline FixedStr_140287470(const FixedStr_140287470& o) { BSFixedString_ctor(this, &o); }
};

struct RefObj_140287470 {
    uint64_t unk00[3];
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSTArrayRefCounted_dtor(RefObj_140287470* obj);
}

struct SmartPtr_140287470 {
    RefObj_140287470* ptr;

    __forceinline SmartPtr_140287470& operator=(const SmartPtr_140287470& other) {
        RefObj_140287470* old = ptr;
        RefObj_140287470* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSTArrayRefCounted_dtor(old);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    __forceinline SmartPtr_140287470(const SmartPtr_140287470& other) : ptr(other.ptr) {
        RefObj_140287470* p = other.ptr;
        if (p) { _InterlockedIncrement(&p->refCount); }
        ptr = p;
    }
};

struct ScatterEntry_140287470;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_140287470* dst, ScatterEntry_140287470* next, const FixedStr_140287470* key, const SmartPtr_140287470* value);

struct ScatterEntry_140287470 {
    FixedStr_140287470 key;
    SmartPtr_140287470 value;
    ScatterEntry_140287470* next;

    __forceinline ScatterEntry_140287470(ScatterEntry_140287470* nextEntry, const FixedStr_140287470& newKey, const SmartPtr_140287470& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140287470;
extern ScatterEntry_140287470* BSTScatterTableKernel_GetNewEntry(ScatterTable_140287470* table, ScatterEntry_140287470* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_140287470 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140287470* sentinel;
    bool SetAt(ScatterEntry_140287470* entries, uint32_t hash, const FixedStr_140287470* key, const SmartPtr_140287470* value);
};

// src: PC_PDB_2019 0x140287470
bool ScatterTable_140287470::SetAt(ScatterEntry_140287470* entries, uint32_t hash, const FixedStr_140287470* key, const SmartPtr_140287470* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140287470* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140287470(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140287470* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140287470* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_140287470* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140287470), entry, sizeof(ScatterEntry_140287470));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140287470

// @f4 0x140287640
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiPointer<BSNavmeshObstacleCoverDataArray>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAl   bstscattertable.h:1058
namespace f4m_140287650 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_140287650

// @f4 0x1402876d0
// BSTArray<NiPointer<BSNavmeshObstacleCoverData>,BSTArrayHeapAllocator>::BSTArray<NiPointer<BSNavmeshObstacleCoverData>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1402876e0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1402876e0

// @f4 0x1402876f0
// BSTArrayRefCounted<NiPointer<BSNavmeshObstacleCoverData>,BSTArrayHeapAllocator>::BSTArrayRefCounted<NiPointer<BSNavmeshObstacleCoverData>,BSTArrayHeapAllocator>   bstarrayptr.h:48
namespace f4m_140287700 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10 k10;
	unsigned int u18;
};
void BSTArrayHeapAllocator_ctor(Object* apThis);
void BSTArrayBase_ctor(void* apThis);

Object* BSTArrayRefCounted_ctor(Object* apThis)
{
	BSTArrayHeapAllocator_ctor(apThis);
	BSTArrayBase_ctor(&apThis->k10);
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_140287700

// @f4 0x1402877c0
// BSTScatterTableDefaultKVStorage<BSFixedString,NiPointer<BSNavmeshObstacleCoverDataArray> >::BSTScatterTableDefaultKVStorage<BSFixedString,NiPointer<BSNavmeshObstacleCoverDataArray> >   bstscattertable.h:1611
namespace f4m_1402877d0 {
extern "C" void BSFixedString_ctor(void* self, const void* other);

struct BSFixedString_1402877d0 {
    void* unk00;
    void* unk08;
};

struct RefCounted_1402877d0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    volatile long refCount;
};

extern "C" BSFixedString_1402877d0* BSTScatterTableDefaultKVStorage_ctor(BSFixedString_1402877d0* self, const void* other, void** src)
{
    BSFixedString_ctor(self, other);
    RefCounted_1402877d0* p = static_cast<RefCounted_1402877d0*>(*src);
    self->unk08 = *src;
    RefCounted_1402877d0* q = static_cast<RefCounted_1402877d0*>(*src);
    if (q != nullptr) {
        _InterlockedIncrement(&q->refCount);
    }
    self->unk08 = q;
    return self;
}
}   // namespace f4m_1402877d0

// @f4 0x140287800
// BSTScatterTableEntry<BSFixedString,NiPointer<BSNavmeshObstacleCoverDataArray>,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,NiPointer<BSNavmeshObstacleCoverDataArray>,BSTScatter   bstscattertable.h:70
namespace f4m_140287810 {
extern "C" void BSFixedString_ctor(void* self, const void* other);

struct BSFixedString_140287810 {
    void* data;
};

struct RefCounted_140287810 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    volatile long refCount;
};

struct Result_140287810 {
    BSFixedString_140287810 str;
    RefCounted_140287810* ptr;
    void* unk10;
};

extern "C" Result_140287810* BSTScatterTableEntry_ctor(Result_140287810* self, void* rdx, const void* r8, RefCounted_140287810** r9)
{
    BSFixedString_ctor(&self->str, r8);
    RefCounted_140287810* obj = *r9;
    self->ptr = obj;
    RefCounted_140287810* obj2 = *r9;
    if (obj2 != nullptr) {
        _InterlockedIncrement(&obj2->refCount);
    }
    self->ptr = obj2;
    self->unk10 = rdx;
    return self;
}
}   // namespace f4m_140287810

// @f4 0x140287930
// BSNavmeshObstacleCoverDataArray::BSNavmeshObstacleCoverDataArray
namespace f4m_140287940 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10 k10;
	unsigned int u18;
};
void BSTArrayHeapAllocator_ctor(Object* apThis);
void BSTArrayBase_ctor(void* apThis);

Object* BSNavmeshObstacleCoverDataArray_ctor(Object* apThis)
{
	BSTArrayHeapAllocator_ctor(apThis);
	BSTArrayBase_ctor(&apThis->k10);
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_140287940

// @f4 0x140287990
// BSTArray<NiPointer<BSNavmeshObstacleCoverData>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<BSNavmeshObstacleCoverData>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1402879a0 {
struct RefBase_1402879a0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1402879a0 { RefBase_1402879a0* obj; };

struct ScrapArr_1402879a0 {
    Elem_1402879a0* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1402879a0::BSTArray_dtor() {
    Elem_1402879a0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_1402879a0

// @f4 0x140287a00
// BSTArrayRefCounted<NiPointer<BSNavmeshObstacleCoverData>,BSTArrayHeapAllocator>::~BSTArrayRefCounted<NiPointer<BSNavmeshObstacleCoverData>,BSTArrayHeapAllocator>   bstarrayptr.h:62
namespace f4m_140287a10 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class BSNavmeshObstacleCoverData
{
public:
    virtual ~BSNavmeshObstacleCoverData();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

class NiPointer_BSNavmeshObstacleCoverData
{
public:
    ~NiPointer_BSNavmeshObstacleCoverData() throw()
    {
        BSNavmeshObstacleCoverData* p = object;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->DeleteThis();
    }
    BSNavmeshObstacleCoverData* object;
};

// Stand-in for the BSTArray base (destructor BSTArray_dtor).
class BSTArray_FUN_1402879a0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~BSTArray_FUN_1402879a0() throw();
};

class BSTArrayRefCounted_NiPointer_BSNavmeshObstacleCoverData : public BSTArray_FUN_1402879a0
{
public:
    // src: PC_PDB_2019 0x140287a10
    ~BSTArrayRefCounted_NiPointer_BSNavmeshObstacleCoverData() throw();

    uint32_t m_uiRefCount;      // 0x18
};

BSTArrayRefCounted_NiPointer_BSNavmeshObstacleCoverData::~BSTArrayRefCounted_NiPointer_BSNavmeshObstacleCoverData() throw()
{
    NiPointer_BSNavmeshObstacleCoverData* data = (NiPointer_BSNavmeshObstacleCoverData*)this->data;
    if (data)
    {
        uint32_t count = size;
        NiPointer_BSNavmeshObstacleCoverData* it = data;
        if (count)
        {
            size_t n = count;
            do
            {
                it->~NiPointer_BSNavmeshObstacleCoverData();
                ++it;
                --n;
            } while (n);
        }
        Deallocate();
        size = 0;
    }
}
}   // namespace f4m_140287a10

// @f4 0x140287ae0
// BSTScatterTableDefaultKVStorage<BSFixedString,NiPointer<BSNavmeshObstacleCoverDataArray> >::~BSTScatterTableDefaultKVStorage<BSFixedString,NiPointer<BSNavmeshObstacleCoverDataArray> >
namespace f4m_140287af0 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Ref-counted block; the count word sits at +0x18.
struct RefCountedBlock_140287af0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    volatile long value;
};

// Object holding the block pointer at +8.
struct BlockHolder_140287af0
{
    void* unk00;
    RefCountedBlock_140287af0* block;
};

void BSTArrayRefCounted_dtor(RefCountedBlock_140287af0* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);
void BSFixedString_dtor(void* field);

// Drops the held block, then destroys the string field the holder starts with.
void BSTScatterTableDefaultKVStorage_dtor(BlockHolder_140287af0* holder)
{
    {
        RefCountedBlock_140287af0* object = holder->block;
        if (object != nullptr && _InterlockedDecrement(&object->value) == 0)
        {
            BSTArrayRefCounted_dtor(object);

            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

            MemoryManager_Deallocate(&DAT_1438cc980, object, false);
        }
    }

    BSFixedString_dtor(holder);
}
}   // namespace f4m_140287af0

// @f4 0x140287b50
// BSTScatterTableEntry<BSFixedString,NiPointer<BSNavmeshObstacleCoverDataArray>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFixedString,NiPointer<BSNavmeshObstacleCoverDataArray>,BSTScatte   bstscattertable.h:73
namespace f4m_140287b60 {
extern "C" void BSTArrayRefCounted_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void BSFixedString_dtor(void* self);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_140287b60 {
    uint8_t unk00[0x18];
    volatile long refCount;
};

struct Cls_140287b60 {
    uint8_t unk00[8];
    RefCounted_140287b60* unk08;
    uint64_t unk10;
};

extern "C" void BSTScatterTableEntry_dtor(Cls_140287b60* self)
{
    RefCounted_140287b60* rbx = self->unk08;
    self->unk10 = 0;
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            BSTArrayRefCounted_dtor(rbx);
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
        }
    }
    BSFixedString_dtor(self);
}
}   // namespace f4m_140287b60

// @f4 0x140287c10
// NiPointer<BSNavmeshObstacleCoverDataArray>::~NiPointer<BSNavmeshObstacleCoverDataArray>   nismartpointer.h:119
namespace f4m_140287c20 {
extern "C" void BSTArrayRefCounted_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140287c20 {
    void* ptr;
};

struct RefCounted_140287c20 {
    uint8_t unk00[0x18];
    volatile long refCount;
};

extern "C" void NiPointer_dtor(Cls_140287c20* self)
{
    RefCounted_140287c20* obj = static_cast<RefCounted_140287c20*>(self->ptr);
    if (obj == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&obj->refCount) != 0) {
        return;
    }
    BSTArrayRefCounted_dtor(obj);
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, obj, false);
}
}   // namespace f4m_140287c20

// @f4 0x140287c90
// NiPointer<BSNavmeshObstacleCoverDataArray>::operator=   nismartpointer.h:143
namespace f4m_140287ca0 {
extern "C" void BSTArrayRefCounted_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140287ca0 {
    void* ptr;
};

struct RefObj_140287ca0 {
    uint8_t unk00[0x18];
    volatile long refCount;
};

extern "C" Cls_140287ca0* NiPointer_op_assign(Cls_140287ca0* self, Cls_140287ca0* other)
{
    RefObj_140287ca0* oldPtr = static_cast<RefObj_140287ca0*>(self->ptr);
    RefObj_140287ca0* newPtr = static_cast<RefObj_140287ca0*>(other->ptr);
    if (oldPtr != newPtr) {
        if (newPtr != nullptr) {
            _InterlockedIncrement(&newPtr->refCount);
        }
        self->ptr = newPtr;
        if (oldPtr != nullptr) {
            if (_InterlockedDecrement(&oldPtr->refCount) == 0) {
                BSTArrayRefCounted_dtor(oldPtr);
                if (DAT_1438cce00 != 2U) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(&DAT_1438cc980, oldPtr, false);
            }
        }
    }
    return self;
}
}   // namespace f4m_140287ca0

// @f4 0x140287d10
// NiPointer<BSNavmeshObstacleCoverDataArray>::operator=   nismartpointer.h:155
namespace f4m_140287d20 {
struct ArrayItem;
struct ItemArray
{
    ArrayItem** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;
};

struct SharedArray : ItemArray
{
    long references;
};

struct ArrayPointer
{
    SharedArray* array;

    ArrayPointer& NiPointer_op_assign_2(SharedArray* replacement);
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSTArrayRefCounted_dtor(SharedArray* array);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

ArrayPointer& ArrayPointer::NiPointer_op_assign_2(SharedArray* replacement)
{
    SharedArray* previous = array;
    if (previous != replacement)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->references);
        array = replacement;
        if (previous && _InterlockedDecrement(&previous->references) == 0)
        {
            BSTArrayRefCounted_dtor(previous);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, previous, false);
        }
    }
    return *this;
}
}   // namespace f4m_140287d20

// @f4 0x140287dc0
// BSTArrayRefCounted<NiPointer<BSNavmeshObstacleCoverData>,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_140287dd0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSTArrayRefCounted_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSTArrayRefCounted_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSTArrayRefCounted_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140287dd0

// @f4 0x140287e20
// BSTScatterTableEntry<BSFixedString,NiPointer<BSNavmeshObstacleCoverDataArray>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140287e30 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSTScatterTableEntry_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSTScatterTableEntry_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSTScatterTableEntry_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140287e30

// @f4 0x140287e80
// NiPointer<BSNavmeshObstacleCoverData>::`scalar deleting destructor'
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_140287e90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** NiPointer_scalar_deleting_destructor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140287e90
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x140287ef0
// BSPathingStreamRead::`scalar deleting destructor'
namespace f4m_140287f00 {
struct BSPathingStreamReadVTable;
struct BSPathingStreamRead
{
    const BSPathingStreamReadVTable* vtable;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const BSPathingStreamReadVTable DAT_142c69b38;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

BSPathingStreamRead* BSPathingStreamRead_scalar_deleting_destructor(BSPathingStreamRead* object, uint32_t deletionFlags)
{
    object->vtable = &DAT_142c69b38;
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140287f00

// @f4 0x140287f40
// NavMeshObstacleCoverManager::`scalar deleting destructor'
namespace f4m_140287f50 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    unsigned char m28; // +0x28
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c698d8[];
extern unsigned char DAT_1438cc980[];
void* TESForm_dtor(void*);
void* BSTScatterTableBase_KillTable(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_NoOpFunctor_2();
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* NavMeshObstacleCoverManager_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142c698d8;
    BSTScatterTableBase_KillTable(&apArg1->m28, BSTScatterTableKernel_NoOpFunctor_2, 0);
    BSTScatterTableBase_KillTable(&apArg1->m28, BSTScatterTableKernel_NoOpFunctor_2, 1);
    TESForm_dtor(apArg1);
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
}   // namespace f4m_140287f50

// @f4 0x140287fe0
// PathingStreamMasterFileRead::`scalar deleting destructor'
namespace f4m_140287ff0 {
// PathingStreamMasterFileRead_scalar_deleting_destructor: PathingStreamMasterFileRead, virtual function slot 16 (the deleting
// destructor). Unwinds to the BSPathingStreamRead base, then returns the object to its pool
// when bit 0 of a_flags asks for it, setting the pool up first if needed.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead() {}
};

class PathingStreamMasterFileRead : public BSPathingStreamRead
{
public:
    PathingStreamMasterFileRead* PathingStreamMasterFileRead_scalar_deleting_destructor(unsigned int a_flags);
};

PathingStreamMasterFileRead* PathingStreamMasterFileRead::PathingStreamMasterFileRead_scalar_deleting_destructor(unsigned int a_flags)
{
    this->BSPathingStreamRead::~BSPathingStreamRead();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140287ff0

// @f4 0x140288050
// BSTArray<NiPointer<BSNavmeshObstacleCoverData>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140288060 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_140288060

// @f4 0x140288090
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,NiPointer<BSNavmeshObstacleCoverDataArray>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1402880a0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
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

// BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>>: one slot of the hash table.
struct BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntry {
    void* key;
    void* value;
    BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>>>
struct BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntry), 0, false);
}
}   // namespace f4m_1402880a0

// @f4 0x1402880e0
// BSTArray<NiPointer<BSNavmeshObstacleCoverData>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1402880f0 {
struct RefBase_1402880f0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_1402880f0 {
    RefBase_1402880f0* obj;
};
struct Elem16_1402880f0 {
    RefBase_1402880f0* obj;
    uint64_t unk08;
};

struct ScrapArr_1402880f0 {
    Elem8_1402880f0* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1402880f0::BSTArray_Clear(bool freeMem) {
    Elem8_1402880f0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402880f0

// @f4 0x1402881f0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,NiPointer<BSNavmeshObstacleCoverDataArray>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140288200 {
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
}   // namespace f4m_140288200

// @f4 0x140288230
// BSTArrayRefCounted<NiPointer<BSNavmeshObstacleCoverData>,BSTArrayHeapAllocator>::DecRefCount   bstarrayptr.h:95
namespace f4m_140288240 {
extern "C" void BSTArrayRefCounted_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140288240 {
    uint8_t unk00[0x18];
    volatile long refCount;
};

extern "C" void BSTArrayRefCounted_DecRefCount(Cls_140288240* self)
{
    if (_InterlockedDecrement(&self->refCount) == 0 && self != nullptr) {
        BSTArrayRefCounted_dtor(self);
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
}
}   // namespace f4m_140288240

// @f4 0x1402882a0
// BSTArray<NiPointer<BSNavmeshObstacleCoverData>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1402882b0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1402882b0

// @f4 0x140288310
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPointer<BSNavmeshObstacleCoverDataArray>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeap   bstscattertable.h:301
namespace f4m_140288320 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140288320

// @f4 0x140288370
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiPointer<BSNavmeshObstacleCoverDataArray>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAl   bstscattertable.h:1133
namespace f4m_140288380 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void NiPointer_op_assign(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        NiPointer_op_assign(destination, &found->value);
    return result;
}
}   // namespace f4m_140288380

// @f4 0x140288420
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPointer<BSNavmeshObstacleCoverDataArray>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeap   bstscattertable.h:236
namespace f4m_140288430 {
// BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>>: one slot of the hash table.
struct BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntry {
    void* key;
    void* value;
    BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values NiPointer<BSNavmeshObstacleCoverDataArray>: the counts of a hash table.
struct BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntry* BSTScatterTableKernel_GetNewEntry(BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntry* BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntryKernel::BSTScatterTableKernel_GetNewEntry(BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntry* entries)
{
    BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntry* entry = nullptr;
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
}   // namespace f4m_140288430

// @f4 0x140288500
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPointer<BSNavmeshObstacleCoverDataArray>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeap   bstscattertable.h:148
namespace f4m_140288510 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_140288510

// @f4 0x140288560
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiPointer<BSNavmeshObstacleCoverDataArray>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAl   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140288570 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_2(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140288570
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140288690
// NiPointer<BSNavmeshObstacleCoverDataArray>::Release   nismartpointer.h:82
namespace f4m_1402886a0 {
struct MemoryManager;
struct ObjectCollection;
struct ReferencedObject;
struct ObjectArray
{
    ReferencedObject** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t size;
};
struct ReferencedArray
{
    ObjectArray objects;
    long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSTArrayRefCounted_dtor(ReferencedArray* array);

void NiPointer_Release(ObjectCollection* collection, ReferencedArray* array)
{
    if (array && _InterlockedDecrement(&array->referenceCount) == 0)
    {
        BSTArrayRefCounted_dtor(array);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, array, false);
    }
}
}   // namespace f4m_1402886a0

// @f4 0x1402886f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPointer<BSNavmeshObstacleCoverDataArray>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeap   bstscattertable.h:370
namespace f4m_140288700 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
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
}   // namespace f4m_140288700

// @f4 0x140288840
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiPointer<BSNavmeshObstacleCoverDataArray>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAl   bstscattertable.h:1077
namespace f4m_140288850 {
struct HashMap_140288850
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140288850* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_140288850* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_140288850* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140288850

// @f4 0x1429bf3f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429bf400 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429bf400

// @f4 0x1429bf400
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429bf410 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429bf410

// @f4 0x1429bf410
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429bf420 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429bf420

// @f4 0x1429bf420
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429bf430 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429bf430

// @f4 0x1429bf440
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429bf450 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e1bc4;
extern "C" float DAT_1458e1bc8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e1bc4 = v;
    DAT_1458e1bc8 = v;
}
}   // namespace f4m_1429bf450

// @f4 0x1429bf470
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429bf480 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e1bb4;
extern "C" float DAT_1458e1bb8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e1bb4 = v;
    DAT_1458e1bb8 = v;
}
}   // namespace f4m_1429bf480

// @f4 0x142b61bd0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b61be0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b61be0

// @f4 0x142b61be0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b61bf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b61bf0
