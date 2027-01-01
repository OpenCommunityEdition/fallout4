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
