#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <memory>
#include <string.h>
#include "BSSimpleList.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "BSTArray.h"

// @f4 0x14059ed20
// BGSScenePhase::BGSScenePhase   bgsscenephase.cpp:97
namespace f4m_14059ed30 {
extern "C" uint32_t _tls_index;
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t etMemContextS;

// Sets the thread's allocation context until it is restored.  src: reasoned
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    int32_t saved;
};

// A list of conditions.  src: PC_PDB_2019 0x14059ed30
class TESCondition {
public:
    TESCondition();

    void* head;
};

// A scene phase.  src: PC_PDB_2019 0x14059ed30
class BGSScenePhase {
public:
    BGSScenePhase();

    TESCondition StartConditions;
    TESCondition CompletionConditions;
    uint16_t iPhaseFlags;
    bool bActive;
    bool bScriptEndRun;
    bool bRunEnd;
};

// src: PC_PDB_2019 0x14059ed30
BGSScenePhase::BGSScenePhase()
{
    MemoryContextScope scope(0x1);
    iPhaseFlags = 0;
    bScriptEndRun = false;
    bRunEnd = false;
    bActive = false;
}
}   // namespace f4m_14059ed30

// @f4 0x14059ed80
// BGSScenePhase::~BGSScenePhase   bgsscenephase.cpp:115
namespace f4m_14059ed90 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void TESCondition_dtor(Object* obj);

void BGSScenePhase_dtor(Object* obj)
{
    TESCondition_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    TESCondition_dtor(obj);
}
}   // namespace f4m_14059ed90

// @f4 0x14059ef40
// BGSScenePhase::ClearData   bgsscenephase.cpp:219
namespace f4m_14059ef50 {
extern "C" void TESCondition_ClearAllConditionItems(void* self);
extern "C" void BGSScenePhase_SetQuestStages(void* self, uint16_t a, uint16_t b);
extern "C" uint16_t TESQuestStage_usInvalidStageIndexC;

struct Cls_14059ef50 {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
};

extern "C" void BGSScenePhase_ClearData(Cls_14059ef50* self)
{
    TESCondition_ClearAllConditionItems(self);
    TESCondition_ClearAllConditionItems(&self->unk08);
    self->unk10 = 0;
    uint16_t v = TESQuestStage_usInvalidStageIndexC;
    BGSScenePhase_SetQuestStages(self, v, v);
}
}   // namespace f4m_14059ef50

// @f4 0x14059f710
// BGSScenePhase::CheckStartConditions   bgsscenephase.cpp:298
namespace f4m_14059f720 {
extern "C" void* pPlayer_f;
extern "C" void ConditionCheckParams_ctor(void* self, void* a2, void* a3, void* a4);
extern "C" void TESCondition_IsTrue(void* self, void* a2);

extern "C" void BGSScenePhase_CheckStartConditions(void* self, void* obj)
{
    void* r9;
    if (obj != nullptr) {
        r9 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0xA8);
    } else {
        r9 = nullptr;
    }
    uint8_t buffer[0x70];
    ConditionCheckParams_ctor(buffer, pPlayer_f, nullptr, r9);
    TESCondition_IsTrue(self, buffer);
}
}   // namespace f4m_14059f720

// @f4 0x14059f760
// BGSScenePhase::LoadGame   bgsscenephase.cpp:416
namespace f4m_14059f770 {
struct Object;

struct Member12_Object
{
	char data[0x1];
};

struct Member13_Object
{
	char data[0x1];
};

struct Member14_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x12];
	Member12_Object k12;
	Member13_Object k13;
	Member14_Object k14;
};

void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void BGSScenePhase_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k14, 1, 1);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k13, 1, 1);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k12, 1, 1);
}
}   // namespace f4m_14059f770

// @f4 0x14059f870
// BGSScenePhase::Revert   bgsscenephase.cpp:432
namespace f4m_14059f880 {
// Reasoned: clears three state bytes (0x12-0x14).
struct FUN_14059f880_Object
{
    void BGSScenePhase_Revert();

    uint8_t unk00[0x12];
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
};

void FUN_14059f880_Object::BGSScenePhase_Revert()
{
    unk13 = 0;
    unk14 = 0;
    unk12 = 0;
}
}   // namespace f4m_14059f880

// @f4 0x1405a03d0
// `anonymous namespace'::ScenePhaseResultsCallBack::`scalar deleting destructor'
namespace f4m_1405a03e0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void REFREventCallbacks_IEventCallback_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* ScenePhaseResultsCallBack_scalar_deleting_destructor(void* object, uint32_t flags)
{
    REFREventCallbacks_IEventCallback_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405a03e0

// @f4 0x1405a0730
// `anonymous namespace'::ScenePhaseResultsCallBack::GetType   bgsscenephase.cpp:63
namespace f4m_1405a0740 {
extern void* DAT_1459daae0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459daae0.
void* ScenePhaseResultsCallBack_GetType()
{
    return &DAT_1459daae0;
}
}   // namespace f4m_1405a0740

// @f4 0x1429d5420
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429d5430 {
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
}   // namespace f4m_1429d5430

// @f4 0x1429d5450
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429d5460 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429d5460

// @f4 0x142b6e010
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6e020 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142b6e020() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142b6e020
