#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "BSFixedString.h"

// @f4 0x140899cb0
// CombatBehaviorContextThrow::CheckShouldThrow   combatbehaviorrangedthrow.cpp:117
namespace f4m_140899cc0 {
// addr: 0x140899cc0
// src: reasoned from PC_PDB_2019 0x140899cc0 (CombatBehaviorContextThrow::CheckShouldThrow)

class Actor;

class CombatState140899cc0 {
public:
    float CombatState_GetUnreachableTargetDistance(Actor* target) const;
};

struct AITimeStamp140899cc0 {
    float fTime;
};

struct CombatController140899cc0 {
    char pad0[0x48];
    CombatState140899cc0* pState;
};

struct CombatBehaviorThread140899cc0 {
    char pad0[0x68];
    CombatController140899cc0* pController;
};

struct CombatBehaviorTls140899cc0 {
    char pad0[0x158];
    CombatBehaviorThread140899cc0* pThread;
};

extern __declspec(thread) CombatBehaviorTls140899cc0* CombatBehaviorController_pCurrentThread;
extern "C" float DAT_14371e4a0;
extern "C" float DAT_14371e488;
extern "C" float AITimer_fTimer;

static inline float GetElapsed140899cc0(AITimeStamp140899cc0 stamp) {
    return AITimer_fTimer - stamp.fTime;
}

struct CombatBehaviorContextThrow140899cc0 {
    void* spAimController;
    char Weapon[0x10];
    unsigned int EquipIndex;
    AITimeStamp140899cc0 fLastThrowTimeStamp;

    bool CombatBehaviorContextThrow_CheckShouldThrow();
};

bool CombatBehaviorContextThrow140899cc0::CombatBehaviorContextThrow_CheckShouldThrow() {
    CombatState140899cc0* pState = CombatBehaviorController_pCurrentThread->pThread->pController->pState;
    float delay;
    if (pState->CombatState_GetUnreachableTargetDistance(0) > 0.0f) {
        delay = DAT_14371e4a0;
    } else {
        delay = DAT_14371e488;
    }
    return GetElapsed140899cc0(fLastThrowTimeStamp) >= delay;
}
}   // namespace f4m_140899cc0

// @f4 0x14089b260
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow,CombatBehaviorContextBase> >::CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow,   combatblackboard.inl:580
namespace f4m_14089b270 {
// src: reasoned name. One field of a data layout: it constructs its part of the block (virtual slot 3).
class LayoutField {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Construct(void* part);  // 03 (reasoned name)

    char unk08[8];
    uint32_t offset;  // 10
};

// src: reasoned name. A data layout: its fields and the size of the block they describe.
struct DataLayout {
    LayoutField** fields;  // 00
    uint32_t capacity;     // 08
    char unk0C[4];
    uint32_t count;        // 10
    char unk14[4];
    uint32_t size;         // 18
};

// src: reasoned name. An object whose data block at +0x20 is described by a layout.
struct LayoutData20 {
    char unk00[0x20];
    char block[1];  // 20
};

DataLayout* BSTSingletonImplicit_QInstance();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData20* CombatStaticBlackboard_ctor(LayoutData20* object)
{
    DataLayout* layout = BSTSingletonImplicit_QInstance();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace f4m_14089b270

// @f4 0x14089bc10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorThrow>::Exit   combatbehaviortreenode.inl:25
namespace f4m_14089bc20 {
extern unsigned tls_index;  // _tls_index // src: PDB 1.10.155

// src: PDB 1.10.155
struct CombatTimerEntry
{
    unsigned pad0;
    unsigned pad4;
    unsigned offset;
    unsigned padC;
};

// src: PDB 1.10.155
union EntryStorage
{
    CombatTimerEntry* external;
    CombatTimerEntry inlineEntries[1];
};

// src: PDB 1.10.155
struct CombatTimerArray
{
    void* base;
    char pad8[8];
    unsigned flags;
    char pad14[4];
    EntryStorage storage;
};

// src: PDB 1.10.155
struct ThreadCombatState
{
    char pad0[0x128];
    CombatTimerArray* timerArray;
    __int64 timerIndex;
    char pad138[0x20];
};

// The per-thread combat state pointer slot.
extern __declspec(thread) unsigned int CombatBehaviorController_pCurrentThread;

// src: PDB 1.10.155 (CombatProjectileAimController::StopFiring)
struct CombatProjectileAimController;
extern void __fastcall CombatProjectileAimController_StopFiring(CombatProjectileAimController* controller);

// src: PDB 1.10.155
struct CombatBehaviorStack
{
    unsigned char* pBuffer;
    unsigned uiBufferSize;
    unsigned uiSize;
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;
};

// src: PDB 1.10.155 (CombatBehaviorTreeNodeObjectBase<CombatBehaviorThrow>::Exit)
void __fastcall CombatBehaviorTreeNodeObjectBase_Exit(void* self, CombatBehaviorThread* apThread)
{
    ThreadCombatState* state = *(ThreadCombatState**)(unsigned long long*)&CombatBehaviorController_pCurrentThread;
    CombatTimerArray* timers = state->timerArray;
    __int64 timerIndex = state->timerIndex;

    CombatTimerEntry* entries;
    if (timers->flags & 0x80000000u)
        entries = timers->storage.inlineEntries;
    else
        entries = timers->storage.external;

    unsigned targetOffset = entries[(unsigned int)timerIndex].offset;
    unsigned long long address = targetOffset;
    address += *(unsigned long long*)timers;
    CombatProjectileAimController*& controller = *(CombatProjectileAimController**)address;
    if (controller)
        CombatProjectileAimController_StopFiring(controller);

    apThread->Stack.uiSize -= 4;
}
}   // namespace f4m_14089bc20

// @f4 0x14089c140
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow,CombatBehaviorContextBase> >::LoadGame   combatblackboard.inl:644
namespace f4m_14089c150 {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor_2(void*);
void BGSLoadGameBuffer_LoadStringA(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList140886780 {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner140886780 {
    char pad[0x24];
    uint32_t value;
};

struct Context140886780 {
    void CombatStaticBlackboard_LoadGame(void* arg2);
};

void Context140886780::CombatStaticBlackboard_LoadGame(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList140886780* list = (ShapeList140886780*)BSTSingletonImplicit_QInstance(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor_2(&local);
        BGSLoadGameBuffer_LoadStringA(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
        uint32_t oldVal = ((ShapeOwner140886780*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner140886780*)arg2)->value < total)
            ((ShapeOwner140886780*)arg2)->value = total;

        BSFixedString_dtor(&local);
    } while (--count != 0);
}
}   // namespace f4m_14089c150
