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

// @f4 0x142b61be0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b61bf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b61bf0
