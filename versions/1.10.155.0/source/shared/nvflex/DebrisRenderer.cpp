#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140266150
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140266160 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140266160

// @f4 0x140266170
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140266180 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140266180

// @f4 0x1402661b0
// NVFlex::DebrisRenderer::DebrisRenderer   debrisrenderer.cpp:38
namespace f4m_1402661c0 {
// NiRefObject vtable.  src: RTTI (??_7NiRefObject@@6B@)
extern "C" char DAT_142c4cc38[];

// DebrisRenderer vtable.  src: RTTI (??_7DebrisRenderer@NVFlex@@6B@)
extern "C" char DAT_142c678f0[];

// The renderer's data table.  src: reasoned name
extern "C" char DAT_1436de2b8[];

// The global live-object counter.  src: reasoned name
extern "C" volatile long NiRefObject_ms_uiObjects;

#pragma pack(push, 4)
// The debris renderer.  src: RTTI (DebrisRenderer@NVFlex)
struct DebrisRenderer {
    void* m_pVTable;        // +0x00
    uint32_t m_uField08;    // +0x08
    uint8_t m_pad00c[0x10];
    uint64_t m_uField1c;    // +0x1c
    uint32_t m_uField24;    // +0x24
    void* m_pField28;       // +0x28
    uint8_t m_pad030[8];
    uint64_t m_uField38;    // +0x38
    void* m_pField40;       // +0x40
};
#pragma pack(pop)

// Constructs the debris renderer.  src: RTTI (DebrisRenderer@NVFlex)
DebrisRenderer* NVFlex_DebrisRenderer_ctor(DebrisRenderer* self, void* pArg)
{
    void** pVTable = &self->m_pVTable;
    *pVTable = DAT_142c4cc38;
    self->m_uField08 = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);

    *pVTable = DAT_142c678f0;
    self->m_uField1c = 0;

    void** pField28 = &self->m_pField28;
    *pField28 = DAT_1436de2b8;

    self->m_uField24 = 0;
    self->m_uField38 = 0;
    self->m_pField40 = pArg;
    return self;
}
}   // namespace f4m_1402661c0

// @f4 0x140266200
// NVFlex::DebrisRenderer::~DebrisRenderer   debrisrenderer.cpp:45
namespace f4m_140266210 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};

extern unsigned char g_142c4cc38[];
extern unsigned char g_142c678f0[];
extern unsigned char g_1436de2a8[];
extern unsigned char g_1438cc980[];
extern unsigned char g_1438cce00[];
extern unsigned char g_1458d0aa8[];
extern unsigned char g_145ac64f0[];
extern unsigned char g_145c08e70[];
void BSTScatterTableBase_dtor(__int64);
void TaskQueueInterface_QueueNodeDetach(__int64, __int64);
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);
void BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(__int64, __int64);

__int64 NVFlex_DebrisRenderer_dtor(__int64 a0)
{
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    unsigned int v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1026;
    __int64 v1027;
    __int64 v1041;
    __int64 v1056;
    __int64 v1058;
    __int64 v1059;
    __int64 v1073;
    unsigned int v1074;
    __int64 v1075;
    __int64 v1091;
    __int64 v1105;
    __int64 t11;
    int t13;
    __int64 t24;
    v1005 = (__int64)((__int64)g_142c678f0);
    v1006 = (__int64)((__int64)(a0));
    *(__int64*)((char*)((__int64)(a0))) = (__int64)(v1005);
    if ((unsigned char)(*(unsigned char*)g_1436de2a8) == (unsigned char)0) {
        v1007 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 56));
        v1008 = (unsigned int)((unsigned int)0);
        if (v1007 != (__int64)0) {
            v1009 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 28));
            if (v1009 != (unsigned int)0) {
                v1010 = (__int64)(v1007 + (__int64)8);
                do {
                    v1009 = (unsigned int)(v1009 - (unsigned int)1);
                    if ((__int64)*(__int64*)((char*)(v1010) + 8) != v1008) {
                        v1011 = (__int64)((__int64)(*(__int64*)g_1458d0aa8));
                        if (v1011 != (__int64)0) {
                            v1012 = (__int64)(*(__int64*)((char*)(v1010)));
                            BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject((__int64)(v1011), (__int64)(v1012));
                        }
                        v1026 = (__int64)(*(__int64*)((char*)(v1010)));
                        v1027 = (__int64)((__int64)(*(__int64*)g_145ac64f0));
                        TaskQueueInterface_QueueNodeDetach((__int64)(v1027), (__int64)(v1026));
                        v1041 = (__int64)(*(__int64*)((char*)(v1010)));
                        *(__int64*)((char*)(v1010) + 8) = (__int64)(v1008);
                        if (v1041 != (__int64)0) {
                            t11 = (__int64)((__int64)&*(int*)((char*)(v1041) + 8));
                            t13 = (int)_InterlockedDecrement((long*)(t11));
                            if (t13 == (int)0) {
                                (*(__int64*)((char*)(v1041)));
                                ((vc0*)(v1041))->s1();
                            }
                        }
                    }
                    v1010 = (__int64)(v1010 + (__int64)24);
                } while (v1009 != (unsigned int)0);
            }
            v1056 = (__int64)(*(__int64*)((char*)(v1006) + 56));
            if ((int)(*(int*)g_1438cce00) != (int)2) {
                v1058 = (__int64)((__int64)g_1438cce00);
                v1059 = (__int64)((__int64)g_1438cc980);
                MemoryManager_UpdateInitState((__int64)(v1059), (__int64)(v1058));
            }
            v1073 = (__int64)((__int64)g_1438cc980);
            v1074 = (unsigned int)((unsigned int)0);
            v1075 = (__int64)(v1056);
            MemoryManager_Deallocate((__int64)(v1073), (__int64)(v1075), (int)((int)(v1074)));
            *(int*)((char*)(v1006) + 28) = (int)((unsigned int)(v1008));
            *(__int64*)((char*)(v1006) + 56) = (__int64)(v1008);
        } else {
            *(int*)((char*)((__int64)(a0)) + 28) = (int)((unsigned int)(v1008));
        }
        *(int*)((char*)(v1006) + 32) = (int)0;
        *(int*)((char*)(v1006) + 36) = (int)0;
    }
    v1091 = (__int64)(v1006 + (__int64)24);
    BSTScatterTableBase_dtor((__int64)(v1091));
    v1105 = (__int64)((__int64)g_142c4cc38);
    *(__int64*)((char*)(v1006)) = (__int64)(v1105);
    t24 = (__int64)((__int64)g_145c08e70);
    _InterlockedDecrement((long*)(t24));
    return (__int64)(v1105);
}
}   // namespace f4m_140266210

// @f4 0x140266320
// NVFlex::DebrisRenderer::BeginUpdateDebris   debrisrenderer.cpp:63
namespace f4m_140266330 {
// Does nothing (an empty override or callback).
void NVFlex_DebrisRenderer_BeginUpdateDebris()
{
}
}   // namespace f4m_140266330

// @f4 0x140266750
// NVFlex::DebrisRenderer::RemoveDebris   debrisrenderer.cpp:121
namespace f4m_140266760 {
struct RuntimeType
{
    const char* name;
    const RuntimeType* parent;
};

struct SceneObject
{
    virtual void Destroy();
    virtual void Delete();
    virtual const RuntimeType* GetType() const;
};

struct ObjectEvent
{
    void* source;
    void* target;
    void* eventData;
    uint64_t eventId;
    uint64_t eventFlags;
    SceneObject* object;
};

extern const RuntimeType NVFlex_DebrisNode_ms_RTTI;
void NVFlex_DebrisNode_DetachRigidBody(SceneObject* object, ObjectEvent* event);

void NVFlex_DebrisRenderer_RemoveDebris(void*, ObjectEvent* event)
{
    SceneObject* object = event->object;
    if (object)
    {
        for (const RuntimeType* type = object->GetType(); type; type = type->parent)
        {
            if (type == &NVFlex_DebrisNode_ms_RTTI)
            {
                NVFlex_DebrisNode_DetachRigidBody(object, event);
                break;
            }
        }
    }
}
}   // namespace f4m_140266760

// @f4 0x1402667c0
// NVFlex::DebrisRenderer::EndUpdateDebris   debrisrenderer.cpp:134
namespace f4m_1402667d0 {
// Does nothing (an empty override or callback).
void NVFlex_DebrisRenderer_EndUpdateDebris()
{
}
}   // namespace f4m_1402667d0

// @f4 0x1402667d0
// <lambda_3633d3082a0964abb218fd7c28359367>::operator()   debrisrenderer.cpp:49
namespace f4m_1402667e0 {
struct Arg2;

struct Arg2
{
	unsigned __int64 u0;
};

extern unsigned __int64 DAT_1458d0aa8;
extern unsigned __int64 TaskQueueInterface_pInstance;
void BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(unsigned __int64, unsigned __int64);
void TaskQueueInterface_QueueNodeDetach(unsigned __int64, unsigned __int64);

void lambda_3633d308_op_call(void*, void*, Arg2* apArg2)
{
	unsigned __int64 v0 = DAT_1458d0aa8;
	if (v0)
	{
	BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(v0, apArg2->u0);
	}
	TaskQueueInterface_QueueNodeDetach(TaskQueueInterface_pInstance, apArg2->u0);
}
}   // namespace f4m_1402667e0

// @f4 0x140266810
// <lambda_3633d3082a0964abb218fd7c28359367>::<helper_func_cdecl>   debrisrenderer.cpp:55
namespace f4m_140266820 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

extern unsigned __int64 DAT_1458d0aa8;
extern unsigned __int64 TaskQueueInterface_pInstance;
void BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(unsigned __int64, unsigned __int64);
void TaskQueueInterface_QueueNodeDetach(unsigned __int64, unsigned __int64);

void lambda_3633d308(void*, Arg1* apArg1)
{
	unsigned __int64 v0 = DAT_1458d0aa8;
	if (v0)
	{
	BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(v0, apArg1->u0);
	}
	TaskQueueInterface_QueueNodeDetach(TaskQueueInterface_pInstance, apArg1->u0);
}
}   // namespace f4m_140266820

// @f4 0x140266870
// <lambda_ecd9c526633ab79f1b709490489c75bc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140266880 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_ecd9c526_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140266880

// @f4 0x1402668f0
// <lambda_94c1c25ff3560830a9613aecb1168b45>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140266900 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_94c1c25f_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140266900

// @f4 0x140266980
// <lambda_39a0dd81eea2aa4f6857cb3706af2e3a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140266990 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_39a0dd81_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140266990

// @f4 0x1402669d0
// <lambda_39a0dd81eea2aa4f6857cb3706af2e3a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402669e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_39a0dd81(ManagedObject* const& object)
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
}   // namespace f4m_1402669e0

// @f4 0x140266a50
// <lambda_ce260b4f2b2f75f82af3ecfc1fb15d8d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140266a60 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_ce260b4f_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140266a60

// @f4 0x140266a70
// <lambda_ce260b4f2b2f75f82af3ecfc1fb15d8d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140266a80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_ce260b4f(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140266a80

// @f4 0x140266ae0
// BSCRC32::CRC<TESObjectCELL *>   bscrc32.h:107
namespace f4m_140266af0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140266af0

// @f4 0x140266b00
// BSCRC32::CRC<TESObjectCELL *>   bscrc32.h:96
namespace f4m_140266b10 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_140266b10

// @f4 0x140266b40
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectCELL *>,BSTScatterTableHeapAllocator   bstscattertable.h:342
namespace f4m_140266b50 {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

struct RefPtr_140266b50
{
    NiRefObject* object;

    RefPtr_140266b50& operator=(NiRefObject* rhs)
    {
        NiRefObject* old = object;
        if (old != rhs)
        {
            if (rhs)
                _InterlockedIncrement(&rhs->refCount);
            object = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

struct HashEntry
{
    unsigned __int64 key;
    NiRefObject* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad0;
    unsigned int capacity;
    unsigned __int64 free;
    HashEntry* eol;

    bool Get(HashEntry* entries, unsigned int hash, const unsigned __int64* key, RefPtr_140266b50& out);
};

bool HashTable::Get(HashEntry* entries, unsigned int hash, const unsigned __int64* key, RefPtr_140266b50& out)
{
    HashEntry* found = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (capacity - 1)];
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
            } while (entry && entry != eol);
        }
    }
    bool result = found != 0;
    if (result)
        out = found->value;
    return result;
}
}   // namespace f4m_140266b50

// @f4 0x140266be0
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectCELL *>,BSTScatterTableHeapAllocator<B   bstscattertable.h:962
namespace f4m_140266bf0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

class SharedObject {
public:
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Entry {
    void* key;
    SharedObject* shared;
    void* data;
};

typedef void (*EntryCallback)(Entry*, SharedObject**);

class EntryTable {
public:
    void BSTScatterTableBase_KillTable(EntryCallback callback, bool freeMemory);

    uint32_t pad0;
    uint32_t count;
    uint32_t used;
    uint32_t used2;
    char pad10[0x10];
    Entry* entries;
};

void EntryTable::BSTScatterTableBase_KillTable(EntryCallback callback, bool freeMemory)
{
    Entry* e = entries;
    if (e) {
        uint32_t i = count;
        if (i) {
            do {
                --i;
                if (e->data != 0) {
                    callback(e, &e->shared);
                    SharedObject* s = e->shared;
                    e->data = 0;
                    if (s && AtomicDecrement(&s->refCount) == 0)
                        s->DeleteThis();
                }
                ++e;
            } while (i != 0);
        }
        if (freeMemory) {
            Entry* block = entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(block, false);
            count = 0;
            entries = 0;
        }
    } else {
        count = 0;
    }
    uint32_t c = count;
    used = c;
    used2 = c;
}
}   // namespace f4m_140266bf0

// @f4 0x140266cb0
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectCELL *>,BSTScatterTableHeapAllocator<B   bstscattertable.h:962
namespace f4m_140266cc0 {
class MemoryManager;
class NiAVObject;
namespace BSPrecomputedVisibility {
class MultiCellVisibilityData;
}
void BSTScatterTableBase_KillTable_2(int64_t a1,uint64_t a2,char a3);
namespace BSPrecomputedVisibility {
class MultiCellVisibilityData {
public:
    void UnregisterDynamicObject(NiAVObject *);
};
}
class MemoryManager {
    friend void BSTScatterTableBase_KillTable_2(int64_t a1,uint64_t a2,char a3);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint8_t * DAT_1458d0aa8;
extern uint8_t * TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueNodeDetach(uint8_t *, uint8_t *);

inline uint32_t decref_21(int64_t * v1, int64_t * v2)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v2 + 8))(v2);
    }
    return count;
}

void BSTScatterTableBase_KillTable_2(int64_t a1,uint64_t a2,char a3)
{
    int64_t *v1;
    int64_t *v2;
    uint8_t *v3;
    int64_t *v4;
    int v5;

    if (*(int64_t *)(a1 + 0x20) != 0) {
        v5 = *(int *)(a1 + 4);
        if (v5 != 0) {
            v4 = (int64_t *)(*(int64_t *)(a1 + 0x20) + 8);
            do {
                v5 = v5 + -1;
                if (v4[1] != 0) {
                    if (DAT_1458d0aa8 != (uint8_t *)0x0) {
                        ((BSPrecomputedVisibility::MultiCellVisibilityData *)(DAT_1458d0aa8))->UnregisterDynamicObject((NiAVObject *)((uint8_t *)*v4));
                    }
                    TaskQueueInterface_QueueNodeDetach(TaskQueueInterface_pInstance,(uint8_t *)*v4);
                    v2 = (int64_t *)*v4;
                    v4[1] = 0;
                    if (v2 != (int64_t *)0x0) {
                        v1 = v2 + 1;
                        decref_21(v1, v2);
                    }
                }
                v4 = v4 + 3;
            } while (v5 != 0);
        }
        if (a3 != '\0') {
            v3 = *(uint8_t **)(a1 + 0x20);
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(v3), false);
            *(uint32_t *)(a1 + 4) = 0;
            *(uint64_t *)(a1 + 0x20) = 0;
        }
    }
    else {
        *(uint32_t *)(a1 + 4) = 0;
    }
    *(uint32_t *)(a1 + 8) = *(uint32_t *)(a1 + 4);
    *(uint32_t *)(a1 + 0xc) = *(uint32_t *)(a1 + 4);
    return;
}
}   // namespace f4m_140266cc0

// @f4 0x140266d90
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectCELL *>,BSTScatterTableHeapAllocator   bstscattertable.h:438
namespace f4m_140266da0 {
struct NiRefObj_1402645c0 {
    virtual ~NiRefObj_1402645c0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_1402645c0 {
    NiRefObj_1402645c0* ptr;

    __forceinline NiPtr_1402645c0& operator=(const NiPtr_1402645c0& other) {
        NiRefObj_1402645c0* old = ptr;
        NiRefObj_1402645c0* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr_1402645c0(const NiPtr_1402645c0& other) : ptr(other.ptr) {
        NiRefObj_1402645c0* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_1402645c0 {
    uint64_t key;
    NiPtr_1402645c0 value;
    ScatterEntry_1402645c0* next;

    ScatterEntry_1402645c0(const uint64_t& newKey, const NiPtr_1402645c0& newValue, ScatterEntry_1402645c0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1402645c0;
extern ScatterEntry_1402645c0* BSTScatterTableKernel_GetNewEntry(ScatterTable_1402645c0* table, ScatterEntry_1402645c0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1402645c0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1402645c0* sentinel;

    bool BSTScatterTableKernel_SetAt(ScatterEntry_1402645c0* entries, uint32_t hash, const uint64_t* key, const NiPtr_1402645c0* value);
};

// src: PC_PDB_2019 0x1402645c0
bool ScatterTable_1402645c0::BSTScatterTableKernel_SetAt(ScatterEntry_1402645c0* entries, uint32_t hash, const uint64_t* key, const NiPtr_1402645c0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1402645c0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1402645c0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1402645c0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1402645c0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1402645c0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1402645c0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1402645c0), entry, sizeof(ScatterEntry_1402645c0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1402645c0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140266da0

// @f4 0x140266f60
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectCELL *>,BSTScatterTableHeapAllocator<B   bstscattertable.h:1058
namespace f4m_140266f70 {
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
}   // namespace f4m_140266f70

// @f4 0x140267160
// SettingT<INIPrefSettingCollection>::SettingT<INIPrefSettingCollection>   setting.h:1016
namespace f4m_140267170 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(Object*);
};

extern Object2* SettingT_pCollection;
extern __declspec(thread) int etMemContextS;
extern unsigned char DAT_142c556f0[];
void SettingT_InitCollection();

Object* SettingT_ctor(Object* apID, void* abValue, unsigned char apArg1)
{
    apID->m10 = abValue;
    apID->m8 = 0;
    (*(unsigned char*)&apID->m8) = apArg1;
    apID->m0 = DAT_142c556f0;
    int value = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->vf1(apID);
    etMemContextS = value;
    return apID;
}
}   // namespace f4m_140267170

// @f4 0x140267220
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectCELL *>,BSTScatterTableHeapAllocator<B   bstscattertable.h:1024
namespace f4m_140267230 {
// addr: 0x140364e60
// src: reasoned from PC_PDB_2019 0x140364e60 (BSTScatterTableBase destructor, BSGeometry to NiPointer of BSFadeNode)

// src: reasoned from PC_PDB_2019 0x140364e60
class RefObj_140364e60
{
public:
    virtual ~RefObj_140364e60();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Entry_140364e60
{
    void* key;
    RefObj_140364e60* value;
    Entry_140364e60* pNext;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Table_140364e60
{
    unsigned int m_unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    unsigned long long m_unk10;
    unsigned long long m_unk18;
    Entry_140364e60* pTable;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
void BSTScatterTableKernel_NoOpFunctor(Entry_140364e60* apEntry, RefObj_140364e60** apValue);
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);
void MemoryManager_Deallocate(char* apMgr, void* apMemory, bool abAligned);

// src: reasoned from PC_PDB_2019 0x140364e60
void BSTScatterTableBase_dtor(Table_140364e60* apThis)
{
    if (apThis->pTable)
    {
        Entry_140364e60* pEntry = apThis->pTable;
        for (unsigned int i = apThis->uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor(pEntry, &pEntry->value);
                RefObj_140364e60* pObj = pEntry->value;
                pEntry->pNext = 0;
                if (pObj)
                {
                    long count = _InterlockedDecrement(&pObj->m_uiRefCount);
                    if (count == 0)
                        pObj->DeleteThis();
                }
            }
            ++pEntry;
        }
        pEntry = apThis->pTable;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, pEntry, false);
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->pTable = 0;
        apThis->uiLastFree = 0;
    }
    else
    {
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->uiLastFree = 0;
    }
}
}   // namespace f4m_140267230

// @f4 0x140267380
// NiPointer<NVFlex::DebrisNode>::operator=   nismartpointer.h:143
namespace f4m_140267390 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_140267390

// @f4 0x1402673c0
// NiPointer<NVFlex::DebrisNode>::operator=   nismartpointer.h:155
namespace f4m_1402673d0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1402673d0

// @f4 0x140267440
// BSTScatterTableEntry<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140267450 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* initFence);
void MemoryManager_Deallocate(unsigned char* cbuffer, void* block, bool aligned);

class TESObjectCELL;

namespace NVFlex {
struct DebrisNode {
    virtual void dtr_NiRefObject(); // vtable slot 0
    virtual void DeleteThis();      // vtable slot 1
    volatile long m_uiRefCount;     // offset 8
};
} // namespace NVFlex

template <class T>
struct NiPointer {
    T* m_pObject;
};

template <class TKey, class TValue>
struct BSTScatterTableDefaultKVStorage {
    TKey Key;
    TValue Value;
};

template <class TKey, class TValue, template <class, class> class TStorage>
struct BSTScatterTableEntry : TStorage<TKey, TValue> {
    BSTScatterTableEntry* pNext;
};

typedef NiPointer<NVFlex::DebrisNode> DebrisNodePointer;
typedef BSTScatterTableDefaultKVStorage<TESObjectCELL*, DebrisNodePointer> DebrisNodeStorage;
typedef BSTScatterTableEntry<TESObjectCELL*, DebrisNodePointer, BSTScatterTableDefaultKVStorage> DebrisNodeEntry;

// BSTScatterTableEntry<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'  // src: PDB 1.10.155
DebrisNodeEntry* BSTScatterTableEntry_scalar_deleting_destructor(DebrisNodeEntry* entry, int flags)
{
    entry->pNext = nullptr;

    NVFlex::DebrisNode* object = entry->Value.m_pObject;
    if (object != nullptr && _InterlockedDecrement(&object->m_uiRefCount) == 0)
        object->DeleteThis();

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, entry, false);
    }

    return entry;
}
}   // namespace f4m_140267450

// @f4 0x1402674b0
// NVFlex::DebrisRenderer::`scalar deleting destructor'
namespace f4m_1402674c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void NVFlex_DebrisRenderer_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* NVFlex_DebrisRenderer_scalar_deleting_destructor(void* object, uint32_t flags)
{
    NVFlex_DebrisRenderer_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402674c0

// @f4 0x140267520
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140267530 {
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

// BSTScatterTableEntry<TESObjectCELL*, NiPointer<NVFlex::DebrisNode>>: one slot of the hash table.
struct TESObjectCELLNiPointerNVFlex_DebrisNodeEntry {
    void* key;
    void* value;
    TESObjectCELLNiPointerNVFlex_DebrisNodeEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL*, NiPointer<NVFlex::DebrisNode>>>
struct TESObjectCELLNiPointerNVFlex_DebrisNodeEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESObjectCELLNiPointerNVFlex_DebrisNodeEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(TESObjectCELLNiPointerNVFlex_DebrisNodeEntry), 0, false);
}
}   // namespace f4m_140267530

// @f4 0x1402675a0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1402675b0 {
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
}   // namespace f4m_1402675b0

// @f4 0x140267600
// TESObjectCELL::DynamicNode   tesobjectcell.h:1288
namespace f4m_140267610 {
uint64_t TESObjectCELL_Get3D();

uint64_t TESObjectCELL_DynamicNode()
{
    const uint64_t callResult1 = TESObjectCELL_Get3D();
    if (!(callResult1 == 0)) {
        const uint16_t value2 = *reinterpret_cast<const uint16_t*>(callResult1 + 0x132);
        if (!(static_cast<uint16_t>(4) >= value2)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x128);
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0x20);
            return value4;
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_140267610

// @f4 0x140267640
// BSTHashMapBase<BSTHashMapTraits<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTDefaultScatterTable<TESObjectCELL *,NiPointer<NVFlex::DebrisNode> > > >::GetAt   bsthashmap.h:211
namespace f4m_140267650 {
struct HashTable;

void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        return BSTScatterTableKernel_GetAt(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_140267650

// @f4 0x1402676a0
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectCELL *>,BSTScatterTableHeapAllocator   bstscattertable.h:301
namespace f4m_1402676b0 {
struct Entry_1402676b0
{
    uint64_t key;                     // 0x00
    void* value;                      // 0x08
    Entry_1402676b0* next;            // 0x10: null when the slot is empty
};

struct Table_1402676b0
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    char pad08[0x8];
    Entry_1402676b0* sentinel;        // 0x10
};

// Finds the entry for the key in the hashed bucket chain, or null.
Entry_1402676b0* BSTScatterTableKernel_GetAt_2(Table_1402676b0* table, Entry_1402676b0* entries, uint32_t hash, const uint64_t* key)
{
    Entry_1402676b0* result = 0;
    if (entries)
    {
        Entry_1402676b0* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1402676b0

// @f4 0x140267700
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectCELL *>,BSTScatterTableHeapAllocator<B   bstscattertable.h:1133
namespace f4m_140267710 {
struct MapEntry;
struct MapValue;

// Checksum of a 64-bit key.
void BSCRC32_GenerateCRC(uint32_t* checksum, uint64_t key, uint32_t seed);

// Hash map keyed by 64-bit values.
struct KeyedMap
{
    uint64_t reserved00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t growth;
    uint32_t reserved14;
    MapEntry* sentinel;
    MapEntry* entries;

    bool BSTScatterTableKernel_GetAt(MapEntry* table, uint32_t hash, const uint64_t& key, MapValue* value);
    bool BSTScatterTableBase_GetAtImpl(const uint64_t& key, MapValue* value);
};

// Inserts or replaces the value stored under key.
bool KeyedMap::BSTScatterTableBase_GetAtImpl(const uint64_t& key, MapValue* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return BSTScatterTableKernel_GetAt(entries, hash, key, value);
}
}   // namespace f4m_140267710

// @f4 0x140267760
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectCELL *>,BSTScatterTableHeapAllocator   bstscattertable.h:236
namespace f4m_140267770 {
// BSTScatterTableEntry<TESObjectCELL*, NiPointer<NVFlex::DebrisNode>>: one slot of the hash table.
struct TESObjectCELLNiPointerNVFlex_DebrisNodeEntry {
    void* key;
    void* value;
    TESObjectCELLNiPointerNVFlex_DebrisNodeEntry* next;
};

// BSTScatterTableKernel for keys TESObjectCELL* and values NiPointer<NVFlex::DebrisNode>: the counts of a hash table.
struct TESObjectCELLNiPointerNVFlex_DebrisNodeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESObjectCELLNiPointerNVFlex_DebrisNodeEntry* BSTScatterTableKernel_GetNewEntry(TESObjectCELLNiPointerNVFlex_DebrisNodeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESObjectCELLNiPointerNVFlex_DebrisNodeEntry* TESObjectCELLNiPointerNVFlex_DebrisNodeEntryKernel::BSTScatterTableKernel_GetNewEntry(TESObjectCELLNiPointerNVFlex_DebrisNodeEntry* entries)
{
    TESObjectCELLNiPointerNVFlex_DebrisNodeEntry* entry = nullptr;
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
}   // namespace f4m_140267770

// @f4 0x1402677c0
// BSTScatterTableDefaultHashPolicy<TESObjectCELL *>::Hash   bstscattertable.h:1634
namespace f4m_1402677d0 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_1402677d0

// @f4 0x140267850
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectCELL *>,BSTScatterTableHeapAllocator   bstscattertable.h:148
namespace f4m_140267860 {
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140267860

// @f4 0x140267860
// BSTScatterTableDefaultKVStorage<TESObjectCELL *,NiPointer<NVFlex::DebrisNode> >::QKey   bstscattertable.h:1615
namespace f4m_140267870 {
void* BSTScatterTableDefaultKVStorage_QKey(void* value)
{
    return value;
}
}   // namespace f4m_140267870

// @f4 0x140267870
// BSTScatterTableEntry<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140267880 {
void* BSTScatterTableEntry_QKey(void* value)
{
    return value;
}
}   // namespace f4m_140267880

// @f4 0x140267880
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectCELL *>,BSTScatterTableHeapAllocator   bstscattertable.h:163
namespace f4m_140267890 {
// src: reasoned name

extern unsigned char DAT_1436de2b8[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436de2b8;
}
}   // namespace f4m_140267890

// @f4 0x140267890
// BSTScatterTableDefaultKVStorage<TESObjectCELL *,NiPointer<NVFlex::DebrisNode> >::QValue   bstscattertable.h:1616
namespace f4m_1402678a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402678a0

// @f4 0x1402678a0
// BSTScatterTableEntry<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1402678b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402678b0

// @f4 0x1402678b0
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectCELL *>,BSTScatterTableHeapAllocator<B   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1402678c0 {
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
}   // namespace f4m_1402678c0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402679f0
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectCELL *>,BSTScatterTableHeapAllocator   bstscattertable.h:370
namespace f4m_140267a00 {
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
}   // namespace f4m_140267a00

// @f4 0x140267b40
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectCELL *>,BSTScatterTableHeapAllocator<B   bstscattertable.h:1077
namespace f4m_140267b50 {
struct HashMap_140267b50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140267b50* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_140267b50* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_140267b50* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140267b50

// @f4 0x1429bd5c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429bd5d0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429bd5d0

// @f4 0x1429bd5d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429bd5e0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429bd5e0

// @f4 0x1429bd5e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429bd5f0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429bd5f0

// @f4 0x1429bd5f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429bd600 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429bd600

// @f4 0x1429bd600
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429bd610 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429bd610

// @f4 0x1429bd6d0
// NVFlex::`dynamic initializer for 'default_collisionDistance''   defaults.h:22
namespace f4m_1429bd6e0 {
extern float default_radius_f;
extern float DAT_142c4b1a0;
extern float default_collisionDistance_f;

void NVFlex_init_default_collisionDistance()
{
	default_collisionDistance_f = DAT_142c4b1a0 * default_radius_f;
}
}   // namespace f4m_1429bd6e0

// @f4 0x1429bd6f0
// NVFlex::`dynamic initializer for 'default_gravity''   defaults.h:37
namespace f4m_1429bd700 {
extern float fHk2BSScaleSC;
extern float DAT_142c66c20;
extern float default_gravity_f;

void NVFlex_init_default_gravity()
{
	default_gravity_f = DAT_142c66c20 * fHk2BSScaleSC;
}
}   // namespace f4m_1429bd700

// @f4 0x1429bd710
// NVFlex::`dynamic initializer for 'default_maxSpeed''   defaults.h:28
namespace f4m_1429bd720 {
extern float fHk2BSScaleSC;
extern float DAT_142c66c1c;
extern float default_maxSpeed_f;

void NVFlex_init_default_maxSpeed()
{
	default_maxSpeed_f = DAT_142c66c1c * fHk2BSScaleSC;
}
}   // namespace f4m_1429bd720

// @f4 0x1429bd730
// NVFlex::`dynamic initializer for 'default_radius''   defaults.h:20
namespace f4m_1429bd740 {
extern float fHk2BSScaleSC;
extern float DAT_142c54428;
extern float default_radius_f;

void NVFlex_init_default_radius()
{
	default_radius_f = DAT_142c54428 * fHk2BSScaleSC;
}
}   // namespace f4m_1429bd740

// @f4 0x1429bd750
// NVFlex::`dynamic initializer for 'default_sleepThreshold''   defaults.h:32
namespace f4m_1429bd760 {
extern float default_radius_f;
extern float DAT_142c56178;
extern float default_sleepThreshold_f;

void NVFlex_init_default_sleepThreshold()
{
	default_sleepThreshold_f = DAT_142c56178 * default_radius_f;
}
}   // namespace f4m_1429bd760

// @f4 0x1429bd770
// NVFlex::`dynamic initializer for 'default_solidRestDistance''   defaults.h:33
namespace f4m_1429bd780 {
extern float default_radius_f;
extern float default_solidRestDistance_f;

void NVFlex_init_default_solidRestDistance()
{
    default_solidRestDistance_f = default_radius_f;
}
}   // namespace f4m_1429bd780

// @f4 0x1429bd790
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429bd7a0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429bd7a0

// @f4 0x1429bd7b0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429bd7c0 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e11c4;
extern "C" float DAT_1458e11c8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e11c4 = v;
    DAT_1458e11c8 = v;
}
}   // namespace f4m_1429bd7c0

// @f4 0x1429bd7e0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429bd7f0 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e11b4;
extern "C" float DAT_1458e11b8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e11b4 = v;
    DAT_1458e11b8 = v;
}
}   // namespace f4m_1429bd7f0

// @f4 0x142b60ce0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b60cf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b60cf0

// @f4 0x142b60cf0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b60d00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b60d00

// @f4 0x142b60d00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b60d10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b60d10

// @f4 0x142b60d10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b60d20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b60d20
