#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include <new>
#include <stdint.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "Actor.h"
#include "BSFixedString.h"
#include <float.h>
#include <type_traits>
#include "NiAVObject.h"
#include "BSFaceGenAnimationData.h"
#include <cstdint>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "Setting.h"
#include "BSPointerHandle.h"
#include <string.h>
#include "TESObjectREFR.h"
#include <atomic>
#include "BSTArray_inst.h"
#include "BSTSmallArrayHeapAllocator_16.h"
#include <windows.h>

// @f4 0x140e34a10
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e34a20 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e34a20

// @f4 0x140e34a60
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e34a70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140e34a70

// @f4 0x140e34ab0
// AIProcessUtils::ClearWanderStarted   aiprocess_high.cpp:562
namespace f4m_140e34ac0 {
// src: reasoned - clear the global flag byte at DAT_145ac7448
extern "C" char DAT_145ac7448;

void AIProcessUtils_ClearWanderStarted()
{
    DAT_145ac7448 = 0;
}
}   // namespace f4m_140e34ac0

// @f4 0x140e34ac0
// AIProcessUtils::UpdateGreetingIdleChatterTickets   aiprocess_high.cpp:1719
namespace f4m_140e34ad0 {
// The "was empty" flag.  src: reasoned name
extern "C" uint8_t AIProcessUtils_GreetingIdleChatterTicket_bDeniedAnyRequests;

// The reset counter.  src: reasoned name
extern "C" uint32_t AIProcessUtils_GreetingIdleChatterTicket_NumQueriesAllowed;

// The remembered empty state.  src: reasoned name
extern "C" bool AIProcessUtils_GreetingIdleChatterTicket_bGrantingTickets;

// Clears the state and remembers whether it was already empty.
// src: reasoned name
void AIProcessUtils_UpdateGreetingIdleChatterTickets()
{
    AIProcessUtils_GreetingIdleChatterTicket_bGrantingTickets = AIProcessUtils_GreetingIdleChatterTicket_bDeniedAnyRequests == 0;

    AIProcessUtils_GreetingIdleChatterTicket_NumQueriesAllowed = 0;
    AIProcessUtils_GreetingIdleChatterTicket_bDeniedAnyRequests = 0;
}
}   // namespace f4m_140e34ad0

// @f4 0x140e34af0
// AIProcess::~AIProcess   aiprocess_high.cpp:1784
namespace f4m_140e34b00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    void* m8;
    Object2* m10;
    unsigned char m18;
    uint8_t pad19[0x3f];
    void* m58;
    uint8_t pad60[0x8];
    unsigned char m68;
    uint8_t pad69[0xf];
    void* m78;
    Object3* m80;
};

struct Object2
{
    uint8_t pad0[0x308];
    unsigned char m308;
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSSimpleList_dtor(void*);
void ActorPackage_dtor(void*);
void ActorPackage_NullOut(void*);
void BSSimpleList_dtor_2(void*);
void AIProcess_ClearData(void*);
void MiddleHighUtil_ClearReservation(Object*, void*);
void ClearArray_f(void*, bool);
void HighProcessData_dtor(void*);
void AIProcess_RemoveAllQueuedItems(Object*);
void MiddleHighProcessData_dtor(void*);
void CachedValues_dtor(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

static inline void free_memory(void* ptr)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void AIProcess_dtor(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        ClearArray_f(&apArg1->m10->m308, true);
        void* highData = apArg1->m10;
        if (highData != 0)
        {
            HighProcessData_dtor(highData);
            free_memory(highData);
        }
    }
    if (apArg1->m8 != 0)
    {
        MiddleHighUtil_ClearReservation(apArg1, apArg1->m8);
        AIProcess_RemoveAllQueuedItems(apArg1);
        void* middleData = apArg1->m8;
        if (middleData != 0)
        {
            MiddleHighProcessData_dtor(middleData);
            free_memory(middleData);
        }
    }
    void* baseData = apArg1->m0;
    if (baseData != 0)
    {
        free_memory(baseData);
    }
    ActorPackage_NullOut(&apArg1->m18);
    AIProcess_ClearData(apArg1);
    void* cached = apArg1->m58;
    if (cached != 0)
    {
        CachedValues_dtor(cached);
        free_memory(cached);
        (&apArg1->m58)[0] = 0;
    }
    if (apArg1->m80 != 0)
    {
        void* next;
        do
        {
            Object3* node = apArg1->m80;
            next = node->m8;
            (&node->m8)[0] = 0;
            void* listNode = apArg1->m80;
            if (listNode != 0)
            {
                BSSimpleList_dtor(listNode);
                free_memory(listNode);
            }
            (&apArg1->m80)[0] = (Object3*)next;
        } while (next != 0);
    }
    (&apArg1->m78)[0] = 0;
    BSSimpleList_dtor_2(&apArg1->m68);
    ActorPackage_dtor(&apArg1->m18);
}
}   // namespace f4m_140e34b00

// @f4 0x140e34cf0
// AIProcess::MoveToHigh   aiprocess_high.cpp:11197
namespace f4m_140e34d00 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct Counter_140e34d00 {
    Counter_140e34d00() : value(0) {}

    uint32_t value;
};

struct Part1_140e34d00 {
    uint8_t unk00[0x4c0];
};

struct Part2_140e34d00 {
    uint8_t unk00[0x5a0];
};

struct Part3_140e34d00 {
    uint8_t unk00[0x60];
};

// Lazily created sub-objects.
struct Holder_140e34d00 {
    Counter_140e34d00* counter;     // 0x00
    Part1_140e34d00* part1;         // 0x08
    Part2_140e34d00* part2;         // 0x10
    uint8_t unk18[0x40];
    Part3_140e34d00* part3;         // 0x58
    uint8_t unk60[0x7f];
    uint8_t ready;                  // 0xdf
};

Part1_140e34d00* MiddleHighProcessData_ctor(void* memory);
Part2_140e34d00* HighProcessData_ctor(void* memory);
Part3_140e34d00* CachedValues_ctor(void* memory);

void AIProcess_MoveToHigh(Holder_140e34d00* holder)
{
    holder->ready = 0;
    if (holder->counter == 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, 4, 0, false);
        holder->counter = memory ? new (memory) Counter_140e34d00 : 0;
    }
    if (holder->part1 == 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x4c0, 0, false);
        holder->part1 = memory ? MiddleHighProcessData_ctor(memory) : 0;
    }
    if (holder->part2 == 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x5a0, 0, false);
        holder->part2 = memory ? HighProcessData_ctor(memory) : 0;
    }
    if (holder->part3 == 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x60, 0, false);
        holder->part3 = memory ? CachedValues_ctor(memory) : 0;
    }
}
}   // namespace f4m_140e34d00

// @f4 0x140e34fc0
// AIProcess::MoveToMiddleLow   aiprocess_high.cpp:11221
namespace f4m_140e34fd0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct Counter_140e34fd0 {
    Counter_140e34fd0() : value(0) {}

    uint32_t value;
};

struct Part1_140e34fd0 {
    uint8_t unk00[0x4c0];
};

struct Part2_140e34fd0 {
    uint8_t unk00[0x5a0];
};

struct Part3_140e34fd0 {
    uint8_t unk00[0x60];
};

// Lazily created sub-objects.
struct Holder_140e34fd0 {
    Counter_140e34fd0* counter;     // 0x00
    Part1_140e34fd0* part1;         // 0x08
    Part2_140e34fd0* part2;         // 0x10
    uint8_t unk18[0x40];
    Part3_140e34fd0* part3;         // 0x58
    uint8_t unk60[0x7f];
    uint8_t ready;                  // 0xdf
};

void HighProcessData_dtor(Part2_140e34fd0* part);
void MiddleHighProcessData_dtor(Part1_140e34fd0* part);
void CachedValues_dtor(Part3_140e34fd0* part);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void AIProcess_MoveToMiddleLow(Holder_140e34fd0* holder)
{
    Part2_140e34fd0* part2 = holder->part2;
    holder->ready = 2;
    if (part2) {
        HighProcessData_dtor(part2);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, part2, false);
        holder->part2 = 0;
    }
    Part1_140e34fd0* part1 = holder->part1;
    if (part1) {
        MiddleHighProcessData_dtor(part1);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, part1, false);
        Part3_140e34fd0* part3 = holder->part3;
        holder->part1 = 0;
        if (part3) {
            CachedValues_dtor(part3);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, part3, false);
        }
        holder->part3 = 0;
    }
    if (holder->counter == 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, 4, 0, false);
        holder->counter = memory ? new (memory) Counter_140e34fd0 : 0;
    }
}
}   // namespace f4m_140e34fd0

// @f4 0x140e35120
// AIProcess::MoveToLow   aiprocess_high.cpp:11229
namespace f4m_140e35130 {
// Forward declarations for types referenced by offset
struct HighProcessData; // src: PDB 1.10.155
struct MiddleHighProcessData; // src: PDB 1.10.155
struct CachedValues; // src: PDB 1.10.155
struct MiddleLowProcessData; // src: PDB 1.10.155

// AIProcess layout (src: PDB 1.10.155)
// Offset 0x00: MiddleLowProcessData *pMiddleLow
// Offset 0x08: MiddleHighProcessData *pMiddleHigh
// Offset 0x10: HighProcessData *pHigh
// Offset 0x58: CachedValues *pCachedValues
// Offset 0xDF: unsigned char ucProcessLevel
struct AIProcess // src: PDB 1.10.155
{
    MiddleLowProcessData *pMiddleLow;
    MiddleHighProcessData *pMiddleHigh;
    HighProcessData *pHigh;
    char pad_0x18[0x58 - 0x18];
    CachedValues *pCachedValues;
    char pad_0x60[0xDF - 0x60];
    unsigned char ucProcessLevel;
};

// Callees
extern void HighProcessData_dtor(HighProcessData *pHigh); // src: PDB 1.10.155 (HighProcessData::~HighProcessData)
extern void MiddleHighProcessData_dtor(MiddleHighProcessData *pMiddleHigh); // src: PDB 1.10.155 (MiddleHighProcessData::~MiddleHighProcessData)
extern void CachedValues_dtor(CachedValues *pCachedValues); // src: PDB 1.10.155 (CachedValues::~CachedValues)
extern void MemoryManager_Deallocate(void *cbuffer, void *ptr, int b); // MemoryManager::Deallocate
extern void MemoryManager_UpdateInitState(void *cbuffer, unsigned *uiinitFence); // MemoryManager::UpdateInitState

// Globals
extern unsigned char DAT_1438cc980[]; // MemoryManager cbuffer
extern unsigned int DAT_1438cce00; // MemoryManager uiinitFence

// AIProcess::MoveToLow  // src: PDB 1.10.155
void AIProcess_MoveToLow(AIProcess *process)
{
    HighProcessData *pHigh = process->pHigh;
    process->ucProcessLevel = 3;
    if (pHigh != nullptr)
    {
        HighProcessData_dtor(pHigh);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, pHigh, 0);
        process->pHigh = nullptr;
    }
    MiddleHighProcessData *pMiddleHigh = process->pMiddleHigh;
    if (pMiddleHigh != nullptr)
    {
        MiddleHighProcessData_dtor(pMiddleHigh);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, pMiddleHigh, 0);
        CachedValues *pCachedValues = process->pCachedValues;
        process->pMiddleHigh = nullptr;
        if (pCachedValues != nullptr)
        {
            CachedValues_dtor(pCachedValues);
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, pCachedValues, 0);
        }
        process->pCachedValues = nullptr;
    }
    MiddleLowProcessData *pMiddleLow = process->pMiddleLow;
    if (process->pMiddleLow != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, pMiddleLow, 0);
        process->pMiddleLow = nullptr;
    }
}
}   // namespace f4m_140e35130

// @f4 0x140e35260
// AIProcess::SetActivateReady   aiprocess_high.cpp:10048
namespace f4m_140e35270 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetActivateReady(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x57c] = v; }
}   // namespace f4m_140e35270

// @f4 0x140e35280
// AIProcess::QActivateReady   aiprocess_high.cpp:10054
namespace f4m_140e35290 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset57C(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1404]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e35290

// @f4 0x140e352a0
// AIProcess::GetReplayDelayArray   aiprocess_high.cpp:1847
namespace f4m_140e352b0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x20.  src: reasoned name
struct Part {
    char unknown000[0x20];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* AIProcess_GetReplayDelayArray() const;
};

// The part's member, or the default when there is no part.
Member* Owner::AIProcess_GetReplayDelayArray() const
{
    return part ? &part->member : 0;
}
}   // namespace f4m_140e352b0

// @f4 0x140e35d40
// AIProcess::SetPickNewIdle   aiprocess_high.cpp:2098
namespace f4m_140e35d50 {
void AIProcess_SetPickNewIdle(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value1 == 0) {
        return;
    }
    *reinterpret_cast<uint8_t*>(value1 + 0x571) = static_cast<uint8_t>(arg2);
    if (static_cast<uint8_t>(arg2) == 0) {
        return;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value3 == 0) {
        return;
    }
    *reinterpret_cast<uint8_t*>(value3 + 0x596) = 1;
    return;
}
}   // namespace f4m_140e35d50

// @f4 0x140e35d70
// AIProcess::GetPickNewIdle   aiprocess_high.cpp:2112
namespace f4m_140e35d80 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x571.  src: reasoned name
struct Part {
    char unknown000[0x571];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool AIProcess_GetPickNewIdle() const;
};

// The part's value, or the default when there is no part.
bool Owner::AIProcess_GetPickNewIdle() const
{
    return part ? part->flag : false;
}
}   // namespace f4m_140e35d80

// @f4 0x140e35d90
// AIProcess::ToggleDonotInterruptAnimation   aiprocess_high.cpp:2119
namespace f4m_140e35da0 {
struct FUN_140e35da0_Target
{
    uint8_t unk00[0x10];
    void* ptr_rdx;
};

struct FUN_140e35da0_Data
{
    uint8_t unk00[0x59c];
    uint8_t flag;
};

extern "C" void AIProcess_ToggleDonotInterruptAnimation(FUN_140e35da0_Target* self)
{
    FUN_140e35da0_Data* data = (FUN_140e35da0_Data*)self->ptr_rdx;
    if (data != nullptr)
    {
        data->flag = (data->flag == 0);
    }
}
}   // namespace f4m_140e35da0

// @f4 0x140e35dc0
// AIProcess::GetDonotInterruptAnimation   aiprocess_high.cpp:2132
namespace f4m_140e35dd0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x59c.  src: reasoned name
struct Part {
    char unknown000[0x59c];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool AIProcess_GetDonotInterruptAnimation() const;
};

// The part's value, or the default when there is no part.
bool Owner::AIProcess_GetDonotInterruptAnimation() const
{
    return part ? part->flag : false;
}
}   // namespace f4m_140e35dd0

// @f4 0x140e35de0
// AIProcess::IsQueueDialogueInterrupt   aiprocess_high.cpp:2138
namespace f4m_140e35df0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x59d.  src: reasoned name
struct Part {
    char unknown000[0x59d];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool AIProcess_IsQueueDialogueInterrupt() const;
};

// The part's value, or the default when there is no part.
bool Owner::AIProcess_IsQueueDialogueInterrupt() const
{
    return part ? part->flag : false;
}
}   // namespace f4m_140e35df0

// @f4 0x140e35e00
// AIProcess::QueueDialogueInterrupt   aiprocess_high.cpp:2143
namespace f4m_140e35e10 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_QueueDialogueInterrupt(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x59d] = v; }
}   // namespace f4m_140e35e10

// @f4 0x140e35e20
// AIProcess::SetSkipVoiceEndIdleStop   aiprocess_high.cpp:2232
namespace f4m_140e35e30 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetSkipVoiceEndIdleStop(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x572] = v; }
}   // namespace f4m_140e35e30

// @f4 0x140e35e40
// AIProcess::GetSkipVoiceEndIdleStop   aiprocess_high.cpp:2239
namespace f4m_140e35e50 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x572.  src: reasoned name
struct Part {
    char unknown000[0x572];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool AIProcess_GetSkipVoiceEndIdleStop() const;
};

// The part's value, or the default when there is no part.
bool Owner::AIProcess_GetSkipVoiceEndIdleStop() const
{
    return part ? part->flag : false;
}
}   // namespace f4m_140e35e50

// @f4 0x140e35e60
// AIProcess::SetLastCrippledValue   aiprocess_high.cpp:2246
namespace f4m_140e35e70 {
// The part's setting at +0x458.  src: reasoned name
struct Part {
    char unknown000[0x458];
    void* setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_SetLastCrippledValue(void* value);
};

// Sets the part's setting, if there is a part.
void Owner::AIProcess_SetLastCrippledValue(void* value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e35e70

// @f4 0x140e35e80
// AIProcess::GetLastCrippledValue   aiprocess_high.cpp:2254
namespace f4m_140e35e90 {
// The part's value at +0x458.  src: reasoned name
struct Part {
    char unknown000[0x458];
    void* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* AIProcess_GetLastCrippledValue() const;
};

// The part's value, or null when there is no part.
void* Owner::AIProcess_GetLastCrippledValue() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140e35e90

// @f4 0x140e35ea0
// AIProcess::SetReturnFaceTimer   aiprocess_high.cpp:2172
namespace f4m_140e35eb0 {
// AIProcess_SetReturnFaceTimer: sets the float at +0x544 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e35eb0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint32_t unk540;  // 540
    float    value;  // 544
};

struct Object_140e35eb0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e35eb0* inner;  // 10

    void AIProcess_SetReturnFaceTimer(float a_value);
};

void Object_140e35eb0::AIProcess_SetReturnFaceTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e35eb0

// @f4 0x140e35ec0
// AIProcess::GetReturnFaceTimer   aiprocess_high.cpp:2180
namespace f4m_140e35ed0 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset544(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[337];
    }
    return 0.0f;
}
}   // namespace f4m_140e35ed0

// @f4 0x140e35ee0
// AIProcess::UpdateHoldFaceTimer   aiprocess_high.cpp:18857
namespace f4m_140e35ef0 {
struct TimerOwner_140e35ef0;

struct TimedActor_140e35ef0 {
    uint8_t unk000[0x544];
    float remainingTime;
};

struct TimerOwner_140e35ef0 {
    uint8_t unk00[0x10];
    TimedActor_140e35ef0* actor;
};

extern float DAT_145b5b6d0;

void Actor_SetFaceToArchetypeExpression(void* target);

void AIProcess_UpdateHoldFaceTimer(TimerOwner_140e35ef0* owner, void* target)
{
    if (target == 0)
        return;

    if (owner->actor != 0 && owner->actor->remainingTime > 0.0f)
    {
        owner->actor->remainingTime -= DAT_145b5b6d0;
        if (0.0f >= owner->actor->remainingTime)
        {
            Actor_SetFaceToArchetypeExpression(target);
            owner->actor->remainingTime = 0.0f;
        }
    }
}
}   // namespace f4m_140e35ef0

// @f4 0x140e35f50
// AIProcess::SetTryTalkTimer   aiprocess_high.cpp:2193
namespace f4m_140e35f60 {
// Sets the float at +0x548 of the object at +0x10, when there is one.

struct Target
{
	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	uint64_t unk200;  // 200
	uint64_t unk208;  // 208
	uint64_t unk210;  // 210
	uint64_t unk218;  // 218
	uint64_t unk220;  // 220
	uint64_t unk228;  // 228
	uint64_t unk230;  // 230
	uint64_t unk238;  // 238
	uint64_t unk240;  // 240
	uint64_t unk248;  // 248
	uint64_t unk250;  // 250
	uint64_t unk258;  // 258
	uint64_t unk260;  // 260
	uint64_t unk268;  // 268
	uint64_t unk270;  // 270
	uint64_t unk278;  // 278
	uint64_t unk280;  // 280
	uint64_t unk288;  // 288
	uint64_t unk290;  // 290
	uint64_t unk298;  // 298
	uint64_t unk2A0;  // 2A0
	uint64_t unk2A8;  // 2A8
	uint64_t unk2B0;  // 2B0
	uint64_t unk2B8;  // 2B8
	uint64_t unk2C0;  // 2C0
	uint64_t unk2C8;  // 2C8
	uint64_t unk2D0;  // 2D0
	uint64_t unk2D8;  // 2D8
	uint64_t unk2E0;  // 2E0
	uint64_t unk2E8;  // 2E8
	uint64_t unk2F0;  // 2F0
	uint64_t unk2F8;  // 2F8
	uint64_t unk300;  // 300
	uint64_t unk308;  // 308
	uint64_t unk310;  // 310
	uint64_t unk318;  // 318
	uint64_t unk320;  // 320
	uint64_t unk328;  // 328
	uint64_t unk330;  // 330
	uint64_t unk338;  // 338
	uint64_t unk340;  // 340
	uint64_t unk348;  // 348
	uint64_t unk350;  // 350
	uint64_t unk358;  // 358
	uint64_t unk360;  // 360
	uint64_t unk368;  // 368
	uint64_t unk370;  // 370
	uint64_t unk378;  // 378
	uint64_t unk380;  // 380
	uint64_t unk388;  // 388
	uint64_t unk390;  // 390
	uint64_t unk398;  // 398
	uint64_t unk3A0;  // 3A0
	uint64_t unk3A8;  // 3A8
	uint64_t unk3B0;  // 3B0
	uint64_t unk3B8;  // 3B8
	uint64_t unk3C0;  // 3C0
	uint64_t unk3C8;  // 3C8
	uint64_t unk3D0;  // 3D0
	uint64_t unk3D8;  // 3D8
	uint64_t unk3E0;  // 3E0
	uint64_t unk3E8;  // 3E8
	uint64_t unk3F0;  // 3F0
	uint64_t unk3F8;  // 3F8
	uint64_t unk400;  // 400
	uint64_t unk408;  // 408
	uint64_t unk410;  // 410
	uint64_t unk418;  // 418
	uint64_t unk420;  // 420
	uint64_t unk428;  // 428
	uint64_t unk430;  // 430
	uint64_t unk438;  // 438
	uint64_t unk440;  // 440
	uint64_t unk448;  // 448
	uint64_t unk450;  // 450
	uint64_t unk458;  // 458
	uint64_t unk460;  // 460
	uint64_t unk468;  // 468
	uint64_t unk470;  // 470
	uint64_t unk478;  // 478
	uint64_t unk480;  // 480
	uint64_t unk488;  // 488
	uint64_t unk490;  // 490
	uint64_t unk498;  // 498
	uint64_t unk4A0;  // 4A0
	uint64_t unk4A8;  // 4A8
	uint64_t unk4B0;  // 4B0
	uint64_t unk4B8;  // 4B8
	uint64_t unk4C0;  // 4C0
	uint64_t unk4C8;  // 4C8
	uint64_t unk4D0;  // 4D0
	uint64_t unk4D8;  // 4D8
	uint64_t unk4E0;  // 4E0
	uint64_t unk4E8;  // 4E8
	uint64_t unk4F0;  // 4F0
	uint64_t unk4F8;  // 4F8
	uint64_t unk500;  // 500
	uint64_t unk508;  // 508
	uint64_t unk510;  // 510
	uint64_t unk518;  // 518
	uint64_t unk520;  // 520
	uint64_t unk528;  // 528
	uint64_t unk530;  // 530
	uint64_t unk538;  // 538
	uint64_t unk540;  // 540
	float value;  // 548
};

struct Holder140e35f60
{
	void AIProcess_SetTryTalkTimer(float a_value);

	uint64_t unk00;   // 00
	uint64_t unk08;   // 08
	Target* target;   // 10
};

void Holder140e35f60::AIProcess_SetTryTalkTimer(float a_value)
{
	if (target)
		target->value = a_value;
}
}   // namespace f4m_140e35f60

// @f4 0x140e35f70
// AIProcess::GetTryTalkTimer   aiprocess_high.cpp:2201
namespace f4m_140e35f80 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x548.  src: reasoned name
struct Part {
    char unknown000[0x548];
    float value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    float AIProcess_GetTryTalkTimer() const;
};

// The part's value, or the default when there is no part.
float Owner::AIProcess_GetTryTalkTimer() const
{
    return part ? part->value : -1.0f;
}
}   // namespace f4m_140e35f80

// @f4 0x140e35fa0
// AIProcess::SetTryTalkAmount   aiprocess_high.cpp:2212
namespace f4m_140e35fb0 {
struct FUN_140e35fb0_Data
{
    uint8_t  unk000[0x54c];
    uint16_t value; // 0x54c
};

// Reasoned: updates the 16-bit value of the optional data at 0x10.
struct FUN_140e35fb0_Owner
{
    void AIProcess_SetTryTalkAmount(uint16_t v);

    uint8_t        unk00[0x10];
    FUN_140e35fb0_Data* data; // 0x10
};

void FUN_140e35fb0_Owner::AIProcess_SetTryTalkAmount(uint16_t v)
{
    if (data)
        data->value = v;
}
}   // namespace f4m_140e35fb0

// @f4 0x140e35fc0
// AIProcess::GetTryTalkAmount   aiprocess_high.cpp:2220
namespace f4m_140e35fd0 {
struct FUN_140e35fd0_Data
{
    uint8_t  unk000[0x54c];
    uint16_t value; // 0x54c
};

// Reasoned: the 16-bit value of the data at 0x10, or 0.
struct FUN_140e35fd0_Owner
{
    uint16_t AIProcess_GetTryTalkAmount() const;

    uint8_t             unk00[0x10];
    FUN_140e35fd0_Data* data; // 0x10
};

uint16_t FUN_140e35fd0_Owner::AIProcess_GetTryTalkAmount() const
{
    uint16_t result = 0;
    if (data)
        result = data->value;
    return result;
}
}   // namespace f4m_140e35fd0

// @f4 0x140e36070
// AIProcess::SetLastSeenLocation   aiprocess_high.cpp:2286
namespace f4m_140e36080 {
void AIProcess_SetLastSeenLocation(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        *reinterpret_cast<uint32_t*>(value3 + 0xe8) = value2;
        const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
        *reinterpret_cast<uint32_t*>(value3 + 0xec) = value5;
        const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
        *reinterpret_cast<uint32_t*>(value3 + 0xf0) = value7;
    }
}
}   // namespace f4m_140e36080

// @f4 0x140e360a0
// AIProcess::GetLastSeenLocation   aiprocess_high.cpp:2292
namespace f4m_140e360b0 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" uint64_t AIProcess_GetLastSeenLocation(TargetStruct* self)
{
    if (self->unk10 != 0)
    {
        return self->unk08 + 0xe8;
    }

    return 0;
}
}   // namespace f4m_140e360b0

// @f4 0x140e368e0
// AIProcess::SetDoingSayTo   aiprocess_high.cpp:2773
namespace f4m_140e368f0 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetDoingSayTo(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x584] = v; }
}   // namespace f4m_140e368f0

// @f4 0x140e374b0
// AIProcess::CallVampireFeedAttack   aiprocess_high.cpp:2688
namespace f4m_140e374c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0xbc];
    unsigned char mbc; // +0xbc
};

struct Object2
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern void* pPlayer_f;
void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* Actor_Kill(void*, void*, float, unsigned char, unsigned char);
void* SandmanKill_NotifyOfSandmanKill();

void AIProcess_CallVampireFeedAttack(Object* apArg1, void* apArg2)
{
    Object2* tmp;
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&apArg1->mbc, &tmp);
    void* value11 = 0;
    void* value12 = tmp;
    if (tmp != 0)
    {
        void* value6 = (tmp->m1a == 0x41 ? tmp : 0);
        Object3* value7 = (Object3*)tmp;
        if ((tmp->m1a == 0x41 ? tmp : 0) != 0)
        {
            void* value2 = (tmp->m1a == 0x41 ? tmp : 0);
            void* value3 = tmp;
            Actor_Kill((tmp->m1a == 0x41 ? tmp : 0), apArg2, 0.0f, 1, 0);
            if ((void*)apArg2 == (void*)pPlayer_f)
            {
                SandmanKill_NotifyOfSandmanKill();
            }
            value6 = value2;
            value7 = (Object3*)value3;
        }
        Object4* sub = (Object4*)&value7->m20;
        long result4 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value11 = value6;
        value12 = value7;
    }
}
}   // namespace f4m_140e374c0

// @f4 0x140e37550
// AIProcess::ProcessCannibal   aiprocess_high.cpp:2704
namespace f4m_140e37560 {
extern const unsigned BSUntypedPointerHandle_hNull;
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() throw() {
    unsigned remaining =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESBoundObject;
class BGSAction;
class TESPackage;
class AIProcess;
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
struct OBJ_REFR {
  NiPoint3A Angle, Location;
  TESBoundObject *pObjectReference;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceComponents[0x90];
  OBJ_REFR data;
  bool TestFlag(unsigned bit) const { return ((iFormFlags >> bit) & 1) != 0; }
  void ReenableInputForPlayer();
  bool GetEditorDead() const;
};
class Actor : public TESObjectREFR {
public:
  char actorComponents[0x134 - 0xf0];
  unsigned bReanimating : 1;
  unsigned nWeaponState : 3;
  int GetWeaponState() const { return nWeaponState; }
  char actorData[0x300 - 0x138];
  AIProcess *pCurrentProcess;
  struct Methods {
    void *actorMethods[201];
    void (*DrawWeaponMagicHands)(Actor *, bool);
  };
  void DrawWeaponMagicHands(bool draw) {
    (*reinterpret_cast<Methods **>(this))->DrawWeaponMagicHands(this, draw);
  }
  bool PerformAction(BGSAction *, TESObjectREFR *);
  void SetHasBeenEaten(bool);
  void AttackAlarm(Actor *, bool);
};
class PlayerCharacter : public Actor {
public:
  void SetAIControlledPackage(bool);
};
class PlayerCamera {
public:
  void StopTempForced3rdPerson();
};
extern PlayerCharacter *pPlayer_f;
extern Actor *TESObjectREFR_pPlayerRefr;
extern PlayerCamera *DAT_1458ceb28;
namespace CorpseEaten {
void NotifyOfCorpseEaten();
}
extern BGSAction *AnimationSystemUtils_GetDefaultObjectForActionPerkCannibal();
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ReferenceHandles;

struct HighProcessData {
  char processState[0x17c];
  float fActivationHeight;
  char animationAndIdleState[0x571 - 0x180];
  bool bPlayIdle;
};
class AIProcess {
public:
  void *lowAndMiddleData[2];
  HighProcessData *pHigh;
  char packageState[0xbc - 0x18];
  ObjectHandle hTarget;
  void ProcessCannibal(Actor *apActor) throw();
  bool SetTargetForPackage(Actor *);
  bool GetCurrentActionComplete() const;
  void SetCurrentActionComplete(bool);
  void AddToProcedureIndexRunning(Actor *, int);
  void SetRunOncePackage(TESPackage *, Actor *);
  bool StopCurrentIdle(Actor &, bool, bool);
};
// src: PC_PDB_2019 0x140e37560
void AIProcess::ProcessCannibal(Actor *apActor) throw() {
  if (!pHigh)
    return;
  if (apActor->nWeaponState) {
    apActor->DrawWeaponMagicHands(false);
    return;
  }
  NiPointer<TESObjectREFR> sptarget;
  ReferenceHandles::GetSmartPointer(hTarget, sptarget);
  if (!sptarget) {
    SetTargetForPackage(apActor);
    ReferenceHandles::GetSmartPointer(hTarget, sptarget);
  }
  if (sptarget && !sptarget.m_pObject->TestFlag(11) &&
      !sptarget.m_pObject->TestFlag(5)) {
    if (apActor->GetWeaponState() >= 3)
      apActor->DrawWeaponMagicHands(false);
    Actor *target = sptarget.m_pObject->cFormType == 0x41
                        ? static_cast<Actor *>(sptarget.m_pObject)
                        : 0;
    if (!GetCurrentActionComplete()) {
      if (pHigh)
        pHigh->fActivationHeight =
            sptarget.m_pObject->data.Location.z - apActor->data.Location.z;
      if (apActor->PerformAction(AnimationSystemUtils_GetDefaultObjectForActionPerkCannibal(), target)) {
        if (apActor == TESObjectREFR_pPlayerRefr)
          CorpseEaten::NotifyOfCorpseEaten();
        if (target)
          target->SetHasBeenEaten(true);
        SetCurrentActionComplete(true);
        if (pHigh)
          pHigh->bPlayIdle = false;
        if (pHigh)
          pHigh->fActivationHeight = 0;
      }
    } else if (pHigh && pHigh->bPlayIdle) {
      AddToProcedureIndexRunning(apActor, 1);
      pPlayer_f->ReenableInputForPlayer();
      if (target) {
        if (!target->GetEditorDead()) {
          target->AttackAlarm(apActor, false);
          target->pCurrentProcess->SetRunOncePackage(0, target);
        }
        apActor->pCurrentProcess->SetRunOncePackage(0, pPlayer_f);
        pPlayer_f->SetAIControlledPackage(false);
        DAT_1458ceb28->StopTempForced3rdPerson();
      }
    }
  } else {
    apActor->pCurrentProcess->StopCurrentIdle(*apActor, true, true);
    AddToProcedureIndexRunning(apActor, 1);
    apActor->pCurrentProcess->SetRunOncePackage(0, pPlayer_f);
    pPlayer_f->SetAIControlledPackage(false);
  }
}
}   // namespace f4m_140e37560

// @f4 0x140e37820
// AIProcess::ClearDialogTarget   aiprocess_high.cpp:2785
namespace f4m_140e37830 {
extern "C" {
    extern uint32_t BSUntypedPointerHandle_hNull;
}

struct FUN_140e37830_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void AIProcess_ClearDialogTarget(FUN_140e37830_Struct* self)
{
    uint64_t rdx = self->unk10;

    if (rdx != 0)
    {
        uint32_t val = BSUntypedPointerHandle_hNull;
        uint32_t* target = (uint32_t*)rdx;
        target[0x440 / 4] = val;
    }
}
}   // namespace f4m_140e37830

// @f4 0x140e37840
// AIProcess::GetSandboxLocation   aiprocess_high.cpp:2260
namespace f4m_140e37850 {
// AIProcess_GetSandboxLocation: returns the value at +0x70 of the linked object, or null without one.

struct LinkedObject
{
    unsigned char pad00[0x70];
    void* value;
};

struct LinkHolder
{
    void* AIProcess_GetSandboxLocation() const;

    unsigned char pad00[0x10];
    LinkedObject* linked;
};

void* LinkHolder::AIProcess_GetSandboxLocation() const
{
    LinkedObject* object = linked;
    if (object) {
        return object->value;
    }
    return object;
}
}   // namespace f4m_140e37850

// @f4 0x140e37860
// AIProcess::SetSandboxLocation   aiprocess_high.cpp:2267
namespace f4m_140e37870 {
// The part's setting at +0x70.  src: reasoned name
struct Part {
    char unknown000[0x70];
    void* setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_SetSandboxLocation(void* value);
};

// Sets the part's setting, if there is a part.
void Owner::AIProcess_SetSandboxLocation(void* value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e37870

// @f4 0x140e37880
// AIProcess::GetSocialTalkTimer   aiprocess_high.cpp:2791
namespace f4m_140e37890 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset384(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[225];
    }
    return 0.0f;
}
}   // namespace f4m_140e37890

// @f4 0x140e378a0
// AIProcess::SetSocialTalkTimer   aiprocess_high.cpp:2797
namespace f4m_140e378b0 {
// AIProcess_SetSocialTalkTimer: sets the float at +0x384 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e378b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint32_t unk380;  // 380
    float    value;  // 384
};

struct Object_140e378b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e378b0* inner;  // 10

    void AIProcess_SetSocialTalkTimer(float a_value);
};

void Object_140e378b0::AIProcess_SetSocialTalkTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e378b0

// @f4 0x140e378c0
// AIProcess::GetDetectAlert   aiprocess_high.cpp:2803
namespace f4m_140e378d0 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset573(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1395]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e378d0

// @f4 0x140e378e0
// AIProcess::SetDetectAlert   aiprocess_high.cpp:2809
namespace f4m_140e378f0 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetDetectAlert(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x573] = v; }
}   // namespace f4m_140e378f0

// @f4 0x140e37900
// AIProcess::SetFistsDrawn   aiprocess_high.cpp:2815
namespace f4m_140e37910 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetFistsDrawn(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x58b] = v; }
}   // namespace f4m_140e37910

// @f4 0x140e37e70
// AIProcess::ResetSearchChatterTimer   aiprocess_high.cpp:2875
namespace f4m_140e37e80 {
// The part's setting at +0x36c.  src: reasoned name
struct Part {
    char unknown000[0x36c];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_ResetSearchChatterTimer();
};

// Sets the part's setting to 2139095039, if there is a part.
void Owner::AIProcess_ResetSearchChatterTimer()
{
    if (part)
        part->setting = 2139095039;
}
}   // namespace f4m_140e37e80

// @f4 0x140e37e90
// AIProcess::GetActorsDetectionEvent   aiprocess_high.cpp:2881
namespace f4m_140e37ea0 {
struct LinkedData
{
    uint8_t unk000[0x4b8];
    void* target;  // 0x4b8
};

struct DataHolder
{
    void* unk00;
    void* unk08;
    LinkedData* data;  // 0x10
};

// Returns the target of the holder's data, or null when there is no data.
void* AIProcess_GetActorsDetectionEvent(const DataHolder* holder)
{
    LinkedData* data = holder->data;
    return data ? data->target : 0;
}
}   // namespace f4m_140e37ea0

// @f4 0x140e37eb0
// AIProcess::SetActorsDetectionEvent   aiprocess_high.cpp:2891
namespace f4m_140e37ec0 {
namespace {

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern unsigned int BSUntypedPointerHandle_hNull;
extern float AITimer_fTimer;
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct MemoryManager_140e37ec0 {
};

struct Result_140e37ec0 {
    uint32_t unk00; 
    float unk04;    
    float unk08;    
    float unk0c;    
    unsigned int unk10;    
    unsigned int unk14;    


    Result_140e37ec0() : unk10(0xff7fffff) {
        unk14 = 0;
        unk00 = 0;
        unk04 = NiPoint3_ZERO;
        unk08 = DAT_145c08da4;
        (&unk0c)[0] = DAT_145c08da8;
        unk10 = 0xff7fffff;
        unk14 = BSUntypedPointerHandle_hNull;
    }
};

struct Holder_140e37ec0 {
    uint8_t unk00[0x4b8];      
    Result_140e37ec0* result;  
};

struct Self_140e37ec0 {
    uint8_t unk00[0x10];       
    Holder_140e37ec0* holder;  
};

struct Arg3_140e37ec0 {
    float unk00; 
    float unk04; 
    float unk08; 
};

struct Extra_140e37ec0 {
    uint8_t unk00[0x28]; 
    uint32_t unk28;      
};


extern "C" void MemoryManager_UpdateInitState(void* allocator, unsigned int* state);
extern "C" void BSPointerHandleManagerInterface_CreateHandle(unsigned int* value, void* ref);
extern "C" void* MemoryManager_Allocate(void* manager, unsigned __int64 size, unsigned int alignment, bool inPlace);

}  // namespace

inline void* operator new(size_t, void* where) { return where; }
inline void operator delete(void*, void*) {}


// src: PC_PDB_2019 0x140e37ec0
void AIProcess_SetActorsDetectionEvent(Self_140e37ec0* self, void* unused, Arg3_140e37ec0* arg3, uint32_t arg4, Extra_140e37ec0* arg5)
{
    Holder_140e37ec0* holder = self->holder;
    if (holder == 0)
        return;

    Result_140e37ec0* result = holder->result;
    if (result == 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        void* mem = MemoryManager_Allocate(DAT_1438cc980, 0x18, 0, false);
        result = mem ? new (mem) Result_140e37ec0() : 0;
    }

    result->unk00 = arg4;
    result->unk04 = arg3->unk00;
    result->unk08 = arg3->unk04;
    result->unk0c = arg3->unk08;

    unsigned int value;
    *(float*)&value = AITimer_fTimer;
    result->unk10 = value;

    if (arg5 != 0 && (arg5->unk28 & 0x3ff) == 0)
        result->unk14 = BSUntypedPointerHandle_hNull;
    else
    {
        BSPointerHandleManagerInterface_CreateHandle((unsigned int*)&value, arg5);
        result->unk14 = value;
    }

    self->holder->result = result;
}
}   // namespace f4m_140e37ec0

// @f4 0x140e37ff0
// AIProcess::RemoveDetectionEvent   aiprocess_high.cpp:2908
namespace f4m_140e38000 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140e38000 {
    uint8_t unk00[0x10];
    uint8_t* unk10;
};

extern "C" void AIProcess_RemoveDetectionEvent(Cls_140e38000* self)
{
    uint8_t* rax = self->unk10;
    if (rax == nullptr) {
        return;
    }
    void* rbx = *reinterpret_cast<void**>(rax + 0x4b8);
    if (rbx == nullptr) {
        return;
    }
    *reinterpret_cast<void**>(rax + 0x4b8) = nullptr;
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
}
}   // namespace f4m_140e38000

// @f4 0x140e38060
// AIProcess::CheckForExpiredDetectionEvent   aiprocess_high.cpp:2918
namespace f4m_140e38070 {
extern float AITimer_fTimer;
extern float DAT_1437259b8;

struct FadeNode_140e38070
{
    char pad00[0x10];
    float fadeValue;   
};

struct ActorOwner_140e38070
{
    char pad00[0x10];
    void* unk10;
};

// src: RTTI
struct Actor
{
    char pad00[0x4b8];
    FadeNode_140e38070* fadeNode;
};

void AIProcess_RemoveDetectionEvent(ActorOwner_140e38070* owner);

void AIProcess_CheckForExpiredDetectionEvent(ActorOwner_140e38070* owner)
{
    Actor* actor = (Actor*)owner->unk10;
    if (actor == NULL)
        return;
    FadeNode_140e38070* fadeNode = actor->fadeNode;
    if (fadeNode == NULL)
        return;
    float diff = AITimer_fTimer - fadeNode->fadeValue;
    if (diff > DAT_1437259b8)
        AIProcess_RemoveDetectionEvent(owner);
}
}   // namespace f4m_140e38070

// @f4 0x140e380a0
// AIProcess::ResetDelayTimer   aiprocess_high.cpp:2928
namespace f4m_140e380b0 {
// The part's setting at +0x398.  src: reasoned name
struct Part {
    char unknown000[0x398];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_ResetDelayTimer();
};

// Sets the part's setting to 0, if there is a part.
void Owner::AIProcess_ResetDelayTimer()
{
    if (part)
        part->setting = 0;
}
}   // namespace f4m_140e380b0

// @f4 0x140e380c0
// AIProcess::ResetTalkTimer   aiprocess_high.cpp:2934
namespace f4m_140e380d0 {
extern "C" {
    extern float DAT_143719390;
}

struct FUN_140e380d0_Object {
    uint8_t unk00[0x10];
    void* ptr;
};

extern "C" void AIProcess_ResetTalkTimer(FUN_140e380d0_Object* self) {
    void* target = self->ptr;

    if (target != nullptr) {
        float val = DAT_143719390;
        *reinterpret_cast<float*>(static_cast<uint8_t*>(target) + 0x364) = val;
    }
}
}   // namespace f4m_140e380d0

// @f4 0x140e380f0
// AIProcess::ClearSubGraphs   aiprocess_high.cpp:3082
namespace f4m_140e38100 {
class Actor;
struct SubgraphHandle;

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacity;
};

template <class T, unsigned int InlineCount>
class BSTSmallArray;

template <>
class BSTSmallArray<SubgraphHandle, 2> {
public:
    const void* Data() const
    {
        return (allocator.capacity & 0x80000000u) ? storage.inlineData : storage.heapData;
    }

    void Clear()
    {
        if (Data()) {
            allocator.Deallocate();
            size = 0;
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union Storage {
        void* heapData;
        uint64_t inlineData[2];
    } storage;
    uint32_t size;
};

namespace BGSAnimationSystemUtils {
void ReleaseSubGraph(const Actor& actor, BSTSmallArray<SubgraphHandle, 2>& subgraphs, bool releaseAssets);
}

struct SubgraphArray : BSTArrayHeapAllocator, BSTArrayBase {
    BSTSmallArray<SubgraphHandle, 2>& operator[](uint32_t index)
    {
        return static_cast<BSTSmallArray<SubgraphHandle, 2>*>(data)[index];
    }
};

struct MiddleHighProcessData {
    char reserved[0x2b8];
    SubgraphArray subgraphs;
    BSTSmallArray<SubgraphHandle, 2> activeSubgraphs;
    BSTSmallArray<SubgraphHandle, 2> previousSubgraphs;
    BSTSmallArray<SubgraphHandle, 2> queuedSubgraphs;
    BSTSmallArray<SubgraphHandle, 2> pendingSubgraphs;
};

class AIProcess {
public:
    void ClearSubGraphs(const Actor& actor, bool releaseAssets);

    void* high;
    MiddleHighProcessData* middleHigh;
};

// src: PC_PDB_2019 0x140e38100
void AIProcess::ClearSubGraphs(const Actor& actor, bool releaseAssets)
{
    if (middleHigh) {
        for (uint32_t index = 0; index < middleHigh->subgraphs.size; ++index) {
            if (middleHigh->subgraphs[index].size != 0) {
                BGSAnimationSystemUtils::ReleaseSubGraph(actor, middleHigh->subgraphs[index], releaseAssets);
            }
        }
        middleHigh->activeSubgraphs.Clear();
        middleHigh->previousSubgraphs.Clear();
        middleHigh->queuedSubgraphs.Clear();
        middleHigh->pendingSubgraphs.Clear();
    }
}
}   // namespace f4m_140e38100

// @f4 0x140e38260
// AIProcess::SetPreloadedInitialSubgraphs   aiprocess_high.cpp:3148
namespace f4m_140e38270 {
void BGSAnimationSystemUtils_ReleaseSubGraph(uint64_t, uint64_t, uint8_t);
void BSTArray_CopyTo(uint64_t, uint64_t);
void BSTArray_CopyTo_2(uint64_t, uint64_t);
void BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess(uint64_t, uint64_t);

void AIProcess_SetPreloadedInitialSubgraphs(int64_t argument1,uint64_t argument2,int64_t argument3)

{
  uint64_t value1;
  int64_t value2;
  int64_t value3;
  
  value1 = *(uint64_t *)(argument3 + 0x30);
  if (*(int64_t *)(argument1 + 8) != 0) {
    value2 = *(int64_t *)(*(int64_t *)(argument1 + 8) + 0x2b8);
    if (*(int *)(value2 + 0x18) != 0) {
      BGSAnimationSystemUtils_ReleaseSubGraph((uint64_t)(argument2),(uint64_t)(value2),(uint8_t)(1));
    }
    BSTArray_CopyTo((uint64_t)(value1),(uint64_t)(*(uint64_t *)(*(int64_t *)(argument1 + 8) + 0x2b8)));
    BSTArray_CopyTo_2((uint64_t)(argument3 + 0xf0),(uint64_t)(*(int64_t *)(argument1 + 8) + 0x2d0));
  }
  value2 = *(int64_t *)(argument3 + 0x30);
  if (*(int64_t *)(argument1 + 8) != 0) {
    value3 = *(int64_t *)(*(int64_t *)(argument1 + 8) + 0x2b8);
    if (*(int *)(value3 + 0x58) != 0) {
      BGSAnimationSystemUtils_ReleaseSubGraph((uint64_t)(argument2),(uint64_t)(value3 + 0x40),(uint8_t)(1));
    }
    BSTArray_CopyTo((uint64_t)(value2 + 0x40),(uint64_t)(*(int64_t *)(*(int64_t *)(argument1 + 8) + 0x2b8) + 0x40));
    BSTArray_CopyTo_2((uint64_t)(argument3 + 0x110),(uint64_t)(*(int64_t *)(argument1 + 8) + 0x310));
  }
  BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess((uint64_t)(argument3 + 0x48),(uint64_t)(argument1));
  BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess((uint64_t)(argument3 + 0x80),(uint64_t)(argument1));
  *(uint8_t *)(argument3 + 0x154) = 1;
  return;
}
}   // namespace f4m_140e38270

// @f4 0x140e384b0
// AIProcess::LoadInitialSubGraphs   aiprocess_high.cpp:3031
namespace f4m_140e384c0 {
struct Object;
struct Arg1;
struct Local8;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

struct Arg1
{
	char pad00[0xb8];
	unsigned __int64 ub8;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

extern unsigned __int64 tes_f;
unsigned int TES_GetCellPriority(unsigned __int64, unsigned __int64, unsigned int);
unsigned char LoadInitialSubgraphsHelper(Arg1*, unsigned __int64, void*, unsigned __int64);

unsigned char AIProcess_LoadInitialSubGraphs(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	Local8 kLocal8;
	if (apThis->u8)
	{
	unsigned int r0 = TES_GetCellPriority(tes_f, apArg1->ub8, 0);
	unsigned __int64 v0 = apThis->u8;
	kLocal8.u0 = (unsigned int)r0;
	unsigned char r1 = LoadInitialSubgraphsHelper(apArg1, auiArg2, &kLocal8, v0);
	return (unsigned char)r1;
	}
	return 0;
}
}   // namespace f4m_140e384c0

// @f4 0x140e38690
// AIProcess::AreInitialSubGraphsLoaded   aiprocess_high.cpp:3070
namespace f4m_140e386a0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x2b8];
    Object3* m2b8; // +0x2b8
};

struct Object3
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    uint8_t pad41[0x5f];
    unsigned char ma0; // +0xa0
};

unsigned char BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(void*, void*, void*);

bool AIProcess_AreInitialSubGraphsLoaded(Object* apArg1, void* apArg2, int apArg3)
{
    if (apArg1->m8 != 0)
    {
        Object3* hoist0 = apArg1->m8->m2b8;
        if ((BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(apArg2, hoist0, &apArg3)) != 0)
        {
            if ((BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(apArg2, &apArg1->m8->m2b8->m40, &apArg3)) != 0)
            {
                if ((BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(apArg2, &apArg1->m8->m2b8->ma0, &apArg3)) != 0)
                {
                    return true;
                }
            }
        }
        return false;
    }
    return true;
}
}   // namespace f4m_140e386a0

// @f4 0x140e38730
// AIProcess::LoadInstantInteractionAnimations   aiprocess_high.cpp:3219
namespace f4m_140e38740 {
// addr: 0x140e38740
// src: reasoned from PC_PDB_2019 0x140e38740 (AIProcess::LoadInstantInteractionAnimations)

class NiPoint3_140e38740;
class TESObjectCELL_140e38740;
class SubgraphHandleArray_140e38740;

enum IO_TASK_PRIORITY_140e38740 { kPriorityDefault_140e38740 = 0 };
enum Role_140e38740 { kRoleFurniture_140e38740 = 2 };

class NiRefObject_140e38740 {
public:
    virtual ~NiRefObject_140e38740();
    virtual void DeleteThis() throw();

    long m_uiRefCount;
};

class BSHandleRefObject_140e38740 : public NiRefObject_140e38740 {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class IKeywordFormBase_140e38740 {
public:
    void* vtbl;
};

class TESObjectREFR_140e38740 {
public:
    char pad00[0x20];
    BSHandleRefObject_140e38740 handleRef;    // 0x20
    char pad30[0x20];
    IKeywordFormBase_140e38740 keywordForm;   // 0x50
    char pad58[0x60];
    TESObjectCELL_140e38740* pParentCell;     // 0xb8
    char padC0[0x74];
    unsigned int uiFormFlags;                 // 0x134
};

class Actor_140e38740 : public TESObjectREFR_140e38740 {
public:
};

template <class T>
class NiPointer_140e38740 {
public:
    NiPointer_140e38740() : m_pObject(0) {}
    ~NiPointer_140e38740()
    {
        if (m_pObject)
            m_pObject->handleRef.DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

struct BSPointerHandle_140e38740 {
    unsigned int uiHandle;
};

// GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer(const BSPointerHandle_140e38740& arHandle, TESObjectREFR_140e38740*& arOut) throw();

class TES_140e38740 {
public:
    IO_TASK_PRIORITY_140e38740 TES_GetCellPriority(const TESObjectCELL_140e38740* apCell, NiPoint3_140e38740* apPos) throw(); // GetCellPriority
};

extern TES_140e38740* tes_f;

// RequestAnimationSubGraph
bool BGSAnimationSystemUtils_RequestAnimationSubGraph(const Actor_140e38740& arActor, const Role_140e38740& arRole,
                   const IKeywordFormBase_140e38740& arKeyword, const IO_TASK_PRIORITY_140e38740& arPriority,
                   SubgraphHandleArray_140e38740& arHandles) throw();
// InitializeActorInstant
bool BGSAnimationSystemUtils_InitializeActorInstant(Actor_140e38740& arActor, bool abInstant) throw();

struct HighProcessData_140e38740 {
    char pad000[0xa0];
    char subGraphs[0x20]; // 0xa0
};

struct MiddleHighProcessData_140e38740 {
    char pad000[0x2b8];
    HighProcessData_140e38740* pHighData;     // 0x2b8
    char pad2c0[0x3a4 - 0x2c0];
    BSPointerHandle_140e38740 hFurniture;     // 0x3a4
    char pad3a8[0x4b8 - 0x3a8];
    bool bInstantInteractionLoaded;           // 0x4b8
};

class AIProcess_140e38740 {
public:
    bool AIProcess_LoadInstantInteractionAnimations(Actor_140e38740& arActor);
    void* pMiddleLow;
    MiddleHighProcessData_140e38740* pMiddleHigh; // 0x08
};

bool AIProcess_140e38740::AIProcess_LoadInstantInteractionAnimations(Actor_140e38740& arActor)
{
    bool bloaded = false;
    if (pMiddleHigh) {
        TESObjectREFR_140e38740* pfurniture = 0;
        BSPointerHandleManagerInterface_GetSmartPointer(pMiddleHigh->hFurniture, pfurniture);
        IO_TASK_PRIORITY_140e38740 epriority = tes_f->TES_GetCellPriority(arActor.pParentCell, 0);
        NiPointer_140e38740<TESObjectREFR_140e38740> spfurniture;
        spfurniture.m_pObject = pfurniture;
        if (spfurniture) {
            if (BGSAnimationSystemUtils_RequestAnimationSubGraph(arActor, kRoleFurniture_140e38740, spfurniture->keywordForm, epriority,
                              *(SubgraphHandleArray_140e38740*)pMiddleHigh->pHighData->subGraphs)) {
                pMiddleHigh->bInstantInteractionLoaded = true;
                bloaded = true;
            }
        }
    }
    if (!bloaded) {
        if (BGSAnimationSystemUtils_InitializeActorInstant(arActor, true))
            bloaded = (arActor.uiFormFlags & 0xc0000) == 0x80000;
    }
    return bloaded;
}
}   // namespace f4m_140e38740

// @f4 0x140e38a70
// AIProcess::IsInstantInteractionInProgress   aiprocess_high.cpp:3346
namespace f4m_140e38a80 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4B8(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1208]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e38a80

// @f4 0x140e38a90
// AIProcess::IsCurrentFurnitureSubgraphFinishedLoading   aiprocess_high.cpp:3196
namespace f4m_140e38aa0 {
class TESObjectCELL;
class NiPoint3;
enum IO_TASK_PRIORITY : int;
class TES {
public:
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL*, NiPoint3*);
};
extern TES* tes_f;

template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

class TESObjectREFR {
public:
    TESObjectCELL* GetParentCell() const { return FieldAt<TESObjectCELL*>(this, 0xb8); }
};
class Actor : public TESObjectREFR {};
struct SubgraphHandle { uint64_t value; };
template <class T, unsigned N>
struct SmallArrayStorage {
    uint32_t capacityAndFlags;
    union { T* heap; T local[N]; } storage;
};
template <class T, unsigned N>
class BSTSmallArray : public SmallArrayStorage<T, N>, public BSTArrayBase {};
typedef BSTSmallArray<SubgraphHandle, 2> SubgraphHandles;
namespace BGSAnimationSystemUtils {
    bool IsAnimationSubGraphLoaded(const Actor&, const SubgraphHandles&, const IO_TASK_PRIORITY&);
}

struct ActorSubgraphs {
    const SubgraphHandles& CurrentFurniture() const { return FieldAt<SubgraphHandles>(this, 0xa0); }
};
struct MiddleHighProcessData {
    const ActorSubgraphs* Subgraphs() const { return FieldAt<ActorSubgraphs*>(this, 0x2b8); }
};
class AIProcess {
public:
    bool IsCurrentFurnitureSubgraphFinishedLoading(const Actor&) const;
private:
    class MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

static inline bool IsSubgraphLoaded(const Actor& actor, const SubgraphHandles& handles, IO_TASK_PRIORITY priority)
{
    return handles.size && BGSAnimationSystemUtils::IsAnimationSubGraphLoaded(actor, handles, priority);
}

// src: PC_PDB_2019 0x140e38aa0
bool AIProcess::IsCurrentFurnitureSubgraphFinishedLoading(const Actor& actor) const
{
    if (const MiddleHighProcessData* middleHigh = pMiddleHigh) {
        const SubgraphHandles& furniture = middleHigh->Subgraphs()->CurrentFurniture();
        if (IsSubgraphLoaded(actor, furniture, tes_f->GetCellPriority(actor.GetParentCell(), 0)))
            return true;
    }
    return false;
}
}   // namespace f4m_140e38aa0

// @f4 0x140e38b10
// AIProcess::IsDefaultSubgraphFinishedLoading   aiprocess_high.cpp:3203
namespace f4m_140e38b20 {
class NiPoint3;
enum IO_TASK_PRIORITY : int;
class TES {
public:
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL*, NiPoint3*);
};
extern TES* tes_f;

struct SubgraphHandle { uint64_t value; };
template <class T, unsigned N>
struct SmallArrayStorage {
    uint32_t capacityAndFlags;
    union { T* heap; T local[N]; } storage;
};
template <class T, unsigned N>
class BSTSmallArray : public SmallArrayStorage<T, N>, public BSTArrayBase {};
typedef BSTSmallArray<SubgraphHandle, 2> SubgraphHandles;
namespace BGSAnimationSystemUtils {
    bool IsAnimationSubGraphLoaded(const Actor&, const SubgraphHandles&, const IO_TASK_PRIORITY&);
}

static inline bool IsPendingSubgraphLoaded(const Actor& actor, const SubgraphHandles& pending, IO_TASK_PRIORITY priority)
{
    return pending.size && BGSAnimationSystemUtils::IsAnimationSubGraphLoaded(actor, pending, priority);
}
struct ActorSubgraphs {
    SubgraphHandles currentDefault;
    SubgraphHandles pendingDefault;
    SubgraphHandles currentWeapon;
    SubgraphHandles pendingWeapon;
};
struct MiddleHighProcessData {
    char precedingSubgraphs[0x2b8];
    ActorSubgraphs* subgraphs;
};
class AIProcess {
public:
    bool IsDefaultSubgraphFinishedLoading(const Actor&) const;
    class MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e38b20
bool AIProcess::IsDefaultSubgraphFinishedLoading(const Actor& actor) const
{
    if (const MiddleHighProcessData* middleHigh = pMiddleHigh) {
        const SubgraphHandles& pending = middleHigh->subgraphs->pendingDefault;
        if (IsPendingSubgraphLoaded(actor, pending, tes_f->GetCellPriority(actor.pParentCell, 0)))
            return true;
    }
    return false;
}
}   // namespace f4m_140e38b20

// @f4 0x140e38b90
// AIProcess::RequestLoadAnimationsForDefaultChange   aiprocess_high.cpp:3421
namespace f4m_140e38ba0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8;
};

struct Object2
{
    uint8_t pad0[0x2b8];
    Object3* __restrict m2b8;
    uint8_t pad2c0[0x10];
    unsigned char m2d0;
    bool pad2d1[0x1f];
    unsigned char m2f0;
};

struct Object3
{
    uint8_t pad0[0x20];
    bool m20;
    uint8_t pad21[0x17];
    uint32_t m38;
};

struct Object4
{
    int m0;
    int8_t pad4[4];
    void* m8;
    uint8_t pad10[0x8];
    int m18;
};

struct Object5
{
    uint8_t pad0[184];
    void* __restrict mb8;
};

extern void* TESObjectREFR_pPlayerRefr;
extern void* tes_f;
extern "C" int TES_GetCellPriority(void*, void*, int) throw();
extern "C" bool RequestDefaultSubGraph_f(void*, void*, void*, void*) throw();
extern "C" unsigned char IsDefaultAnimationChangeNecessary_f(void*, void*);
extern "C" void BGSAnimationSystemUtils_ReleaseSubGraph(void*, void*, unsigned char);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void*) throw();
char AIProcess_RequestLoadAnimationsForDefaultChange(Object* apArg1, Object5* __restrict apArg2)
{
    bool ret_p2;
    
    if ((&apArg1->m8)[0] != 0)
    {
        
        Object3* value = (&apArg1->m8->m2b8)[0];
        unsigned char result;
        Object4* value2 = (Object4*)&apArg1->m8->m2f0;
        result = IsDefaultAnimationChangeNecessary_f(apArg2, &apArg1->m8->m2d0);
        if (0 != result)
        {
            int tmp;
            if (0 != (&value->m38)[0])
            {
                {
                  unsigned char result2 = IsDefaultAnimationChangeNecessary_f(apArg2, value2);
                  if (0 == result2)
                  {
                      { ret_p2 = true; goto exit_p2; }
                  }
                  BGSAnimationSystemUtils_ReleaseSubGraph(apArg2, &value->m20, 1);
                }
                void* value6 = &value2->m8;
                if ((0x80000000 & value2->m0) != 0)
                {
                    value6 = &value2->m8;
                }
                else
                {
                    value6 = (&value2->m8)[0];
                }
                if (value6 != 0)
                {
                    BSTSmallArrayHeapAllocatorCore_Deallocate(value2);
                    (&value2->m18)[0] = 0;
                }
            }
            if ((void*)apArg2 == (void*)TESObjectREFR_pPlayerRefr)
            {
                tmp = 0;
            }
            else
            {
                tmp = (TES_GetCellPriority(tes_f, (&apArg2->mb8)[0], 0));
            }
            unsigned char result6 = RequestDefaultSubGraph_f(apArg2, &tmp, &value->m20, value2);
            if (result6 != 0)
            {
                { ret_p2 = true; goto exit_p2; }
            }
        }
    }
    ret_p2 = false;
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_140e38ba0

// @f4 0x140e38c90
// AIProcess::ClearUnusedDefaultAnimationSet   aiprocess_high.cpp:3475
namespace f4m_140e38ca0 {
uint64_t ClearUnusedSubgraph_f(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

extern unsigned char IsDefaultAnimationChangeNecessary_2[];

void AIProcess_ClearUnusedDefaultAnimationSet(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x2b8);
    ClearUnusedSubgraph_f(arg2, reinterpret_cast<uintptr_t>(IsDefaultAnimationChangeNecessary_2), (value1 + 0x2d0), value2, value1 + 0x2f0, value2 + 0x20);
    return;
}
}   // namespace f4m_140e38ca0

// @f4 0x140e38ce0
// AIProcess::HasDefaultAnimationSet   aiprocess_high.cpp:3482
namespace f4m_140e38cf0 {
struct Object;
struct Type1_8;
struct Type2_2b8;

struct Object
{
	char pad00[0x8];
	Type1_8* p8;
};

struct Type1_8
{
	char pad00[0x2b8];
	Type2_2b8* p2b8;
};

struct Type2_2b8
{
	char pad00[0x18];
	unsigned int u18;
	char pad1c[0x1c];
	unsigned int u38;
};



unsigned char AIProcess_HasDefaultAnimationSet(Object* apThis)
{
	Type1_8* v0 = apThis->p8;
	if (v0)
	{
	Type2_2b8* v1 = v0->p2b8;
	if (v1->u18 || v1->u38)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140e38cf0

// @f4 0x140e38d10
// AIProcess::CurrentlyLoadingDefaultSet   aiprocess_high.cpp:3496
namespace f4m_140e38d20 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalDwordAt8Offset308(const uint32_t* const* fields) {
    const uint32_t* values = fields[1];
    if (values && values[194]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e38d20

// @f4 0x140e38d30
// AIProcess::IsWeaponSubgraphFinishedLoading   aiprocess_high.cpp:3211
namespace f4m_140e38d40 {
class NiPoint3;
enum IO_TASK_PRIORITY : int;
class TES {
public:
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL*, NiPoint3*);
};
extern TES* tes_f;

struct SubgraphHandle { uint64_t value; };
template <class T, unsigned N>
struct SmallArrayStorage {
    uint32_t capacityAndFlags;
    union { T* heap; T local[N]; } storage;
};
template <class T, unsigned N>
class BSTSmallArray : public SmallArrayStorage<T, N>, public BSTArrayBase {};
typedef BSTSmallArray<SubgraphHandle, 2> SubgraphHandles;
namespace BGSAnimationSystemUtils {
    bool IsAnimationSubGraphLoaded(const Actor&, const SubgraphHandles&, const IO_TASK_PRIORITY&);
}

static inline bool IsPendingSubgraphLoaded(const Actor& actor, const SubgraphHandles& pending, IO_TASK_PRIORITY priority)
{
    return pending.size && BGSAnimationSystemUtils::IsAnimationSubGraphLoaded(actor, pending, priority);
}
struct ActorSubgraphs {
    SubgraphHandles currentDefault;
    SubgraphHandles pendingDefault;
    SubgraphHandles currentWeapon;
    SubgraphHandles pendingWeapon;
};
struct MiddleHighProcessData {
    char precedingSubgraphs[0x2b8];
    ActorSubgraphs* subgraphs;
};
class AIProcess {
public:
    bool IsWeaponSubgraphFinishedLoading(const Actor&) const;
    class MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e38d40
bool AIProcess::IsWeaponSubgraphFinishedLoading(const Actor& actor) const
{
    if (const MiddleHighProcessData* middleHigh = pMiddleHigh) {
        const SubgraphHandles& pending = middleHigh->subgraphs->pendingWeapon;
        if (IsPendingSubgraphLoaded(actor, pending, tes_f->GetCellPriority(actor.pParentCell, 0)))
            return true;
    }
    return false;
}
}   // namespace f4m_140e38d40

// @f4 0x140e38db0
// AIProcess::RequestLoadAnimationsForWeaponChange   aiprocess_high.cpp:3431
namespace f4m_140e38dc0 {
// src: PC_PDB_2019 0x140e38dc0
// bool AIProcess::RequestLoadAnimationsForWeaponChange(Actor& arActor) (Game/AI/Process/AIProcess.cpp): when the
// equipped weapon needs other animations, releases the weapon subgraphs held so far and requests the new ones at the
// actor's cell priority (the player's at the highest).

class NiPoint3;

// src: PC_PDB_2019 (IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apPosition);
};

// src: PC_PDB_2019 (SubgraphHandle)
struct SubgraphHandle
{
    unsigned __int64 uiHandle;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    __forceinline void Clear()
    {
        if (this->GetBuffer()) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

typedef BSTSmallArray<SubgraphHandle, 2> SubgraphHandleArray;

namespace BGSAnimationSystemUtils
{
    void ReleaseSubGraph(const Actor& arActor, SubgraphHandleArray& arSubGraphs, bool abForce);
}

// `anonymous namespace'::IsWeaponAnimationChangeNecessary
bool IsWeaponAnimationChangeNecessary_f(Actor& arActor, SubgraphHandleArray& arSubGraphs);
// `anonymous namespace'::RequestWeaponSubGraph
bool RequestWeaponSubGraph_f(Actor& arActor, const IO_TASK_PRIORITY& aePriority, SubgraphHandleArray& arReleased,
                   SubgraphHandleArray& arRequested);

// src: PC_PDB_2019 (the weapon animation state, reduced)
struct WeaponAnimationData
{
    char unk00[0x60];
    SubgraphHandleArray WeaponSubGraphs;   // 60
};

// src: PC_PDB_2019 (MiddleHighProcessData, reduced)
class MiddleHighProcessData
{
public:
    char unk000[0x2B8];
    WeaponAnimationData* pWeaponAnimation;       // 2B8
    char unk2C0[0x310 - 0x2C0];
    SubgraphHandleArray CurrentWeaponSubGraphs;  // 310
    SubgraphHandleArray LoadingWeaponSubGraphs;  // 330
};

class PlayerCharacter;
extern Actor* TESObjectREFR_pPlayerRefr;   // PlayerCharacter::Singleton
extern TES* tes_f;     // TES singleton

class AIProcess
{
public:
    bool RequestLoadAnimationsForWeaponChange(Actor& arActor);

    void* pMiddleLow;                      // 00
    MiddleHighProcessData* pMiddleHigh;    // 08
};

bool AIProcess::RequestLoadAnimationsForWeaponChange(Actor& arActor)
{
    MiddleHighProcessData* pData = pMiddleHigh;
    if (pData) {
        WeaponAnimationData* pWeapon = pData->pWeaponAnimation;
        SubgraphHandleArray& rLoading = pData->LoadingWeaponSubGraphs;
        if (IsWeaponAnimationChangeNecessary_f(arActor, pData->CurrentWeaponSubGraphs)) {
            if (pWeapon->WeaponSubGraphs.size) {
                if (!IsWeaponAnimationChangeNecessary_f(arActor, rLoading))
                    goto Requested;
                BGSAnimationSystemUtils::ReleaseSubGraph(arActor, pWeapon->WeaponSubGraphs, true);
                rLoading.Clear();
            }
            IO_TASK_PRIORITY ePriority;
            if (&arActor == TESObjectREFR_pPlayerRefr)
                ePriority = IO_TASK_PRIORITY_CRITICAL;
            else
                ePriority = tes_f->GetCellPriority(arActor.pParentCell, 0);
            if (RequestWeaponSubGraph_f(arActor, ePriority, pWeapon->WeaponSubGraphs, rLoading)) {
            Requested:
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140e38dc0

// @f4 0x140e38eb0
// AIProcess::ClearUnusedWeaponAnimationSet   aiprocess_high.cpp:3489
namespace f4m_140e38ec0 {
uint64_t ClearUnusedSubgraph_f(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

extern unsigned char IsWeaponAnimationChangeNecessary_2[];

void AIProcess_ClearUnusedWeaponAnimationSet(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x2b8);
    ClearUnusedSubgraph_f(arg2, reinterpret_cast<uintptr_t>(IsWeaponAnimationChangeNecessary_2), (value1 + 0x310), (value2 + 0x40), value1 + 0x330, value2 + 0x60);
    return;
}
}   // namespace f4m_140e38ec0

// @f4 0x140e38f10
// AIProcess::CurrentlyLoadingWeaponSet   aiprocess_high.cpp:3502
namespace f4m_140e38f20 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalDwordAt8Offset348(const uint32_t* const* fields) {
    const uint32_t* values = fields[1];
    if (values && values[210]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e38f20

// @f4 0x140e38f30
// AIProcess::GetWeaponSubgraphID   aiprocess_high.cpp:3508
namespace f4m_140e38f40 {
// addr: 0x140e38f40
// src: public symbols, PC_PDB_2019 0x140e38f40 (AIProcess::GetWeaponSubgraphID)

struct SubgraphIdentifier_140e38f40 {
    unsigned __int64 ulIdentifier;
};

SubgraphIdentifier_140e38f40* SubgraphIdentifier_ctor(SubgraphIdentifier_140e38f40* apOut);

struct MiddleHighProcessData_140e38f40 {
    char pad[0x310];
    unsigned int capacity;
    unsigned int pad2;
    union { SubgraphIdentifier_140e38f40* heap; SubgraphIdentifier_140e38f40 inl; } data;
    unsigned int pad3[2];
    unsigned int size;
};

class AIProcess_140e38f40 {
public:
    void* pMiddleLow;
    MiddleHighProcessData_140e38f40* pMiddleHigh;
    SubgraphIdentifier_140e38f40 AIProcess_GetWeaponSubgraphID();
};

SubgraphIdentifier_140e38f40 AIProcess_140e38f40::AIProcess_GetWeaponSubgraphID()
{
    SubgraphIdentifier_140e38f40 tmp;
    SubgraphIdentifier_140e38f40* p;
    if (pMiddleHigh && pMiddleHigh->size) {
        const SubgraphIdentifier_140e38f40* e = (pMiddleHigh->capacity & 0x80000000) ? &pMiddleHigh->data.inl : pMiddleHigh->data.heap;
        tmp = *e;
        p = &tmp;
    } else {
        p = SubgraphIdentifier_ctor(&tmp);
    }
    return *p;
}
}   // namespace f4m_140e38f40

// @f4 0x140e38fc0
// AIProcess::QueueItemEquip   aiprocess_high.cpp:3514
namespace f4m_140e38fd0 {
struct Sub_140e38fd0 {
    uint8_t unk000[0x594];
    uint8_t unk594;
};

struct Obj_140e38fd0 {
    uint64_t unk00;
    uint64_t unk08;
    Sub_140e38fd0* unk10;
};

extern "C" bool AIProcess_QueueItemEquip(Obj_140e38fd0* self)
{
    Sub_140e38fd0* sub = self->unk10;
    bool result = sub != nullptr;
    if (result)
    {
        sub->unk594 = 1;
    }
    return result;
}
}   // namespace f4m_140e38fd0

// @f4 0x140e38fe0
// AIProcess::IsItemEquipQueued   aiprocess_high.cpp:3523
namespace f4m_140e38ff0 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset594(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1428]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e38ff0

// @f4 0x140e39000
// AIProcess::ClearItemEquipQueued   aiprocess_high.cpp:3528
namespace f4m_140e39010 {
// The part's setting at +0x594.  src: reasoned name
struct Part {
    char unknown000[0x594];
    uint8_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_ClearItemEquipQueued();
};

// Sets the part's setting to 0, if there is a part.
void Owner::AIProcess_ClearItemEquipQueued()
{
    if (part)
        part->setting = 0;
}
}   // namespace f4m_140e39010

// @f4 0x140e39020
// AIProcess::SetProcessingForceEquip   aiprocess_high.cpp:3535
namespace f4m_140e39030 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetProcessingForceEquip(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x599] = v; }
}   // namespace f4m_140e39030

// @f4 0x140e39040
// AIProcess::IsProcessingForceEquip   aiprocess_high.cpp:3542
namespace f4m_140e39050 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset599(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1433]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e39050

// @f4 0x140e39060
// AIProcess::IsDoingCommand   aiprocess_high.cpp:3556
namespace f4m_140e39070 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset595(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1429]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e39070

// @f4 0x140e39080
// AIProcess::SetDoingCommand   aiprocess_high.cpp:3548
namespace f4m_140e39090 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetDoingCommand(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x595] = v; }
}   // namespace f4m_140e39090

// @f4 0x140e390a0
// AIProcess::IsPCapLineFired   aiprocess_high.cpp:3563
namespace f4m_140e390b0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x596.  src: reasoned name
struct Part {
    char unknown000[0x596];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool AIProcess_IsPCapLineFired() const;
};

// The part's value, or the default when there is no part.
bool Owner::AIProcess_IsPCapLineFired() const
{
    return part ? part->flag : false;
}
}   // namespace f4m_140e390b0

// @f4 0x140e390c0
// AIProcess::SetPCapLineFired   aiprocess_high.cpp:3572
namespace f4m_140e390d0 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetPCapLineFired(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x596] = v; }
}   // namespace f4m_140e390d0

// @f4 0x140e390e0
// AIProcess::IsPlayingPCap   aiprocess_high.cpp:3598
namespace f4m_140e390f0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x59a.  src: reasoned name
struct Part {
    char unknown000[0x59a];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool AIProcess_IsPlayingPCap() const;
};

// The part's value, or the default when there is no part.
bool Owner::AIProcess_IsPlayingPCap() const
{
    return part ? part->flag : false;
}
}   // namespace f4m_140e390f0

// @f4 0x140e39100
// AIProcess::SetPlayingPCap   aiprocess_high.cpp:3607
namespace f4m_140e39110 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetPlayingPCap(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x59a] = v; }
}   // namespace f4m_140e39110

// @f4 0x140e39120
// AIProcess::IsPCapLineFailed   aiprocess_high.cpp:3579
namespace f4m_140e39130 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x59e.  src: reasoned name
struct Part {
    char unknown000[0x59e];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool AIProcess_IsPCapLineFailed() const;
};

// The part's value, or the default when there is no part.
bool Owner::AIProcess_IsPCapLineFailed() const
{
    return part ? part->flag : false;
}
}   // namespace f4m_140e39130

// @f4 0x140e39140
// AIProcess::SetPCapLineFailed   aiprocess_high.cpp:3588
namespace f4m_140e39150 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetPCapLineFailed(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x59e] = v; }
}   // namespace f4m_140e39150

// @f4 0x140e39160
// AIProcess::LoadFurnitureSubGraph   aiprocess_high.cpp:3688
namespace f4m_140e39170 {
class NiPoint3_140e39170;
class TESObjectCELL_140e39170;
class SubgraphHandleArray_140e39170;

enum IO_TASK_PRIORITY_140e39170 { kPriorityDefault_140e39170 = 0 };

enum Role_140e39170 { kRoleFurniture_140e39170 = 2 };

class IKeywordFormBase_140e39170 {
public:
    void* vtbl;
};

class TESFormData_140e39170 {
public:
    char pad00[0x50];
};

class TESObjectREFR_140e39170 : public TESFormData_140e39170, public IKeywordFormBase_140e39170 {
public:
    char pad58[0x60];
    TESObjectCELL_140e39170* pParentCell; // 0xb8
};

class Actor_140e39170 : public TESObjectREFR_140e39170 {
public:
    TESObjectCELL_140e39170* GetParentCell() const { return pParentCell; }
};

class TES_140e39170 {
public:
    IO_TASK_PRIORITY_140e39170 TES_GetCellPriority(const TESObjectCELL_140e39170* apCell, NiPoint3_140e39170* apPos); // GetCellPriority
};

extern TES_140e39170* tes_f;

// ReleaseSubGraph
void BGSAnimationSystemUtils_ReleaseSubGraph(const Actor_140e39170& arActor, SubgraphHandleArray_140e39170& arHandles, bool abFlag);
// RequestAnimationSubGraph
bool BGSAnimationSystemUtils_RequestAnimationSubGraph(const Actor_140e39170& arActor, const Role_140e39170& arRole,
                   const IKeywordFormBase_140e39170& arKeyword, const IO_TASK_PRIORITY_140e39170& arPriority,
                   SubgraphHandleArray_140e39170& arHandles);

struct HighProcessData_140e39170 {
    char pad000[0xc0];
    char furnitureSubGraphs[0x20]; // 0xc0
};

struct MiddleHighProcessData_140e39170 {
    char pad000[0x2b8];
    HighProcessData_140e39170* pHighData; // 0x2b8
    char pad2c0[0x1f7];
    bool bFurnitureAnimPlayed; // 0x4b7
};

class AIProcess_140e39170 {
public:
    void AIProcess_LoadFurnitureSubGraph(const Actor_140e39170& arActor, TESObjectREFR_140e39170* arFurniture, bool abResetFurnitureAnimPlayed);
    void* pad00;
    MiddleHighProcessData_140e39170* pMiddleHigh; // 0x08
};

// addr: 0x140e39170
// src: reasoned from PC_PDB_2019 0x140e39170 (AIProcess::LoadFurnitureSubGraph)
void AIProcess_140e39170::AIProcess_LoadFurnitureSubGraph(const Actor_140e39170& arActor, TESObjectREFR_140e39170* arFurniture, bool abResetFurnitureAnimPlayed)
{
    if (pMiddleHigh) {
        BGSAnimationSystemUtils_ReleaseSubGraph(arActor, *(SubgraphHandleArray_140e39170*)pMiddleHigh->pHighData->furnitureSubGraphs, true);
        pMiddleHigh->bFurnitureAnimPlayed = !abResetFurnitureAnimPlayed && pMiddleHigh->bFurnitureAnimPlayed;
        IO_TASK_PRIORITY_140e39170 epriority = tes_f->TES_GetCellPriority(arActor.GetParentCell(), 0);
        BGSAnimationSystemUtils_RequestAnimationSubGraph(arActor, kRoleFurniture_140e39170, *(IKeywordFormBase_140e39170*)arFurniture, epriority, *(SubgraphHandleArray_140e39170*)pMiddleHigh->pHighData->furnitureSubGraphs);
    }
}
}   // namespace f4m_140e39170

// @f4 0x140e39240
// AIProcess::SwapFurnitureSubGraphs   aiprocess_high.cpp:3705
namespace f4m_140e39250 {
uint64_t BGSAnimationSystemUtils_SwapSubGraphContainers(uint64_t, uint64_t);

void AIProcess_SwapFurnitureSubGraphs(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x2b8);
    BGSAnimationSystemUtils_SwapSubGraphContainers((value2 + 0xa0), value2 + 0xc0);
    return;
}
}   // namespace f4m_140e39250

// @f4 0x140e39270
// AIProcess::ReleaseFurnitureSubGraphs   aiprocess_high.cpp:3718
namespace f4m_140e39280 {
// The part of the owner this function uses.  src: reasoned name
struct AttachTarget
{
    char pad0[0x2B8];
    void* m_pField2B8;  // +0x2B8
};

// The owner of the attachment target.  src: reasoned name
struct AttachOwner
{
    char pad0[8];
    AttachTarget* m_pTarget;  // +0x08
};

// Applies one attachment point to the object.  src: reasoned name
extern "C" void BGSAnimationSystemUtils_ReleaseSubGraph(void* aObject, void* aPoint, bool aFlag);

// Applies the two requested attachment points.
// src: reasoned name
void AIProcess_ReleaseFurnitureSubGraphs(AttachOwner* self, void* aObject, bool aFirst, bool aSecond)
{
    AttachTarget* target = self->m_pTarget;
    if (!target)
        return;

    if (aFirst)
        BGSAnimationSystemUtils_ReleaseSubGraph(aObject, (char*)target->m_pField2B8 + 0xC0, true);

    if (aSecond)
    {
        AttachTarget* again = self->m_pTarget;
        BGSAnimationSystemUtils_ReleaseSubGraph(aObject, (char*)again->m_pField2B8 + 0xA0, true);
    }
}
}   // namespace f4m_140e39280

// @f4 0x140e392f0
// AIProcess::QueueAnimationAction   aiprocess_high.cpp:3615
namespace f4m_140e39300 {
extern "C" {
    extern void BSTArray_Add(void* rcx);
}

extern "C" void AIProcess_QueueAnimationAction(void* rcx)
{
    void* unk10 = *(void**)((uint8_t*)rcx + 0x10);

    if (unk10 != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)unk10 + 0x4d8;
        BSTArray_Add(adjusted_ptr);
    }
}
}   // namespace f4m_140e39300

// @f4 0x140e39310
// AIProcess::QueueAnimationGraphAdjustments   aiprocess_high.cpp:3622
namespace f4m_140e39320 {
// The record kept at +0x4f0 inside the object that Holder points to at +0x10 (its layout is not known).
struct Record4F0;
void BSTObjectArena_AppendTo(void* a_out, Record4F0* a_record);

struct Holder
{
	void* m_unk00;
	void* m_unk08;
	char* m_object;

	void AIProcess_QueueAnimationGraphAdjustments(void* a_out);
};

// Fills a_out from the record at +0x4f0 of the object at +0x10, when there is an object.
void Holder::AIProcess_QueueAnimationGraphAdjustments(void* a_out)
{
	if (m_object)
		BSTObjectArena_AppendTo(a_out, reinterpret_cast<Record4F0*>(m_object + 0x4f0));
}
}   // namespace f4m_140e39320

// @f4 0x140e39340
// AIProcess::GetLastQueuedAnimationGraphAdjustments   aiprocess_high.cpp:3629
namespace f4m_140e39350 {
extern "C" {
    extern void BSTArray_CopyTo_3(void* rcx);
}

extern "C" void AIProcess_GetLastQueuedAnimationGraphAdjustments(void* rcx)
{
    void* unk10 = *(void**)((uint8_t*)rcx + 0x10);

    if (unk10 != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)unk10 + 0x508;
        BSTArray_CopyTo_3(adjusted_ptr);
    }
}
}   // namespace f4m_140e39350

// @f4 0x140e39360
// AIProcess::RunQueuedAnimationActionAndAdjustments   aiprocess_high.cpp:3638
namespace f4m_140e39370 {
class BGSAction;
class TESObjectREFR;
extern void BSFixedString_ctor(BSFixedString*) throw();
extern void BSFixedString_dtor(BSFixedString*) throw();
extern unsigned BSFixedString_QLength(const BSFixedString*) throw();
struct ActionString : BSFixedString {
    ActionString() { BSFixedString_ctor(this); }
    ~ActionString() { BSFixedString_dtor(this); }
};
class ActionInput {
public:
    enum ACTIONPRIORITY { Normal = 2 };
    struct Data {
        union {
            float f;
            unsigned u;
        };
        Data(float value) : f(value) {}
    };

protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR*, BGSAction*, TESObjectREFR*, Data) throw();

public:
    virtual ~ActionInput() throw();
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    TESObjectREFR* spRef;
    TESObjectREFR* spTargetRef;
    BGSAction* pAction;
    unsigned ePriority;
    Data ActionData;
};
class TESIdleForm;
class ActionOutput {
public:
    ActionString AnimEvent, TargetAnimEvent;
    unsigned iResult;
    TESIdleForm* pSequence;
    const TESIdleForm* pAnimObjIdle;
    unsigned uiSequenceIndex;
    ActionOutput() throw() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
    virtual ~BGSActionData() throw() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt() throw();
    unsigned uiFlags;
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target,
                  Data data) throw()
        : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt() throw();
    TESActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target,
                  Data data) throw()
        : BGSActionData(priority, source, action, target, data) {}
};

class TESObjectREFR {
public:
    char formAndReference[0x48];
};
struct IAnimationGraphManagerHolder {
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraph(const BSFixedString&);
};
class Actor : public TESObjectREFR { public: IAnimationGraphManagerHolder graph; };
struct Adjustment {
    BSFixedString name;
    union { int i; float f; } value;
    bool isFloat, isVariable;
};
struct Adjustments : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    Adjustment* begin() const { return empty() ? 0 : static_cast<Adjustment*>(data); }
    Adjustment* end() const { return empty() ? 0 : static_cast<Adjustment*>(data)+size; }
    void clear() {
        Adjustment* p = static_cast<Adjustment*>(data);
        if (p) {
            unsigned n = size;
            if (n) {
                size_t count = n;
                do {
                    BSFixedString_dtor(&p->name);
                    ++p;
                } while (--count);
            }
            size = 0;
        }
    }
};
struct ActionQueue {
    unsigned capacity;
    union { int* external; int local[2]; };
    unsigned size;
    int* buffer() { return capacity & 0x80000000 ? local : external; }
};
struct HighProcessData {
    char state[0x4d8];
    ActionQueue queuedActions;
    Adjustments queuedAdjustments, previousAdjustments;
};
class AIProcess {
public:
    char lowerProcess[16];
    HighProcessData* pHigh;
    void SetDesiredPathingDataFromMovementController(const Actor&) throw();
    void ClearDesiredPathingData() throw();
    void RunQueuedAnimationActionAndAdjustments(Actor& arActor);
};
struct BGSDefaultObjectManager { char formState[32]; BGSAction* objects[394]; };
extern BGSDefaultObjectManager& BSTSingletonImplicit_QInstance() throw();
extern bool IsInArray_f(const Adjustments&,const Adjustment&) throw();
extern bool IAnimationGraphManagerHolder_SetGraphVariable(IAnimationGraphManagerHolder*,const BSFixedString&,float) throw();
extern bool IAnimationGraphManagerHolder_SetGraphVariable_2(IAnimationGraphManagerHolder*,const BSFixedString&,int) throw();
extern bool DAT_143794d50;
template<class T> inline void Swap(T& a,T& b) { T tmp=a; a=b; b=tmp; }

// src: PC_PDB_2019 0x140e39370
void AIProcess::RunQueuedAnimationActionAndAdjustments(Actor& arActor) {
    if (!pHigh) return;
    if (pHigh->queuedActions.size || pHigh->queuedAdjustments.size) {
        SetDesiredPathingDataFromMovementController(arActor);
        for (const Adjustment& item : pHigh->queuedAdjustments) {
            if (!IsInArray_f(pHigh->previousAdjustments,item) && BSFixedString_QLength(&item.name)) {
                if (item.isVariable) {
                    if (item.isFloat) IAnimationGraphManagerHolder_SetGraphVariable(&arActor.graph,item.name,item.value.f);
                    else IAnimationGraphManagerHolder_SetGraphVariable_2(&arActor.graph,item.name,item.value.i);
                } else if (DAT_143794d50) arActor.graph.NotifyAnimationGraph(item.name);
            }
        }
        for (unsigned i=0;i<pHigh->queuedActions.size;++i) {
            int key=pHigh->queuedActions.buffer()[i];
            BGSAction* action = BSTSingletonImplicit_QInstance().objects[key];
            if (action) {
                TESActionData actionData(ActionInput::Normal,&arActor,action,0,ActionInput::Data(0));
                actionData.DoIt();
            }
        }
    }
    if (pHigh->queuedActions.buffer()) pHigh->queuedActions.size=0;
    HighProcessData* high=pHigh;
    Swap(high->previousAdjustments.size,high->queuedAdjustments.size);
    Swap(high->previousAdjustments.capacity,high->queuedAdjustments.capacity);
    Swap(high->previousAdjustments.data,high->queuedAdjustments.data);
    pHigh->queuedAdjustments.clear();
    ClearDesiredPathingData();
}
}   // namespace f4m_140e39370

// @f4 0x140e398b0
// AIProcess::GetAwarePlayerTimer   aiprocess_high.cpp:3821
namespace f4m_140e398c0 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset3F8(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[254];
    }
    return 0.0f;
}
}   // namespace f4m_140e398c0

// @f4 0x140e398d0
// AIProcess::ModAwarePlayerTimer   aiprocess_high.cpp:3827
namespace f4m_140e398e0 {
void AIProcess_ModAwarePlayerTimer(uint64_t arg1, float arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1 == 0)) {
        const float value2 = *reinterpret_cast<const float*>(value1 + 0x3f8);
        *reinterpret_cast<float*>(value1 + 0x3f8) = (arg2 + value2);
    }
}
}   // namespace f4m_140e398e0

// @f4 0x140e39900
// AIProcess::SetAwarePlayerTimer   aiprocess_high.cpp:3815
namespace f4m_140e39910 {
// AIProcess_SetAwarePlayerTimer: sets the float at +0x3F8 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e39910 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    float    value;  // 3F8
};

struct Object_140e39910 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e39910* inner;  // 10

    void AIProcess_SetAwarePlayerTimer(float a_value);
};

void Object_140e39910::AIProcess_SetAwarePlayerTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e39910

// @f4 0x140e39920
// AIProcess::GetHelloTimer   aiprocess_high.cpp:3803
namespace f4m_140e39930 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset3FC(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[255];
    }
    return 0.0f;
}
}   // namespace f4m_140e39930

// @f4 0x140e39940
// AIProcess::ModHelloTimer   aiprocess_high.cpp:3809
namespace f4m_140e39950 {
struct FUN_140e39950_Target
{
    uint8_t unk00[0x10];
    float* float_ptr;
};

extern "C" void AIProcess_ModHelloTimer(FUN_140e39950_Target* self, float value)
{
    float* target = self->float_ptr;
    if (target != nullptr)
    {
        float* offset_ptr = reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(target) + 0x3fc);
        *offset_ptr += value;
    }
}
}   // namespace f4m_140e39950

// @f4 0x140e39970
// AIProcess::SetHelloTimer   aiprocess_high.cpp:3797
namespace f4m_140e39980 {
// AIProcess_SetHelloTimer: sets the float at +0x3FC of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e39980 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint32_t unk3F8;  // 3F8
    float    value;  // 3FC
};

struct Object_140e39980 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e39980* inner;  // 10

    void AIProcess_SetHelloTimer(float a_value);
};

void Object_140e39980::AIProcess_SetHelloTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e39980

// @f4 0x140e39990
// AIProcess::ComputeCanInitiateDialogueWithNPC   aiprocess_high.cpp:3833
namespace f4m_140e399a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x10];
    void* m10;
};

struct Object2
{
    uint8_t pad0[0x128];
    unsigned char m128;
    uint8_t pad129[0x313];
    unsigned int m43c;
};

struct Object3
{
    uint8_t pad0[0x300];
    void* m300;
    uint8_t pad308[0x134];
    unsigned int m43c;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual int vf36();
};

struct Object5
{
    uint8_t pad0[0x30];
    unsigned char m30;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void* vf140();
};

extern void* pPlayer_f;
extern void* DAT_1458cee98;
extern float DAT_1437193a8;
float TESObjectREFR_GetDistanceSqFromReference(void*, void*, int, int, unsigned char);
unsigned char Actor_ShouldSkipFallOutBehavior(void*, int);
unsigned char Actor_ShouldTalkTo(void*, void*);
int Actor_RequestDetectionLevel(void*, void*, int);
unsigned char Actor_IsInActiveCombat(void*);
unsigned char AIProcess_ComputeCanRespondToDialogueFromNPC(void*, void*, void*);
unsigned char PlayerCharacter_IsImportantConversationRunning(void*);

bool AIProcess_ComputeCanInitiateDialogueWithNPC(Object* apArg1, Object2* apArg2, Object3* apArg3, unsigned char apArg4)
{
    bool result = 0;
    if (apArg1->m10 != 0 && apArg3 != (Object3*)apArg2 && apArg3 != (Object3*)pPlayer_f)
    {
        if (((uint8_t)(apArg2->m43c >> 0xd) & 1) != 0)
        {
            if (((uint8_t)(apArg3->m43c >> 0xd) & 1) != 0)
            {
                if (Actor_IsInActiveCombat(apArg2) == 0)
                {
                    if (Actor_IsInActiveCombat(apArg3) == 0)
                    {
                        if (Actor_ShouldSkipFallOutBehavior(apArg2, 1) == 0)
                        {
                            if (PlayerCharacter_IsImportantConversationRunning(pPlayer_f) == 0)
                            {
                                Object4* sub = (Object4*)&apArg2->m128;
                                if (sub->vf36() != 7)
                                {
                                    Object6* obj = (Object6*)apArg3;
                                    if (obj->vf140() != 0)
                                    {
                                        if (Actor_ShouldTalkTo(apArg3, apArg2) != 0)
                                        {
                                            float range = DAT_1437193a8;
                                            float dist = TESObjectREFR_GetDistanceSqFromReference(pPlayer_f, apArg3, 0, 0, 1);
                                            if (dist > range * range)
                                            {
                                                result = result;
                                            }
                                            else if (apArg3->m300 != 0)
                                            {
                                                if (AIProcess_ComputeCanRespondToDialogueFromNPC(apArg3->m300, apArg3, apArg2) != 0)
                                                {
                                                    if (apArg4 == 0 || ((Object5*)DAT_1458cee98)->m30 == 0)
                                                    {
                                                        result = 1;
                                                    }
                                                    else
                                                    {
                                                        result = Actor_RequestDetectionLevel(apArg2, apArg3, 3) > 0;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140e399a0

// @f4 0x140e39b20
// AIProcess::ComputeCanRespondToDialogueFromNPC   aiprocess_high.cpp:3886
namespace f4m_140e39b30 {
extern "C" void* AIProcess_GetCommandingActor(void* self, void* out);
extern "C" bool Actor_ShouldSkipFallOutBehavior(void* self, int flag);
extern "C" bool TESPackage_IsInterruptPackage(void* self);

struct Cls_140e39b30 {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[8];
    void* unk20;
};

struct Cls_140e39b30_570 {
    uint8_t unk00[0x570];
    uint8_t unk570;
};

extern "C" bool AIProcess_ComputeCanRespondToDialogueFromNPC(Cls_140e39b30* self, void* arg)
{
    if (self->unk10 != nullptr) {
        void* out;
        void* rax = AIProcess_GetCommandingActor(self, &out);
        if (*reinterpret_cast<int*>(rax) == 0) {
            void* p = self->unk10;
            if (p != nullptr) {
                if (reinterpret_cast<Cls_140e39b30_570*>(p)->unk570 != 0) {
                    return false;
                }
            }
            if (Actor_ShouldSkipFallOutBehavior(arg, 1)) {
                return false;
            }
            void* q = self->unk20;
            if (q != nullptr) {
                if (TESPackage_IsInterruptPackage(q)) {
                    return false;
                }
            }
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140e39b30

// @f4 0x140e39ba0
// AIProcess::RemoveSpokenToActor   aiprocess_high.cpp:3895
namespace f4m_140e39bb0 {
uint32_t* TESObjectREFR_GetHandle(void* obj, void* out);
void BSTArray_Remove(void* arr, uint32_t index, uint32_t count);

struct IdArray {
    uint32_t* data;
    uint64_t cap;
    uint32_t size;
};

struct Inner {
    uint8_t pad[0x78];
    IdArray ids;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    Inner* inner;

    void Remove(void* obj);
};

void Owner::Remove(void* obj)
{
    if (inner && obj) {
        uint64_t scratch;
        uint32_t* key = TESObjectREFR_GetHandle(obj, &scratch);
        IdArray* arr = &inner->ids;
        uint32_t found = 0xffffffff;
        for (uint32_t i = 0; i < arr->size; ++i) {
            if (found == 0xffffffff) {
                if (arr->data[i] == *key) {
                    found = i;
                }
            } else {
                break;
            }
        }
        if (found != 0xffffffff) {
            BSTArray_Remove(arr, found, 1);
        }
    }
}
}   // namespace f4m_140e39bb0

// @f4 0x140e39c30
// AIProcess::AddSpokenToActor   aiprocess_high.cpp:3907
namespace f4m_140e39c40 {
class Actor;

template <unsigned int FREE_LIST_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : iBits(o.iBits) {}
    uint32_t iBits;
};

template <class T, class Base>
class BSPointerHandle : public Base
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : Base(o) {}
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class ActorHandleArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;      // 0x10 relative

    void push_back(const ActorHandle& item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = base.AddUninitialized(functor, capacity, 4);
        if (index != 0xFFFFFFFF)
        {
            ActorHandle* slot = (ActorHandle*)data + index;
            new (slot) ActorHandle(item);
        }
    }
};

class HighProcessData
{
public:
    char pad00[0x78];
    ActorHandleArray SpokenToActors;    // 0x78
};

class AIProcess
{
public:
    void AddSpokenToActor(ActorHandle ahActor);

    void* pMiddleLow;               // 0x00
    void* pMiddleHigh;              // 0x08
    HighProcessData* pHigh;         // 0x10
};

// src: PC_PDB_2019 0x140e39c40
void AIProcess::AddSpokenToActor(ActorHandle ahActor)
{
    if (pHigh)
        pHigh->SpokenToActors.push_back(ahActor);
}
}   // namespace f4m_140e39c40

// @f4 0x140e39cc0
// AIProcess::ClearSpokenList   aiprocess_high.cpp:3919
namespace f4m_140e39cd0 {
// src: PDB 1.10.155
struct LastSpokenArray {
    BSTArrayHeapAllocator allocator;  // data pointer + capacity
    uint32_t iSize;
};

// src: PDB 1.10.155
struct HighProcessData {
    char pad[0x78];
    LastSpokenArray LastSpokenToArray;
};

// src: PDB 1.10.155
struct AIProcess {
    char pad[0x10];
    HighProcessData* pHigh;
};

// BSTArrayHeapAllocator::Deallocate  // src: PDB 1.10.155
extern "C" void BSTArrayHeapAllocator_Deallocate(LastSpokenArray* array);

// AIProcess::ClearSpokenList  // src: PDB 1.10.155
void AIProcess_ClearSpokenList(AIProcess* process)
{
    HighProcessData* pHigh = process->pHigh;
    if (pHigh == nullptr)
        return;
    LastSpokenArray& array = pHigh->LastSpokenToArray;
    if (array.allocator.data == nullptr)
        return;
    BSTArrayHeapAllocator_Deallocate(&array);
    array.iSize = 0;
}
}   // namespace f4m_140e39cd0

// @f4 0x140e39d00
// AIProcess::IsActorInSpokenList   aiprocess_high.cpp:3927
namespace f4m_140e39d10 {
struct Object;
struct Local8;
struct Type2_10;

struct Object
{
	char pad00[0x10];
	Type2_10* p10;
};

struct Local8
{
	char pad00[0x8];
};

struct Member78_Type2_10
{
	char data[0x8];
};

struct Type2_10
{
	char pad00[0x78];
	Member78_Type2_10 k78;
};

unsigned __int64 TESObjectREFR_GetHandle(unsigned __int64, void*);
unsigned char IsInArray_2(void*, unsigned __int64);

unsigned char AIProcess_IsActorInSpokenList(Object* apThis, unsigned __int64 auiArg1)
{
	Local8 kLocal8;
	if (apThis->p10)
	{
	if (auiArg1)
	{
	unsigned __int64 r0 = TESObjectREFR_GetHandle(auiArg1, &kLocal8);
	unsigned char r1 = IsInArray_2(&apThis->p10->k78, r0);
	if ((unsigned char)r1)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140e39d10

// @f4 0x140e39d90
// AIProcess::IsActorInsideAmbushArea   aiprocess_high.cpp:3945
namespace f4m_140e39da0 {
// addr: 0x140e39da0
// src: public symbol name, PC_PDB_2019 0x140e39da0
// AIProcess::IsActorInsideAmbushArea(apActor, apTarget): asks the current package
// whether the target is inside its ambush area as seen from the actor.

struct Actor_140e39da0;

struct AmbushArea_140e39da0 {
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual void v05();
	virtual void v06();
	virtual void v07();
	virtual void v08();
	virtual void v09();
	virtual void v0a();
	virtual void v0b();
	virtual void v0c();
	virtual void v0d();
	virtual void v0e();
	virtual void v0f();
	virtual void v10();
	virtual void v11();
	virtual void v12();
	virtual void v13();
	virtual void v14();
	virtual void v15();
	virtual void v16();
	virtual void v17();
	virtual void v18();
	virtual void v19();
	virtual void v1a();
	virtual void v1b();
	virtual void v1c();
	virtual void v1d();
	virtual void v1e();
	virtual void v1f();
	virtual void v20();
	virtual void v21();
	virtual void v22();
	virtual void v23();
	virtual void v24();
	virtual void v25();
	virtual void v26();
	virtual void v27();
	virtual void v28();
	virtual void v29();
	virtual void v2a();
	virtual void v2b();
	virtual void v2c();
	virtual void v2d();
	virtual void v2e();
	virtual void v2f();
	virtual void v30();
	virtual void v31();
	virtual void v32();
	virtual void v33();
	virtual void v34();
	virtual void v35();
	virtual void v36();
	virtual void v37();
	virtual void v38();
	virtual void v39();
	virtual void v3a();
	virtual void v3b();
	virtual void v3c();
	virtual void v3d();
	virtual void v3e();
	virtual void v3f();
	virtual void v40();
	virtual void v41();
	virtual void v42();
	virtual void v43();
	virtual void v44();
	virtual void v45();
	virtual void v46();
	virtual void v47();
	virtual void v48();
	virtual void v49();
	virtual void v4a();
	virtual bool IsInside(Actor_140e39da0* apTarget, Actor_140e39da0* apActor, void* apUnk, float afDistance, bool abFlag);
};

struct AIProcess_140e39da0 {
	__int64 pad0;
	__int64 pad8;
	void* pMiddleHigh;
};

AmbushArea_140e39da0* __fastcall AIProcess_GetPackageThatIsRunning(AIProcess_140e39da0* thisPtr);

bool __fastcall AIProcess_IsActorInsideAmbushArea(AIProcess_140e39da0* thisPtr, Actor_140e39da0* apActor, Actor_140e39da0* apTarget)
{
	if (thisPtr->pMiddleHigh) {
		AmbushArea_140e39da0* area = AIProcess_GetPackageThatIsRunning(thisPtr);
		if (!area)
			return false;
		if (area->IsInside(apTarget, apActor, 0, -1.0f, false))
			return true;
	}
	return false;
}
}   // namespace f4m_140e39da0

// @f4 0x140e39e00
// AIProcess::CheckIfThereSomeoneTalkWith   aiprocess_high.cpp:3957
namespace f4m_140e39e10 {
struct Actor_140e39e10
{
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00a();
    virtual void Unk00b();
    virtual void Unk00c();
    virtual void Unk00d();
    virtual void Unk00e();
    virtual void Unk00f();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01a();
    virtual void Unk01b();
    virtual void Unk01c();
    virtual void Unk01d();
    virtual void Unk01e();
    virtual void Unk01f();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02a();
    virtual void Unk02b();
    virtual void Unk02c();
    virtual void Unk02d();
    virtual void Unk02e();
    virtual void Unk02f();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03a();
    virtual void Unk03b();
    virtual void Unk03c();
    virtual void Unk03d();
    virtual void Unk03e();
    virtual void Unk03f();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04a();
    virtual void Unk04b();
    virtual void Unk04c();
    virtual void Unk04d();
    virtual void Unk04e();
    virtual void Unk04f();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05a();
    virtual void Unk05b();
    virtual void* GetCurrentTarget();         // 0x2e0
    virtual void Unk05d();
    virtual void Unk05e();
    virtual void Unk05f();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06a();
    virtual void Unk06b();
    virtual void Unk06c();
    virtual void Unk06d();
    virtual void Unk06e();
    virtual void Unk06f();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07a();
    virtual void Unk07b();
    virtual void Unk07c();
    virtual void Unk07d();
    virtual void Unk07e();
    virtual void Unk07f();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08a();
    virtual void Unk08b();
    virtual void Unk08c();
    virtual void Unk08d();
    virtual void Unk08e();
    virtual void Unk08f();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk09a();
    virtual void Unk09b();
    virtual void Unk09c();
    virtual void Unk09d();
    virtual void Unk09e();
    virtual void Unk09f();
    virtual void Unk0a0();
    virtual void Unk0a1();
    virtual void Unk0a2();
    virtual void Unk0a3();
    virtual void Unk0a4();
    virtual void Unk0a5();
    virtual void Unk0a6();
    virtual void Unk0a7();
    virtual void Unk0a8();
    virtual void Unk0a9();
    virtual void Unk0aa();
    virtual void Unk0ab();
    virtual void Unk0ac();
    virtual void Unk0ad();
    virtual void Unk0ae();
    virtual void Unk0af();
    virtual void Unk0b0();
    virtual void Unk0b1();
    virtual void Unk0b2();
    virtual void Unk0b3();
    virtual void Unk0b4();
    virtual void Unk0b5();
    virtual void Unk0b6();
    virtual void Unk0b7();
    virtual void Unk0b8();
    virtual void Unk0b9();
    virtual void Unk0ba();
    virtual void Unk0bb();
    virtual void Unk0bc();
    virtual void Unk0bd();
    virtual void Unk0be();
    virtual void Unk0bf();
    virtual void Unk0c0();
    virtual void Unk0c1();
    virtual void Unk0c2();
    virtual void Unk0c3();
    virtual void Unk0c4();
    virtual void Unk0c5();
    virtual void Unk0c6();
    virtual void Unk0c7();
    virtual void Unk0c8();
    virtual void Unk0c9();
    virtual void Unk0ca();
    virtual void Unk0cb();
    virtual void Unk0cc();
    virtual void Unk0cd();
    virtual void Unk0ce();
    virtual void Unk0cf();
    virtual void Unk0d0();
    virtual void Unk0d1();
    virtual void Unk0d2();
    virtual void Unk0d3();
    virtual void Unk0d4();
    virtual void Unk0d5();
    virtual void Unk0d6();
    virtual void Unk0d7();
    virtual void Unk0d8();
    virtual void Unk0d9();
    virtual void Unk0da();
    virtual void Unk0db();
    virtual void Unk0dc();
    virtual void Unk0dd();
    virtual void Unk0de();
    virtual void Unk0df();
    virtual void Unk0e0();
    virtual void Unk0e1();
    virtual void Unk0e2();
    virtual void Unk0e3();
    virtual void Unk0e4();
    virtual void Unk0e5();
    virtual void Unk0e6();
    virtual void Unk0e7();
    virtual void Unk0e8();
    virtual void Unk0e9();
    virtual void Unk0ea();
    virtual void Unk0eb();
    virtual void Unk0ec();
    virtual void Unk0ed();
    virtual void Unk0ee();
    virtual void Unk0ef();
    virtual void Unk0f0();
    virtual void Unk0f1();
    virtual void Unk0f2();
    virtual void Unk0f3();
    virtual void Unk0f4();
    virtual void Unk0f5();
    virtual void Unk0f6();
    virtual void Unk0f7();
    virtual void Unk0f8();
    virtual void Unk0f9();
    virtual void Unk0fa();
    virtual void Unk0fb();
    virtual void Unk0fc();
    virtual void Unk0fd();
    virtual bool IsBusy();                    // 0x7f0
};

struct Data_140e39e10
{
    uint8_t pad000[0x384];
    float timer;            // 0x384
    int32_t target;         // 0x388
};

struct Object_140e39e10;

struct Manager_140e39e10
{
    bool ProcessLists_IsInRandomDialogueActorList(uint32_t* handle);
    void ProcessLists_InsertRandomDialogueActorList(uint32_t* handle);
};

extern Manager_140e39e10* DAT_1458cee98;
extern float DAT_14371a958;
extern float DAT_14371a970;

bool TESPackage_IsInterruptPackage(Object_140e39e10* object);
bool Actor_ShouldSkipFallOutBehavior(Actor_140e39e10* actor, uint32_t flag);
uint32_t* Actor_GetActorHandle(Actor_140e39e10* actor, uint32_t* handle);
float CombatFormulas_GetRandomBetween(float low, float high);

struct Handler_140e39e10
{
    void* vtable;
    uint64_t unk08;
    Data_140e39e10* data;   // 0x10

    Object_140e39e10* AIProcess_GetPackageThatIsRunning();
    bool AIProcess_CheckIfThereSomeoneTalkWith(Actor_140e39e10* actor);
};

bool Handler_140e39e10::AIProcess_CheckIfThereSomeoneTalkWith(Actor_140e39e10* actor)
{
    if (data)
    {
        Object_140e39e10* object = AIProcess_GetPackageThatIsRunning();
        if (object && !TESPackage_IsInterruptPackage(object) && !Actor_ShouldSkipFallOutBehavior(actor, 1) && !actor->IsBusy())
        {
            Manager_140e39e10* manager = DAT_1458cee98;
            uint32_t handle;
            if (!manager->ProcessLists_IsInRandomDialogueActorList(Actor_GetActorHandle(actor, &handle)) &&
                data->timer <= 0.0f && data->target == -1 && !actor->GetCurrentTarget())
            {
                manager = DAT_1458cee98;
                manager->ProcessLists_InsertRandomDialogueActorList(Actor_GetActorHandle(actor, &handle));
                data->timer = CombatFormulas_GetRandomBetween(DAT_14371a970, DAT_14371a958);
            }
        }
    }
    return false;
}
}   // namespace f4m_140e39e10

// @f4 0x140e39f10
// AIProcess::SendRandomDialogue   aiprocess_high.cpp:3981
namespace f4m_140e39f20 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class Actor;
template<unsigned IndexBits,unsigned AgeBits>class BSUntypedPointerHandle {public:unsigned iBits;BSUntypedPointerHandle(const BSUntypedPointerHandle&o):iBits(o.iBits){}};
template<class T,class H=BSUntypedPointerHandle<21,5> >class BSPointerHandle:public H {public:BSPointerHandle(const BSPointerHandle&o):H(o){}};
typedef BSPointerHandle<Actor> ActorHandle;
namespace {struct RandomDialogueFunctor {Actor*pStartActor;};}
extern BSContainer::ForEachResult RandomDialogueFunctor_op_call(RandomDialogueFunctor*,ActorHandle);
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:const T*begin()const{if(size==0)return 0;return static_cast<const T*>(this->data);}const T*end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
};
class ProcessLists {public:const BSTArray<ActorHandle>& HighActors()const{return *reinterpret_cast<const BSTArray<ActorHandle>*>(reinterpret_cast<const char*>(this)+64);}};
extern ProcessLists* DAT_1458cee98;
class AIProcess {public:void SendRandomDialogue(Actor*);};
// src: PC_PDB_2019 0x140e39f20
// ProcessLists::HighActorHandleArray at64; RandomDialogueFunctor captures the requesting actor.
void AIProcess::SendRandomDialogue(Actor*apActor){
 RandomDialogueFunctor func={apActor};
 const BSTArray<ActorHandle>&actors=DAT_1458cee98->HighActors();
 const ActorHandle*current=actors.begin();const ActorHandle*finish=actors.end();
 for(;current!=finish;++current){if(RandomDialogueFunctor_op_call(&func,*current)!=BSContainer::Continue)break;}
}
}   // namespace f4m_140e39f20

// @f4 0x140e39f90
// AIProcess::ClearGreetingInfoData   aiprocess_high.cpp:3991
namespace f4m_140e39fa0 {
struct FUN_140e39fa0_State
{
    uint8_t unk000[0x438];
    void*   target; // 0x438
};

// Reasoned: clears the state's target (0x10 -> 0x438) and refreshes, when there is a state.
struct FUN_140e39fa0_Owner
{
    void AIProcess_ClearSubtitleItem();
    void AIProcess_ClearGreetingInfoData();

    uint8_t              unk00[0x10];
    FUN_140e39fa0_State* state; // 0x10
};

void FUN_140e39fa0_Owner::AIProcess_ClearGreetingInfoData()
{
    if (state)
    {
        state->target = NULL;
        AIProcess_ClearSubtitleItem();
    }
}
}   // namespace f4m_140e39fa0

// @f4 0x140e39fc0
// AIProcess::SetupNewPackage   aiprocess_high.cpp:4046
namespace f4m_140e39fd0 {
uint64_t AIProcess_SetCurrentActionComplete(uint64_t, uint32_t);
uint64_t AIProcess_SetTargetActivated(uint64_t, uint32_t);
uint64_t AIProcess_SetPackageIdleDone(uint64_t, uint32_t);
uint64_t AIProcess_SetPackageDoneOnce(uint64_t, uint32_t);
uint64_t AIProcess_SetFollowTarget(uint64_t, uint64_t);
uint64_t AIProcess_SetEscortingPlayer(uint64_t, uint32_t);
uint64_t AIProcess_ClearTarget(uint64_t);
uint64_t AIProcess_ClearAcquireList(uint64_t);
uint64_t MiddleHighUtil_ClearReservation(uint64_t, uint64_t);

extern uint32_t BSUntypedPointerHandle_hNull;

void AIProcess_SetupNewPackage(uint64_t arg1)
{
    uint32_t outputValue1;
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0xa8) = static_cast<uint64_t>(0);
    if (!(value101 == 0)) {
        *reinterpret_cast<uint16_t*>(value101 + 0x494) = static_cast<uint16_t>(2);
        const uint64_t value471 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        if (!(value471 == 0)) {
            *reinterpret_cast<uint8_t*>(value471 + 0x577) = static_cast<uint8_t>(0);
        }
        AIProcess_SetCurrentActionComplete(arg1, 0);
        AIProcess_SetTargetActivated(arg1, 0);
        AIProcess_SetPackageIdleDone(arg1, 0);
        AIProcess_SetPackageDoneOnce(arg1, 0);
        const uint32_t value1031 = BSUntypedPointerHandle_hNull;
        outputValue1 = value1031;
        AIProcess_SetFollowTarget(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
        AIProcess_SetEscortingPlayer(arg1, 0);
        AIProcess_ClearTarget(arg1);
        AIProcess_ClearAcquireList(arg1);
        const uint64_t value1521 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        MiddleHighUtil_ClearReservation(arg1, value1521);
        const uint64_t value1641 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        *reinterpret_cast<uint64_t*>(value1641 + 0x3b0) = static_cast<uint64_t>(0);
    }
    const uint64_t value1751 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1751 == 0)) {
        *reinterpret_cast<uint8_t*>(value1751 + 0x578) = static_cast<uint8_t>(0);
        const uint64_t value1911 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint32_t*>(value1911 + 0x450) = 0;
        const uint64_t value2011 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint32_t*>(value2011 + 0x37c) = 0;
        const uint64_t value2111 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint8_t*>(value2111 + 0x579) = static_cast<uint8_t>(0);
        const uint64_t value2221 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint32_t*>(value2221 + 0x3a4) = 0;
        const uint64_t value2321 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint8_t*>(value2321 + 0x573) = static_cast<uint8_t>(0);
        const uint64_t value2431 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint8_t*>(value2431 + 0x58b) = static_cast<uint8_t>(0);
        const uint64_t value2541 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint8_t*>(value2541 + 0x588) = static_cast<uint8_t>(0);
    }
}
}   // namespace f4m_140e39fd0

// @f4 0x140e3a0e0
// AIProcess::GetSubtitleItem   aiprocess_high.cpp:4078
namespace f4m_140e3a0f0 {
extern "C" void BSFixedStringCS_ctor(void* self, void* name);
extern "C" void atexit_f(void* self);
extern "C" uint32_t DAT_1458d0688;
extern "C" char DAT_1458d0680;
extern "C" char DAT_142c4bb83;
extern "C" char QEmptyString_2_destroy_empty;

struct Cls_140e3a0f0 {
    uint8_t unk00[0x10];
    uint8_t* ptr10;
};

extern "C" void* AIProcess_GetSubtitleItem(Cls_140e3a0f0* self)
{
    uint8_t* p = self->ptr10;
    if (p != nullptr) {
        return p + 0x2E0;
    }
    if ((DAT_1458d0688 & 1U) == 0) {
        DAT_1458d0688 |= 1U;
        BSFixedStringCS_ctor(&DAT_1458d0680, &DAT_142c4bb83);
        atexit_f(&QEmptyString_2_destroy_empty);
    }
    return &DAT_1458d0680;
}
}   // namespace f4m_140e3a0f0

// @f4 0x140e3a160
// AIProcess::ClearSubtitleItem   aiprocess_high.cpp:4091
namespace f4m_140e3a170 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x2e0];
    unsigned char m2e0; // +0x2e0
};

extern int DAT_1458d0688;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d0680[];
void* BSFixedStringCS_ctor(void*, void*);
void BSFixedStringCS_op_assign(void*, void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty_2();

void AIProcess_ClearSubtitleItem(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        if ((DAT_1458d0688 & 1) == 0)
        {
            DAT_1458d0688 = DAT_1458d0688 | 1;
            BSFixedStringCS_ctor(DAT_1458d0680, DAT_142c4bb83);
            atexit_f(QEmptyString_2_destroy_empty_2);
        }
        BSFixedStringCS_op_assign(&apArg1->m10->m2e0, DAT_1458d0680);
        return;
    }
}
}   // namespace f4m_140e3a170

// @f4 0x140e3a370
// AIProcess::SetAvoidWaitTimer   aiprocess_high.cpp:4138
namespace f4m_140e3a380 {
// AIProcess_SetAvoidWaitTimer: sets the float at +0x2D8 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e3a380 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    float    value;  // 2D8
};

struct Object_140e3a380 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e3a380* inner;  // 10

    void AIProcess_SetAvoidWaitTimer(float a_value);
};

void Object_140e3a380::AIProcess_SetAvoidWaitTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e3a380

// @f4 0x140e3a390
// AIProcess::RemoveAvoidPathingNode   aiprocess_high.cpp:4145
namespace f4m_140e3a3a0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void AIProcess_RemoveAvoidPathingNode(int64_t argument1,int64_t argument2)
{
  int64_t value1;
  int64_t value2;

  value1 = *(int64_t *)(argument1 + 0x10);
  if ((value1 == 0) || (value2 = *(int64_t *)(value1 + 0x2d0), value2 == 0)) {
    return;
  }
  do {
  } while (*(int64_t *)(value2 + 0x28) != argument2);
  *(uint64_t *)(value1 + 0x2d0) = *(uint64_t *)(value2 + 0x30);
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
  }
  MemoryManager_Deallocate((uint64_t)(DAT_1438cc980), (uint64_t)(value2), (uint64_t)(0));
  return;
}
}   // namespace f4m_140e3a3a0

// @f4 0x140e3a410
// AIProcess::GetHeadTrackChangeTimer   aiprocess_high.cpp:4166
namespace f4m_140e3a420 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x254.  src: reasoned name
struct Part {
    char unknown000[0x254];
    float value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    float AIProcess_GetHeadTrackChangeTimer() const;
};

// The part's value, or the default when there is no part.
float Owner::AIProcess_GetHeadTrackChangeTimer() const
{
    return part ? part->value : 1.0f;
}
}   // namespace f4m_140e3a420

// @f4 0x140e3a440
// AIProcess::SetHeadTrackChangeTimer   aiprocess_high.cpp:4172
namespace f4m_140e3a450 {
// The object whose field is written; the written float lives at offset 0x254.
struct TargetObject {
    char pad00[0x254];
    float value;
};

// The receiver: holds the target pointer at offset 0x10.
struct Container {
    char pad00[0x10];
    TargetObject* target;
};

void AIProcess_SetHeadTrackChangeTimer(Container* self, float value) {
    TargetObject* target = self->target;
    if (target)
        target->value = value;
}
}   // namespace f4m_140e3a450

// @f4 0x140e3a460
// AIProcess::GetActivationHeight   aiprocess_high.cpp:4178
namespace f4m_140e3a470 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset17C(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[95];
    }
    return 0.0f;
}
}   // namespace f4m_140e3a470

// @f4 0x140e3a480
// AIProcess::SetActivationHeight   aiprocess_high.cpp:4184
namespace f4m_140e3a490 {
// AIProcess_SetActivationHeight: sets the float at +0x17C of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e3a490 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint32_t unk178;  // 178
    float    value;  // 17C
};

struct Object_140e3a490 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e3a490* inner;  // 10

    void AIProcess_SetActivationHeight(float a_value);
};

void Object_140e3a490::AIProcess_SetActivationHeight(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e3a490

// @f4 0x140e3a4a0
// AIProcess::ClearLastHeadTrackTarget   aiprocess_high.cpp:4190
namespace f4m_140e3a4b0 {
extern "C" {
    extern uint32_t BSUntypedPointerHandle_hNull;
}

struct FUN_140e3a4b0_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void AIProcess_ClearLastHeadTrackTarget(FUN_140e3a4b0_Struct* self)
{
    uint64_t rdx = self->unk10;

    if (rdx != 0)
    {
        uint32_t val = BSUntypedPointerHandle_hNull;
        uint32_t* target = (uint32_t*)rdx;
        target[0x270 / 4] = val;
    }
}
}   // namespace f4m_140e3a4b0

// @f4 0x140e3a680
// AIProcess::CleanUpGreetingInfo   aiprocess_high.cpp:5317
namespace f4m_140e3a690 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void DialogueItem_dtor(uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void AIProcess_CleanUpGreetingInfo(int64_t argument1)

{
  int64_t value1;
  
  if (*(int64_t *)(argument1 + 0x10) != 0) {
    value1 = *(int64_t *)(*(int64_t *)(argument1 + 0x10) + 0x438);
    if (value1 != 0) {
      DialogueItem_dtor((uint64_t)(value1));
      if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
      }
      MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
    }
    *(uint64_t *)(*(int64_t *)(argument1 + 0x10) + 0x438) = 0;
    *(uint32_t *)(*(int64_t *)(argument1 + 0x10) + 0x440) = 0;
    *(uint8_t *)(*(int64_t *)(argument1 + 0x10) + 0x579) = 0;
    *(uint8_t *)(*(int64_t *)(argument1 + 0x10) + 0x570) = 0;
    *(uint32_t *)(*(int64_t *)(argument1 + 0x10) + 0x548) = 0xbf800000;
    *(uint16_t *)(*(int64_t *)(argument1 + 0x10) + 0x54c) = 0;
  }
  return;
}
}   // namespace f4m_140e3a690

// @f4 0x140e3a740
// AIProcess::QueueDeathDialogue   aiprocess_high.cpp:5334
namespace f4m_140e3a750 {
extern "C" void* pPlayer_f;
extern "C" void AIProcess_QueueDialogueToSay(void* self, void* a, uint32_t b, uint32_t c, void* d, void* e);

struct Cls_140e3a750 {
    uint8_t unk00[0x10];
    uint8_t* ptr10;
};

extern "C" void AIProcess_QueueDeathDialogue(Cls_140e3a750* self, void* arg)
{
    uint8_t* p = self->ptr10;
    if (p != nullptr && arg != nullptr && p[0x58a] == 0) {
        void* v = pPlayer_f;
        AIProcess_QueueDialogueToSay(self, arg, 3, 0x20, nullptr, v);
        self->ptr10[0x58a] = 1;
    }
}
}   // namespace f4m_140e3a750

// @f4 0x140e3a7a0
// AIProcess::ClearDeathDialogue   aiprocess_high.cpp:5345
namespace f4m_140e3a7b0 {
// The part's setting at +0x58a.  src: reasoned name
struct Part {
    char unknown000[0x58a];
    uint8_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_ClearDeathDialogue();
};

// Sets the part's setting to 0, if there is a part.
void Owner::AIProcess_ClearDeathDialogue()
{
    if (part)
        part->setting = 0;
}
}   // namespace f4m_140e3a7b0

// @f4 0x140e3a9b0
// AIProcess::PlayQueuedGreeting   aiprocess_high.cpp:5390
namespace f4m_140e3a9c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x10];
    Object3* m10;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual unsigned char vf78();
};

struct Object3
{
    uint8_t pad0[0x308];
    unsigned char m308;
    uint8_t pad309[0xf];
    unsigned int m318;
};

struct Object4
{
    Object5* m0;
};

struct Object5
{
    Object6* m0;
};

struct Object6
{
    int m0;
    int m4;
    void* m8;
    void* m10;
};

extern void* pPlayer_f;
void op_delete(void*);
void* AIProcess_ProcessGreet(Object*, void*, void*, void*, unsigned char, unsigned char, unsigned char, unsigned char);
void* AIProcess_ProcessGreet_2(Object*, void*, int, int, void*, __int64, unsigned char, unsigned char, unsigned char, unsigned char);
void* BSTArray_Remove_2(Object4*, int, int);

void AIProcess_PlayQueuedGreeting(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m10 != 0)
    {
        unsigned char result = apArg2->vf78();
        if (result == 0 && apArg1->m10->m318 > 0)
        {
            Object4* sub = (Object4*)&apArg1->m10->m308;
            Object6* value3 = sub->m0->m0;
            BSTArray_Remove_2(sub, 0, 0 + 1);
            if (value3 != 0)
            {
                if (value3->m8 != 0)
                {
                    AIProcess_ProcessGreet(apArg1, apArg2, value3->m8, value3->m10, 0, 0, 0, 0);
                }
                else
                {
                    AIProcess_ProcessGreet_2(apArg1, apArg2, value3->m0, value3->m4, pPlayer_f, 0, 0, 0, 0, 0);
                }
            }
            op_delete(value3);
            return;
        }
        AIProcess_ProcessGreet(apArg1, apArg2, 0, 0, 0, 0, 0, 0);
    }
}
}   // namespace f4m_140e3a9c0

// @f4 0x140e3aae0
// AIProcess::ClearQueueofGreetings   aiprocess_high.cpp:5415
namespace f4m_140e3aaf0 {
extern "C" {
    extern void ClearArray_f(void* rcx, uint8_t dl);
}

struct FUN_140e3aaf0_Object
{
    uint8_t unk00[0x10];
    void* unk10;
};

extern "C" void AIProcess_ClearQueueofGreetings(FUN_140e3aaf0_Object* rcx)
{
    void* ptr = rcx->unk10;

    if (ptr != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)ptr + 0x308;
        ClearArray_f(adjusted_ptr, 1);
    }
}
}   // namespace f4m_140e3aaf0

// @f4 0x140e3ab00
// AIProcess::GetGreetingsQueued   aiprocess_high.cpp:5423
namespace f4m_140e3ab10 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalDwordAt10Offset318(const uint32_t* const* fields) {
    const uint32_t* values = fields[2];
    if (values && values[198]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e3ab10

// @f4 0x140e3ab20
// AIProcess::GetGreetingInfo   aiprocess_high.cpp:5429
namespace f4m_140e3ab30 {
extern "C" void AIProcess_CleanUpGreetingInfo(void* self);

// src: reasoned name
struct Object
{
    uint8_t m_auGap000[0x20];
    void*   m_pField20;   // 0x20
};

// src: reasoned name
struct Node
{
    uint8_t m_auGap000[0x438];
    Object* m_pField438;  // 0x438
};

// src: reasoned name
struct Self
{
    uint8_t m_auGap00[0x10];
    Node*   m_pField10;   // 0x10
};

// src: reasoned name
Object* AIProcess_GetGreetingInfo(Self* self)
{
    Node* node = self->m_pField10;
    if (!node)
        return NULL;

    Object* object = node->m_pField438;
    if (!object || object->m_pField20)
        return object;

    AIProcess_CleanUpGreetingInfo(self);
    return NULL;
}
}   // namespace f4m_140e3ab30

// @f4 0x140e3ab60
// AIProcess::SkipRestofGreeting   aiprocess_high.cpp:5442
namespace f4m_140e3ab70 {
struct FUN_140e3ab70_Input
{
    uint8_t unk00[0x10];
    void* ptr_rax;
};

struct FUN_140e3ab70_SubTarget
{
    uint8_t unk00[0x438];
    void* ptr_rax_final;
};

extern "C" void AIProcess_SkipRestofGreeting(FUN_140e3ab70_Input* self)
{
    void* rax_val = self->ptr_rax;
    if (rax_val != nullptr)
    {
        FUN_140e3ab70_SubTarget* sub_target = (FUN_140e3ab70_SubTarget*)rax_val;
        void* rax_final = sub_target->ptr_rax_final;
        if (rax_final != nullptr)
        {
            uint8_t* target = (uint8_t*)rax_final;
            target[0x3c] = 1;
        }
    }
}
}   // namespace f4m_140e3ab70

// @f4 0x140e3ab90
// AIProcess::GetSkippingRestofGreeting   aiprocess_high.cpp:5451
namespace f4m_140e3aba0 {
struct SubData
{
    uint8_t unk00[0x3c];
    uint8_t flag;
};

struct IntermediateData
{
    uint8_t unk00[0x438];
    SubData* subData;
};

struct TargetStruct
{
    uint8_t unk00[0x10];
    IntermediateData* intermediate;
};

extern "C" uint8_t AIProcess_GetSkippingRestofGreeting(TargetStruct* self)
{
    if (self->intermediate != nullptr)
    {
        if (self->intermediate->subData != nullptr)
        {
            return self->intermediate->subData->flag;
        }
    }

    return 0;
}
}   // namespace f4m_140e3aba0

// @f4 0x140e3abc0
// AIProcess::ProcessObserveCombat   aiprocess_high.cpp:5461
namespace f4m_140e3abd0 {
struct PathingRefCounted {
  virtual ~PathingRefCounted() throw();
  long uiRefCount;
  void Inc() throw() { _InterlockedIncrement(&uiRefCount); }
  void Dec() throw() {
    if (_InterlockedDecrement(&uiRefCount) == 0)
      delete this;
  }
};
template <class T> struct BSTSmartPointer {
  T *ptr;
  BSTSmartPointer(T *p = 0) throw() : ptr(p) {
    if (p)
      p->Inc();
  }
  ~BSTSmartPointer() throw() {
    T *old = ptr;
    if (old)
      old->Dec();
  }
  __forceinline void Set(T *p) throw() {
    T *old = ptr;
    if (old != p) {
      if (p)
        p->Inc();
      ptr = p;
      if (old)
        old->Dec();
    }
  }
  __forceinline void Assign(const BSTSmartPointer &other) throw() {
    T *old = ptr;
    T *p = other.ptr;
    if (p != old) {
      if (p)
        p->Inc();
      ptr = p;
      if (old)
        old->Dec();
    }
  }
  T *operator->() const { return ptr; }
};
struct IMovementParameters : PathingRefCounted {};
class BSPathingAvoidNodeArray;
extern void BSTArrayRefCounted_DecRefCount(BSPathingAvoidNodeArray *) throw();
class BSPathingAvoidNodeArray {
public:
  char nodes[24];
  long uiRefCount;
  void Inc() throw() { _InterlockedIncrement(&uiRefCount); }
  void Dec() throw() { BSTArrayRefCounted_DecRefCount(this); }
};
class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavMesh, *pNavMeshes, *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  void ClearAlternateTangent() { uiClientData &= ~2; }
  void MarkStartTangent() { uiClientData |= 1; }
  BSPathingLocation &operator=(const BSPathingLocation &) throw();
  ~BSPathingLocation() throw();
};
struct BSPathingStart {
  BSPathingLocation Location;
  float fHeading;
  void SetLocation(const BSPathingLocation &loc) {
    unsigned char data = Location.uiClientData;
    Location = loc;
    Location.uiClientData = data;
  }
  void SetHeading(float angle) {
    fHeading = angle;
    Location.ClearAlternateTangent();
    Location.MarkStartTangent();
  }
};
class BSPathingGoal {
public:
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
  void SetPointToFace(const NiPoint3 &, float) throw();
};
struct BSPathingRequest : PathingRefCounted {
  BSPathingStart Start;
  BSPathingGoal Goal;
  BSTSmartPointer<BSPathingAvoidNodeArray> spAvoidNodes;
  char restrictionsAndSearch[0xd8 - 0xa0];
  unsigned actorFlags;
  unsigned char traversalFlags;
  char actorAvoidance[0x100 - 0xdd];
  BSTSmartPointer<IMovementParameters> spDefaultParameters;
  char meanderAndIdle[0x140 - 0x108];
};
extern void *op_new(size_t) throw();
class PathingRequestFlee : public BSPathingRequest {
public:
  static void *operator new(size_t n) throw() { return op_new(n); }
  PathingRequestFlee() throw();
  float fFleeDistance;
};
class Actor;
class Pathing {
public:
  BSPathingLocation MakePathingLocation(const Actor *) throw();
};
extern Pathing *DAT_1458cd038;
extern unsigned __int64 DAT_145b5b6d8;
class TESPackage : public TESForm {
public:
  unsigned packFlags;
  unsigned char packageType;
  char packageData[0xc8 - 0x25];
};
class SpectatorPackage : public TESPackage {
public:
  unsigned __int64 iLastPathRequestTime;
  bool IsComplete() const throw();
  void Update(Actor *) throw();
  bool IsActorWithinThreatArea(Actor &) const throw();
  void LookAtCombatants(Actor *, bool) throw();
  void MakeCombatComment(Actor *, bool) throw();
  float GetEventRadius() const throw();
  BSPathingAvoidNodeArray *CreateAvoidNodeArray() const throw();
  NiPoint3 GetEventCenter() const throw();
};
struct ActorState {
  void *state;
  unsigned flags[2];
};
struct TESRace : TESForm {
  char raceData[0x1a0 - 0x20];
  unsigned dataFlags;
  bool HasFlag(unsigned bit) const { return (dataFlags >> bit) & 1; }
};
struct ActorDispatch {
  void *referenceMethods[199];
  float (*GetHeading)(Actor *) throw();
};
class Actor {
public:
  ActorDispatch *dispatch;
  char referenceState[0x128 - 8];
  ActorState movement;
  char actorData[0x418 - 0x138];
  TESRace *pRace;
  void EndInterruptPackage(bool) throw();
  unsigned char GetTraversalFlags() const throw();
};
class AIProcess {
public:
  void *pMiddleLow, *pMiddleHigh, *pHigh;
  void ProcessObserveCombat(Actor *apActor) throw();
};
extern TESPackage *AIProcess_GetPackageThatIsRunning(AIProcess *) throw();
extern bool Actor_IsPathing(const Actor *) throw();
extern bool ActorState_DoSetMoveMode(ActorState *, unsigned short) throw();
extern void Actor_MakeMovementParametersRun(Actor *,
                          BSTSmartPointer<IMovementParameters> &) throw();
extern void BSPathingRequest_SetActorAvoidanceParametersAllActors(BSPathingRequest *) throw();
extern bool Actor_SetPathfindingFlee(Actor *,
                          const BSTSmartPointer<PathingRequestFlee> &) throw();

// src: PC_PDB_2019 0x140e3abd0
void AIProcess::ProcessObserveCombat(Actor *apActor) throw() {
  if (!pHigh)
    return;
  SpectatorPackage *package =
      static_cast<SpectatorPackage *>(AIProcess_GetPackageThatIsRunning(this));
  if (!package || package->packageType != 24)
    return;
  if (package->IsComplete()) {
    apActor->EndInterruptPackage(false);
    return;
  }
  package->Update(apActor);
  bool threatened = package->IsActorWithinThreatArea(*apActor);
  if (!Actor_IsPathing(apActor)) {
    package->LookAtCombatants(apActor, true);
    package->MakeCombatComment(apActor, true);
    if (DAT_145b5b6d8 > package->iLastPathRequestTime + 1500) {
      package->iLastPathRequestTime = DAT_145b5b6d8;
      float radius = package->GetEventRadius();
      ActorState_DoSetMoveMode(&apActor->movement, 128);
      if (threatened) {
        BSTSmartPointer<PathingRequestFlee> spfleeRequest(
            new PathingRequestFlee);
        spfleeRequest->traversalFlags = apActor->GetTraversalFlags();
        spfleeRequest->Start.SetLocation(
            DAT_1458cd038->MakePathingLocation(apActor));
        spfleeRequest->actorFlags =
            (spfleeRequest->actorFlags & ~4u) |
            ((unsigned(!apActor->pRace->HasFlag(20)) | 2u) << 2);
        spfleeRequest->Goal.fGoalRadius = 64.0f;
        {
          BSTSmartPointer<BSPathingAvoidNodeArray> avoid(
              package->CreateAvoidNodeArray());
          spfleeRequest->spAvoidNodes.Set(avoid.ptr);
        }
        spfleeRequest->fFleeDistance = radius + 128.0f;
        spfleeRequest->Start.SetHeading(apActor->dispatch->GetHeading(apActor));
        spfleeRequest->Goal.SetPointToFace(package->GetEventCenter(), FLT_MIN);
        spfleeRequest->Goal.Location.uiFlags |= 2;
        BSTSmartPointer<IMovementParameters> spparameters;
        Actor_MakeMovementParametersRun(apActor, spparameters);
        spfleeRequest->spDefaultParameters.Assign(spparameters);
        BSPathingRequest_SetActorAvoidanceParametersAllActors(spfleeRequest.ptr);
        Actor_SetPathfindingFlee(apActor, spfleeRequest);
      }
    }
  } else {
    package->LookAtCombatants(apActor, true);
    package->MakeCombatComment(apActor, true);
  }
  if (!threatened)
    apActor->EndInterruptPackage(false);
}
}   // namespace f4m_140e3abd0

// @f4 0x140e3af50
// AIProcess::SetCommandState   aiprocess_high.cpp:5540
namespace f4m_140e3af60 {
struct Inner_140e3af60 {
    uint8_t unk0[0x430];
    uint64_t f430;
    uint8_t unk438[0x55c - 0x438];
    uint32_t f55c;
    uint8_t unk560[0x575 - 0x560];
    uint8_t f575;
    uint8_t f576;
    uint8_t unk577[0x595 - 0x577];
    uint8_t f595;
};

struct Self_140e3af60 {
    uint64_t unk0[2];
    Inner_140e3af60* inner;
};

void Actor_EvaluatePackage(void* r9, bool a2, uint32_t a3);

void AIProcess_SetCommandState(Self_140e3af60* self, uint8_t dl, uint8_t r8b, void* r9) {
    if (!self->inner) {
        return;
    }
    self->inner->f575 = dl;
    if (!dl) {
        r8b = 0;
        if (self->inner->f576 != 0) {
            if (self->inner) {
                self->inner->f430 = 0;
                if (self->inner) {
                    self->inner->f595 = 0;
                }
            }
            if (self->inner) {
                self->inner->f55c = 0;
            }
            if (self->inner) {
                self->inner->f430 = 0;
                if (self->inner) {
                    self->inner->f595 = 0;
                }
            }
            Actor_EvaluatePackage(r9, true, 0);
        }
    }
    self->inner->f576 = r8b;
}
}   // namespace f4m_140e3af60

// @f4 0x140e3b000
// AIProcess::GetCommandState   aiprocess_high.cpp:5562
namespace f4m_140e3b010 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset575(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1397]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e3b010

// @f4 0x140e3b020
// AIProcess::GetCommandWorkShopState   aiprocess_high.cpp:5569
namespace f4m_140e3b030 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset576(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1398]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e3b030

// @f4 0x140e3b040
// AIProcess::GetCommandPackage   aiprocess_high.cpp:5576
namespace f4m_140e3b050 {
// The object referenced through the owner's state pointer. Its layout is only
// known as far as the slot this accessor reads.  src: reasoned name
struct Target
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    void* slot430;                 // +0x430
};

// The owner of the state pointer.  src: reasoned name
struct Owner
{
    uint64_t unk000;                 // +0x00
    uint64_t unk008;                 // +0x08
    Target* target;                  // +0x10
};

// Returns the state slot of the target, or null when no target is set.
void* AIProcess_GetCommandPackage(Owner* self)
{
    Target* target = self->target;
    return target ? target->slot430 : nullptr;
}
}   // namespace f4m_140e3b050

// @f4 0x140e3b060
// AIProcess::SetCommandPackage   aiprocess_high.cpp:5582
namespace f4m_140e3b070 {
struct ActorOwner_140e3b070
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

struct ActorProcess_140e3b070
{
    char pad00[0x430];
    void* unk430;
    char pad438[0x595 - 0x438];
    bool unk595;
};

void AIProcess_SetCommandPackage(ActorOwner_140e3b070* owner, void* value)
{
    ActorProcess_140e3b070* process = (ActorProcess_140e3b070*)owner->unk10;
    if (process == NULL)
        return;

    process->unk430 = value;

    process = (ActorProcess_140e3b070*)owner->unk10;
    if (value == NULL)
    {
        if (process != NULL)
            process->unk595 = false;
    }
    else
    {
        if (process != NULL)
            process->unk595 = true;
    }
}
}   // namespace f4m_140e3b070

// @f4 0x140e3b0a0
// AIProcess::QCommandType   aiprocess_high.cpp:5596
namespace f4m_140e3b0b0 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int AIProcess_QCommandType(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x55c) : 0; }
}   // namespace f4m_140e3b0b0

// @f4 0x140e3b0c0
// AIProcess::SetCommandType   aiprocess_high.cpp:5603
namespace f4m_140e3b0d0 {
// The part's setting at +0x55c.  src: reasoned name
struct Part {
    char unknown000[0x55c];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_SetCommandType(uint32_t value);
};

// Sets the part's setting, if there is a part.
void Owner::AIProcess_SetCommandType(uint32_t value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e3b0d0

// @f4 0x140e3b0e0
// AIProcess::QBlockPackageEvalForCompanionCommand   aiprocess_high.cpp:5611
namespace f4m_140e3b0f0 {
unsigned char AIProcess_IsPackageDone(__int64, __int64, int);

unsigned char AIProcess_QBlockPackageEvalForCompanionCommand(__int64 obj, __int64 value)
{
    __int64 ptr;
    unsigned int value2;
    ptr = *(__int64*)((char*)obj + 0x10);
    if (ptr != 0) {
        value2 = *(int*)((char*)ptr + 0x55c);
        if ((int)value2 > 0) {
            if ((int)value2 > 9) {
                if (value2 != 10) {
                    if (value2 == 11) goto done;
                    if (value2 != 12) goto done2;
                }
                return AIProcess_IsPackageDone(obj, value, value2) == 0;
            }
            done:
            return 1;
        }
    }
    done2:
    return 0;
}
}   // namespace f4m_140e3b0f0

// @f4 0x140e3b140
// AIProcess::GetCurrentRetrieveTarget   aiprocess_high.cpp:5646
namespace f4m_140e3b150 {
// The part's value at +0x560.  src: reasoned name
struct Part {
    char unknown000[0x560];
    void* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* AIProcess_GetCurrentRetrieveTarget() const;
};

// The part's value, or null when there is no part.
void* Owner::AIProcess_GetCurrentRetrieveTarget() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140e3b150

// @f4 0x140e3b160
// AIProcess::SetCurrentRetrieveTarget   aiprocess_high.cpp:5654
namespace f4m_140e3b170 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual __int64 Unk_33();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual __int64 Unk_33();
};
struct VObject3 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual __int64 Unk_33();
};

extern unsigned char DAT_1458d0888[];
void ExtraDataList_SetExtraFlag(__int64, int, int);
void BGSDynamicPersistenceManager_PromoteReference(__int64, __int64, __int64);
void BGSDynamicPersistenceManager_DemoteReference(__int64, __int64, __int64, int);

void AIProcess_SetCurrentRetrieveTarget(__int64 obj, __int64 value, __int64 value2)
{
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr4;
    __int64 ptr5;
    __int64 value3;
    __int64 ptr6;
    __int64 ptr = *(__int64*)((char*)obj + 0x10);
    if (ptr != 0) {
        ptr2 = *(__int64*)((char*)ptr + 0x560);
        if (ptr2 != 0) {
            ptr3 = ((VObject*)ptr2)->Unk_33();
            if (ptr3 != 0) {
                ExtraDataList_SetExtraFlag(*(__int64*)((char*)ptr3 + 0x100), (unsigned int)(0 + 2), 0);
                BGSDynamicPersistenceManager_DemoteReference(*(__int64*)DAT_1458d0888, ptr3, value2, 0);
            }
        }
        *(__int64*)((char*)*(__int64*)((char*)obj + 0x10) + 0x560) = value;
        ptr4 = *(__int64*)((char*)*(__int64*)((char*)obj + 0x10) + 0x560);
        if (ptr4 != 0) {
            if (((VObject2*)ptr4)->Unk_33() != 0) {
                ptr5 = *(__int64*)((char*)obj + 0x10);
                value3 = *(__int64*)DAT_1458d0888;
                ptr6 = *(__int64*)((char*)ptr5 + 0x560);
                BGSDynamicPersistenceManager_PromoteReference(value3, ((VObject3*)ptr6)->Unk_33(), value2);
            }
        }
    }
}
}   // namespace f4m_140e3b170

// @f4 0x140e3b240
// AIProcess::SetQueuedDialogueTarget   aiprocess_high.cpp:5679
namespace f4m_140e3b250 {
// src: RTTI (class key)
class Actor;

// A handle into the object handle table: index and age bits.  src: modding community (Buffout 4 PDB)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

// A typed handle.  src: modding community (Buffout 4 PDB)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
};

// src: RTTI
class MiddleHighProcessData {
public:
    uint8_t pad000[0x568];
    BSPointerHandle<Actor> queuedDialogueTarget;
};

// An actor's AI state, in parts that exist only while the actor is processed at that level.  src: RTTI
class AIProcess {
public:
    void SetQueuedDialogueTarget(BSPointerHandle<Actor> handle);

    uint8_t pad00[0x10];
    MiddleHighProcessData* middleHigh;
};

// Stores the handle when the process has its middleHigh part.  src: modding community (Buffout 4 PDB)
void AIProcess::SetQueuedDialogueTarget(BSPointerHandle<Actor> handle)
{
    if (middleHigh) {
        middleHigh->queuedDialogueTarget = handle;
    }
}
}   // namespace f4m_140e3b250

// @f4 0x140e3b260
// AIProcess::QTalkingtoPC   aiprocess_high.cpp:6494
namespace f4m_140e3b270 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset574(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1396]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e3b270

// @f4 0x140e3b280
// AIProcess::SetTalkingtoPC   aiprocess_high.cpp:6500
namespace f4m_140e3b290 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetTalkingtoPC(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x574] = v; }
}   // namespace f4m_140e3b290

// @f4 0x140e3b2a0
// AIProcess::SetBreathTimer   aiprocess_high.cpp:6507
namespace f4m_140e3b2b0 {
// AIProcess_SetBreathTimer: sets the float at +0x3EC of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e3b2b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint32_t unk3E8;  // 3E8
    float    value;  // 3EC
};

struct Object_140e3b2b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e3b2b0* inner;  // 10

    void AIProcess_SetBreathTimer(float a_value);
};

void Object_140e3b2b0::AIProcess_SetBreathTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e3b2b0

// @f4 0x140e3b2c0
// AIProcess::GetBreathTimer   aiprocess_high.cpp:6513
namespace f4m_140e3b2d0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x3ec.  src: reasoned name
struct Part {
    char unknown000[0x3ec];
    float value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    float AIProcess_GetBreathTimer() const;
};

// The part's value, or the default when there is no part.
float Owner::AIProcess_GetBreathTimer() const
{
    return part ? part->value : 20.0f;
}
}   // namespace f4m_140e3b2d0

// @f4 0x140e3b2f0
// AIProcess::GetGreetingFlag   aiprocess_high.cpp:6519
namespace f4m_140e3b300 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset570(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1392]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e3b300

// @f4 0x140e3b310
// AIProcess::SetGreetingFlag   aiprocess_high.cpp:6525
namespace f4m_140e3b320 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetGreetingFlag(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x570] = v; }
}   // namespace f4m_140e3b320

// @f4 0x140e3b330
// AIProcess::GetSoundDelay   aiprocess_high.cpp:6531
namespace f4m_140e3b340 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset3C8(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[242];
    }
    return 0.0f;
}
}   // namespace f4m_140e3b340

// @f4 0x140e3b350
// AIProcess::SetSoundDelay   aiprocess_high.cpp:6537
namespace f4m_140e3b360 {
// AIProcess_SetSoundDelay: sets the float at +0x3C8 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e3b360 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    float    value;  // 3C8
};

struct Object_140e3b360 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e3b360* inner;  // 10

    void AIProcess_SetSoundDelay(float a_value);
};

void Object_140e3b360::AIProcess_SetSoundDelay(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e3b360

// @f4 0x140e3b370
// AIProcess::AddDynamicIdleCRCImpl   aiprocess_high.cpp:5290
namespace f4m_140e3b380 {
struct SomeData_140e3b380
{
    char pad00[0x190];
    uint32_t field190; 
    uint32_t field194; 
    uint32_t field198; 
};

struct SomeOwner_140e3b380
{
    char pad00[0x10];
    SomeData_140e3b380* data; 
};

void AIProcess_AddDynamicIdleCRCImpl(SomeOwner_140e3b380* owner, uint32_t value)
{
    SomeData_140e3b380* data = owner->data;
    if (data != 0)
    {
        data->field198 = data->field194;
        data = owner->data;
        data->field194 = data->field190;
        owner->data->field190 = value;
    }
}
}   // namespace f4m_140e3b380

// @f4 0x140e3b3b0
// AIProcess::GetPreviousDynamicIdleCRCSImpl   aiprocess_high.cpp:5303
namespace f4m_140e3b3c0 {
struct HighProcessData { char unk00[0x190]; unsigned int uiPreviousDynamicIdleCRCs[3]; };
class AIProcess
{
public:
    char unk00[0x10];
    HighProcessData* pHigh;
    void AIProcess_GetPreviousDynamicIdleCRCSImpl(unsigned int* CRCA, unsigned int auiRequestSize) const;
};
// src: PC_PDB_2019 0x140e3b3c0
void AIProcess::AIProcess_GetPreviousDynamicIdleCRCSImpl(unsigned int* CRCA, unsigned int auiRequestSize) const
{
    if (pHigh && CRCA)
    {
        unsigned int n = auiRequestSize < 3 ? auiRequestSize : 3;
        for (unsigned int i = 0; i < n; ++i)
            CRCA[i] = pHigh->uiPreviousDynamicIdleCRCs[i];
    }
}
}   // namespace f4m_140e3b3c0

// @f4 0x140e3b400
// AIProcess::SetIdleTimer   aiprocess_high.cpp:6698
namespace f4m_140e3b410 {
// AIProcess_SetIdleTimer: sets the float at +0x3E4 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e3b410 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint32_t unk3E0;  // 3E0
    float    value;  // 3E4
};

struct Object_140e3b410 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e3b410* inner;  // 10

    void AIProcess_SetIdleTimer(float a_value);
};

void Object_140e3b410::AIProcess_SetIdleTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e3b410

// @f4 0x140e3b710
// AIProcess::StartCombatFleePackage   aiprocess_high.cpp:6778
namespace f4m_140e3b720 {
// Engine types reached by this function. Layouts follow the 1.10.155 symbols.
// src: PDB 1.10.155

class Actor;
class TESNPC;
class TESPackage;
class FleePackage;
class NiAVObject;
struct TESObjectCELL;
struct MiddleHighProcessData;
struct HighProcessData;

// A reference handle is a 32-bit index into the reference table.
struct BSPointerHandle
{
	unsigned int uiHandle;
};

// An interned string; the pointer is the string pool entry.
struct BSFixedString
{
	const void* pData;
};

// The virtual functions of Actor this code reaches.
struct ActorVtbl
{
	void* pUnk000[140];                                            // 0x000
	NiAVObject* (__fastcall* Get3D)(Actor* apThis);                // 0x460
	void* pUnk468[107];                                            // 0x468
	void (__fastcall* InitiateFlee)(Actor* apThis, Actor* apTarget, bool abCheckLineOfSight, bool abRunOnce, bool abFleeToReference,
		TESObjectCELL* apCell, Actor* apFleeTo, float afRadius, float afDelay);  // 0x7C0
};

class Actor
{
public:
	ActorVtbl* pVtbl;  // 0x000
};

// A package keeps its type byte at 0x24; 22 is the flee package.
class TESPackage
{
public:
	char pad00[0x24];          // 0x000
	unsigned char ucPackType;  // 0x024
};

class AIProcess
{
public:
	MiddleHighProcessData* pMiddleLow;    // 0x000
	MiddleHighProcessData* pMiddleHigh;   // 0x008
	HighProcessData* pHigh;               // 0x010

	void StartCombatFleePackage(Actor* apActor, Actor* apTarget);
};

// Data the unit reads, by address.
extern "C" const float DAT_142c4b1f0;          // -1.0f
extern "C" const char DAT_142c57a60[];         // "%s%s"
extern "C" const char DAT_142d42480[];         // "AnimFaceArchetypeAfraid"
extern "C" unsigned __int64 DAT_1437152b8;     // the female entry of the sex-name table

// Functions the unit calls, by address.
TESNPC* Actor_GetActorBase(Actor* apActor);                                          // Actor::GetActorBase
TESPackage* TESNPC_ComputeEnterCombatOverrideInteruptPackage(TESNPC* apActorBase, Actor* apActor);                 // TESNPC::ComputeEnterCombatOverrideInteruptPackage
void AIProcess_InitiateCombatInterruptOverridePackage_MiddleHigh(AIProcess* apThis, Actor* apActor, TESPackage* apPackage,
	Actor* apTarget);                                                           // AIProcess::InitiateCombatInterruptOverridePackage_MiddleHigh
TESPackage* AIProcess_GetRunOncePackage(AIProcess* apThis);                                   // AIProcess::GetRunOncePackage
BSPointerHandle* TESObjectREFR_GetHandle(Actor* apReference, BSPointerHandle* pResult);   // TESObjectREFR::GetHandle
void FleePackage_AddAvoidedRef(FleePackage* apPackage, BSPointerHandle* pHandle);           // FleePackage::AddAvoidedRef
unsigned int Actor_GetSex(Actor* apActor);                                     // Actor::GetSex
BSFixedString* BSFixedString_ctor_2(BSFixedString* pString, const char* pText);                  // BSFixedString::BSFixedString
void BSFixedString_dtor(BSFixedString* pString);                                     // BSFixedString::~BSFixedString
const char* BSFixedString_QString(BSFixedString* pString);                              // BSFixedString::QString
bool AIProcess_TransitionToExpression(AIProcess* apThis, Actor* apActor,
	const BSFixedString& arExpression);                                         // AIProcess::TransitionToExpression
int BSsprintf_f(char* pBuffer, size_t uiSize, const char* pFormat, ...);      // BSsprintf

// AIProcess::StartCombatFleePackage
// src: PC_PDB_2019 0x140e3b720
void AIProcess::StartCombatFleePackage(Actor* apActor, Actor* apTarget)
{
	char buffer[0x100];
	BSFixedString sAfraid;

	if (this->pMiddleHigh == nullptr)
		return;

	TESPackage* pOverridePackage = TESNPC_ComputeEnterCombatOverrideInteruptPackage(Actor_GetActorBase(apActor), apActor);
	if (pOverridePackage != nullptr)
	{
		if (this->pHigh == nullptr || apActor->pVtbl->Get3D(apActor) != nullptr)
			AIProcess_InitiateCombatInterruptOverridePackage_MiddleHigh(this, apActor, pOverridePackage, apTarget);
		return;
	}

	TESPackage* pRunOncePackage = AIProcess_GetRunOncePackage(this);
	if (pRunOncePackage != nullptr && pRunOncePackage->ucPackType == 22)
	{
		// The handle is written into the storage the face name reuses later.
		FleePackage_AddAvoidedRef((FleePackage*)pRunOncePackage, TESObjectREFR_GetHandle(apTarget, (BSPointerHandle*)&sAfraid));
		return;
	}

	apActor->pVtbl->InitiateFlee(apActor, apTarget, true, true, false, nullptr, nullptr,
		DAT_142c4b1f0, DAT_142c4b1f0);

	BSFixedString_ctor_2(&sAfraid, DAT_142d42480);

	if (Actor_GetSex(apActor) == 1)
	{
		BSsprintf_f(buffer, 0x100, DAT_142c57a60, (const char*)DAT_1437152b8,
			BSFixedString_QString(&sAfraid));
		BSFixedString sExpression;
		bool bTransitioned = AIProcess_TransitionToExpression(this, apActor, *BSFixedString_ctor_2(&sExpression, buffer));
		BSFixedString_dtor(&sExpression);
		if (bTransitioned)
			goto finished;
	}
	AIProcess_TransitionToExpression(this, apActor, sAfraid);

finished:
	BSFixedString_dtor(&sAfraid);
}
}   // namespace f4m_140e3b720

// @f4 0x140e3b8c0
// AIProcess::CallforHelp   aiprocess_high.cpp:6965
namespace f4m_140e3b8d0 {
extern void* TaskQueueInterface_pInstance;

void TaskQueueInterface_QueueCallForHelp(void*);

void AIProcess_CallforHelp(void*, void*, void* value3)
{
    if (value3 != 0) {
        TaskQueueInterface_QueueCallForHelp(TaskQueueInterface_pInstance);
    }
}
}   // namespace f4m_140e3b8d0

// @f4 0x140e3ba50
// AIProcess::SetStaggerDirection   aiprocess_high.cpp:6994
namespace f4m_140e3ba60 {
// AIProcess_SetStaggerDirection: sets the float at +0x358 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e3ba60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    float    value;  // 358
};

struct Object_140e3ba60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e3ba60* inner;  // 10

    void AIProcess_SetStaggerDirection(float a_value);
};

void Object_140e3ba60::AIProcess_SetStaggerDirection(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e3ba60

// @f4 0x140e3ba70
// AIProcess::GetStaggerDirection   aiprocess_high.cpp:7000
namespace f4m_140e3ba80 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset358(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[214];
    }
    return 0.0f;
}
}   // namespace f4m_140e3ba80

// @f4 0x140e3ba90
// AIProcess::SetStaggerMagnitude   aiprocess_high.cpp:7006
namespace f4m_140e3baa0 {
// AIProcess_SetStaggerMagnitude: sets the float at +0x35C of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e3baa0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint32_t unk358;  // 358
    float    value;  // 35C
};

struct Object_140e3baa0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e3baa0* inner;  // 10

    void AIProcess_SetStaggerMagnitude(float a_value);
};

void Object_140e3baa0::AIProcess_SetStaggerMagnitude(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e3baa0

// @f4 0x140e3bab0
// AIProcess::GetStaggerMagnitude   aiprocess_high.cpp:7012
namespace f4m_140e3bac0 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset35C(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[215];
    }
    return 0.0f;
}
}   // namespace f4m_140e3bac0

// @f4 0x140e3bad0
// AIProcess::CalculateMoveMode   aiprocess_high.cpp:7021
namespace f4m_140e3bae0 {
class AIProcess;

class ActorState
{
    friend class AIProcess;
public:
    virtual ~ActorState();

    uint16_t GetMoveModeForMaxSpeed(uint8_t aucMaxSpeed);

    // src: CommonLibF4
    uint32_t : 14;
    uint32_t flyState : 3;
    uint32_t lifeState : 4;
    uint32_t : 8;
    uint32_t forceRun : 1;

    uint32_t GetLifeState() const { return lifeState; }
    uint32_t GetFlyState() const { return flyState; }
    bool GetForceRun() const { return static_cast<bool>(forceRun); }
    uint16_t GetMoveMode() const { return DoGetMoveMode(); }

protected:
    uint16_t DoGetMoveMode() const;
};

class TESObjectREFR : public TESForm
{
    uint64_t pad020[(0x110 - 0x20) / sizeof(uint64_t)];
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

private:
    uint64_t pad008[2];
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    virtual void V72(); virtual void V73(); virtual void V74(); virtual void V75();
    virtual void V76(); virtual void V77(); virtual void V78(); virtual void V79();
    virtual void V80(); virtual void V81(); virtual void V82(); virtual void V83();
    virtual void V84(); virtual void V85(); virtual void V86(); virtual void V87();
    virtual void V88(); virtual void V89(); virtual void V90(); virtual void V91();
    virtual void V92(); virtual void V93(); virtual void V94(); virtual void V95();
    virtual void V96(); virtual void V97(); virtual void V98(); virtual void V99();
    virtual void V100(); virtual void V101(); virtual void V102(); virtual void V103();
    virtual void V104(); virtual void V105(); virtual void V106(); virtual void V107();
    virtual void V108(); virtual void V109(); virtual void V110(); virtual void V111();
    virtual void V112(); virtual void V113(); virtual void V114(); virtual void V115();
    virtual void V116(); virtual void V117(); virtual void V118(); virtual void V119();
    virtual void V120(); virtual void V121(); virtual void V122(); virtual void V123();
    virtual void V124(); virtual void V125(); virtual void V126(); virtual void V127();
    virtual void V128(); virtual void V129(); virtual void V130(); virtual void V131();
    virtual void V132(); virtual void V133(); virtual void V134(); virtual void V135();
    virtual void V136(); virtual void V137(); virtual void V138(); virtual void V139();
    virtual void V140(); virtual void V141(); virtual void V142(); virtual void V143();
    virtual void V144(); virtual void V145(); virtual void V146(); virtual void V147();
    virtual void V148(); virtual void V149(); virtual void V150(); virtual void V151();
    virtual void V152(); virtual void V153(); virtual void V154(); virtual void V155();
    virtual void V156(); virtual void V157(); virtual void V158(); virtual void V159();
    virtual void V160(); virtual void V161(); virtual void V162(); virtual void V163();
    virtual void V164(); virtual void V165(); virtual void V166(); virtual void V167();
    virtual void V168(); virtual void V169(); virtual void V170(); virtual void V171();
    virtual void V172(); virtual void V173(); virtual void V174(); virtual void V175();
    virtual void V176(); virtual void V177(); virtual void V178(); virtual void V179();
    virtual void V180(); virtual void V181(); virtual void V182(); virtual void V183();
    virtual void V184(); virtual void V185(); virtual void V186(); virtual void V187();
    virtual void V188(); virtual void V189(); virtual void V190(); virtual void V191();
    virtual void V192(); virtual void V193(); virtual void V194(); virtual void V195();
    virtual void V196(); virtual void V197(); virtual void V198(); virtual void V199();
    virtual void V200(); virtual void V201(); virtual void V202(); virtual void V203();
    virtual void V204(); virtual void V205(); virtual void V206(); virtual void V207();
    virtual void V208(); virtual void V209(); virtual void V210(); virtual void V211();
    virtual void V212(); virtual void V213(); virtual void V214(); virtual void V215();
    virtual void V216(); virtual void V217(); virtual void V218(); virtual void V219();
    virtual void V220(); virtual void V221(); virtual void V222(); virtual void V223();
    virtual void V224(); virtual void V225(); virtual void V226(); virtual void V227();
    virtual void V228(); virtual void V229(); virtual void V230(); virtual void V231();
    virtual void V232(); virtual void V233(); virtual void V234(); virtual void V235();
    virtual void V236(); virtual void V237(); virtual void V238(); virtual void V239();
    virtual void V240(); virtual void V241(); virtual void V242(); virtual void V243();
    virtual void V244(); virtual void V245(); virtual void V246(); virtual void V247();
    virtual void V248(); virtual void V249(); virtual void V250(); virtual void V251();
    virtual bool IsInCombat() const;

};

struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct HighProcessData;

class ActorPackage
{
public:
    // src: CommonLibF4
    uint64_t pad000[3];
    uint32_t target;
    int currentProcedureIndex;
    float packageStartTime;
    uint32_t modifiedPackageFlag;
    uint16_t modifiedInterruptFlag;
    int8_t actorPackageFlags;
    uint8_t preferredSpeed;

    bool HasMaxSpeed() const { return static_cast<bool>((modifiedPackageFlag >> 13) & 1); }
};

class AIProcess
{
public:
    ActorPackage* GetActorPackageThatIsRunning();
    int CalculateMoveMode(Actor* apActor, float afDistanceSq, float afShortDistSq, float afLongDistSq, bool balarmcombat, bool abpuretravel);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019 0x140e3bae0
int AIProcess::CalculateMoveMode(Actor* apActor, float afDistanceSq, float afShortDistSq, float afLongDistSq, bool balarmcombat, bool abpuretravel)
{
    int iMoveMode = 0x41;
    if (pHigh)
    {
        iMoveMode = apActor->GetMoveMode();
        ActorPackage* pPkg = GetActorPackageThatIsRunning();
        uint32_t uiLifeState = apActor->GetLifeState();
        if (uiLifeState == 6 || uiLifeState == 3)
            return 0;

        if (apActor->IsInCombat())
            return 0x81;

        if (pPkg && pPkg->HasMaxSpeed())
            return apActor->GetMoveModeForMaxSpeed(pPkg->preferredSpeed);

        if (apActor->GetForceRun())
            return 0x81;

        if (!iMoveMode)
            iMoveMode = 0x41;

        if (balarmcombat)
        {
            iMoveMode = 0x81;
        }
        else if (abpuretravel)
        {
            const ActorState& rState = *apActor;
            uint32_t uiFlyState = rState.GetFlyState();
            if (uiFlyState == 0 || uiFlyState == 5)
                iMoveMode = 0x41;
            else
                iMoveMode |= 0x800;
        }
        else
        {
            if (apActor->GetMoveMode() & 0x80)
                iMoveMode = (afDistanceSq < afShortDistSq) ? 0x41 : 0x81;
            else
                iMoveMode = (afDistanceSq > afLongDistSq) ? 0x81 : 0x41;
        }
    }
    return iMoveMode;
}
}   // namespace f4m_140e3bae0

// @f4 0x140e3bf40
// AIProcess::SetEvalTimer   aiprocess_high.cpp:7136
namespace f4m_140e3bf50 {
struct ControlledObjectData
{
    char unk000[0x378];
    float value;
};

struct ControlledObjectOwner
{
    void* vtable;
    void* unk08;
    ControlledObjectData* data;
};

// src: reasoned name (forwards a float to the owned data when present)
void AIProcess_SetEvalTimer(ControlledObjectOwner* owner, float value)
{
    if (owner->data)
        owner->data->value = value;
}
}   // namespace f4m_140e3bf50

// @f4 0x140e3bfb0
// AIProcess::GetProcedureEvalTimer   aiprocess_high.cpp:7142
namespace f4m_140e3bfc0 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset380(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[224];
    }
    return 0.0f;
}
}   // namespace f4m_140e3bfc0

// @f4 0x140e3bfd0
// AIProcess::SetProcedureEvalTimer   aiprocess_high.cpp:7148
namespace f4m_140e3bfe0 {
// AIProcess_SetProcedureEvalTimer: sets the float at +0x380 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e3bfe0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    float    value;  // 380
};

struct Object_140e3bfe0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e3bfe0* inner;  // 10

    void AIProcess_SetProcedureEvalTimer(float a_value);
};

void Object_140e3bfe0::AIProcess_SetProcedureEvalTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e3bfe0

// @f4 0x140e3bff0
// AIProcess::FinishDying   aiprocess_high.cpp:7167
namespace f4m_140e3c000 {
// src: PC_PDB_2019 0x140e3c000
class TESForm;
class TESObjectREFR;
class ExtraDataList;
class Actor;
class Calendar;
class bhkWorld;
extern "C" float Calendar_GetHour(void* p);
extern "C" Calendar* DAT_1458d0ac0;
extern "C" const float DAT_142d411d8;
extern "C" const float DAT_142d42588;
class TESObjectREFR { public: virtual NiAVObject* Get3D() const; };
class TESForm { public: void SetHavokDeath(bool b); };
class ExtraDataList { public: void SetRagDollData(TESObjectREFR* p); };
class Calendar { public: float GetTimeScale() const; };
class bhkWorld { public: static bool IsActive(NiAVObject* obj, bool a, bool b); };
class Actor {
public:
    char pad0[0x100];
    ExtraDataList* m_extraData;
    void DoDeathStuff();
};
class HighProcessData;
class AIProcess {
    char pad0[0x10];
    HighProcessData* pHigh;
    char pad1[0x30];
    float fHourLastProcessed;
public:
    void FinishDying(Actor* apActor);
};
void AIProcess::FinishDying(Actor* apActor)
{
    if (pHigh)
    {
        bool active = bhkWorld::IsActive(((TESObjectREFR*)apActor)->TESObjectREFR::Get3D(), true, false);
        if (active)
        {
            float last = fHourLastProcessed;
            float hour = Calendar_GetHour(DAT_1458d0ac0);
            float elapsed;
            if (!(hour >= last))
                elapsed = last + 23.0f - hour;
            else
                elapsed = hour - last;
            float threshold = DAT_1458d0ac0->GetTimeScale() * DAT_142d42588;
            bool skip = threshold > elapsed;
            bool* pskip = &skip;
            if (*pskip)
                return;
        }
        apActor->DoDeathStuff();
        void** vtable = *(void***)apActor;
        ((void (*)(void*, int))vtable[0x420 / 8])(apActor, 0);
        ((TESForm*)apActor)->SetHavokDeath(true);
        apActor->m_extraData->SetRagDollData((TESObjectREFR*)apActor);
    }
}
}   // namespace f4m_140e3c000

// @f4 0x140e3c0c0
// AIProcess::GetWaitingForVoice   aiprocess_high.cpp:639
namespace f4m_140e3c0d0 {
extern "C" bool BSSoundHandle_IsValid(void* self);
extern "C" bool BSSoundHandle_IsReady(void* self);
extern "C" uint8_t BSSoundHandle_NullHandle;

extern "C" bool AIProcess_GetWaitingForVoice(void* self)
{
    uint8_t* obj = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10));
    if (obj != nullptr) {
        obj += 0x3CC;
    } else {
        obj = &BSSoundHandle_NullHandle;
    }
    if (BSSoundHandle_IsValid(obj)) {
        if (!BSSoundHandle_IsReady(obj)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140e3c0d0

// @f4 0x140e3c110
// AIProcess::GetWaitingforLipFile   aiprocess_high.cpp:7197
namespace f4m_140e3c120 {
struct Inner_140e3c120 {
    char pad00[0xc];
    uint32_t flags;         // 0x0c
};

struct Middle_140e3c120 {
    char pad00[0x4a0];
    Inner_140e3c120* inner; // 0x4a0
};

struct Owner_140e3c120 {
    char pad00[0x10];
    Middle_140e3c120* middle;   // 0x10

    bool AIProcess_GetWaitingforLipFile();
};

bool Owner_140e3c120::AIProcess_GetWaitingforLipFile()
{
    if (middle) {
        Inner_140e3c120* inner = middle->inner;
        if (inner) {
            uint32_t state = inner->flags & 0x70000000;
            if (state == 0x10000000 || state == 0x20000000)
                return true;
        }
    }
    return false;
}
}   // namespace f4m_140e3c120

// @f4 0x140e3c150
// AIProcess::GetLipQueued   aiprocess_high.cpp:7203
namespace f4m_140e3c160 {
template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

namespace BSResource
{
    struct FileID { uint32_t file, ext; };
    struct ID : FileID { uint32_t dir; };
    struct EntryBase
    {
        ID id;
        volatile long control;
        uint32_t State() const { return control & 0x70000000; }
    };
    template <class Traits> class EntryDB;
    template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
    template <class T, class Args> class Entry : public EntryBase {};
}

namespace LipSynchAnimDB { struct DBTraits; }
class LipSynchAnim;
typedef BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> > LipTraits;
typedef BSResource::Entry<LipSynchAnim*, LipTraits::CArgs> LipAnimEntry;

struct HighProcessData
{
    const LipAnimEntry* LipAnim() const { return FieldAt<LipAnimEntry*>(this, 0x4a0); }
};

class AIProcess
{
public:
    bool GetWaitingforLipFile() const
    {
        const HighProcessData* high = FieldAt<HighProcessData*>(this, 0x10);
        if (!high || !high->LipAnim())
            return false;
        const uint32_t state = high->LipAnim()->State();
        return state == 0x10000000 || state == 0x20000000;
    }

    bool GetLipFileFailed() const
    {
        const HighProcessData* high = FieldAt<HighProcessData*>(this, 0x10);
        if (!high || !high->LipAnim())
            return false;
        const uint32_t state = high->LipAnim()->State();
        return state == 0x50000000 || state == 0;
    }

    bool GetLipQueued() const;
};

// src: PC_PDB_2019 0x140e3c160
bool AIProcess::GetLipQueued() const
{
    return GetWaitingforLipFile() && !GetLipFileFailed();
}
}   // namespace f4m_140e3c160

// @f4 0x140e3c1b0
// AIProcess::GetLipFileFailed   aiprocess_high.cpp:7209
namespace f4m_140e3c1c0 {
// The wrapper reached through the owner: the pointer at +0x4a0.  src: reasoned name
struct KindHolder {
    char pad00[0x0c];
    uint32_t m_uiKind;   // +0x0c
};

// The object reached first; it holds the kind holder.  src: reasoned name
struct KindSource {
    char pad00[0x4a0];
    KindHolder* m_pHolder;   // +0x4a0
};

// The queried object: the source at +0x10.  src: reasoned name
struct KindOwner {
    char pad00[0x10];
    KindSource* m_pSource;   // +0x10
};

// Reports whether the owner's kind field is one of the two accepted values.
// src: reasoned name
bool AIProcess_GetLipFileFailed(KindOwner* pOwner)
{
    if (pOwner->m_pSource && pOwner->m_pSource->m_pHolder)
    {
        uint32_t uiKind = pOwner->m_pSource->m_pHolder->m_uiKind;
        if ((uiKind & 0x70000000) == 0x50000000 ||
            (uiKind & 0x70000000) == 0)
            return true;
    }
    return false;
}
}   // namespace f4m_140e3c1c0

// @f4 0x140e3c1f0
// AIProcess::GetLipAnim   aiprocess_high.cpp:7215
namespace f4m_140e3c200 {
// A form whose type sits in bits 28-30 of its flags.
struct Form_140e3c200
{
    uint8_t  unk00[0xc];
    volatile uint32_t flags; // 0x0c
    uint8_t  unk10[0x10];
    void*    data;  // 0x20
};

struct Actor_140e3c200
{
    uint8_t         unk000[0x4a0];
    Form_140e3c200* form; // 0x4a0

    // The form when it is of type 3 or 4.
    Form_140e3c200* GetTypedForm() const
    {
        if (form)
        {
            uint32_t type = form->flags & 0x70000000;
            if (type == 0x30000000 || type == 0x40000000)
            {
                return form;
            }
        }
        return NULL;
    }
};

struct Object_140e3c200
{
    void* AIProcess_GetLipAnim() const;

    uint8_t          unk00[0x10];
    Actor_140e3c200* actor; // 0x10
};

void* Object_140e3c200::AIProcess_GetLipAnim() const
{
    if (actor)
    {
        Form_140e3c200* form = actor->GetTypedForm();
        if (form)
        {
            return form->data;
        }
    }
    return NULL;
}
}   // namespace f4m_140e3c200

// @f4 0x140e3c240
// AIProcess::GetLipAnimHandle   aiprocess_high.cpp:7221
namespace f4m_140e3c250 {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member DAT_145ac74f8;

// The part's member at +0x4a0.  src: reasoned name
struct Part {
    char unknown000[0x4a0];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* AIProcess_GetLipAnimHandle() const;
};

// The part's member, or the default when there is no part.
Member* Owner::AIProcess_GetLipAnimHandle() const
{
    return part ? &part->member : &DAT_145ac74f8;
}
}   // namespace f4m_140e3c250

// @f4 0x140e3c260
// AIProcess::SetLipAnim   aiprocess_high.cpp:7228
namespace f4m_140e3c270 {
extern "C" void BSResource_RHandleType_op_assign(void* self);

extern "C" void AIProcess_SetLipAnim(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* obj = *reinterpret_cast<void**>(p + 0x10);
    if (obj != nullptr) {
        BSResource_RHandleType_op_assign(reinterpret_cast<uint8_t*>(obj) + 0x4A0);
        uint8_t* q = *reinterpret_cast<uint8_t**>(p + 0x10);
        *reinterpret_cast<uint32_t*>(q + 0x4A8) = 0;
    }
}
}   // namespace f4m_140e3c270

// @f4 0x140e3c2a0
// AIProcess::ClearLipAnim   aiprocess_high.cpp:7239
namespace f4m_140e3c2b0 {
class Actor;
class BSFaceGenNiNode;
class LipSynchAnim;
struct MiddleLowProcessData;
struct MiddleHighProcessData;

namespace LipSynchAnimDB
{
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase;

    template <class Traits>
    class EntryDB;

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class Resource, class Args>
    class Entry;

    // src: PC_PDB_2019 0x140011ed0
    template <class T>
    class EntryQueue
    {
    public:
        void Push(T* entry);

    private:
        std::aligned_storage<24, 8>::type queueState;
    };

    // src: PC_PDB_2019 0x1400dabd0
    template <class T, unsigned int BucketCount>
    struct EntryBucketQueue
    {
        EntryQueue<T> buckets[BucketCount];
        unsigned int currentBucket;
    };

    // src: PC_PDB_2019 0x1401d9120
    template <class T, class DB>
    class RHandleType
    {
    public:
        RHandleType() : entry(nullptr) {}

        RHandleType& operator=(T* entry);
        operator bool() const { return entry != nullptr; }
        T* GetEntry() const { return entry; }

    private:
        T* entry;
    };

    // src: PC_PDB_2019 0x141b6e100
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* entry);
    };
}

// src: PC_PDB_2019 0x140011ed0
typedef BSResource::EntryDB<LipSynchAnimDB::DBTraits> LipAnimDB;
typedef BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, LipAnimDB> LipAnimDBTraits;
typedef BSResource::Entry<LipSynchAnim*, LipAnimDBTraits::CArgs> LipAnimEntry;
typedef BSResource::RHandleType<LipAnimEntry, LipAnimDB> LipAnimHandle;
typedef BSResource::EntryBucketQueue<LipAnimEntry, 2> LipAnimReleaseQueue;

// src: PC_PDB_2019 0x1401d8790
struct LipAnimDatabaseLayout
{
    std::aligned_storage<0x2700, 8>::type entryDBState;
    LipAnimReleaseQueue releaseQueue;
};

extern LipAnimDatabaseLayout* DAT_1458d0790;

// src: PC_PDB_2019 0x1409c45e0
class BSSoundHandle
{
public:
    BSSoundHandle() : soundID(0xffffffff), assumeSuccess(false), state(0) {}

private:
    unsigned int soundID;
    bool assumeSuccess;
    unsigned char state;
};

namespace NonMorphFaceManagement
{
    // src: PC_PDB_2019 0x1409c45e0
    struct InstanceData
    {
        void* activeInstance; // src: reasoned name for the active face instance.
    };

    void SpeakSound(InstanceData& data, const LipAnimHandle& handle, BSSoundHandle sound);
}

// src: PC_PDB_2019 0x140e690c0
struct HighProcessData
{
    NonMorphFaceManagement::InstanceData faceInstance;
    std::aligned_storage<0x498, 8>::type processState;
    LipAnimHandle lipAnim;
};

// src: PC_PDB_2019 0x140668e70
class BSFaceGenAnimationData
{
public:
    void SetLipSynchAnimResource(LipAnimHandle& handle);
};

// src: reasoned dispatch layout for the face node accessor.
struct ActorFaceDispatch
{
    std::aligned_storage<0x460, 8>::type earlierMethods;
    BSFaceGenNiNode* (*GetFaceNodeSkinned)(Actor* actor); // src: PC_PDB_2019 0x140da21d0
};

// src: PC_PDB_2019 0x140e3c2b0
class Actor
{
public:
    const ActorFaceDispatch* faceDispatch;
};

// src: PC_PDB_2019 0x140e3c2b0
class AIProcess
{
public:
    void ClearLipAnim(Actor* apActor);
    BSFaceGenAnimationData* GetFaceAnimationData(Actor& actor); // src: PC_PDB_2019 0x140e703c0

private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019 0x140e3c2b0
void AIProcess::ClearLipAnim(Actor* apActor)
{
    if (!pHigh)
        return;

    if (pHigh->lipAnim && pHigh->faceInstance.activeInstance)
    {
        LipAnimHandle&& emptyHandle = LipAnimHandle();
        NonMorphFaceManagement::SpeakSound(pHigh->faceInstance, emptyHandle, BSSoundHandle());
        if (LipAnimEntry* entry = emptyHandle.GetEntry())
        {
            LipAnimDatabaseLayout* database = DAT_1458d0790;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(reinterpret_cast<BSResource::EntryBase*>(entry)))
            {
                LipAnimReleaseQueue& releaseQueue = database->releaseQueue;
                const unsigned int nextBucket = releaseQueue.currentBucket + 1;
                const unsigned int completedBuckets = nextBucket & ~1u;
                releaseQueue.buckets[nextBucket ^ completedBuckets].Push(entry);
            }
        }
    }

    pHigh->lipAnim = nullptr;

    if (apActor && apActor->faceDispatch->GetFaceNodeSkinned(apActor))
    {
        BSFaceGenAnimationData* faceData = GetFaceAnimationData(*apActor);
        if (faceData)
        {
            LipAnimHandle hanim;
            faceData->SetLipSynchAnimResource(hanim);
            if (LipAnimEntry* entry = hanim.GetEntry())
            {
                LipAnimDatabaseLayout* database = DAT_1458d0790;
                if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(reinterpret_cast<BSResource::EntryBase*>(entry)))
                {
                    LipAnimReleaseQueue& releaseQueue = database->releaseQueue;
                    const unsigned int nextBucket = releaseQueue.currentBucket + 1;
                    const unsigned int completedBuckets = nextBucket & ~1u;
                    releaseQueue.buckets[nextBucket ^ completedBuckets].Push(entry);
                }
            }
        }
    }
}
}   // namespace f4m_140e3c2b0

// @f4 0x140e3c3f0
// AIProcess::SetPlantedExplosive   aiprocess_high.cpp:7277
namespace f4m_140e3c400 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetPlantedExplosive(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x57e] = v; }
}   // namespace f4m_140e3c400

// @f4 0x140e3c410
// AIProcess::GetPlantedExplosive   aiprocess_high.cpp:7283
namespace f4m_140e3c420 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset57E(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1406]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e3c420

// @f4 0x140e3c430
// AIProcess::QAggroRadiusStarted   aiprocess_high.cpp:11238
namespace f4m_140e3c440 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x592.  src: reasoned name
struct Part {
    char unknown000[0x592];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool AIProcess_QAggroRadiusStarted() const;
};

// The part's value, or the default when there is no part.
bool Owner::AIProcess_QAggroRadiusStarted() const
{
    return part ? part->flag : false;
}
}   // namespace f4m_140e3c440

// @f4 0x140e3c450
// AIProcess::SetAggroRadiusStarted   aiprocess_high.cpp:11247
namespace f4m_140e3c460 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetAggroRadiusStarted(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x592] = v; }
}   // namespace f4m_140e3c460

// @f4 0x140e3c470
// AIProcess::GetSoundOutPutModel   aiprocess_high.cpp:7322
namespace f4m_140e3c480 {
// The part's value at +0x338.  src: reasoned name
struct Part {
    char unknown000[0x338];
    void* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* AIProcess_GetSoundOutPutModel() const;
};

// The part's value, or null when there is no part.
void* Owner::AIProcess_GetSoundOutPutModel() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140e3c480

// @f4 0x140e3c490
// AIProcess::SetSoundOutPutModel   aiprocess_high.cpp:7314
namespace f4m_140e3c4a0 {
// The part's setting at +0x338.  src: reasoned name
struct Part {
    char unknown000[0x338];
    void* setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_SetSoundOutPutModel(void* value);
};

// Sets the part's setting, if there is a part.
void Owner::AIProcess_SetSoundOutPutModel(void* value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e3c4a0

// @f4 0x140e3c4b0
// AIProcess::GetIsDualCasting   aiprocess_high.cpp:7289
namespace f4m_140e3c4c0 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset57D(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1405]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e3c4c0

// @f4 0x140e3c4d0
// AIProcess::SetDualCasting   aiprocess_high.cpp:7295
namespace f4m_140e3c4e0 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetDualCasting(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x57d] = v; }
}   // namespace f4m_140e3c4e0

// @f4 0x140e3c4f0
// AIProcess::GetLocationOffsetByWaterLevel   aiprocess_high.cpp:7303
namespace f4m_140e3c500 {
extern "C" void Actor_OffsetLocationByWaterLevel(void* self, void* other);

struct Obj_140e3c500 {
    uint8_t unk00[0x10];
    uint8_t* ptr10;
};

extern "C" void* AIProcess_GetLocationOffsetByWaterLevel(Obj_140e3c500* self, void* arg)
{
    uint8_t* p = self->ptr10;
    if (p != nullptr) {
        Actor_OffsetLocationByWaterLevel(arg, p + 0x328);
        return self->ptr10 + 0x328;
    }
    return static_cast<uint8_t*>(arg) + 0xD0;
}
}   // namespace f4m_140e3c500

// @f4 0x140e3c540
// AIProcess::SetLookAt   aiprocess_high.cpp:8779
namespace f4m_140e3c550 {
extern "C" bool PendingHeadTrackQueue_CheckPendingAndUpdateTarget(void* self, void* arg);
extern "C" void PendingHeadTrackQueue_DoLookAt(void* self, void* a, void* b);

struct Cls_140e3c550 {
    uint8_t unk00[8];
    uint8_t* ptr08;
};

struct Cls_140e3c550_target {
    uint8_t unk00[0x4aa];
    uint8_t flag4aa;
};

extern "C" void AIProcess_SetLookAt(Cls_140e3c550* self, void* a, void* b)
{
    uint8_t* p = self->ptr08;
    if (p != nullptr) {
        if (!PendingHeadTrackQueue_CheckPendingAndUpdateTarget(p, b)) {
            reinterpret_cast<Cls_140e3c550_target*>(self->ptr08)->flag4aa = 1;
            PendingHeadTrackQueue_DoLookAt(self->ptr08, a, b);
        }
    }
}
}   // namespace f4m_140e3c550

// @f4 0x140e3c5a0
// AIProcess::GetLookAt   aiprocess_high.cpp:8791
namespace f4m_140e3c5b0 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4AA(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1194]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e3c5b0

// @f4 0x140e3c5c0
// AIProcess::GetLookAtLocation   aiprocess_high.cpp:8800
namespace f4m_140e3c5d0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member NiPoint3_ZERO;

// The part's member at +0x408.  src: reasoned name
struct Part {
    char unknown000[0x408];
    Member member;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    Member* AIProcess_GetLookAtLocation() const;
};

// The part's member, or the default when there is no part.
Member* Owner::AIProcess_GetLookAtLocation() const
{
    return part ? &part->member : &NiPoint3_ZERO;
}
}   // namespace f4m_140e3c5d0

// @f4 0x140e3c5e0
// AIProcess::DisableLookAt   aiprocess_high.cpp:8806
namespace f4m_140e3c5f0 {
struct MiddleHighProcessData;
struct Actor;

// Actor's virtual table: only the slot this unit calls is named.  src: PDB 1.10.155
struct ActorVirtualTable
{
    unsigned char unknown[0x7F0];
    bool (*IsInCombat)(Actor *arActor);
};

struct Actor
{
    ActorVirtualTable *vtable;
};

// Middle-high process flags touched here.  src: PDB 1.10.155
struct __declspec(align(8)) MiddleHighProcessData
{
    unsigned char unknown[0x4AA];
    bool bLookAt;
    bool bEating;
    bool bCalcLight;
    bool bPreventCombat;
    bool bDyingFromBleedout;
    bool bFleeing;
    bool bInstantGetOut;
    bool bHostileGuard;
    bool bStopIdleFailed;
    bool bKillQueued;
    bool bRagdollInstant;
    bool bScriptDeferredKill;
    bool bFurnitureEntryLeftFootFirst;
    bool bFurnitureAnimationPlayed;
    bool bQueuedInstantInteractionAnimation;
    bool bQueuedModifyInitialAnimationPose;
    bool bAvoidPlayer;
    bool bUsingPathingFaceTargetWhileTrackingOutOfRange;
};

struct AIProcess
{
    void *pMiddleLow;
    MiddleHighProcessData *pMiddleHigh;

    void DisableLookAt(Actor *arActor);  // src: PDB 1.10.155
};

void PendingHeadTrackQueue_RemovePending(MiddleHighProcessData *apData);
void Actor_ClearLookAtTarget(Actor *arActor);

// AIProcess::DisableLookAt  src: PDB 1.10.155
void AIProcess::DisableLookAt(Actor *arActor)
{
    if (pMiddleHigh != nullptr)
    {
        pMiddleHigh->bLookAt = false;
        PendingHeadTrackQueue_RemovePending(pMiddleHigh);
        if (pMiddleHigh != nullptr)
        {
            if (pMiddleHigh->bUsingPathingFaceTargetWhileTrackingOutOfRange &&
                !arActor->vtable->IsInCombat(arActor))
            {
                Actor_ClearLookAtTarget(arActor);
            }
            pMiddleHigh->bUsingPathingFaceTargetWhileTrackingOutOfRange = false;
        }
    }
}
}   // namespace f4m_140e3c5f0

// @f4 0x140e3c650
// AIProcess::SetHeadTrackPathingFaceTarget   aiprocess_high.cpp:8817
namespace f4m_140e3c660 {
uint64_t Actor_SetLookAtTarget(uint64_t, uint64_t, float, float, float);

extern float DAT_142c48d60;
extern float DAT_142c9bdc0;

uint64_t AIProcess_SetHeadTrackPathingFaceTarget(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        return arg2;
    }
    const float value2 = DAT_142c48d60;
    const float value3 = DAT_142c9bdc0;
    Actor_SetLookAtTarget(arg2, arg3, value3, value2, value2);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint8_t*>(value5 + 0x4bb) = 1;
    return value5;
}
}   // namespace f4m_140e3c660

// @f4 0x140e3c6a0
// AIProcess::ClearHeadTrackFaceTarget   aiprocess_high.cpp:8826
namespace f4m_140e3c6b0 {
extern "C" void Actor_ClearLookAtTarget(void* self);

struct Cls_140e3c6b0 {
    uint8_t unk00[8];
    uint8_t* ptr08;
};

struct Cls_140e3c6b0_arg {
    void** vtable;
};

extern "C" void AIProcess_ClearHeadTrackFaceTarget(Cls_140e3c6b0* self, Cls_140e3c6b0_arg* arg)
{
    uint8_t* p = self->ptr08;
    if (p != nullptr) {
        if (p[0x4bb] != 0) {
            void** vtbl = arg->vtable;
            typedef bool (*Fn)(void*);
            bool r = reinterpret_cast<Fn>(vtbl[0x7f0 / 8])(arg);
            if (!r) {
                Actor_ClearLookAtTarget(arg);
            }
        }
        self->ptr08[0x4bb] = 0;
    }
}
}   // namespace f4m_140e3c6b0

// @f4 0x140e3c700
// AIProcess::IsHeadTrackPathingToFaceTarget   aiprocess_high.cpp:8836
namespace f4m_140e3c710 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4BB(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1211]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e3c710

// @f4 0x140e3c720
// AIProcess::GetAutomaticFireAtLeastOnce   aiprocess_high.cpp:7330
namespace f4m_140e3c730 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset56F(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1391]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e3c730

// @f4 0x140e3c740
// AIProcess::SetAutomaticFireAtLeastOnce   aiprocess_high.cpp:7336
namespace f4m_140e3c750 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetAutomaticFireAtLeastOnce(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x56f] = v; }
}   // namespace f4m_140e3c750

// @f4 0x140e3c760
// AIProcess::CanForceGreet   aiprocess_high.cpp:7344
namespace f4m_140e3c770 {
// AIProcess::CanForceGreet // src: PDB 1.10.155

struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct HighProcessData;
struct TESObjectCELL;
struct TESBoundObject;
struct AIProcess;
struct Actor;

enum SIT_SLEEP_STATE // src: PDB 1.10.155
{
    SIT_SLEEP_NORMAL = 0,
    SIT_SLEEP_IS_SITTING = 3,
    SIT_SLEEP_IS_SLEEPING = 7
};

struct VATS // src: PDB 1.10.155
{
    char m_pad0[0x40];
    int eMode; // 0x40 // src: PDB 1.10.155
};

struct TESPackage // src: PDB 1.10.155
{
    char m_pad0[0x24];
    struct
    {
        unsigned char cPackType; // 0x24 // src: PDB 1.10.155
    } PackData;
};

struct BSHandleRefObject // src: PDB 1.10.155
{
    virtual void slot0();
    virtual void DeleteThis(); // src: PDB 1.10.155
    unsigned int m_uiRefCount; // src: PDB 1.10.155
};

struct OBJ_REFR // src: PDB 1.10.155
{
    NiPoint3 angle;
    float m_padAngle;
    NiPoint3 location;
    float m_padLoc;
    TESBoundObject* pObjectReference;
};

struct TESObjectREFR // src: PDB 1.10.155
{
    char m_pad0[0x20];
    BSHandleRefObject BSHandleRefObject; // 0x20
    char m_pad1[0x90];
    OBJ_REFR data; // 0xC0
};

struct ActorState // src: PDB 1.10.155
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0a();
    virtual void unk0b();
    virtual void unk0c();
    virtual void unk0d();
    virtual void unk0e();
    virtual void unk0f();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1a();
    virtual void unk1b();
    virtual void unk1c();
    virtual void unk1d();
    virtual void unk1e();
    virtual void unk1f();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const; // 0x24 (offset 0x120)
};

struct Actor // src: PDB 1.10.155
{
    char m_pad0[0xB8];
    TESObjectCELL* pParentCell; // 0xB8
    OBJ_REFR data;              // 0xC0 -> location at 0xD0
    char m_pad1[0x40];          // 0x128
    ActorState ActorState;      // 0x128
    char m_pad2[0x1D0];         // 0x300
    AIProcess* pCurrentProcess; // 0x300
};

struct BSPointerHandle // src: PDB 1.10.155
{
    unsigned int m_handle;
};

template <typename T>
struct BSPointerHandleSmartPointer // src: PDB 1.10.155
{
    T* m_pObject;
};

struct AIProcess // src: PDB 1.10.155
{
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh; // 0x10

    bool AIProcess_CanForceGreet(Actor* apActor); // src: PDB 1.10.155 - AIProcess::CanForceGreet
};

extern const float DAT_142cbb420;
extern VATS* DAT_1458e2a30;
extern Actor* pPlayer_f;

bool Actor_Request360LOS(Actor* apActor, Actor* apTarget, int aPriority);
TESPackage* Actor_GetCurrentPackage(Actor* apActor);
float Actor_IsPointDeepUnderWater(Actor* apActor, const NiPoint3* apLocation, TESObjectCELL* apCell, void* apReserved);
const BSPointerHandle* AIProcess_GetCurrentFurniture(AIProcess* apProcess, BSPointerHandle* apHandle);
void BSPointerHandleManagerInterface_GetSmartPointer_2(const BSPointerHandle* apHandle, BSPointerHandleSmartPointer<TESObjectREFR>* apSmartPtr);
bool TESFurniture_IsWorkbench(TESBoundObject* apBoundObject, TESObjectREFR* apRefr);

bool AIProcess::AIProcess_CanForceGreet(Actor* apActor)
{
    if (this->pHigh)
    {
        if (DAT_1458e2a30->eMode != 0)
            return false;
    }
    else
    {
        return false;
    }

    if (!Actor_Request360LOS(apActor, pPlayer_f, 3))
        return false;

    SIT_SLEEP_STATE v4 = pPlayer_f->ActorState.DoGetSitSleepState();
    if (Actor_GetCurrentPackage(pPlayer_f) != nullptr && Actor_GetCurrentPackage(pPlayer_f)->PackData.cPackType == 6)
        return false;

    if (v4 != SIT_SLEEP_NORMAL && v4 != SIT_SLEEP_IS_SITTING)
        return false;

    if (Actor_IsPointDeepUnderWater(pPlayer_f, &pPlayer_f->data.location, pPlayer_f->pParentCell, nullptr) >= DAT_142cbb420)
        return false;

    SIT_SLEEP_STATE v5 = apActor->ActorState.DoGetSitSleepState();
    switch (v5)
    {
    case SIT_SLEEP_NORMAL:
    case SIT_SLEEP_IS_SITTING:
    case SIT_SLEEP_IS_SLEEPING:
        break;
    default:
        return false;
    }

    AIProcess* pCurrentProcess = pPlayer_f->pCurrentProcess;
    if (pCurrentProcess != nullptr)
    {
        BSPointerHandle handle;
        const BSPointerHandle* pHandle = AIProcess_GetCurrentFurniture(pCurrentProcess, &handle);
        BSPointerHandleSmartPointer<TESObjectREFR> spfurn;
        spfurn.m_pObject = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_2(pHandle, &spfurn);
        TESObjectREFR* m_pObject = spfurn.m_pObject;
        if (m_pObject != nullptr)
        {
            if (TESFurniture_IsWorkbench(m_pObject->data.pObjectReference, m_pObject))
            {
                BSHandleRefObject* refObj = &m_pObject->BSHandleRefObject;
                if ((_InterlockedDecrement(reinterpret_cast<long*>(&refObj->m_uiRefCount)) & 0x3FF) == 0)
                    refObj->DeleteThis();
                return false;
            }
            BSHandleRefObject* refObj = &m_pObject->BSHandleRefObject;
            if ((_InterlockedDecrement(reinterpret_cast<long*>(&refObj->m_uiRefCount)) & 0x3FF) == 0)
                refObj->DeleteThis();
        }
    }

    return true;
}
}   // namespace f4m_140e3c770

// @f4 0x140e3c8e0
// AIProcess::GetTracerCounter   aiprocess_high.cpp:17474
namespace f4m_140e3c8f0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x55a.  src: reasoned name
struct Part {
    char unknown000[0x55a];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool AIProcess_GetTracerCounter() const;
};

// The part's value, or the default when there is no part.
bool Owner::AIProcess_GetTracerCounter() const
{
    return part ? part->flag : false;
}
}   // namespace f4m_140e3c8f0

// @f4 0x140e3c900
// AIProcess::SetTracerCounter   aiprocess_high.cpp:17480
namespace f4m_140e3c910 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetTracerCounter(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x55a] = v; }
}   // namespace f4m_140e3c910

// @f4 0x140e3c920
// AIProcess::SaveWeaponLastPos   aiprocess_high.cpp:7397
namespace f4m_140e3c930 {
struct Cls_140e3c930 {
    uint8_t unk00[0x10];
    uint8_t* ptr10;
};

struct Vec3_140e3c930 {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

extern "C" void AIProcess_SaveWeaponLastPos(Cls_140e3c930* self, uint32_t flag, Vec3_140e3c930* src)
{
    uint8_t* p = self->ptr10;
    if (p == nullptr) {
        return;
    }
    uint32_t x = src->x;
    if (flag != 0) {
        *reinterpret_cast<uint32_t*>(p + 0x3ac) = x;
        *reinterpret_cast<uint32_t*>(p + 0x3b0) = src->y;
        *reinterpret_cast<uint32_t*>(p + 0x3b4) = src->z;
    } else {
        *reinterpret_cast<uint32_t*>(p + 0x3b8) = x;
        *reinterpret_cast<uint32_t*>(p + 0x3bc) = src->y;
        *reinterpret_cast<uint32_t*>(p + 0x3c0) = src->z;
    }
}
}   // namespace f4m_140e3c930

// @f4 0x140e3c980
// AIProcess::GetWeaponLastPos   aiprocess_high.cpp:7411
namespace f4m_140e3c990 {
extern unsigned char NiPoint3_ZERO[];

uint64_t AIProcess_GetWeaponLastPos(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1 == 0)) {
        if (!(static_cast<uint32_t>(arg2) == 0)) {
            return (value1 + 0x3ac);
        }
        return (value1 + 0x3b8);
    }
    return reinterpret_cast<uintptr_t>(NiPoint3_ZERO);
}
}   // namespace f4m_140e3c990

// @f4 0x140e3cae0
// AIProcess::SetLastGreeted   aiprocess_high.cpp:7779
namespace f4m_140e3caf0 {
// src: RTTI (class key)
class TESObjectREFR;

// A handle into the object handle table: index and age bits.  src: modding community (Buffout 4 PDB)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

// A typed handle.  src: modding community (Buffout 4 PDB)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
};

// src: RTTI
class MiddleHighProcessData {
public:
    uint8_t pad000[0x3C4];
    BSPointerHandle<TESObjectREFR> lastGreeted;
};

// An actor's AI state, in parts that exist only while the actor is processed at that level.  src: RTTI
class AIProcess {
public:
    void SetLastGreeted(BSPointerHandle<TESObjectREFR> handle);

    uint8_t pad00[0x10];
    MiddleHighProcessData* middleHigh;
};

// Stores the handle when the process has its middleHigh part.  src: modding community (Buffout 4 PDB)
void AIProcess::SetLastGreeted(BSPointerHandle<TESObjectREFR> handle)
{
    if (middleHigh) {
        middleHigh->lastGreeted = handle;
    }
}
}   // namespace f4m_140e3caf0

// @f4 0x140e3cb00
// AIProcess::GetSoundHandle   aiprocess_high.cpp:7785
namespace f4m_140e3cb10 {
struct FUN_140e3cb10_Entry
{
    uint8_t data[8];
};

struct FUN_140e3cb10_Data
{
    uint8_t             unk00[0x3cc];
    FUN_140e3cb10_Entry entries[1]; // 0x3cc
};

extern FUN_140e3cb10_Entry BSSoundHandle_NullHandle;

// Reasoned: the indexed entry of the data (0x10), or the shared default.
struct FUN_140e3cb10_Object
{
    FUN_140e3cb10_Entry* AIProcess_GetSoundHandle(int32_t index) const;

    uint8_t             unk00[0x10];
    FUN_140e3cb10_Data* data; // 0x10
};

FUN_140e3cb10_Entry* FUN_140e3cb10_Object::AIProcess_GetSoundHandle(int32_t index) const
{
    if (data)
        return &data->entries[index];
    return &BSSoundHandle_NullHandle;
}
}   // namespace f4m_140e3cb10

// @f4 0x140e3cb30
// AIProcess::SetSoundHandle   aiprocess_high.cpp:7791
namespace f4m_140e3cb40 {
extern "C" {
    void AIProcess_SetSoundHandle(void* rcx_ptr, int32_t edx_val, void* r8_ptr);
}

struct FUN_140e3cb40_RCX
{
    uint8_t unk00[0x10];
    void* r9_ptr;
};

extern "C" void AIProcess_SetSoundHandle(void* rcx_ptr, int32_t edx_val, void* r8_ptr)
{
    FUN_140e3cb40_RCX* self = (FUN_140e3cb40_RCX*)rcx_ptr;
    void* r9_val = self->r9_ptr;
    if (r9_val != nullptr)
    {
        uint64_t rax_val = *(uint64_t*)r8_ptr;
        int64_t offset = (int64_t)edx_val * 8 + 0x3cc;
        uint64_t* target = (uint64_t*)((uint8_t*)r9_val + offset);
        target[0] = rax_val;
    }
}
}   // namespace f4m_140e3cb40

// @f4 0x140e3cb50
// AIProcess::StopSoundHandle   aiprocess_high.cpp:7798
namespace f4m_140e3cb60 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x3cc];
    unsigned char m3cc; // +0x3cc
};

extern void* BSSoundHandle_NullHandle;
void BSSoundHandle_Stop(void*);
unsigned char BSSoundHandle_IsPlaying(void*);
unsigned char BSSoundHandle_IsValid(void*, int);
void BSSoundHandle_Release(void*, unsigned char);

void AIProcess_StopSoundHandle(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        if ((BSSoundHandle_IsValid((uint8_t*)&apArg1->m10->m3cc + ((__int64)apArg2 * 8), apArg2)) != 0)
        {
            if ((BSSoundHandle_IsPlaying((uint8_t*)&apArg1->m10->m3cc + ((__int64)apArg2 * 8))) != 0)
            {
                BSSoundHandle_Stop((uint8_t*)&apArg1->m10->m3cc + ((__int64)apArg2 * 8));
            }
            BSSoundHandle_Release((uint8_t*)&apArg1->m10->m3cc + ((__int64)apArg2 * 8), 1);
            (*(void**)((uint8_t*)apArg1->m10 + ((__int64)apArg2 * 8) + 0x3cc)) = BSSoundHandle_NullHandle;
        }
    }
}
}   // namespace f4m_140e3cb60

// @f4 0x140e3cbf0
// AIProcess::StartTorchSound   aiprocess_high.cpp:7815
namespace f4m_140e3cc00 {
extern "C" bool BSSoundHandle_IsValid(void* self);
extern "C" void AIProcess_ForEachEquippedItem(void* self, uint8_t flag, void* args);

struct Cls_140e3cc00 {
    uint8_t unk00[0x10];
    void* ptr10;
};

extern "C" void AIProcess_StartTorchSound(Cls_140e3cc00* self, void* arg)
{
    void* p = self->ptr10;
    if (p != nullptr) {
        if (!BSSoundHandle_IsValid(static_cast<uint8_t*>(p) + 0x3D4)) {
            struct {
                void* a;
                void* b;
            } args;
            args.a = self;
            args.b = &arg;
            AIProcess_ForEachEquippedItem(self, 0x22, &args);
        }
    }
}
}   // namespace f4m_140e3cc00

// @f4 0x140e3cc40
// AIProcess::GetMovementStopped   aiprocess_high.cpp:7839
namespace f4m_140e3cc50 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset579(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1401]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e3cc50

// @f4 0x140e3cc60
// AIProcess::ClearMovementStopped   aiprocess_high.cpp:7845
namespace f4m_140e3cc70 {
// The part's setting at +0x579.  src: reasoned name
struct Part {
    char unknown000[0x579];
    uint8_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_ClearMovementStopped();
};

// Sets the part's setting to 0, if there is a part.
void Owner::AIProcess_ClearMovementStopped()
{
    if (part)
        part->setting = 0;
}
}   // namespace f4m_140e3cc70

// @f4 0x140e3cc80
// AIProcess::GetDoorActivated   aiprocess_high.cpp:7851
namespace f4m_140e3cc90 {
// name: ref handle with null-handle default

extern uint32_t BSUntypedPointerHandle_hNull;

// src: reasoned name (reads a 32-bit value from a member object, or a global default when the member is null)
uint32_t* AIProcess_GetHighRefHandle_140e3cc90(void* self, uint32_t* out)
{
    char* member = *(char**)((char*)self + 0x10);
    uint32_t* value;
    if (member) {
        value = (uint32_t*)(member + 0x178);
    } else {
        value = &BSUntypedPointerHandle_hNull;
    }
    *out = *value;
    return out;
}
}   // namespace f4m_140e3cc90

// @f4 0x140e3ccb0
// AIProcess::SetDoorActivated   aiprocess_high.cpp:7857
namespace f4m_140e3ccc0 {
extern float DAT_143794d98;

void AIProcess_SetDoorActivated(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1 == 0)) {
        const float value2 = DAT_143794d98;
        *reinterpret_cast<float*>(value1 + 0x4ac) = value2;
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint32_t*>(value5 + 0x178) = value4;
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint8_t*>(value7 + 0x590) = static_cast<uint8_t>(arg3);
    }
}
}   // namespace f4m_140e3ccc0

// @f4 0x140e3cdf0
// AIProcess::SetDetectionModifier   aiprocess_high.cpp:7889
namespace f4m_140e3ce00 {
extern float DAT_14371b888;

void AIProcess_SetDetectionModifier(uint64_t arg1, float arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1 == 0)) {
        const float value2 = DAT_14371b888;
        *reinterpret_cast<float*>(value1 + 0x48c) = value2;
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<float*>(value4 + 0x488) = arg2;
    }
}
}   // namespace f4m_140e3ce00

// @f4 0x140e3ce20
// AIProcess::GetDetectionModifier   aiprocess_high.cpp:7898
namespace f4m_140e3ce30 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset488(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[290];
    }
    return 0.0f;
}
}   // namespace f4m_140e3ce30

// @f4 0x140e3ce40
// AIProcess::ForceDetectionUpdate   aiprocess_high.cpp:7904
namespace f4m_140e3ce50 {
// The part's setting at +0x4cc.  src: reasoned name
struct Part {
    char unknown000[0x4cc];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_ForceDetectionUpdate();
};

// Sets the part's setting to 3212836864, if there is a part.
void Owner::AIProcess_ForceDetectionUpdate()
{
    if (part)
        part->setting = 3212836864;
}
}   // namespace f4m_140e3ce50

// @f4 0x140e3ce60
// AIProcess::GetGreetingTimer   aiprocess_high.cpp:7910
namespace f4m_140e3ce70 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset3DC(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[247];
    }
    return 0.0f;
}
}   // namespace f4m_140e3ce70

// @f4 0x140e3ce80
// AIProcess::SetGreetingTimer   aiprocess_high.cpp:7916
namespace f4m_140e3ce90 {
// AIProcess_SetGreetingTimer: sets the float at +0x3DC of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e3ce90 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint32_t unk3D8;  // 3D8
    float    value;  // 3DC
};

struct Object_140e3ce90 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e3ce90* inner;  // 10

    void AIProcess_SetGreetingTimer(float a_value);
};

void Object_140e3ce90::AIProcess_SetGreetingTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e3ce90

// @f4 0x140e3cea0
// AIProcess::GetLastGreeting   aiprocess_high.cpp:7935
namespace f4m_140e3ceb0 {
// The part's value at +0x400.  src: reasoned name
struct Part {
    char unknown000[0x400];
    void* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* AIProcess_GetLastGreeting() const;
};

// The part's value, or null when there is no part.
void* Owner::AIProcess_GetLastGreeting() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140e3ceb0

// @f4 0x140e3cec0
// AIProcess::SetLastGreeting   aiprocess_high.cpp:7942
namespace f4m_140e3ced0 {
// The part's setting at +0x400.  src: reasoned name
struct Part {
    char unknown000[0x400];
    void* setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_SetLastGreeting(void* value);
};

// Sets the part's setting, if there is a part.
void Owner::AIProcess_SetLastGreeting(void* value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e3ced0

// @f4 0x140e3cee0
// AIProcess::GetNextGreeting   aiprocess_high.cpp:7949
namespace f4m_140e3cef0 {
// The part's value at +0x408.  src: reasoned name
struct Part {
    char unknown000[0x408];
    void* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* AIProcess_GetNextGreeting() const;
};

// The part's value, or null when there is no part.
void* Owner::AIProcess_GetNextGreeting() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140e3cef0

// @f4 0x140e3cf00
// AIProcess::SetNextGreeting   aiprocess_high.cpp:7956
namespace f4m_140e3cf10 {
// The part's setting at +0x408.  src: reasoned name
struct Part {
    char unknown000[0x408];
    void* setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_SetNextGreeting(void* value);
};

// Sets the part's setting, if there is a part.
void Owner::AIProcess_SetNextGreeting(void* value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e3cf10

// @f4 0x140e3cf20
// AIProcess::GetExclusiveTimer   aiprocess_high.cpp:7962
namespace f4m_140e3cf30 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset3E0(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[248];
    }
    return 0.0f;
}
}   // namespace f4m_140e3cf30

// @f4 0x140e3cf40
// AIProcess::SetExclusiveTimer   aiprocess_high.cpp:7968
namespace f4m_140e3cf50 {
// AIProcess_SetExclusiveTimer: sets the float at +0x3E0 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e3cf50 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    float    value;  // 3E0
};

struct Object_140e3cf50 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e3cf50* inner;  // 10

    void AIProcess_SetExclusiveTimer(float a_value);
};

void Object_140e3cf50::AIProcess_SetExclusiveTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e3cf50

// @f4 0x140e3cf60
// AIProcess::GetDyingTimer   aiprocess_high.cpp:7922
namespace f4m_140e3cf70 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset3F4(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[253];
    }
    return 0.0f;
}
}   // namespace f4m_140e3cf70

// @f4 0x140e3cf80
// AIProcess::SetDyingTimer   aiprocess_high.cpp:7928
namespace f4m_140e3cf90 {
// AIProcess_SetDyingTimer: sets the float at +0x3F4 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e3cf90 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint32_t unk3F0;  // 3F0
    float    value;  // 3F4
};

struct Object_140e3cf90 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e3cf90* inner;  // 10

    void AIProcess_SetDyingTimer(float a_value);
};

void Object_140e3cf90::AIProcess_SetDyingTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e3cf90

// @f4 0x140e3d090
// AIProcess::ContinuingPackageforPC   aiprocess_high.cpp:8000
namespace f4m_140e3d0a0 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset577(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1399]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e3d0a0

// @f4 0x140e3d0b0
// AIProcess::SetContinuingPackage   aiprocess_high.cpp:8005
namespace f4m_140e3d0c0 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetContinuingPackage(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x577] = v; }
}   // namespace f4m_140e3d0c0

// @f4 0x140e3d0d0
// AIProcess::GetLightLevelTimeStamp   aiprocess_high.cpp:8010
namespace f4m_140e3d0e0 {
// src: PC_PDB_2019 0x140e3d0e0
class AITimeStamp {
    float fTimeStamp;
public:
    AITimeStamp() : fTimeStamp(0.0f) {}
};
struct HighProcessData {
    char padding[0x49c];
    AITimeStamp fLightLevelTimeStamp;
};
class AIProcess {
    char padding[0x10];
    HighProcessData* pHigh;
public:
    AITimeStamp GetLightLevelTimeStamp() const;
};
AITimeStamp AIProcess::GetLightLevelTimeStamp() const {
    return pHigh ? pHigh->fLightLevelTimeStamp : AITimeStamp();
}
}   // namespace f4m_140e3d0e0

// @f4 0x140e3d110
// AIProcess::SetLightLevelTimeStamp   aiprocess_high.cpp:8016
namespace f4m_140e3d120 {
// The part's setting at +0x49c.  src: reasoned name
struct Part {
    char unknown000[0x49c];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_SetLightLevelTimeStamp(uint32_t value);
};

// Sets the part's setting, if there is a part.
void Owner::AIProcess_SetLightLevelTimeStamp(uint32_t value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e3d120

// @f4 0x140e3d130
// AIProcess::SetPackageEndTimerValue   aiprocess_high.cpp:8022
namespace f4m_140e3d140 {
// AIProcess_SetPackageEndTimerValue: sets the float at +0x450 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e3d140 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    float    value;  // 450
};

struct Object_140e3d140 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e3d140* inner;  // 10

    void AIProcess_SetPackageEndTimerValue(float a_value);
};

void Object_140e3d140::AIProcess_SetPackageEndTimerValue(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e3d140

// @f4 0x140e3d150
// AIProcess::GetPackageEndTimerValue   aiprocess_high.cpp:8028
namespace f4m_140e3d160 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset450(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[276];
    }
    return 0.0f;
}
}   // namespace f4m_140e3d160

// @f4 0x140e3d170
// AIProcess::GetStartedConversation   aiprocess_high.cpp:8035
namespace f4m_140e3d180 {
// The linked object; only its flag byte at +0x591 is read here (its layout is not known yet).
struct LinkedData;

struct Holder {
    void* unk00;
    void* unk08;
    LinkedData* linked;

    bool AIProcess_GetStartedConversation() const;
};

// Returns the linked object's flag byte at +0x591, or false when nothing is linked.
bool Holder::AIProcess_GetStartedConversation() const {
    if (linked) {
        return *reinterpret_cast<bool*>((uint8_t*)linked + 0x591);
    }
    return false;
}
}   // namespace f4m_140e3d180

// @f4 0x140e3d190
// AIProcess::SetStartedConversation   aiprocess_high.cpp:8041
namespace f4m_140e3d1a0 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetStartedConversation(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x591] = v; }
}   // namespace f4m_140e3d1a0

// @f4 0x140e3d1b0
// AIProcess::SaveGame   aiprocess_high.cpp:17486
namespace f4m_140e3d1c0 {
struct AIProcess;
struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct HighProcessData;
struct SaveBuffer;
struct Point3 {
    float x, y, z;
    Point3(const Point3& point) : x(point.x), y(point.y), z(point.z) {}
    Point3& operator=(const Point3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};
struct __declspec(align(16)) AlignedPoint { float x, y, z, w; };
struct MovementOutput {
    AlignedPoint movementRotation, rotationSpeed;
    float movementSpeed;
    float alignment[3];
    Point3 velocity, angularVelocity;
};
struct Timer { float start, target; };
struct GunState { uintptr_t collisionRequest; Timer updateTimer; float changedTime; };
struct FixedString { const char* data; };
struct AttackData { uintptr_t referenceState[2]; FixedString event; };
struct EquippedItem { void* object; void* instance; void* slot; uint32_t index; void* data; };
struct KnowledgeEntry { uint32_t formID; void* knowledge; };
struct AvoidArea { Point3 avoidanceBounds[3]; float expiration; void* reference; AvoidArea* next; };
struct ReferenceList { void* value; ReferenceList* next; };
template<class T> struct ProcessArray : BSTArrayHeapAllocator, BSTArrayBase {
    T* Items() const { return static_cast<T*>(data); }
    static uint32_t Count(const ProcessArray* array) { return array ? array->size : 0; }
};
template<size_t Size> struct ProcessComponent { unsigned char storage[Size]; };
struct OwnedReference {
    const void* formDispatch;
    uint64_t formHeader[3];
    struct HandleReference {
        virtual void Destroy();
        virtual void DeleteThis();
        volatile long refCount;
    } handle;
};

void BGSSaveGameBuffer_ExpandBuffer(SaveBuffer*, uint32_t);
void BGSSaveGameBuffer_SaveData(SaveBuffer*, const void*, uint32_t, bool);
struct SaveBuffer {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void* GetActor();
    unsigned char* data;
    uint32_t capacity;
    uint32_t position;
    uintptr_t formContext;
    uint8_t version;

    static bool SwapsBytes() { return false; }
    template<class T> void Write(T value) {
        if (!SwapsBytes()) {
            const uint32_t end = position + sizeof(T);
            if (end > capacity)
                BGSSaveGameBuffer_ExpandBuffer(this, end);
            *reinterpret_cast<T*>(data + position) = value;
            position = end;
        }
    }
    template<class T> void SaveData(const T& value) {
        if (sizeof(T) > 12) {
            BGSSaveGameBuffer_SaveData(this, &value, sizeof(T), false);
            return;
        }
        if (!SwapsBytes()) {
            const T copy = value;
            const uint32_t end = position + sizeof(T);
            if (end > capacity)
                BGSSaveGameBuffer_ExpandBuffer(this, end);
            *reinterpret_cast<T*>(data + position) = copy;
            position = end;
        }
    }
};
void BGSSaveGameBuffer_SaveFormID(SaveBuffer*, uint32_t, bool);
void BGSSaveGameBuffer_SaveFormID_2(SaveBuffer*, const void*, bool);
void BGSSaveGameBuffer_SaveString(SaveBuffer*, const char*, bool);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(SaveBuffer*);
void BGSSaveGameBuffer_SaveVariableSizedValue(SaveBuffer*, uint32_t);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(SaveBuffer*, uint32_t, uint32_t);
void BGSSaveGameBuffer_SaveDataEndian(SaveBuffer*, const void*, uint32_t, uint32_t, uint32_t);
void BGSSaveGameBuffer_SaveData(SaveBuffer*, const void*, uint32_t, bool);
void BGSSaveGameBuffer_SaveFormID_3(SaveBuffer*, const uint32_t*, bool);
void BGSSaveGameBuffer_SaveFormID_4(SaveBuffer*, const uint32_t*, bool);
void BSPointerHandleManagerInterface_GetSmartPointer_3(const uint32_t*, OwnedReference**);
void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t*, OwnedReference**);
uint32_t MiddleHighUtil_SaveQueuedItems(void*, SaveBuffer*);
bool Actor_ShouldSaveAnimationData(void*);
void AIProcess_SaveCharController(AIProcess*, SaveBuffer*);
void BSFixedString_ctor_2(FixedString*, const char*);
const char* BSFixedString_QString(FixedString*);
extern FixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern void QEmptyString_2_destroy_empty_3();
void atexit_f(void (*)());


void CachedValues_SaveGame(void*, SaveBuffer*);
void ActorPackage_SaveGame(void*, SaveBuffer*);
void AITimer_SaveGame(void*, SaveBuffer*);
void ActiveEffectList_Save(void*, SaveBuffer*);
void EquippedItem_SaveGame(void*, SaveBuffer*);
void AITimeStamp_SaveGame(void*, SaveBuffer*);
void DialogueItem_SaveGame(void*, SaveBuffer*);
void SaveGame_AvoidArea_f(void*, SaveBuffer*);
void SaveGame_DetectionEvent(void*, SaveBuffer*);
void SaveGame_QueuedDialogType_f(void*, SaveBuffer*);
void ActorKnowledge_SaveGame(void*, SaveBuffer*);
void BGSAnimationSystemUtils_SaveActiveDynamicIdlesForActor(void*, SaveBuffer*);
void BGSAnimationSystemUtils_SaveUnrecoverableSubgraphsForActor(void*, SaveBuffer*);
void SaveGame_ReanimateData_f(void*, SaveBuffer*);

struct MiddleLowProcessData {
    int32_t hourPackageEvaluated;
};

struct MiddleHighProcessData {
    ProcessComponent<0x58> inventoryEventSource;
    void* poseBound;
    ProcessComponent<0x30> runOncePackage;
    ProcessArray<uint32_t> deadDetectList;
    ReferenceList refListChairBed;
    Point3 rotation;
    Point3 rotationSpeed;
    Point3 actorMountPosition;
    Point3 furniturePathPoint;
    Point3 lastSeenPosition;
    uint32_t bleedoutAttacker;
    uint32_t wardState;
    void* animResponse;
    ProcessComponent<0x18> commandedActors;
    void* damageRootNode[26];
    void* weaponBone;
    void* headNode;
    void* torsoNode;
    void* faceTargetSourceNode;
    void* faceNodeSkinned;
    void* lightingProperty;
    void* listItemstoEquipUnequip;
    void* lastHitData;
    void* headDeferredHideLimb;
    ProcessComponent<0x20> activeEffects;
    void* animationGraphManager;
    void* animationVariableCache;
    ProcessComponent<0x18> subGraphIdleManagerRoots;
    ProcessComponent<0x8> equippedItemsLock;
    ProcessArray<EquippedItem> equippedItems;
    ProcessComponent<0x18> clothExtraDataCache;
    ProcessComponent<0x18> subGraphHandles;
    ProcessComponent<0x20> currentDefaultSubGraphID;
    ProcessComponent<0x20> requestedDefaultSubGraphID;
    ProcessComponent<0x20> currentWeaponSubGraphID;
    ProcessComponent<0x20> requestedWeaponSubGraphID;
    void* stanceData;
    ProcessComponent<0x18> nodeLocationArray;
    float stanceHeightArray[6][2];
    float headHeightOffset;
    uint32_t currentFurniture;
    uint32_t occupiedFurniture;
    void* currentIdle;
    uint32_t commandingActor;
    void* furnitureIdle;
    void* faceAnimationData;
    void* currentPackageSpell;
    void* lastBoundWeapon;
    void* charController;
    void* penetrationDetectUtil;
    void* bodyPartPreload;
    void* lastIdlePlayed;
    void* perkData;
    Point3 lookAtLocation;
    float pursueTimer;
    float furnitureAngle;
    float furnitureEntryFootstepDeltaTarget;
    float packageIdleTimer;
    float equippedWeight;
    float desiredSpeed;
    float animationSpeed;
    float bleedoutTimer;
    float bleedoutRate;
    float bleedoutMaxHealth;
    float maxWardPower;
    float animGraphEventTimeout;
    float torchEvalTimer;
    float alphaMult;
    float scriptRefractPower;
    float sleepingTimer;
    float deferredKillTimer;
    float killMoveTimer;
    float staggerTimer;
    float mountDismountSafetyTimer;
    float rangeWaypointIdleTimer;
    int32_t packageIdleNumber;
    int32_t reservationSlot;
    ProcessComponent<0x8> currentFurnitureSubgraphID;
    uint32_t currentFurnitureMarkerID;
    uint32_t occupiedFurnitureMarkerID;
    uint64_t nextExtraArrow3DUpdate;
    uint32_t deferredKill;
    uint32_t flareFlags;
    uint32_t useItem;
    int16_t animActionSuccess;
    uint16_t update3DModel;
    int8_t weaponCullCounter;
    int8_t archetypeChangeType;
    bool animWeaponCull;
    bool aimingTarget;
    bool doneClothesChange;
    bool pickPackIdle;
    bool doneOnce;
    bool refreshFlareFlags;
    bool pickPocketed;
    bool summonedCreature;
    bool forceNextUpdate;
    bool playedBeginIdles;
    bool playedEndIdles;
    bool quickPlacement;
    bool beenAttacked;
    bool alwaysHit;
    bool doNoDamage;
    bool soulTrapped;
    bool lookAt;
    bool eating;
    bool calcLight;
    bool preventCombat;
    bool dyingFromBleedout;
    bool fleeing;
    bool instantGetOut;
    bool hostileGuard;
    bool stopIdleFailed;
    bool killQueued;
    bool ragdollInstant;
    bool scriptDeferredKill;
    bool furnitureEntryLeftFootFirst;
    bool furnitureAnimationPlayed;
    bool queuedInstantInteractionAnimation;
    bool queuedModifyInitialAnimationPose;
    bool avoidPlayer;
    bool usingPathingFaceTargetWhileTrackingOutOfRange;
};

struct HighProcessData {
    ProcessComponent<0x8> nonMorphChannelsInstance;
    GunState gunState;
    ProcessComponent<0x20> replayDelay;
    uint32_t voiceState;
    void* currentShout;
    uint32_t currentShoutVariation;
    float voiceTimeElapsed;
    float voiceRecoveryTime;
    float healthRegenDelay;
    float conditionRegenDelay;
    float staminaRegenDelay;
    float apRegenDelay;
    float radsRegenDelay;
    void* sandBoxLocation;
    ProcessComponent<0x18> lastSpokenToArray;
    ProcessComponent<0x38> animSequencer;
    Point3 pathingCurrentMovementSpeed;
    Point3 pathingCurrentRotationSpeed;
    Point3 pathingDesiredPosition;
    Point3 pathingDesiredOrientation;
    Point3 pathingDesiredMovementSpeed;
    Point3 pathingDesiredRotationSpeed;
    ProcessComponent<0x10> pathingIdleSelectionEnums;
    MovementOutput movementOutput;
    float motionFeedbackTimer;
    float lastBumpDirection;
    uint32_t lastExtDoorActivated;
    float activationHeight;
    ProcessComponent<0x10> myReanimateData;
    uint32_t CRCA[3];
    uint8_t currentMovementTypeAlignment[4];
    ProcessComponent<0x80> currentMovementType;
    uint32_t fadeState;
    float fadeAlpha;
    void* teleportFadeRef;
    float elevatorFadeTimer;
    uint32_t headTrackingTargets[6];
    bool headTrackingTargetFlags[6];
    float headTrackTargetTimer;
    Point3 headTrackTargetOffset;
    float headTrackHoldOffsetHoldTimer;
    float headTrackTargetOffsetTimer;
    uint32_t eyeTrackHandle;
    uint32_t lastTarget;
    uint32_t pathLookAtTarget;
    ProcessComponent<0x30> cachedPathingLocation;
    void* cachedPathingLocationNavmesh;
    ProcessComponent<0x8> cachedPathingLocationLock;
    float prevTailPitchChange;
    float cachedActorHeight;
    float bumpTimer;
    float bumpReactionTimer;
    uint32_t bumped;
    float takeBackTimer;
    AvoidArea* avoidAreas;
    float avoidWaitTimer;
    uint32_t playerActionReactionType;
    FixedString strVoiceSubtitle;
    ProcessArray<KnowledgeEntry> knowledgeArray;
    ProcessComponent<0x8> knowledgeLock;
    ProcessArray<void*> queueofGreetingsArray;
    AttackData* attackData;
    Point3 locationOffsetByWaterPoint;
    void* outputModel;
    uint32_t activateTopicID;
    float distanceSqFromPlayer;
    Point3 deathForceDirection;
    float deathForce;
    float staggerDirection;
    float staggerMagnitude;
    float lastAngleToCamera;
    float talkTimer;
    float detectListTimer;
    float idleChatterTimer;
    float clearTalkToListTimer;
    float maxAlpha;
    float packageEvalTimer;
    float useItemTimer;
    float procedureEvalTimer;
    float checkToTalkTimer;
    uint32_t randomEventID;
    void* node;
    float delayTimer;
    float distanceMoved;
    float turnTime;
    float evaluateAcquireTimer;
    int16_t lastDetection;
    Point3 leftWeaponLastPos;
    Point3 rightWeaponLastPos;
    uint32_t greetActor;
    float soundDelay;
    ProcessComponent<0x8> soundHandle[2];
    float greetingTimer;
    float exclusiveTimer;
    float idleTimer;
    float detectGreetTimer;
    float breathTimer;
    float voiceTimer;
    float dyingTimer;
    float awarePlayerTimer;
    float helloTimer;
    void* lastGreeting;
    void* nextGreeting;
    void* idleToPlay;
    void* talkIdle;
    FixedString loadingDynamicIdleFilename;
    uint32_t idleTarget;
    void* commandPackage;
    void* greetTopic;
    uint32_t dialogTarget;
    void* faceGenGeomHandle;
    float scriptPackageEndTime;
    void* lastCrippleValue;
    float healthBarAlphaValue;
    void* healthBarNode;
    float actorHealthPercentage;
    float healthBarEmittanceValue;
    int32_t numberGuardsPursuing;
    float reEquipArmorTimer;
    void* leveledSpellList;
    float detectionModifier;
    float detectionModifierTimer;
    float lightLevel;
    float sceneHeadTrackTimer;
    float pCapVoiceFailsafeTimer;
    float lightLevelTimeStamp;
    void* lipSynchAnim;
    float lipTime;
    float activateDoorFailedTimer;
    uint32_t detectionCounter;
    void* actorsGeneratedDetectionEvent;
    void* detectionListener;
    Timer updateDetectionTimer;
    void* pathingRequest;
    ProcessComponent<0x18> queuedActions;
    ProcessComponent<0x18> queuedAdjustments;
    ProcessComponent<0x18> lastQueuedAdjustments;
    Point3 animationDelta;
    Point3 animationAngleMod;
    float animationUpdateDeltaTime;
    float absorbVisualTimer;
    float hitReactionTimer;
    float holdFaceTimer;
    float tryTalkIdleTimer;
    uint16_t tryTalk;
    void* crimeToReactTo;
    uint8_t lastTurnDir;
    uint8_t lastTurn;
    uint8_t tracerCounter;
    uint32_t commandType;
    void* retrieveTarget;
    uint32_t queuedDialogueTarget;
    bool processGreetSayTo;
    bool checkDeadTalk;
    bool skippedUpdate;
    bool automaticFireAtLeastOne;
    bool greetingFlag;
    bool pickNewIdle;
    bool skipVoiceEndIdleStop;
    bool weaponAlertDrawn;
    bool dialoguewithPlayer;
    bool inCommandState;
    bool inWorkShopCommandState;
    bool continuingPackageforPC;
    bool activateAnim;
    bool stop;
    bool unequippedArmorToSwim;
    bool allowForceReadyWeapon;
    bool activateReady;
    bool dualCasting;
    bool plantedExplosive;
    bool approachingAutoTeleportDoor;
    bool allowDeathForce;
    bool arrested;
    bool forceGreeting;
    bool queuedActivation;
    bool isDoingSayTo;
    bool hiding;
    bool stopShoutAudioManually;
    bool farGeometry;
    bool procedureDoesEquip;
    bool forceRotate;
    bool speakingDeathLine;
    bool fistsDrawn;
    bool freezeGraphLocomotionChannels;
    bool freezeGraphLocomotionEvents;
    bool lastGraphAllowRotation;
    bool lastGraphDriven;
    bool activateDoor;
    bool startedDialogue;
    bool startingAggroRadius;
    bool playerActivated;
    bool itemEquipQueued;
    bool doingCommand;
    bool pCapLineFired;
    bool updateMovmentTypeCacheQueued;
    bool hasGreetingIdleChatterTicket;
    bool processingForceEquip;
    bool pCapLinePlaying;
    bool faceGenLoadPending;
    bool donotInterruptAnimation;
    bool dialogueInterruptQueued;
    bool pCapLineFailed;
    bool pathingRequestQuickTurn;
};

struct AIProcess {
    MiddleLowProcessData* middleLow;
    MiddleHighProcessData* middleHigh;
    HighProcessData* high;
    ProcessComponent<0x30> currentPackage;
    float hourLastProcessed;
    float timeAdjustmentsMade;
    uint32_t dateLastProcessed;
    void* cachedValues;
    int32_t numberItemsActivate;
    ReferenceList objectList;
    ReferenceList genericLocationsList;
    void* acquireObject;
    void* savedAcquireObject;
    float essentialDownTimer;
    float deathTime;
    float trackedDamage;
    void* itemBeingUsed;
    Timer combatDelayTimer;
    uint32_t followTarget;
    uint32_t target;
    uint32_t genericLocation;
    uint32_t genericSecondLocation;
    void* targetFormList;
    uint32_t currentSpeakingTopicID;
    uint32_t patrolLocation;
    uint32_t idleTarget;
    int16_t formListNumb;
    char lowProcessFlags;
    char processLevel;
    bool skippedTimeStampForPathing;
    bool ignoringCombat;
    bool endAlarmOnActor;
    bool escortingPlayer;
    bool updateEditorDeadModel;
    bool editorDeadActive;
    bool initializingPosition;
};

static_assert(sizeof(AIProcess) == 0xe8, "Process record layout");
static_assert(offsetof(MiddleHighProcessData, scriptDeferredKill) == 0x4b5, "Middle-high process layout");
static_assert(offsetof(HighProcessData, pathingRequestQuickTurn) == 0x59f, "High process layout");
static_assert(sizeof(EquippedItem) == 0x28, "Equipped item layout");

static inline OwnedReference* ResolveActor(const uint32_t& arHandle)
{
    OwnedReference* reference = 0;
    const uint32_t handle = arHandle;
    BSPointerHandleManagerInterface_GetSmartPointer_3(&handle, &reference);
    return reference;
}

void AIProcess_SaveGame(AIProcess* process, SaveBuffer* writer)
{
    writer->Write(process->hourLastProcessed);
    writer->Write(process->dateLastProcessed);
    bool bcachedValuesExist = process->cachedValues != 0;
    writer->SaveData(bcachedValuesExist);
    if (process->cachedValues)
        CachedValues_SaveGame(process->cachedValues, writer);
    ActorPackage_SaveGame(&process->currentPackage, writer);
    writer->Write(process->lowProcessFlags);
    writer->Write(process->essentialDownTimer);
    BGSSaveGameBuffer_SaveFormID_2(writer, process->itemBeingUsed, false);
    writer->Write(process->numberItemsActivate);
    writer->Write(process->deathTime);
    writer->Write(process->trackedDamage);
    writer->Write(process->skippedTimeStampForPathing);
    writer->Write(process->formListNumb);
    AITimer_SaveGame(&process->combatDelayTimer, writer);
    BGSSaveGameBuffer_SaveFormID_2(writer, process->targetFormList, false);
    uint32_t locationCount = 0;
    const uint32_t locationOffset = BGSSaveGameBuffer_StartVariableSizedValue(writer);
    for (ReferenceList* item = &process->genericLocationsList; item; item = item->next) {
        if (item->value) {
            BGSSaveGameBuffer_SaveFormID_2(writer, item->value, false);
            ++locationCount;
        }
    }
    BGSSaveGameBuffer_SaveVariableSizedValue_2(writer, locationCount, locationOffset);
    writer->Write(process->ignoringCombat);
    BGSSaveGameBuffer_SaveFormID(writer, process->currentSpeakingTopicID, false);
    writer->Write(process->initializingPosition);
    if (!process->middleLow)
        return;
    writer->Write(process->middleLow->hourPackageEvaluated);
    if (!process->middleHigh)
        return;

    writer->Write(process->middleHigh->alphaMult);
    writer->Write(process->middleHigh->scriptRefractPower);
    BGSSaveGameBuffer_SaveDataEndian(writer, &process->middleHigh->useItem, 4, 4, false);
    writer->Write(process->middleHigh->beenAttacked);
    writer->Write(process->middleHigh->lastSeenPosition);
    writer->Write(process->middleHigh->equippedWeight);
    writer->Write(process->middleHigh->currentFurnitureMarkerID);
    writer->Write(process->middleHigh->doneOnce);
    writer->Write(process->middleHigh->pickPocketed);
    writer->Write(process->middleHigh->doneClothesChange);
    writer->Write(process->middleHigh->pursueTimer);
    writer->Write(process->middleHigh->summonedCreature);
    writer->Write(process->middleHigh->animActionSuccess);
    writer->Write(process->middleHigh->reservationSlot);
    writer->Write(process->middleHigh->aimingTarget);
    writer->Write(process->middleHigh->packageIdleNumber);
    writer->Write(process->middleHigh->packageIdleTimer);
    writer->Write(process->middleHigh->playedBeginIdles);
    writer->Write(process->middleHigh->playedEndIdles);
    writer->Write(process->middleHigh->pickPackIdle);
    BGSSaveGameBuffer_SaveFormID_2(writer, process->middleHigh->lastIdlePlayed, false);
    BGSSaveGameBuffer_SaveFormID_2(writer, process->middleHigh->currentIdle, false);
    const uint32_t commandingActorHandle = process->middleHigh->commandingActor;
    BGSSaveGameBuffer_SaveFormID_4(writer, &commandingActorHandle, false);
    const uint32_t currentFurnitureHandle = process->middleHigh->currentFurniture;
    BGSSaveGameBuffer_SaveFormID_3(writer, &currentFurnitureHandle, false);
    BGSSaveGameBuffer_SaveFormID_2(writer, process->middleHigh->furnitureIdle, false);
    writer->Write(process->middleHigh->actorMountPosition);
    writer->Write(process->middleHigh->furniturePathPoint);
    writer->Write(process->middleHigh->furnitureAngle);
    writer->Write(process->middleHigh->furnitureEntryFootstepDeltaTarget);
    writer->Write(process->middleHigh->furnitureEntryLeftFootFirst);
    writer->Write(process->middleHigh->queuedInstantInteractionAnimation);
    writer->Write(process->middleHigh->quickPlacement);
    writer->Write(process->middleHigh->animGraphEventTimeout);
    const uint32_t deadCount = (&process->middleHigh->deadDetectList) ? process->middleHigh->deadDetectList.size : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(writer, deadCount);
    for (uint32_t i = 0; i < deadCount; ++i) {
        OwnedReference* resolved = ResolveActor(process->middleHigh->deadDetectList.Items()[i]);
        BGSSaveGameBuffer_SaveFormID_2(writer, resolved, false);
        if (resolved) {
            OwnedReference::HandleReference& handleRef = resolved->handle;
            if (((_InterlockedExchangeAdd(&handleRef.refCount,-1) - 1) & 0x3ff) == 0)
                handleRef.DeleteThis();
        }
    }
    ActorPackage_SaveGame(&process->middleHigh->runOncePackage, writer);
    ActiveEffectList_Save(&process->middleHigh->activeEffects, writer);
    BGSSaveGameBuffer_SaveFormID_2(writer, process->middleHigh->currentPackageSpell, false);
    const uint32_t queueOffset = BGSSaveGameBuffer_StartVariableSizedValue(writer);
    const uint32_t queued = MiddleHighUtil_SaveQueuedItems(process->middleHigh->listItemstoEquipUnequip, writer);
    BGSSaveGameBuffer_SaveVariableSizedValue_2(writer, queued, queueOffset);
    writer->Write(process->middleHigh->bleedoutRate);
    writer->Write(process->middleHigh->bleedoutTimer);
    writer->Write(process->middleHigh->bleedoutMaxHealth);
    {
        OwnedReference* resolved = ResolveActor(process->middleHigh->bleedoutAttacker);
        BGSSaveGameBuffer_SaveFormID_2(writer, resolved, false);
        if (resolved) {
            OwnedReference::HandleReference& handleRef = resolved->handle;
            if (((_InterlockedExchangeAdd(&handleRef.refCount,-1) - 1) & 0x3ff) == 0)
                handleRef.DeleteThis();
        }
    }
    BGSSaveGameBuffer_SaveDataEndian(writer, &process->middleHigh->wardState, 4, 4, false);
    writer->Write(process->middleHigh->maxWardPower);
    writer->Write(process->middleHigh->soulTrapped);
    writer->Write(process->middleHigh->deferredKill);
    writer->Write(process->middleHigh->doNoDamage);
    writer->Write(process->middleHigh->preventCombat);
    writer->Write(process->middleHigh->dyingFromBleedout);
    writer->Write(process->middleHigh->eating);
    writer->Write(process->middleHigh->fleeing);
    writer->Write(process->middleHigh->hostileGuard);
    writer->Write(process->middleHigh->furnitureAnimationPlayed);
    writer->Write(process->middleHigh->occupiedFurnitureMarkerID);
    {
        const uint32_t handle = process->middleHigh->occupiedFurniture;
        OwnedReference* reference = 0;
        BSPointerHandleManagerInterface_GetSmartPointer(&handle, &reference);
        OwnedReference* resolved = reference;
        BGSSaveGameBuffer_SaveFormID_2(writer, resolved, false);
        if (resolved) {
            OwnedReference::HandleReference& handleRef = resolved->handle;
            if (((_InterlockedExchangeAdd(&handleRef.refCount,-1) - 1) & 0x3ff) == 0)
                handleRef.DeleteThis();
        }
    }
    writer->Write(process->middleHigh->weaponCullCounter);
    writer->Write(process->middleHigh->animWeaponCull);
    int8_t archetypeChangeType = process->middleHigh->archetypeChangeType;
    writer->SaveData(archetypeChangeType);
    writer->Write(process->middleHigh->avoidPlayer);
    const uint32_t equipped = (&process->middleHigh->equippedItems) ? process->middleHigh->equippedItems.size : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(writer, equipped);
    for (uint32_t i = 0; i < equipped; ++i)
        EquippedItem_SaveGame(&process->middleHigh->equippedItems.Items()[i], writer);
    writer->Write(process->middleHigh->rotation);
    writer->Write(process->middleHigh->rotationSpeed);
    writer->Write(process->middleHigh->desiredSpeed);
    writer->Write(process->middleHigh->animationSpeed);
    writer->Write(process->middleHigh->usingPathingFaceTargetWhileTrackingOutOfRange);
    AITimeStamp_SaveGame(&process->middleHigh->rangeWaypointIdleTimer, writer);
    if (process->high) {
        writer->Write(process->high->greetingFlag);
        writer->Write(process->high->continuingPackageforPC);
        writer->Write(process->high->activateAnim);
        writer->Write(process->high->lastDetection);
        writer->Write(process->high->packageEvalTimer);
        writer->Write(process->high->soundDelay);
        writer->Write(process->high->greetingTimer);
        writer->Write(process->high->idleTimer);
        writer->Write(process->high->detectGreetTimer);
        writer->Write(process->high->awarePlayerTimer);
        writer->Write(process->high->detectListTimer);
        writer->Write(process->high->useItemTimer);
        writer->Write(process->high->idleChatterTimer);
        writer->Write(process->high->weaponAlertDrawn);
        writer->Write(process->high->rightWeaponLastPos);
        writer->Write(process->high->leftWeaponLastPos);
        BGSSaveGameBuffer_SaveDataEndian(writer, &process->high->fadeState, 4, 4, false);
        writer->Write(process->high->fadeAlpha);
        writer->Write(process->high->breathTimer);
        writer->Write(process->high->talkTimer);
        writer->Write(process->high->scriptPackageEndTime);
        writer->Write(process->high->stop);
        writer->Write(process->high->numberGuardsPursuing);
        writer->Write(process->high->unequippedArmorToSwim);
        writer->Write(process->high->reEquipArmorTimer);
        writer->Write(process->high->forceRotate);
        writer->Write(process->high->detectionModifier);
        writer->Write(process->high->detectionModifierTimer);
        writer->Write(process->high->checkDeadTalk);
        writer->Write(process->high->lipTime);
        writer->Write(process->high->delayTimer);
        writer->Write(process->high->distanceMoved);
        writer->Write(process->high->turnTime);
        writer->Write(process->high->lastTurn);
        writer->Write(process->high->lastTurnDir);
        writer->Write(process->high->evaluateAcquireTimer);
        writer->Write(process->high->voiceTimer);
        writer->Write(process->high->lastTurnDir);
        writer->Write(process->high->lastTurnDir);
        writer->Write(process->high->detectionCounter);
        writer->Write(process->high->takeBackTimer);
        writer->Write(process->high->processGreetSayTo);
        writer->Write(process->high->maxAlpha);
        writer->Write(process->high->checkToTalkTimer);
        writer->Write(process->high->headTrackTargetTimer);
        writer->Write(process->high->prevTailPitchChange);
        writer->Write(process->high->plantedExplosive);
        writer->Write(process->high->approachingAutoTeleportDoor);
        writer->Write(process->high->arrested);
        writer->Write(process->high->avoidWaitTimer);
        writer->Write(process->high->hiding);
        writer->Write(process->high->isDoingSayTo);
        writer->Write(process->high->clearTalkToListTimer);
        bool blipqueued = false;
        writer->SaveData(blipqueued);
        bool bhasLipSyncAnim = process->high->lipSynchAnim != 0;
        writer->SaveData(bhasLipSyncAnim);
        const uint32_t greetActorHandle = process->high->greetActor;
        BGSSaveGameBuffer_SaveFormID_3(writer, &greetActorHandle, false);
        BGSSaveGameBuffer_SaveFormID_2(writer, process->high->teleportFadeRef, false);
        const uint32_t lastTargetHandle = process->high->lastTarget;
        BGSSaveGameBuffer_SaveFormID_3(writer, &lastTargetHandle, false);
        const uint32_t dialogTargetHandle = process->high->dialogTarget;
        BGSSaveGameBuffer_SaveFormID_4(writer, &dialogTargetHandle, false);
        BGSSaveGameBuffer_SaveFormID_2(writer, process->high->idleToPlay, false);
        const uint32_t idleTargetHandle = process->high->idleTarget;
        BGSSaveGameBuffer_SaveFormID_3(writer, &idleTargetHandle, false);
        const uint32_t pathLookAtTargetHandle = process->high->pathLookAtTarget;
        BGSSaveGameBuffer_SaveFormID_3(writer, &pathLookAtTargetHandle, false);
        for (unsigned i = 0; i < 6; ++i) {
            const uint32_t handle = process->high->headTrackingTargets[i];
            BGSSaveGameBuffer_SaveFormID_3(writer, &handle, false);
            writer->Write(process->high->headTrackingTargetFlags[i]);
        }
        bool hasGreeting = process->high->greetTopic != 0;
        writer->SaveData(hasGreeting);
        if (hasGreeting)
            DialogueItem_SaveGame(process->high->greetTopic, writer);
        const uint32_t areaOffset = BGSSaveGameBuffer_StartVariableSizedValue(writer);
        for (AvoidArea* area = process->high->avoidAreas; area; area = area->next)
            SaveGame_AvoidArea_f(area, writer);
        BGSSaveGameBuffer_SaveVariableSizedValue_2(writer, 0, areaOffset);
        bool hasDetectionEvent = process->high->actorsGeneratedDetectionEvent != 0;
        writer->SaveData(hasDetectionEvent);
        if (hasDetectionEvent)
            SaveGame_DetectionEvent(process->high->actorsGeneratedDetectionEvent, writer);
        uint8_t ucversion = writer->version;
        writer->SaveData(ucversion);
        const uint32_t dataOffset = BGSSaveGameBuffer_StartVariableSizedValue(writer);
        const uint32_t dataStart = writer->position;
        AIProcess_SaveCharController(process, writer);
        BGSSaveGameBuffer_SaveVariableSizedValue_2(writer, writer->position - dataStart, dataOffset);
        writer->Write(process->high->dualCasting);
        const uint32_t greetings = (&process->high->queueofGreetingsArray) ? process->high->queueofGreetingsArray.size : 0;
        BGSSaveGameBuffer_SaveVariableSizedValue(writer, greetings);
        for (uint32_t i = 0; i < greetings; ++i)
            SaveGame_QueuedDialogType_f(process->high->queueofGreetingsArray.Items()[i], writer);
        const uint32_t known = (&process->high->knowledgeArray) ? process->high->knowledgeArray.size : 0;
        BGSSaveGameBuffer_SaveVariableSizedValue(writer, known);
        for (uint32_t i = 0; i < known; ++i) {
            const KnowledgeEntry& entry = process->high->knowledgeArray.Items()[i];
            BGSSaveGameBuffer_SaveFormID(writer, entry.formID, false);
            ActorKnowledge_SaveGame(entry.knowledge, writer);
        }
        BGSSaveGameBuffer_SaveDataEndian(writer, &process->high->voiceState, 4, 4, false);
        BGSSaveGameBuffer_SaveFormID_2(writer, process->high->currentShout, false);
        BGSSaveGameBuffer_SaveDataEndian(writer, &process->high->currentShoutVariation, 4, 4, false);
        writer->Write(process->high->voiceTimeElapsed);
        writer->Write(process->high->voiceRecoveryTime);
        writer->Write(process->high->healthRegenDelay);
        writer->Write(process->high->conditionRegenDelay);
        writer->Write(process->high->staminaRegenDelay);
        writer->Write(process->high->apRegenDelay);
        writer->Write(process->high->radsRegenDelay);
        writer->Write(process->high->stopShoutAudioManually);
        writer->Write(process->high->exclusiveTimer);
        BGSSaveGameBuffer_SaveDataEndian(writer, &process->high->bumped, 4, 4, false);
        AITimeStamp_SaveGame(&process->high->bumpTimer, writer);
        AITimeStamp_SaveGame(&process->high->bumpReactionTimer, writer);
        BGSSaveGameBuffer_SaveFormID_2(writer, process->high->commandPackage, false);
        const uint32_t lastExtDoorActivatedHandle = process->high->lastExtDoorActivated;
        BGSSaveGameBuffer_SaveFormID_3(writer, &lastExtDoorActivatedHandle, false);
        FixedString* attackEvent;
        if (process->high->attackData) {
            attackEvent = &process->high->attackData->event;
        } else {
            if (!(DAT_1458d4178 & 1)) {
                DAT_1458d4178 |= 1;
                BSFixedString_ctor_2(&DAT_1458d4170, "");
                atexit_f(&QEmptyString_2_destroy_empty_3);
            }
            attackEvent = &DAT_1458d4170;
        }
        BGSSaveGameBuffer_SaveString(writer, BSFixedString_QString(attackEvent), false);
        void* actor = writer->GetActor();
        if (actor && Actor_ShouldSaveAnimationData(actor)) {
            writer->Write(true);
            writer->Write(process->high->pickNewIdle);
            BGSAnimationSystemUtils_SaveActiveDynamicIdlesForActor(actor, writer);
            BGSAnimationSystemUtils_SaveUnrecoverableSubgraphsForActor(actor, writer);
        } else {
            writer->Write(false);
        }
        writer->Write(process->high->speakingDeathLine);
        writer->Write(process->high->fistsDrawn);
        writer->Write(process->high->freezeGraphLocomotionChannels);
        writer->Write(process->high->freezeGraphLocomotionEvents);
        writer->Write(process->high->lastGraphAllowRotation);
        writer->Write(process->high->lastGraphDriven);
        writer->Write(process->high->dyingTimer);
        writer->Write(process->high->activateDoor);
        writer->Write(process->high->inCommandState);
        writer->Write(process->high->randomEventID);
        SaveGame_ReanimateData_f(&process->high->myReanimateData, writer);
        AITimer_SaveGame(&process->high->updateDetectionTimer, writer);
        writer->Write(process->high->startedDialogue);
        writer->Write(process->middleHigh->stopIdleFailed);
        BGSSaveGameBuffer_SaveFormID(writer, process->high->activateTopicID, false);
        writer->Write(process->high->forceGreeting);
        writer->Write(process->high->queuedActivation);
        writer->Write(process->high->lightLevel);
        AITimeStamp_SaveGame(&process->high->lightLevelTimeStamp, writer);
        writer->Write(process->high->startingAggroRadius);
        writer->Write(process->high->procedureDoesEquip);
        AITimer_SaveGame(&process->high->gunState.updateTimer, writer);
        AITimeStamp_SaveGame(&process->high->gunState.changedTime, writer);
        writer->Write(process->high->tracerCounter);
        writer->Write(process->high->movementOutput.movementSpeed);
        BGSSaveGameBuffer_SaveData(writer, &process->high->movementOutput.movementRotation, 16, false);
        BGSSaveGameBuffer_SaveData(writer, &process->high->movementOutput.rotationSpeed, 16, false);
        writer->Write(process->high->movementOutput.velocity);
        writer->Write(process->high->movementOutput.angularVelocity);
        BGSSaveGameBuffer_SaveFormID_2(writer, process->high->lastCrippleValue, false);
        BGSSaveGameBuffer_SaveFormID_2(writer, process->high->outputModel, false);
        writer->Write(process->high->doingCommand);
        BGSSaveGameBuffer_SaveFormID_2(writer, process->high->retrieveTarget, false);
        BGSSaveGameBuffer_SaveDataEndian(writer, &process->high->commandType, 4, 4, false);
        writer->Write(process->high->pCapLineFired);
        writer->Write(process->high->pCapVoiceFailsafeTimer);
        writer->Write(process->high->inWorkShopCommandState);
        writer->Write(process->high->tryTalkIdleTimer);
        writer->Write(process->high->tryTalk);
        writer->Write(process->high->processingForceEquip);
        writer->Write(process->high->pCapLinePlaying);
        const uint32_t queuedDialogueTargetHandle = process->high->queuedDialogueTarget;
        BGSSaveGameBuffer_SaveFormID_4(writer, &queuedDialogueTargetHandle, false);
        writer->Write(process->high->donotInterruptAnimation);
        writer->Write(process->high->dialogueInterruptQueued);
        writer->Write(process->high->pCapLineFailed);
        writer->Write(process->high->itemEquipQueued);
    }

    writer->Write(process->middleHigh->scriptDeferredKill);
    writer->Write(process->middleHigh->lookAt);
    writer->Write(process->middleHigh->lookAtLocation);
}
}   // namespace f4m_140e3d1c0

// @f4 0x140e3f8a0
// AIProcess::LoadGame   aiprocess_high.cpp:17835
namespace f4m_140e3f8b0 {
class AIProcess;
class Actor;
struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct HighProcessData;
struct ReaderFormContext { uint32_t formID; uintptr_t reserved; void* form; };
class BGSLoadFormBuffer {
public:
    virtual void Reserved();
    virtual uint8_t GetVersion();
    uintptr_t bufferState[4];
    ReaderFormContext formContext;
};
typedef BGSLoadFormBuffer SaveReader;
struct Point3 {
    Point3() {}
    float x, y, z;
    Point3(const Point3& point) : x(point.x), y(point.y), z(point.z) {}
    Point3& operator=(const Point3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};
struct __declspec(align(16)) AlignedPoint { float x, y, z, w; };
struct MovementOutput {
    AlignedPoint movementRotation, rotationSpeed;
    float movementSpeed;
    float alignment[3];
    Point3 velocity, angularVelocity;
};
struct Timer { float start, target; };
struct GunState { uintptr_t collisionRequest; Timer updateTimer; float changedTime; };
struct RefObject {
    virtual ~RefObject();
    virtual void DeleteThis();
    long count;
    void DecRefCount() {
        if (!(_InterlockedDecrement(&count) & 0x3ff))
            DeleteThis();
    }
};
struct PointerHandle {
    uint32_t handle;
    PointerHandle() : handle(0) {}
    PointerHandle(uint32_t v) : handle(v) {}
    PointerHandle& operator=(uint32_t v) { handle = v; return *this; }
    operator uint32_t() const { return handle; }
};
struct TimeStamp {
    float value;
    TimeStamp() : value(-FLT_MAX) {}
    TimeStamp& operator=(float v) { value = v; return *this; }
};
extern uint32_t BSUntypedPointerHandle_hNull;
extern float NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8;
struct DetectionEvent {
    uint32_t level;
    Point3 position;
    TimeStamp time;
    PointerHandle actor;
    DetectionEvent() {
        level = 0;
        position.x = NiPoint3_ZERO;
        position.y = DAT_145c08da4;
        position.z = DAT_145c08da8;
        time = -FLT_MAX;
        actor = BSUntypedPointerHandle_hNull;
    }
};
struct ReanimateData { uint32_t actor; void* spell; };
struct FixedString { const char* data; };
struct AttackData { uintptr_t referenceState[2]; FixedString event; };
struct EquippedItem { void* object; void* instance; void* slot; uint32_t index; void* data; };
struct KnowledgeEntry { uint32_t formID; void* knowledge; };
struct AvoidArea {
    Point3 avoidanceBounds[3];
    float expiration;
    void* reference;
    AvoidArea* next;
    AvoidArea() : expiration(FLT_MAX), reference(nullptr), next(nullptr) {}
};
struct ReferenceList { void* value; ReferenceList* next; explicit ReferenceList(void* item) : value(item), next(0) {} };
template<class T> struct ProcessArray : BSTArrayHeapAllocator, BSTArrayBase {
    T* Items() const { return static_cast<T*>(data); }
    T& operator[](uint32_t i) const { return static_cast<T*>(data)[i]; }
    static uint32_t Count(const ProcessArray* array) { return array ? array->size : 0; }
};
template<size_t Size> struct ProcessComponent { unsigned char storage[Size]; };
struct MiddleLowProcessData {
    int32_t hourPackageEvaluated;
};

struct MiddleHighProcessData {
    ProcessComponent<0x58> inventoryEventSource;
    void* poseBound;
    ProcessComponent<0x30> runOncePackage;
    ProcessArray<uint32_t> deadDetectList;
    ReferenceList refListChairBed;
    Point3 rotation;
    Point3 rotationSpeed;
    Point3 actorMountPosition;
    Point3 furniturePathPoint;
    Point3 lastSeenPosition;
    uint32_t bleedoutAttacker;
    uint32_t wardState;
    void* animResponse;
    ProcessComponent<0x18> commandedActors;
    void* damageRootNode[26];
    void* weaponBone;
    void* headNode;
    void* torsoNode;
    void* faceTargetSourceNode;
    void* faceNodeSkinned;
    void* lightingProperty;
    void* listItemstoEquipUnequip;
    void* lastHitData;
    void* headDeferredHideLimb;
    ProcessComponent<0x20> activeEffects;
    void* animationGraphManager;
    void* animationVariableCache;
    ProcessComponent<0x18> subGraphIdleManagerRoots;
    ProcessComponent<0x8> equippedItemsLock;
    ProcessArray<EquippedItem> equippedItems;
    ProcessComponent<0x18> clothExtraDataCache;
    ProcessComponent<0x18> subGraphHandles;
    ProcessComponent<0x20> currentDefaultSubGraphID;
    ProcessComponent<0x20> requestedDefaultSubGraphID;
    ProcessComponent<0x20> currentWeaponSubGraphID;
    ProcessComponent<0x20> requestedWeaponSubGraphID;
    void* stanceData;
    ProcessComponent<0x18> nodeLocationArray;
    float stanceHeightArray[6][2];
    float headHeightOffset;
    uint32_t currentFurniture;
    uint32_t occupiedFurniture;
    void* currentIdle;
    uint32_t commandingActor;
    void* furnitureIdle;
    void* faceAnimationData;
    void* currentPackageSpell;
    void* lastBoundWeapon;
    void* charController;
    void* penetrationDetectUtil;
    void* bodyPartPreload;
    void* lastIdlePlayed;
    void* perkData;
    Point3 lookAtLocation;
    float pursueTimer;
    float furnitureAngle;
    float furnitureEntryFootstepDeltaTarget;
    float packageIdleTimer;
    float equippedWeight;
    float desiredSpeed;
    float animationSpeed;
    float bleedoutTimer;
    float bleedoutRate;
    float bleedoutMaxHealth;
    float maxWardPower;
    float animGraphEventTimeout;
    float torchEvalTimer;
    float alphaMult;
    float scriptRefractPower;
    float sleepingTimer;
    float deferredKillTimer;
    float killMoveTimer;
    float staggerTimer;
    float mountDismountSafetyTimer;
    float rangeWaypointIdleTimer;
    int32_t packageIdleNumber;
    int32_t reservationSlot;
    ProcessComponent<0x8> currentFurnitureSubgraphID;
    uint32_t currentFurnitureMarkerID;
    uint32_t occupiedFurnitureMarkerID;
    uint64_t nextExtraArrow3DUpdate;
    uint32_t deferredKill;
    uint32_t flareFlags;
    uint32_t useItem;
    int16_t animActionSuccess;
    uint16_t update3DModel;
    int8_t weaponCullCounter;
    int8_t archetypeChangeType;
    bool animWeaponCull;
    bool aimingTarget;
    bool doneClothesChange;
    bool pickPackIdle;
    bool doneOnce;
    bool refreshFlareFlags;
    bool pickPocketed;
    bool summonedCreature;
    bool forceNextUpdate;
    bool playedBeginIdles;
    bool playedEndIdles;
    bool quickPlacement;
    bool beenAttacked;
    bool alwaysHit;
    bool doNoDamage;
    bool soulTrapped;
    bool lookAt;
    bool eating;
    bool calcLight;
    bool preventCombat;
    bool dyingFromBleedout;
    bool fleeing;
    bool instantGetOut;
    bool hostileGuard;
    bool stopIdleFailed;
    bool killQueued;
    bool ragdollInstant;
    bool scriptDeferredKill;
    bool furnitureEntryLeftFootFirst;
    bool furnitureAnimationPlayed;
    bool queuedInstantInteractionAnimation;
    bool queuedModifyInitialAnimationPose;
    bool avoidPlayer;
    bool usingPathingFaceTargetWhileTrackingOutOfRange;
};

struct HighProcessData {
    void* nonMorphChannelsInstance;
    GunState gunState;
    ProcessComponent<0x20> replayDelay;
    uint32_t voiceState;
    void* currentShout;
    uint32_t currentShoutVariation;
    float voiceTimeElapsed;
    float voiceRecoveryTime;
    float healthRegenDelay;
    float conditionRegenDelay;
    float staminaRegenDelay;
    float apRegenDelay;
    float radsRegenDelay;
    void* sandBoxLocation;
    ProcessComponent<0x18> lastSpokenToArray;
    ProcessComponent<0x38> animSequencer;
    Point3 pathingCurrentMovementSpeed;
    Point3 pathingCurrentRotationSpeed;
    Point3 pathingDesiredPosition;
    Point3 pathingDesiredOrientation;
    Point3 pathingDesiredMovementSpeed;
    Point3 pathingDesiredRotationSpeed;
    ProcessComponent<0x10> pathingIdleSelectionEnums;
    MovementOutput movementOutput;
    float motionFeedbackTimer;
    float lastBumpDirection;
    uint32_t lastExtDoorActivated;
    float activationHeight;
    ReanimateData myReanimateData;
    uint32_t CRCA[3];
    uint8_t currentMovementTypeAlignment[4];
    ProcessComponent<0x80> currentMovementType;
    uint32_t fadeState;
    float fadeAlpha;
    void* teleportFadeRef;
    float elevatorFadeTimer;
    uint32_t headTrackingTargets[6];
    bool headTrackingTargetFlags[6];
    float headTrackTargetTimer;
    Point3 headTrackTargetOffset;
    float headTrackHoldOffsetHoldTimer;
    float headTrackTargetOffsetTimer;
    uint32_t eyeTrackHandle;
    uint32_t lastTarget;
    uint32_t pathLookAtTarget;
    ProcessComponent<0x30> cachedPathingLocation;
    void* cachedPathingLocationNavmesh;
    ProcessComponent<0x8> cachedPathingLocationLock;
    float prevTailPitchChange;
    float cachedActorHeight;
    float bumpTimer;
    float bumpReactionTimer;
    uint32_t bumped;
    float takeBackTimer;
    AvoidArea* avoidAreas;
    float avoidWaitTimer;
    uint32_t playerActionReactionType;
    FixedString strVoiceSubtitle;
    ProcessArray<KnowledgeEntry> knowledgeArray;
    ProcessComponent<0x8> knowledgeLock;
    ProcessArray<void*> queueofGreetingsArray;
    AttackData* attackData;
    Point3 locationOffsetByWaterPoint;
    void* outputModel;
    uint32_t activateTopicID;
    float distanceSqFromPlayer;
    Point3 deathForceDirection;
    float deathForce;
    float staggerDirection;
    float staggerMagnitude;
    float lastAngleToCamera;
    float talkTimer;
    float detectListTimer;
    float idleChatterTimer;
    float clearTalkToListTimer;
    float maxAlpha;
    float packageEvalTimer;
    float useItemTimer;
    float procedureEvalTimer;
    float checkToTalkTimer;
    uint32_t randomEventID;
    void* node;
    float delayTimer;
    float distanceMoved;
    float turnTime;
    float evaluateAcquireTimer;
    int16_t lastDetection;
    Point3 leftWeaponLastPos;
    Point3 rightWeaponLastPos;
    uint32_t greetActor;
    float soundDelay;
    ProcessComponent<0x8> soundHandle[2];
    float greetingTimer;
    float exclusiveTimer;
    float idleTimer;
    float detectGreetTimer;
    float breathTimer;
    float voiceTimer;
    float dyingTimer;
    float awarePlayerTimer;
    float helloTimer;
    void* lastGreeting;
    void* nextGreeting;
    void* idleToPlay;
    void* talkIdle;
    FixedString loadingDynamicIdleFilename;
    uint32_t idleTarget;
    void* commandPackage;
    void* greetTopic;
    uint32_t dialogTarget;
    void* faceGenGeomHandle;
    float scriptPackageEndTime;
    void* lastCrippleValue;
    float healthBarAlphaValue;
    void* healthBarNode;
    float actorHealthPercentage;
    float healthBarEmittanceValue;
    int32_t numberGuardsPursuing;
    float reEquipArmorTimer;
    void* leveledSpellList;
    float detectionModifier;
    float detectionModifierTimer;
    float lightLevel;
    float sceneHeadTrackTimer;
    float pCapVoiceFailsafeTimer;
    float lightLevelTimeStamp;
    void* lipSynchAnim;
    float lipTime;
    float activateDoorFailedTimer;
    uint32_t detectionCounter;
    DetectionEvent* actorsGeneratedDetectionEvent;
    void* detectionListener;
    Timer updateDetectionTimer;
    void* pathingRequest;
    ProcessComponent<0x18> queuedActions;
    ProcessComponent<0x18> queuedAdjustments;
    ProcessComponent<0x18> lastQueuedAdjustments;
    Point3 animationDelta;
    Point3 animationAngleMod;
    float animationUpdateDeltaTime;
    float absorbVisualTimer;
    float hitReactionTimer;
    float holdFaceTimer;
    float tryTalkIdleTimer;
    uint16_t tryTalk;
    void* crimeToReactTo;
    uint8_t lastTurnDir;
    uint8_t lastTurn;
    uint8_t tracerCounter;
    uint32_t commandType;
    void* retrieveTarget;
    uint32_t queuedDialogueTarget;
    bool processGreetSayTo;
    bool checkDeadTalk;
    bool skippedUpdate;
    bool automaticFireAtLeastOne;
    bool greetingFlag;
    bool pickNewIdle;
    bool skipVoiceEndIdleStop;
    bool weaponAlertDrawn;
    bool dialoguewithPlayer;
    bool inCommandState;
    bool inWorkShopCommandState;
    bool continuingPackageforPC;
    bool activateAnim;
    bool stop;
    bool unequippedArmorToSwim;
    bool allowForceReadyWeapon;
    bool activateReady;
    bool dualCasting;
    bool plantedExplosive;
    bool approachingAutoTeleportDoor;
    bool allowDeathForce;
    bool arrested;
    bool forceGreeting;
    bool queuedActivation;
    bool isDoingSayTo;
    bool hiding;
    bool stopShoutAudioManually;
    bool farGeometry;
    bool procedureDoesEquip;
    bool forceRotate;
    bool speakingDeathLine;
    bool fistsDrawn;
    bool freezeGraphLocomotionChannels;
    bool freezeGraphLocomotionEvents;
    bool lastGraphAllowRotation;
    bool lastGraphDriven;
    bool activateDoor;
    bool startedDialogue;
    bool startingAggroRadius;
    bool playerActivated;
    bool itemEquipQueued;
    bool doingCommand;
    bool pCapLineFired;
    bool updateMovmentTypeCacheQueued;
    bool hasGreetingIdleChatterTicket;
    bool processingForceEquip;
    bool pCapLinePlaying;
    bool faceGenLoadPending;
    bool donotInterruptAnimation;
    bool dialogueInterruptQueued;
    bool pCapLineFailed;
    bool pathingRequestQuickTurn;
};

class AIProcess {
public:
    void LoadGame(Actor& arActor, BGSLoadFormBuffer* apLoadGameBuffer);
    PointerHandle GetIdleTarget() const {
        const uint32_t& ref = high ? high->idleTarget : BSUntypedPointerHandle_hNull;
        return PointerHandle(ref);
    }
    MiddleLowProcessData* middleLow;
    MiddleHighProcessData* middleHigh;
    HighProcessData* high;
    ProcessComponent<0x30> currentPackage;
    float hourLastProcessed;
    float timeAdjustmentsMade;
    uint32_t dateLastProcessed;
    void* cachedValues;
    int32_t numberItemsActivate;
    ReferenceList objectList;
    ReferenceList genericLocationsList;
    void* acquireObject;
    void* savedAcquireObject;
    float essentialDownTimer;
    float deathTime;
    float trackedDamage;
    void* itemBeingUsed;
    Timer combatDelayTimer;
    uint32_t followTarget;
    uint32_t target;
    uint32_t genericLocation;
    uint32_t genericSecondLocation;
    void* targetFormList;
    uint32_t currentSpeakingTopicID;
    uint32_t patrolLocation;
    uint32_t idleTarget;
    int16_t formListNumb;
    char lowProcessFlags;
    char processLevel;
    bool skippedTimeStampForPathing;
    bool ignoringCombat;
    bool endAlarmOnActor;
    bool escortingPlayer;
    bool updateEditorDeadModel;
    bool editorDeadActive;
    bool initializingPosition;
};

static_assert(sizeof(AIProcess) == 0xe8, "Process record layout");
static_assert(offsetof(MiddleHighProcessData, scriptDeferredKill) == 0x4b5, "Middle-high process layout");
static_assert(offsetof(HighProcessData, pathingRequestQuickTurn) == 0x59f, "High process layout");
static_assert(sizeof(EquippedItem) == 0x28, "Equipped item layout");

extern void BGSLoadGameBuffer_LoadFormID(SaveReader*, void*);
struct PackageState;
struct MemoryManager;
extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, size_t, bool);
extern PackageState* CachedValues_ctor(void*);
extern void CachedValues_LoadGame(PackageState*, SaveReader*);
extern void ActorPackage_LoadGame(void*, SaveReader*);
extern void BGSLoadGameBuffer_LoadDataEndian(SaveReader*, void*, uint32_t, uint32_t);
extern float DAT_14372baa8;

class TESForm { public: virtual ~TESForm(); unsigned char formData[0x18]; };
class TESBoundObject : public TESForm {};
class BGSListForm : public TESForm {};
class TESObjectREFR : public TESForm, public RefObject {};
class Actor : public TESObjectREFR {};
class MagicItem : public TESForm {};
class TESIdleForm : public TESForm {};
class TESShout : public TESForm {};
class TESPackage : public TESForm {};
class ActorValueInfo : public TESForm {};
class BGSSoundOutput : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t);
extern uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(SaveReader*);
extern void AITimer_LoadGame(void*, SaveReader*);

template<class T> inline T* ReadForm(SaveReader* reader) {
    uint32_t id = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &id);
    return dynamic_cast<T*>(TESForm_GetFormByNumericID(id));
}



extern uint32_t BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle_2(uint32_t*, Actor*);
void BSPointerHandleManagerInterface_CreateHandle(uint32_t*, TESObjectREFR*);
inline uint32_t GetHandle(TESObjectREFR* object) {
    uint32_t result;
    if (object && !(object->count & 0x3ff))
        result = BSUntypedPointerHandle_hNull;
    else
        BSPointerHandleManagerInterface_CreateHandle(&result, object);
    return result;
}
inline uint32_t GetHandle(Actor* actor) {
    uint32_t result;
    if (actor && !(actor->count & 0x3ff))
        result = BSUntypedPointerHandle_hNull;
    else
        BSPointerHandleManagerInterface_CreateHandle_2(&result, actor);
    return result;
}
template<class T> inline void ReadFormInto(SaveReader* reader, void*& destination) {
    destination = ReadForm<T>(reader);
}
template<class T> inline void ReadFormInto(SaveReader* reader, void*& destination, uint32_t& id) {
    id = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &id);
    destination = dynamic_cast<T*>(TESForm_GetFormByNumericID(id));
}
template<class T> inline void ReadHandleInto(SaveReader* reader, uint32_t& destination) {
    destination = GetHandle(ReadForm<T>(reader));
}
template<class T> inline void ReadHandleInto(SaveReader* reader, uint32_t& destination, uint32_t& id) {
    id = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &id);
    destination = GetHandle(dynamic_cast<T*>(TESForm_GetFormByNumericID(id)));
}
inline void* Allocate(size_t size) {
    if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}
void BGSLoadGameBuffer_LoadFormID_2(SaveReader*, uint32_t*);
void BGSLoadGameBuffer_LoadFormID_3(SaveReader*, uint32_t*);
void BSTArray_SetSize(ProcessArray<uint32_t>*, uint32_t);
void AIProcess_Set3DUpdateFlag(AIProcess*, uint32_t);
void ActiveEffectList_Load(void*, SaveReader*);
void MiddleHighUtil_LoadQueuedItems(void*, uint32_t, SaveReader*);
void BSTArray_SetSize_2(ProcessArray<EquippedItem>*, uint32_t);
void EquippedItem_LoadGame(EquippedItem*, SaveReader*);
void BSTArray_Remove_3(ProcessArray<EquippedItem>*, uint32_t, uint32_t);
void AITimeStamp_LoadGame(void*, SaveReader*);
void* BGSLoadFormData_GetActor(void*);
struct LipAnimation { virtual ~LipAnimation(); long refCount; volatile uint32_t flags; };
void BSResource_EntryQueue_Push(void*, void*);
template <uint32_t N>
struct EntryBucketQueue {
    ProcessArray<void*> buckets[N];
    uint32_t currentBucket;
    void Push(void* entry, bool defer = true) {
        uint32_t index = currentBucket;
        if (defer)
            index += N - 1;
        BSResource_EntryQueue_Push(&buckets[index & (N - 1)], entry);
    }
};
struct AnimationManager {
    char prefix[0x2700];
    EntryBucketQueue<2> releaseQueue;
};
extern AnimationManager* DAT_1458d0790;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void*);
struct BSSoundHandle {
    union { uint32_t soundID; struct { uint16_t lo; uint16_t hi; }; };
    bool assumeSuccess;
    uint8_t state;
    BSSoundHandle() : lo(0xffff), hi(0xffff), assumeSuccess(false), state(0) {}
};
void NonMorphFaceManagement_SpeakSound(HighProcessData*, void**, BSSoundHandle);
inline void ReleaseAnimation(void* object) {
    if (object) {
        auto manager = DAT_1458d0790;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(object))
            manager->releaseQueue.Push(object);
    }
}
class DialogueItem {
public:
    DialogueItem() throw();
    char pad[0x40];
    static void* operator new(size_t size) { return Allocate(size); }
};
void DialogueItem_LoadGame(void*, SaveReader*);
struct PathingStreamLoadGame { void* dispatch; SaveReader* reader; };
void PathingStreamLoadGame_ctor(PathingStreamLoadGame*, SaveReader*);
void BSPathingAvoidNode_Read(AvoidArea*, PathingStreamLoadGame*);
void PathingStreamLoadGame_dtor(PathingStreamLoadGame*);
extern float NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8;
extern void* pSaveLoadGame;
void BGSSaveLoadGame_QueueSubBuffer(void*, unsigned, SaveReader*, bool);
bool BSTArrayHeapAllocator_Allocate(void*, uint32_t, unsigned);
bool BSTArrayHeapAllocator_Reallocate(void*, uint32_t, uint32_t, unsigned, unsigned, unsigned);
inline void ResizeGreetings(ProcessArray<void*>& queue, uint32_t greetings) {
    if (greetings == 0) {
        if (queue.data) queue.size = 0;
    } else if (greetings != queue.size) {
        if (greetings > queue.capacity) {
            bool ok = !queue.capacity
                ? BSTArrayHeapAllocator_Allocate(&queue, greetings, 8)
                : BSTArrayHeapAllocator_Reallocate(&queue, greetings, queue.size, 0, 0, 8);
            if (!ok) return;
        }
    }
    queue.size = greetings;
}
void LoadGame_QueuedDialogType_f(void*, SaveReader*);
void BSTArray_SetSize_3(ProcessArray<KnowledgeEntry>*, uint32_t);
RefObject* ActorKnowledge_ctor(void*);
void ActorKnowledge_LoadGame(void*, SaveReader*);
void BSTArrayInternal_SwapElements(void*, void*, void*, unsigned);
void ArrayQuickSortRecursive_f(ProcessArray<KnowledgeEntry>*, void*, unsigned, unsigned);
void BSFixedString_ctor(FixedString*);
void BSFixedString_ctor_2(FixedString*, const char*);
void BSFixedString_dtor(FixedString*);
void BGSLoadGameBuffer_LoadStringA(SaveReader*, FixedString*);
extern FixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern void QEmptyString_2_destroy_empty_3();
void atexit_f(void(*)());
void** Actor_GetAttackDataMap(void*);
void BGSAttackDataMap_FindAttackData(void*, FixedString*, AttackData**);
void MiddleHighUtil_ClearAnimationInfo(MiddleHighProcessData*);
void BGSAnimationSystemUtils_LoadActiveDynamicIdlesForActor(void*, SaveReader*);
void BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor(void*, SaveReader*);
struct MemoryContext {
    int32_t previous;
    void Enter(int32_t next) { previous = etMemContextS; etMemContextS = next; }
    void Leave() { etMemContextS = previous; }
};

template<class T> struct NiPointer {
    T* ptr;
    NiPointer() : ptr(nullptr) {}
    void Assign(T* p) {
        if (ptr != p) {
            if (p) _InterlockedIncrement(&p->count);
            T* old = ptr;
            ptr = p;
            if (old) old->DecRefCount();
        }
    }
    void Release() { if (ptr) ptr->DecRefCount(); }
};
struct HandleEntry { uint32_t flags; RefObject* object; };
extern HandleEntry BSPointerHandleManager_HandleEntries[];
inline bool GetSmartPointer(const PointerHandle& arHandle, NiPointer<TESObjectREFR>& arTarget) {
    const uint32_t handle = arHandle.handle;
    if (handle) {
        uint32_t index = handle & 0x1fffff;
        uint32_t age = handle & 0x3e00000;
        HandleEntry& slot = BSPointerHandleManager_HandleEntries[index];
        if (slot.object) {
            arTarget.Assign(static_cast<TESObjectREFR*>(slot.object));
        }
        if (!(slot.flags & 0x4000000) || (slot.flags & 0x3e00000) != age ||
            (uint32_t(arTarget.ptr->count) >> 11) != index) {
            arTarget.Assign(nullptr);
        }
    } else {
        arTarget.Assign(nullptr);
    }
    return arTarget.ptr != nullptr;
}
void AIProcess_SetupSpecialIdle(AIProcess*, void*, uint32_t, void*, bool, void*);
void BGSLoadGameBuffer_LoadData(SaveReader*, void*, uint32_t);


// src: PC_PDB_2019 0x140e3f8b0
void AIProcess::LoadGame(Actor& arActor, BGSLoadFormBuffer* apLoadGameBuffer)
{
    AIProcess* process = this;
    void* owner = &arActor;
    {
        MemoryContext previousContext;
        previousContext.Enter(111);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->hourLastProcessed, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->dateLastProcessed, 4, 4);
        bool hasPackage = false;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &hasPackage, 1, 1);
        if (hasPackage) {
            void*& package = process->cachedValues;
            if (!package) {
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                void* storage = MemoryManager_Allocate(&DAT_1438cc980, 0x60, 0, false);
                package = storage ? CachedValues_ctor(storage) : 0;
            }
            CachedValues_LoadGame(static_cast<PackageState*>(package), apLoadGameBuffer);
        }
        ActorPackage_LoadGame(&process->currentPackage, apLoadGameBuffer);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->lowProcessFlags, 1, 1);
        float& timer = process->essentialDownTimer;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &timer, 4, 4);
        if (!(DAT_14372baa8 >= timer))
            timer = 0.0f;

        process->itemBeingUsed = ReadForm<TESBoundObject>(apLoadGameBuffer);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->numberItemsActivate, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->deathTime, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->trackedDamage, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->skippedTimeStampForPathing, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->formListNumb, 2, 2);
        AITimer_LoadGame(&process->combatDelayTimer, apLoadGameBuffer);
        process->targetFormList = ReadForm<BGSListForm>(apLoadGameBuffer);

        ReferenceList& head = process->genericLocationsList;
        uint32_t locCount = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
        for (uint32_t i = 0; i < locCount; ++i) {
            TESObjectREFR* reference = ReadForm<TESObjectREFR>(apLoadGameBuffer);
            if (!reference)
                continue;
            if (head.value) {
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ReferenceList), 0, false);
                ReferenceList* prior = storage ? new (storage) ReferenceList(head.value) : 0;
                prior->next = head.next;
                head.next = prior;
                head.value = reference;
            } else {
                head.value = reference;
            }
        }
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->ignoringCombat, 1, 1);
        BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &process->currentSpeakingTopicID);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->initializingPosition, 1, 1);
        previousContext.Leave();
    }

    if (!process->middleLow)
        return;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleLow->hourPackageEvaluated, 4, 4);
    if (!process->middleHigh)
        return;
    MemoryContext middleContext;
    middleContext.Enter(110);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->alphaMult, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->scriptRefractPower, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->useItem, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->beenAttacked, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->lastSeenPosition, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->equippedWeight, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->currentFurnitureMarkerID, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->doneOnce, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->pickPocketed, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->doneClothesChange, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->pursueTimer, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->summonedCreature, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->animActionSuccess, 2, 2);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->reservationSlot, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->aimingTarget, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->packageIdleNumber, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->packageIdleTimer, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->playedBeginIdles, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->playedEndIdles, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->pickPackIdle, 1, 1);
    ReadFormInto<TESIdleForm>(apLoadGameBuffer, process->middleHigh->lastIdlePlayed);
    ReadFormInto<TESIdleForm>(apLoadGameBuffer, process->middleHigh->currentIdle);
    BGSLoadGameBuffer_LoadFormID_2(apLoadGameBuffer, &process->middleHigh->commandingActor);
    BGSLoadGameBuffer_LoadFormID_3(apLoadGameBuffer, &process->middleHigh->currentFurniture);
    ReadFormInto<TESIdleForm>(apLoadGameBuffer, process->middleHigh->furnitureIdle);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->actorMountPosition, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->furniturePathPoint, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->furnitureAngle, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->furnitureEntryFootstepDeltaTarget, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->furnitureEntryLeftFootFirst, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->queuedInstantInteractionAnimation, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->quickPlacement, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->animGraphEventTimeout, 4, 4);
    const uint32_t deadCount = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    BSTArray_SetSize(&process->middleHigh->deadDetectList, deadCount);
    for (uint32_t i = 0; i < deadCount; ++i)
        ReadHandleInto<Actor>(apLoadGameBuffer, process->middleHigh->deadDetectList[i]);
    ActorPackage_LoadGame(&process->middleHigh->runOncePackage, apLoadGameBuffer);
    AIProcess_Set3DUpdateFlag(process, 1);
    ActiveEffectList_Load(&process->middleHigh->activeEffects, apLoadGameBuffer);
    ReadFormInto<MagicItem>(apLoadGameBuffer, process->middleHigh->currentPackageSpell);
    uint32_t equipCount = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    MiddleHighUtil_LoadQueuedItems(&process->middleHigh->listItemstoEquipUnequip, equipCount, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->bleedoutRate, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->bleedoutTimer, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->bleedoutMaxHealth, 4, 4);
    ReadHandleInto<Actor>(apLoadGameBuffer, process->middleHigh->bleedoutAttacker);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->wardState, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->maxWardPower, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->soulTrapped, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->deferredKill, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->doNoDamage, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->preventCombat, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->dyingFromBleedout, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->eating, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->fleeing, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->hostileGuard, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->furnitureAnimationPlayed, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->occupiedFurnitureMarkerID, 4, 4);
    ReadHandleInto<TESObjectREFR>(apLoadGameBuffer, process->middleHigh->occupiedFurniture);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->weaponCullCounter, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->animWeaponCull, 1, 1);
    if (apLoadGameBuffer->GetVersion() >= 0x21) {
        uint8_t archetype;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &archetype, 1, 1);
        process->middleHigh->archetypeChangeType = archetype;
    }
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->avoidPlayer, 1, 1);
    auto& equipped = process->middleHigh->equippedItems;
    if (EquippedItem* items = equipped.Items()) {
        uint32_t count = equipped.size;
        for (uint32_t i = 0; i < count; ++i) {
            RefObject* data = static_cast<RefObject*>(items[i].data);
            if (data && !_InterlockedDecrement(&data->count)) data->DeleteThis();
            RefObject* instance = static_cast<RefObject*>(items[i].instance);
            if (instance && !_InterlockedDecrement(&instance->count)) delete instance;
        }
        equipped.Deallocate();
        equipped.size = 0;
    }
    uint32_t equippedCount = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    BSTArray_SetSize_2(&process->middleHigh->equippedItems, equippedCount);
    for (uint32_t i = 0; i < equippedCount; ++i) {
        EquippedItem& item = process->middleHigh->equippedItems.Items()[i];
        EquippedItem_LoadGame(&item, apLoadGameBuffer);
        if (!item.object) {
            BSTArray_Remove_3(&process->middleHigh->equippedItems, i, 1);
            --equippedCount;
            --i;
        }
    }
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->rotation, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->rotationSpeed, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->desiredSpeed, 4, 4);
    if (apLoadGameBuffer->GetVersion() >= 0x11)
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->animationSpeed, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->usingPathingFaceTargetWhileTrackingOutOfRange, 1, 1);
    if (apLoadGameBuffer->GetVersion() >= 0xe)
        AITimeStamp_LoadGame(&process->middleHigh->rangeWaypointIdleTimer, apLoadGameBuffer);
    if (process->high) {
        MemoryContext highContext;
        highContext.Enter(109);
        void* savedActor = BGSLoadFormData_GetActor(&apLoadGameBuffer->formContext);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->greetingFlag, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->continuingPackageforPC, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->activateAnim, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->lastDetection, 2, 2);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->packageEvalTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->soundDelay, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->greetingTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->idleTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->detectGreetTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->awarePlayerTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->detectListTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->useItemTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->idleChatterTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->weaponAlertDrawn, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->rightWeaponLastPos, 12, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->leftWeaponLastPos, 12, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->fadeState, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->fadeAlpha, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->breathTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->talkTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->scriptPackageEndTime, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->stop, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->numberGuardsPursuing, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->unequippedArmorToSwim, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->reEquipArmorTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->forceRotate, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->detectionModifier, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->detectionModifierTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->checkDeadTalk, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->lipTime, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->delayTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->distanceMoved, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->turnTime, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->lastTurn, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->lastTurnDir, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->evaluateAcquireTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->voiceTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->lastTurnDir, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->lastTurnDir, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->detectionCounter, 4, 4);
        process->high->detectionCounter %= 12;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->takeBackTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->processGreetSayTo, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->maxAlpha, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->checkToTalkTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->headTrackTargetTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->prevTailPitchChange, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->plantedExplosive, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->approachingAutoTeleportDoor, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->arrested, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->avoidWaitTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->hiding, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->isDoingSayTo, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->clearTalkToListTimer, 4, 4);
        uint8_t unused;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &unused, 1, 1);
        bool hadLipSync = false;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &hadLipSync, 1, 1);
        bool lipQueuedAway = false;
        if (process->high && process->high->lipSynchAnim) {
            uint32_t state = static_cast<LipAnimation*>(process->high->lipSynchAnim)->flags & 0x70000000;
            if (state == 0x10000000 || state == 0x20000000)
                lipQueuedAway = true;
        }
        if (lipQueuedAway || hadLipSync) {
            if (HighProcessData* h = process->high) {
                if (h->lipSynchAnim && h->nonMorphChannelsInstance) {
                    void* old = nullptr;
                    NonMorphFaceManagement_SpeakSound(h, &old, BSSoundHandle());
                    ReleaseAnimation(old);
                }
                h = process->high;
                void* current = h->lipSynchAnim;
                if (current) {
                    h->lipSynchAnim = nullptr;
                    ReleaseAnimation(current);
                }
            }
        }
        uint32_t greetActorID, teleportFadeID, lastTargetID, dialogTargetID;
        uint32_t idleToPlayID, idleTargetID, pathLookAtID, headTrackID;
        ReadHandleInto<TESObjectREFR>(apLoadGameBuffer, process->high->greetActor, greetActorID);
        ReadFormInto<TESObjectREFR>(apLoadGameBuffer, process->high->teleportFadeRef, teleportFadeID);
        ReadHandleInto<TESObjectREFR>(apLoadGameBuffer, process->high->lastTarget, lastTargetID);
        ReadHandleInto<Actor>(apLoadGameBuffer, process->high->dialogTarget, dialogTargetID);
        ReadFormInto<TESIdleForm>(apLoadGameBuffer, process->high->idleToPlay, idleToPlayID);
        ReadHandleInto<TESObjectREFR>(apLoadGameBuffer, process->high->idleTarget, idleTargetID);
        ReadHandleInto<TESObjectREFR>(apLoadGameBuffer, process->high->pathLookAtTarget, pathLookAtID);
        for (uint32_t i = 0; i < 6; ++i) {
            ReadHandleInto<TESObjectREFR>(apLoadGameBuffer, process->high->headTrackingTargets[i], headTrackID);
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->headTrackingTargetFlags[i], 1, 1);
        }

        bool hasGreeting = false;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &hasGreeting, 1, 1);
        if (hasGreeting) {
            process->high->greetTopic = new DialogueItem();
            DialogueItem_LoadGame(process->high->greetTopic, apLoadGameBuffer);
        }
        uint32_t areas = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
        process->high->avoidAreas = nullptr;
        while (areas > 0) {
            void* storage = Allocate(sizeof(AvoidArea));
            AvoidArea* area = storage ? new (storage) AvoidArea() : nullptr;
            PathingStreamLoadGame bounds;
            PathingStreamLoadGame_ctor(&bounds, apLoadGameBuffer);
            BSPathingAvoidNode_Read(area, &bounds);
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &area->expiration, 4, 4);
            area->reference = ReadForm<TESObjectREFR>(apLoadGameBuffer);
            PathingStreamLoadGame_dtor(&bounds);
            area->next = process->high->avoidAreas;
            process->high->avoidAreas = area;
            --areas;
        }
        bool hasDetection = false;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &hasDetection, 1, 1);
        if (hasDetection) {
            if (!process->high->actorsGeneratedDetectionEvent) {
                void* storage = Allocate(sizeof(DetectionEvent));
                DetectionEvent* event = storage ? new (storage) DetectionEvent() : nullptr;
                process->high->actorsGeneratedDetectionEvent = event;
            }
            auto event = process->high->actorsGeneratedDetectionEvent;
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &event->level, 4, 4);
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &event->position, 12, 4);
            AITimeStamp_LoadGame(&event->time, apLoadGameBuffer);
            event->actor = GetHandle(ReadForm<TESObjectREFR>(apLoadGameBuffer));
        }
        BGSSaveLoadGame_QueueSubBuffer(pSaveLoadGame, 1, apLoadGameBuffer, false);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->dualCasting, 1, 1);
        const uint32_t greetings = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
        auto& queue = process->high->queueofGreetingsArray;
        ResizeGreetings(queue, greetings);
        for (uint32_t i = 0; i < greetings; ++i) {
            auto& slot = process->high->queueofGreetingsArray.Items()[i];
            void* greeting = Allocate(0x20);
            if (greeting)
                memset(greeting, 0, 0x20);
            slot = greeting;
            LoadGame_QueuedDialogType_f(greeting, apLoadGameBuffer);
        }
        uint32_t known = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
        BSTArray_SetSize_3(&process->high->knowledgeArray, known);
        for (uint32_t i = 0; i < known; ++i) {
            auto& entry = process->high->knowledgeArray.Items()[i];
            BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &entry.formID);
            void* storage = Allocate(0x58);
            RefObject* knowledge = storage ? ActorKnowledge_ctor(storage) : nullptr;
            auto old = static_cast<RefObject*>(entry.knowledge);
            if (old != knowledge) {
                if (knowledge) _InterlockedIncrement(&knowledge->count);
                entry.knowledge = knowledge;
                if (old && !_InterlockedDecrement(&old->count)) old->DeleteThis();
            }
            ActorKnowledge_LoadGame(entry.knowledge, apLoadGameBuffer);
        }
        auto& knowledge = process->high->knowledgeArray;
        if (knowledge.size > 1) {
            const uint32_t last = knowledge.size - 1;
            if (last > 0) {
                uint32_t left = 0, right = last;
                auto first = knowledge.Items();
                for (;;) {
                    auto items = knowledge.Items();
                    const auto pivot = first->formID;
                    do {
                        if (items[right].formID <= pivot)
                            break;
                        --right;
                    } while (left < right);
                    while (left < right && knowledge.Items()[left].formID <= pivot) ++left;
                    if (left >= right) break;
                    KnowledgeEntry tmp;
                    BSTArrayInternal_SwapElements(&knowledge.Items()[left], &knowledge.Items()[right], &tmp, sizeof(tmp));
                }
                KnowledgeEntry tmp;
                BSTArrayInternal_SwapElements(knowledge.Items(), &knowledge.Items()[right], &tmp, sizeof(tmp));
                char comparator;
                if (right > 0) ArrayQuickSortRecursive_f(&knowledge, &comparator, 0, right - 1);
                if (right < knowledge.size - 1) ArrayQuickSortRecursive_f(&knowledge, &comparator, right + 1, last);
            }
        }
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->voiceState, 4, 4);
        ReadFormInto<TESShout>(apLoadGameBuffer, process->high->currentShout);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->currentShoutVariation, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->voiceTimeElapsed, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->voiceRecoveryTime, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->healthRegenDelay, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->conditionRegenDelay, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->staminaRegenDelay, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->apRegenDelay, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->radsRegenDelay, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->stopShoutAudioManually, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->exclusiveTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->bumped, 4, 4);
        AITimeStamp_LoadGame(&process->high->bumpTimer, apLoadGameBuffer);
        AITimeStamp_LoadGame(&process->high->bumpReactionTimer, apLoadGameBuffer);
        ReadFormInto<TESPackage>(apLoadGameBuffer, process->high->commandPackage);
        ReadHandleInto<TESObjectREFR>(apLoadGameBuffer, process->high->lastExtDoorActivated);
        FixedString attackEvent;
        BSFixedString_ctor(&attackEvent);
        BGSLoadGameBuffer_LoadStringA(apLoadGameBuffer, &attackEvent);
        if (!(DAT_1458d4178 & 1)) {
            DAT_1458d4178 |= 1;
            BSFixedString_ctor_2(&DAT_1458d4170, "");
            atexit_f(&QEmptyString_2_destroy_empty_3);
        }
        if (attackEvent.data != DAT_1458d4170.data)
            BGSAttackDataMap_FindAttackData(*Actor_GetAttackDataMap(savedActor), &attackEvent, &process->high->attackData);
        bool restoreIdle = true;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &restoreIdle, 1, 1);
        uint32_t diagK = process->high->idleTarget;
        if (restoreIdle) {
            MiddleHighUtil_ClearAnimationInfo(process->middleHigh);
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->pickNewIdle, 1, 1);
            BGSAnimationSystemUtils_LoadActiveDynamicIdlesForActor(owner, apLoadGameBuffer);
            BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor(owner, apLoadGameBuffer);
            if (process->high->idleToPlay) {
                const uint32_t& handleRef = process->high ? process->high->idleTarget : BSUntypedPointerHandle_hNull;
                const uint32_t handle = handleRef;
                NiPointer<TESObjectREFR> target;
                if (handle) {
                    uint32_t index = handle & 0x1fffff;
                    uint32_t age = handle & 0x3e00000;
                    HandleEntry& slot = BSPointerHandleManager_HandleEntries[index];
                    if (slot.object) {
                        target.Assign(static_cast<TESObjectREFR*>(slot.object));
                    }
                    if (!(slot.flags & 0x4000000) || (slot.flags & 0x3e00000) != age ||
                        (uint32_t(target.ptr->count) >> 11) != index) {
                        target.Assign(nullptr);
                    }
                }
                AIProcess_SetupSpecialIdle(process, owner, 0x35, process->high->idleToPlay, true, target.ptr);
                target.Release();
            }
        }
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->speakingDeathLine, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->fistsDrawn, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->freezeGraphLocomotionChannels, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->freezeGraphLocomotionEvents, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->lastGraphAllowRotation, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->lastGraphDriven, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->dyingTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->activateDoor, 1, 1);
        process->high->procedureEvalTimer = 0;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->inCommandState, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->randomEventID, 4, 4);
        auto& reanimate = process->high->myReanimateData;
        uint32_t reanimID;
        if (diagK != 0) reanimID = 0; else reanimID = 0;
        BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &reanimID);
        reanimate.actor = GetHandle(dynamic_cast<Actor*>(TESForm_GetFormByNumericID(reanimID)));
        reanimate.spell = ReadForm<MagicItem>(apLoadGameBuffer);
        AITimer_LoadGame(&process->high->updateDetectionTimer, apLoadGameBuffer);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->startedDialogue, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->stopIdleFailed, 1, 1);
        BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &process->high->activateTopicID);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->forceGreeting, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->queuedActivation, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->lightLevel, 4, 4);
        AITimeStamp_LoadGame(&process->high->lightLevelTimeStamp, apLoadGameBuffer);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->startingAggroRadius, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->procedureDoesEquip, 1, 1);
        AITimer_LoadGame(&process->high->gunState.updateTimer, apLoadGameBuffer);
        AITimeStamp_LoadGame(&process->high->gunState.changedTime, apLoadGameBuffer);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->tracerCounter, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->movementOutput.movementSpeed, 4, 4);
        BGSLoadGameBuffer_LoadData(apLoadGameBuffer, &process->high->movementOutput.movementRotation, 16);
        BGSLoadGameBuffer_LoadData(apLoadGameBuffer, &process->high->movementOutput.rotationSpeed, 16);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->movementOutput.velocity, 12, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->movementOutput.angularVelocity, 12, 4);
        ReadFormInto<ActorValueInfo>(apLoadGameBuffer, process->high->lastCrippleValue);
        ReadFormInto<BGSSoundOutput>(apLoadGameBuffer, process->high->outputModel);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->doingCommand, 1, 1);
        void*& retrieveTarget = process->high->retrieveTarget;
        uint32_t retrieveID = 0;
        BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &retrieveID);
        retrieveTarget = TESForm_GetFormByNumericID(retrieveID);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->commandType, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->pCapLineFired, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->pCapVoiceFailsafeTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->inWorkShopCommandState, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->tryTalkIdleTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->tryTalk, 2, 2);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->processingForceEquip, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->pCapLinePlaying, 1, 1);
        ReadHandleInto<Actor>(apLoadGameBuffer, process->high->queuedDialogueTarget);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->donotInterruptAnimation, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->dialogueInterruptQueued, 1, 1);
        if (apLoadGameBuffer->GetVersion() >= 3)
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->pCapLineFailed, 1, 1);
        if (apLoadGameBuffer->GetVersion() >= 0x30)
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->itemEquipQueued, 1, 1);
        BSFixedString_dtor(&attackEvent);
        highContext.Leave();
    }
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->scriptDeferredKill, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->lookAt, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->lookAtLocation, 12, 4);
    middleContext.Leave();
}
}   // namespace f4m_140e3f8b0

// @f4 0x140e438e0
// AIProcess::StartNewPackage   aiprocess_high.cpp:8078
namespace f4m_140e438f0 {
// src: PC_PDB_2019 0x140e438f0

class Actor;
class TESPackage;
class TESObjectREFR;
class TESTopicInfo;
class TESIdleForm;
class AIProcess;

struct SmartPtr_14000ac90 {
    TESObjectREFR* ptr;
};

struct MiddleHighProcessData {
    char reserved[0x49d];
    bool bIdleFlag;
};

struct RefCountBlock {
    long count;
    virtual void first();
    virtual void release();
};

class AIProcess {
public:
    void StartNewPackage(Actor* apActor, TESPackage* apPack);

private:
    void* pMiddleLow;              // +0x00
    MiddleHighProcessData* pMiddleHigh; // +0x08
    void* pHigh;                   // +0x10
};

extern "C" {
uint64_t TESObjectREFR_GetHandle(Actor* actor, void* outHandle);
bool BSPointerHandleManagerInterface_GetSmartPointer_2(uint64_t handle, SmartPtr_14000ac90& outPtr);
void TESObjectREFR_Events_SendPackage(unsigned int value, SmartPtr_14000ac90& ptr, int eventType);
TESTopicInfo* TESPackage_GetOnBeginTopicInfo(TESPackage* pack, Actor* actor);
bool AIProcess_SetupSpecialIdle(AIProcess* process, Actor& actor, int defaultObject, TESIdleForm* idle, bool arg4, void* arg5);
void AIProcess_SetBeginIdlesPlayed(AIProcess* process, bool value);
void AIProcess_CalculateIgnoreCombatState(AIProcess* process, Actor* actor, TESPackage* pack);
bool AIProcess_ProcessGreet(AIProcess* process, Actor* actor, void* topic, TESTopicInfo* info, bool a, bool b, bool c, bool d);
}

void AIProcess::StartNewPackage(Actor* apActor, TESPackage* apPack)
{
    if (!apPack)
        return;

    unsigned int handleSlot;
    uint64_t handle = TESObjectREFR_GetHandle(apActor, &handleSlot);

    SmartPtr_14000ac90 smartPtr;
    smartPtr.ptr = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_2(handle, smartPtr);

    TESObjectREFR_Events_SendPackage(*(unsigned int*)((char*)apPack + 0x14), smartPtr, 0);

    TESObjectREFR* refr = smartPtr.ptr;
    if (refr) {
        RefCountBlock* block = (RefCountBlock*)((char*)refr + 0x20);
        long oldValue = _InterlockedExchangeAdd(&block->count, -1) - 1;
        if ((oldValue & 0x3ff) == 0)
            block->release();
    }

    bool bHigh = false;
    if (pHigh) {
        bHigh = true;
        TESIdleForm* idle = *(TESIdleForm**)((char*)apPack + 0x78);
        if (idle) {
            AIProcess_SetupSpecialIdle(this, *apActor, 0x35, idle, bHigh, nullptr);
            AIProcess_SetBeginIdlesPlayed(this, bHigh);
        } else {
            pMiddleHigh->bIdleFlag = true;
        }
    }

    TESTopicInfo* info = TESPackage_GetOnBeginTopicInfo(apPack, apActor);
    if (info) {
        void* topic = *(void**)((char*)info + 0x20);
        AIProcess_ProcessGreet(this, apActor, topic, info, false, true, bHigh, false);
    }

    AIProcess_CalculateIgnoreCombatState(this, apActor, apPack);
}
}   // namespace f4m_140e438f0

// @f4 0x140e43a00
// AIProcess::ChangePackage   aiprocess_high.cpp:8111
namespace f4m_140e43a10 {
// addr: 0x140e43a10
// src: public symbol name, PC_PDB_2019 0x140e43a10

class Actor_140e43a10;
class TESTopic_140e43a10;
class TESTopicInfo_140e43a10;
class TESIdleForm_140e43a10;
class TESObjectREFR_140e43a10;

struct Handle_140e43a10
{
    Handle_140e43a10() : m_uiHandle(0) {}
    Handle_140e43a10(const Handle_140e43a10& arRhs) : m_uiHandle(arRhs.m_uiHandle) {}
    uint32_t m_uiHandle;
};

class RefObject_140e43a10
{
public:
    virtual void Unk_00();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
    long m_uiPad;
};

class Form_140e43a10
{
public:
    virtual void Unk_00();

    uint8_t pad_08[0x0c];
    uint32_t formID;
    uint64_t pad_18;
};

struct Handle_140e43a10;
class TESObjectREFR_140e43a10 : public Form_140e43a10, public RefObject_140e43a10
{
public:
    Handle_140e43a10 TESObjectREFR_GetHandle();
};

class Actor_140e43a10 : public TESObjectREFR_140e43a10
{
};

template <class T>
class Pointer_140e43a10;

extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_2(const Handle_140e43a10& arHandle,
                              Pointer_140e43a10<TESObjectREFR_140e43a10>& arOut);

template <class T>
class Pointer_140e43a10
{
public:
    Pointer_140e43a10() : m_pObject(0) {}
    template <class H>
    Pointer_140e43a10(const H& h) : m_pObject(0)
    {
        BSPointerHandleManagerInterface_GetSmartPointer_2(h, *this);
    }

    T* m_pObject;
};

struct PackageEventAction_140e43a10
{
    TESIdleForm_140e43a10*  pIdle;
    TESTopic_140e43a10*     pTopic;
    TESTopicInfo_140e43a10* pTopicInfo;
};

class Package_140e43a10 : public Form_140e43a10
{
public:
    uint8_t pad_20[0x88];
    PackageEventAction_140e43a10 OnChange;
};

class TESTopicInfo_140e43a10
{
public:
    uint8_t pad_00[0x20];
    TESTopic_140e43a10* pTopic;
};

extern "C" void TESObjectREFR_Events_SendPackage(unsigned int auiFormID,
                              const Pointer_140e43a10<TESObjectREFR_140e43a10>& arRef,
                              int aeType);
extern "C" TESTopicInfo_140e43a10* TESPackage_GetOnChangeTopicInfo(Package_140e43a10* apPack,
                                                 Actor_140e43a10* apActor);

class Process_140e43a10
{
public:
    void* pMiddleLow;
    void* pMiddleHigh;
    void* pHigh;

    void AIProcess_ChangePackage(Actor_140e43a10* apActor, Package_140e43a10* apPack);
};

extern "C" bool AIProcess_SetupSpecialIdle(Process_140e43a10* apThis, Actor_140e43a10& arActor, int aeObject,
                              TESIdleForm_140e43a10* apIdle, bool abUnk,
                              TESObjectREFR_140e43a10* apTarget);
extern "C" bool AIProcess_ProcessGreet(Process_140e43a10* apThis, Actor_140e43a10* apActor,
                              TESTopic_140e43a10* apTopic, TESTopicInfo_140e43a10* apInfo,
                              bool abUnk1, bool abUnk2, bool abUnk3, bool abUnk4);

void Process_140e43a10::AIProcess_ChangePackage(Actor_140e43a10* apActor, Package_140e43a10* apPack)
{
    if (!apPack)
        return;

    Pointer_140e43a10<TESObjectREFR_140e43a10> spActor(apActor->TESObjectREFR_GetHandle());
    TESObjectREFR_Events_SendPackage(apPack->formID, spActor, 2);
    if (spActor.m_pObject)
        spActor.m_pObject->DecRefCount();

    bool bHighProcess = false;
    if (pHigh)
    {
        TESIdleForm_140e43a10* pIdle = apPack->OnChange.pIdle;
        bHighProcess = true;
        if (pIdle)
            AIProcess_SetupSpecialIdle(this, *apActor, 0x35, pIdle, true, 0);
    }

    TESTopicInfo_140e43a10* pInfo = TESPackage_GetOnChangeTopicInfo(apPack, apActor);
    if (pInfo)
        AIProcess_ProcessGreet(this, apActor, pInfo->pTopic, pInfo, false, true, bHighProcess, false);
}
}   // namespace f4m_140e43a10

// @f4 0x140e43ea0
// AIProcess::GetSceneHeadTrackTimer   aiprocess_high.cpp:8048
namespace f4m_140e43eb0 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset494(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[293];
    }
    return 0.0f;
}
}   // namespace f4m_140e43eb0

// @f4 0x140e43ec0
// AIProcess::SetSceneHeadTrackTimer   aiprocess_high.cpp:8054
namespace f4m_140e43ed0 {
void AIProcess_SetSceneHeadTrackTimer(uint64_t arg1, float arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1 == 0)) {
        *reinterpret_cast<float*>(value1 + 0x494) = arg2;
    }
}
}   // namespace f4m_140e43ed0

// @f4 0x140e43ee0
// AIProcess::GetPCapVoiceFailsafeTimer   aiprocess_high.cpp:8061
namespace f4m_140e43ef0 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset498(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[294];
    }
    return 0.0f;
}
}   // namespace f4m_140e43ef0

// @f4 0x140e43f00
// AIProcess::SetPCapVoiceFailsafeTimer   aiprocess_high.cpp:8067
namespace f4m_140e43f10 {
// AIProcess_SetPCapVoiceFailsafeTimer: sets the float at +0x498 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e43f10 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    float    value;  // 498
};

struct Object_140e43f10 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e43f10* inner;  // 10

    void AIProcess_SetPCapVoiceFailsafeTimer(float a_value);
};

void Object_140e43f10::AIProcess_SetPCapVoiceFailsafeTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e43f10

// @f4 0x140e43f20
// AIProcess::GetNumberGuardsArresting   aiprocess_high.cpp:8209
namespace f4m_140e43f30 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int AIProcess_GetNumberGuardsArresting(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x478) : 0; }
}   // namespace f4m_140e43f30

// @f4 0x140e43f40
// AIProcess::ModNumberGuardsArresting   aiprocess_high.cpp:8215
namespace f4m_140e43f50 {
struct FUN_140e43f50_Data
{
    uint8_t unk000[0x478];
    int32_t total; // 0x478
};

// Reasoned: adds to the total of the optional data at 0x10.
struct FUN_140e43f50_Owner
{
    void AIProcess_ModNumberGuardsArresting(int32_t amount);

    uint8_t             unk00[0x10];
    FUN_140e43f50_Data* data; // 0x10
};

void FUN_140e43f50_Owner::AIProcess_ModNumberGuardsArresting(int32_t amount)
{
    if (data)
        data->total += amount;
}
}   // namespace f4m_140e43f50

// @f4 0x140e43f60
// AIProcess::SetNumberGuardsArresting   aiprocess_high.cpp:8221
namespace f4m_140e43f70 {
// The part's setting at +0x478.  src: reasoned name
struct Part {
    char unknown000[0x478];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_SetNumberGuardsArresting(uint32_t value);
};

// Sets the part's setting, if there is a part.
void Owner::AIProcess_SetNumberGuardsArresting(uint32_t value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e43f70

// @f4 0x140e447c0
// AIProcess::SetArrested   aiprocess_high.cpp:8270
namespace f4m_140e447d0 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetArrested(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x581] = v; }
}   // namespace f4m_140e447d0

// @f4 0x140e447e0
// AIProcess::GetArrested   aiprocess_high.cpp:8276
namespace f4m_140e447f0 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset581(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1409]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e447f0

// @f4 0x140e44880
// AIProcess::SetBumped   aiprocess_high.cpp:8313
namespace f4m_140e44890 {
// The part's setting at +0x2c8.  src: reasoned name
struct Part {
    char unknown000[0x2c8];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_SetBumped(uint32_t value);
};

// Sets the part's setting, if there is a part.
void Owner::AIProcess_SetBumped(uint32_t value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e44890

// @f4 0x140e448a0
// AIProcess::GetBumped   aiprocess_high.cpp:8319
namespace f4m_140e448b0 {
struct TargetStruct
{
    uint8_t unk00[0x10];
    void* unk10;
};

struct DataStruct
{
    uint8_t unk00[0x2c8];
    uint32_t unk2c8;
};

extern "C" uint32_t AIProcess_GetBumped(TargetStruct* self)
{
    void* data_ptr = self->unk10;

    if (data_ptr != nullptr)
    {
        DataStruct* data = (DataStruct*)data_ptr;
        return data->unk2c8;
    }
    else
    {
        return 0xffffffff;
    }
}
}   // namespace f4m_140e448b0

// @f4 0x140e448c0
// AIProcess::FillBumpTimer   aiprocess_high.cpp:8325
namespace f4m_140e448d0 {
extern float DAT_14371c410;
extern float AITimer_fTimer;

struct FUN_140e448d0_Target
{
    uint8_t unk00[0x2c4];
    float   value; // 0x2c4
};

// Reasoned: sets the target's value to the base value plus the global offset.
struct FUN_140e448d0_Object
{
    void AIProcess_FillBumpTimer();

    uint8_t           unk00[0x10];
    FUN_140e448d0_Target*    target; // 0x10
};

void FUN_140e448d0_Object::AIProcess_FillBumpTimer()
{
    if (target)
        target->value = AITimer_fTimer + DAT_14371c410;
}
}   // namespace f4m_140e448d0

// @f4 0x140e448f0
// AIProcess::ClearBumpTimer   aiprocess_high.cpp:8332
namespace f4m_140e44900 {
extern "C" {
    extern float DAT_142c4b1f4;
}

struct FUN_140e44900_Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void AIProcess_ClearBumpTimer(FUN_140e44900_Object* self) {
    uint64_t rdx_val = self->unk10;

    if (rdx_val != 0) {
        float val = DAT_142c4b1f4;
        uint32_t* target = reinterpret_cast<uint32_t*>(rdx_val);
        target[0x2c4 / 4] = *reinterpret_cast<uint32_t*>(&val);
    }
}
}   // namespace f4m_140e44900

// @f4 0x140e44ac0
// AIProcess::GetFadeState   aiprocess_high.cpp:8380
namespace f4m_140e44ad0 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int AIProcess_GetFadeState(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x220) : 0; }
}   // namespace f4m_140e44ad0

// @f4 0x140e44ae0
// AIProcess::DoesFadeProhibitAction   aiprocess_high.cpp:8400
namespace f4m_140e44af0 {
// The middle-high AI data.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct MiddleHighProcessData {
    uint8_t pad000[0x220];
    int32_t fadeState;  // src: reasoned
};

// An actor's AI state.  src: modding community (Buffout 4 PDB)
class AIProcess {
public:
    bool DoesFadeProhibitAction();

    uint8_t pad00[0x10];
    MiddleHighProcessData* middleHigh;  // src: modding community
};

// True while the actor is fading (states 3 to 6).  src: modding community (Buffout 4 PDB, name); body src: reasoned
bool AIProcess::DoesFadeProhibitAction()
{
    bool prohibited = false;
    if (middleHigh) {
        switch (middleHigh->fadeState) {
        case 3:
        case 4:
        case 5:
        case 6:
            prohibited = true;
            break;
        }
    }
    return prohibited;
}
}   // namespace f4m_140e44af0

// @f4 0x140e44b10
// AIProcess::FadeIn   aiprocess_high.cpp:8424
namespace f4m_140e44b20 {
extern float DAT_142c48d60;

void AIProcess_FadeIn(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x220);
    if ((value2 - 5) <= 1) {
        return;
    }
    const float value3 = DAT_142c48d60;
    *reinterpret_cast<uint32_t*>(value1 + 0x220) = (static_cast<uint8_t>(arg3) != 0) ? 3 : 1;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    *reinterpret_cast<uint64_t*>(value5 + 0x228) = static_cast<uint64_t>(0);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const float value8 = *reinterpret_cast<const float*>(value7 + 0x224);
    if (value3 > value8) {
        return;
    }
    *reinterpret_cast<uint32_t*>(value7 + 0x224) = 0;
    return;
}
}   // namespace f4m_140e44b20

// @f4 0x140e450e0
// AIProcess::GetFadeAlpha   aiprocess_high.cpp:8417
namespace f4m_140e450f0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x224.  src: reasoned name
struct Part {
    char unknown000[0x224];
    float value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    float AIProcess_GetFadeAlpha() const;
};

// The part's value, or the default when there is no part.
float Owner::AIProcess_GetFadeAlpha() const
{
    return part ? part->value : 1.0f;
}
}   // namespace f4m_140e450f0

// @f4 0x140e45110
// AIProcess::SkipFadeIn   aiprocess_high.cpp:8639
namespace f4m_140e45120 {
struct FUN_140e45120_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* unk10;
};

extern "C" void AIProcess_SkipFadeIn(FUN_140e45120_Struct* self, void* obj)
{
    uint8_t* p = self->unk10;
    if (p == nullptr) {
        return;
    }
    uint32_t v = *reinterpret_cast<uint32_t*>(p + 0x220);
    v = v - 1;
    if ((v & 0xFFFFFFFD) != 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(p + 0x224) = 0x3F800000;
    uint8_t* q = self->unk10;
    *reinterpret_cast<uint32_t*>(q + 0x220) = 0;
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Func)(void*);
    Func f = reinterpret_cast<Func>(vtable[0x7D8 / 8]);
    f(obj);
}
}   // namespace f4m_140e45120

// @f4 0x140e45160
// AIProcess::ForceFadeToNormal   aiprocess_high.cpp:8650
namespace f4m_140e45170 {
struct State
{
    uint8_t unknown000[0x220];
    uint32_t unknown220;
    uint32_t unknown224;
};

struct Target
{
    uint8_t unknown000[0x10];
    State* state;
};

struct Source
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    virtual void unknown630();
    virtual void unknown638();
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6a0();
    virtual void unknown6a8();
    virtual void unknown6b0();
    virtual void unknown6b8();
    virtual void unknown6c0();
    virtual void unknown6c8();
    virtual void unknown6d0();
    virtual void unknown6d8();
    virtual void unknown6e0();
    virtual void unknown6e8();
    virtual void unknown6f0();
    virtual void unknown6f8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738();
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();
    virtual void unknown758();
    virtual void unknown760();
    virtual void unknown768();
    virtual void unknown770();
    virtual void unknown778();
    virtual void unknown780();
    virtual void unknown788();
    virtual void unknown790();
    virtual void unknown798();
    virtual void unknown7a0();
    virtual void unknown7a8();
    virtual void unknown7b0();
    virtual void unknown7b8();
    virtual void unknown7c0();
    virtual void unknown7c8();
    virtual void unknown7d0();
    virtual void unknown7d8();
};

void AIProcess_ForceFadeToNormal(Target* object, Source* source)
{
    if (object->state != NULL)
    {
        object->state->unknown224 = 0x3f800000;
        object->state->unknown220 = 0;
        source->unknown7d8();
    }
}
}   // namespace f4m_140e45170

// @f4 0x140e451a0
// AIProcess::GetElevatorFadeTimer   aiprocess_high.cpp:8386
namespace f4m_140e451b0 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset230(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[140];
    }
    return 0.0f;
}
}   // namespace f4m_140e451b0

// @f4 0x140e451c0
// AIProcess::SetElevatorFadeTimer   aiprocess_high.cpp:8392
namespace f4m_140e451d0 {
// AIProcess_SetElevatorFadeTimer: sets the float at +0x230 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e451d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    float    value;  // 230
};

struct Object_140e451d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e451d0* inner;  // 10

    void AIProcess_SetElevatorFadeTimer(float a_value);
};

void Object_140e451d0::AIProcess_SetElevatorFadeTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e451d0

// @f4 0x140e451e0
// AIProcess::SetDefaultHeadTrackTarget   aiprocess_high.cpp:8843
namespace f4m_140e451f0 {
void SetHeadTrackTargetUtil_f(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t AIProcess_GetFaceAnimationData(uint64_t, uint64_t);

void AIProcess_SetDefaultHeadTrackTarget(int64_t arg1,uint64_t arg2,uint64_t arg3)
{
  uint64_t value1;
  
  if (*(int64_t *)(arg1 + 0x10) != 0) {
    value1 = AIProcess_GetFaceAnimationData((uint64_t)(arg1), (uint64_t)(arg2));
    SetHeadTrackTargetUtil_f((uint64_t)(*(uint64_t *)(arg1 + 0x10)), (uint64_t)(*(uint64_t *)(arg1 + 8)), (uint64_t)(arg2), (uint64_t)(0), (uint64_t)(arg3), (uint64_t)(value1));
  }
  return;
}
}   // namespace f4m_140e451f0

// @f4 0x140e45240
// AIProcess::SetActionHeadTrackTarget   aiprocess_high.cpp:8849
namespace f4m_140e45250 {
class Actor;
class TESObjectREFR;
class HighProcessData;
class MiddleHighProcessData;

void SetHeadTrackTargetActorsOnly_f(HighProcessData* apHigh, MiddleHighProcessData* apMiddleHigh, Actor* apActor, uint32_t auiFlag, TESObjectREFR* apRef, BSFaceGenAnimationData* apFaceData);

class AIProcess
{
public:
    BSFaceGenAnimationData* GetFaceAnimationData(Actor& akActor);
    void SetActionHeadTrackTarget(Actor* apForActor, TESObjectREFR* apRef);

    void* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019 0x140e45250
void AIProcess::SetActionHeadTrackTarget(Actor* apForActor, TESObjectREFR* apRef)
{
    if (pHigh)
    {
        BSFaceGenAnimationData* pFaceData = GetFaceAnimationData(*apForActor);
        SetHeadTrackTargetActorsOnly_f(pHigh, pMiddleHigh, apForActor, 1, apRef, pFaceData);
    }
}
}   // namespace f4m_140e45250

// @f4 0x140e452a0
// AIProcess::SetScriptHeadTrackTarget   aiprocess_high.cpp:8855
namespace f4m_140e452b0 {
uint64_t AIProcess_ClearAllHeadTrackTargets();
uint64_t AIProcess_GetFaceAnimationData(uint64_t, uint64_t);
uint64_t SetHeadTrackTargetUtil_f(uint64_t, uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);

void AIProcess_SetScriptHeadTrackTarget(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value1 == 0) {
        return;
    }
    if (arg2 == arg3) {
        return;
    }
    AIProcess_ClearAllHeadTrackTargets();
    const uint64_t callResult2 = AIProcess_GetFaceAnimationData(arg1, arg2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    SetHeadTrackTargetUtil_f(value5, value4, arg2, 4, arg3, callResult2);
    return;
}
}   // namespace f4m_140e452b0

// @f4 0x140e45310
// AIProcess::SetCombatHeadTrackTarget   aiprocess_high.cpp:8866
namespace f4m_140e45320 {
struct Target_140e45320;

struct Owner_140e45320
{
    void AIProcess_SetCombatHeadTrackTarget(void* a, void* b);

    char pad00[8];
    void* first;                // 0x08
    Target_140e45320* target;   // 0x10
};

void* AIProcess_GetFaceAnimationData(Owner_140e45320* owner, void* a);
void SetHeadTrackTargetUtil_f(Target_140e45320* target, void* first, void* a, uint32_t mode, void* b, void* extra);

void Owner_140e45320::AIProcess_SetCombatHeadTrackTarget(void* a, void* b)
{
    if (target)
    {
        void* extra = AIProcess_GetFaceAnimationData(this, a);
        SetHeadTrackTargetUtil_f(target, first, a, 2, b, extra);
    }
}
}   // namespace f4m_140e45320

// @f4 0x140e45370
// AIProcess::SetDialogHeadTrackTarget   aiprocess_high.cpp:8872
namespace f4m_140e45380 {
struct AIProcess;

struct AIProcess
{
    void SetDialogHeadTrackTarget(void*, void*);

    uint8_t unknown000[0x8];
    uint64_t unknown008;
    int64_t unknown010;
};

void SetHeadTrackTargetUtil_f(uint64_t, uint64_t, void*, int, void*, void*);
void* AIProcess_GetFaceAnimationData(AIProcess*, void*);  // AIProcess::GetFaceAnimationData (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names)
void AIProcess::SetDialogHeadTrackTarget(void* forActor, void* ref)
{
    void* object;

    if (this->unknown010 != 0)
    {
        object = AIProcess_GetFaceAnimationData(this, forActor);
        SetHeadTrackTargetUtil_f((uint64_t)this->unknown010, this->unknown008, forActor, 3, ref, object);
    }
}
}   // namespace f4m_140e45380

// @f4 0x140e453d0
// AIProcess::SetProcedureHeadTrackTarget   aiprocess_high.cpp:8877
namespace f4m_140e453e0 {
struct AIProcess;

struct AIProcess
{
    void SetProcedureHeadTrackTarget(void*, void*);

    uint8_t unknown000[0x8];
    uint64_t unknown008;
    int64_t unknown010;
};

void SetHeadTrackTargetUtil_f(uint64_t, uint64_t, void*, int, void*, void*);
void* AIProcess_GetFaceAnimationData(AIProcess*, void*);  // AIProcess::GetFaceAnimationData (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names)
void AIProcess::SetProcedureHeadTrackTarget(void* forActor, void* ref)
{
    void* object;

    if (this->unknown010 != 0)
    {
        object = AIProcess_GetFaceAnimationData(this, forActor);
        SetHeadTrackTargetUtil_f((uint64_t)this->unknown010, this->unknown008, forActor, 5, ref, object);
    }
}
}   // namespace f4m_140e453e0

// @f4 0x140e45430
// AIProcess::ClearDefaultHeadTrackTarget   aiprocess_high.cpp:8883
namespace f4m_140e45440 {
extern "C" void* AIProcess_GetFaceAnimationData(void* self);
extern "C" void OnNewHeadTrackTarget(void* a, void* b, void* c, void* d);
extern "C" uint32_t BSUntypedPointerHandle_hNull;

struct Cls_140e45440 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void AIProcess_ClearDefaultHeadTrackTarget(Cls_140e45440* self, void* arg)
{
    if (self->unk10 != nullptr) {
        void* rax = AIProcess_GetFaceAnimationData(self);
        uint32_t r8d = BSUntypedPointerHandle_hNull;
        uint8_t* rcx = static_cast<uint8_t*>(self->unk10);
        void* rdx = self->unk08;
        *reinterpret_cast<uint32_t*>(rcx + 0x234) = r8d;
        rcx[0x24c] = 0;
        OnNewHeadTrackTarget(rcx, rdx, arg, rax);
    }
}
}   // namespace f4m_140e45440

// @f4 0x140e45490
// AIProcess::ClearActionHeadTrackTarget   aiprocess_high.cpp:8888
namespace f4m_140e454a0 {
struct AIProcess;

struct AIProcess
{
    void ClearActionHeadTrackTarget(void*, bool);

    uint8_t unknown000[0x8];
    uint64_t unknown008;
    int64_t unknown010;
};

void ClearHeadTrackTarget_OptionalDefaultHold_f(uint64_t, uint64_t, void*, int, bool, void*);
void* AIProcess_GetFaceAnimationData(AIProcess*, void*);  // AIProcess::GetFaceAnimationData (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names)
void AIProcess::ClearActionHeadTrackTarget(void* forActor, bool holdDefault)
{
    void* object;

    if (this->unknown010 != 0)
    {
        object = AIProcess_GetFaceAnimationData(this, forActor);
        ClearHeadTrackTarget_OptionalDefaultHold_f((uint64_t)this->unknown010, this->unknown008, forActor, 1, holdDefault, object);
    }
}
}   // namespace f4m_140e454a0

// @f4 0x140e454f0
// AIProcess::ClearScriptHeadTrackTarget   aiprocess_high.cpp:8894
namespace f4m_140e45500 {
uint64_t AIProcess_GetFaceAnimationData();
uint64_t OnNewHeadTrackTarget(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint32_t BSUntypedPointerHandle_hNull;

void AIProcess_ClearScriptHeadTrackTarget(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value1 == 0) {
        return;
    }
    const uint64_t callResult1 = AIProcess_GetFaceAnimationData();
    const uint32_t value3 = BSUntypedPointerHandle_hNull;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint32_t*>(value4 + 0x244) = value3;
    *reinterpret_cast<uint8_t*>(value4 + 0x250) = 0;
    OnNewHeadTrackTarget(value4, value5, arg2, callResult1);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    *reinterpret_cast<uint32_t*>(value9 + 0x254) = 0;
    if (arg2 == 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(arg2 + 0x2d4) = 0;
    return;
}
}   // namespace f4m_140e45500

// @f4 0x140e45560
// AIProcess::ClearCombatHeadTrackTarget   aiprocess_high.cpp:8906
namespace f4m_140e45570 {
uint64_t AIProcess_GetFaceAnimationData();
uint64_t OnNewHeadTrackTarget(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint32_t BSUntypedPointerHandle_hNull;

void AIProcess_ClearCombatHeadTrackTarget(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value1 == 0) {
        return;
    }
    const uint64_t callResult1 = AIProcess_GetFaceAnimationData();
    const uint32_t value3 = BSUntypedPointerHandle_hNull;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint32_t*>(value4 + 0x23c) = value3;
    *reinterpret_cast<uint8_t*>(value4 + 0x24e) = 0;
    OnNewHeadTrackTarget(value4, value5, arg2, callResult1);
    return;
}
}   // namespace f4m_140e45570

// @f4 0x140e455c0
// AIProcess::ClearDialogHeadTrackTarget   aiprocess_high.cpp:8912
namespace f4m_140e455d0 {
 // src: PDB 1.10.155

struct HighProcessData { // src: PDB 1.10.155
    char pad[0x254];
    float fHeadTrackTargetTimer; // src: PDB 1.10.155
};

struct MiddleHighProcessData {}; // src: PDB 1.10.155

struct AIProcess { // src: PDB 1.10.155
    char pad[8];
    MiddleHighProcessData *pMiddleHigh; // src: PDB 1.10.155
    HighProcessData *pHigh; // src: PDB 1.10.155
};

// src: PDB 1.10.155

// Declarations
extern BSFaceGenAnimationData *AIProcess_GetFaceAnimationData(AIProcess *thisptr, Actor *apForActor); // src: PDB 1.10.155
extern void ClearHeadTrackTarget_OptionalDefaultHold_f(HighProcessData *pHigh, MiddleHighProcessData *pMiddleHigh, Actor *apForActor, unsigned int type, bool abHoldDefault, BSFaceGenAnimationData *apFaceAnimData); // src: PDB 1.10.155
extern float DAT_14371b1f8;

void AIProcess_ClearDialogHeadTrackTarget(AIProcess *thisptr, Actor *apForActor, bool abHoldDefault) // AIProcess::ClearDialogHeadTrackTarget // src: PDB 1.10.155
{
    if (thisptr->pHigh != nullptr) {
        BSFaceGenAnimationData *apFaceAnimData = AIProcess_GetFaceAnimationData(thisptr, apForActor);
        ClearHeadTrackTarget_OptionalDefaultHold_f(thisptr->pHigh, thisptr->pMiddleHigh, apForActor, 3, abHoldDefault, apFaceAnimData);
        if (abHoldDefault) {
            HighProcessData *pHigh = thisptr->pHigh;
            if (pHigh != nullptr) {
                pHigh->fHeadTrackTargetTimer = DAT_14371b1f8;
            }
        }
    }
}
}   // namespace f4m_140e455d0

// @f4 0x140e45640
// AIProcess::ClearProcedureHeadTrackTarget   aiprocess_high.cpp:8920
namespace f4m_140e45650 {
extern "C" void* AIProcess_GetFaceAnimationData(void* self);
extern "C" void ClearHeadTrackTarget_OptionalDefaultHold_f(void* a, void* b, void* c, uint32_t d, uint8_t e, void* f);
extern "C" uint32_t BSUntypedPointerHandle_hNull;
extern "C" float DAT_14371b1f8;

struct Cls_140e45650 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void AIProcess_ClearProcedureHeadTrackTarget(Cls_140e45650* self, void* arg2, uint8_t arg3)
{
    if (self->unk10 != nullptr) {
        void* rax = AIProcess_GetFaceAnimationData(self);
        ClearHeadTrackTarget_OptionalDefaultHold_f(self->unk10, self->unk08, arg2, 5, arg3, rax);
        if (arg3 != 0) {
            void* p = self->unk10;
            uint32_t* rcx;
            if (p != nullptr) {
                rcx = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x234);
            } else {
                rcx = &BSUntypedPointerHandle_hNull;
            }
            if (*rcx != 0 && p != nullptr) {
                *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(p) + 0x254) = DAT_14371b1f8;
            }
        }
    }
}
}   // namespace f4m_140e45650

// @f4 0x140e456e0
// AIProcess::ResetEyeTracking   aiprocess_high.cpp:8765
namespace f4m_140e456f0 {
extern uint32_t EyeTrackingService_uiInvalidEyeHandleC;

struct Target_140e456f0
{
	char pad[0x26c];
	uint32_t id;    // 0x26c
};

struct Owner_140e456f0
{
	char pad[0x10];
	Target_140e456f0* target;   // 0x10
	void AIProcess_ResetEyeTracking(void* arg);
};

void EyeTrackingService_RemoveEyeTarget(uint32_t* id, uint32_t value);
void* AIProcess_GetFaceAnimationData(Owner_140e456f0* self, void* arg);
void SetupEyeTrackingTarget_f(Target_140e456f0* target, void* arg, void* b, void* c);

void Owner_140e456f0::AIProcess_ResetEyeTracking(void* arg)
{
	if (target) {
		uint32_t* id = &target->id;
		if (*id != EyeTrackingService_uiInvalidEyeHandleC)
			EyeTrackingService_RemoveEyeTarget(id, 0);
		void* result = AIProcess_GetFaceAnimationData(this, arg);
		SetupEyeTrackingTarget_f(target, arg, 0, result);
	}
}
}   // namespace f4m_140e456f0

// @f4 0x140e45740
// AIProcess::SetHeadTrackOffsetTimer   aiprocess_high.cpp:10783
namespace f4m_140e45750 {
// AIProcess_SetHeadTrackOffsetTimer: sets the float at +0x268 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e45750 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    float    value;  // 268
};

struct Object_140e45750 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e45750* inner;  // 10

    void AIProcess_SetHeadTrackOffsetTimer(float a_value);
};

void Object_140e45750::AIProcess_SetHeadTrackOffsetTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e45750

// @f4 0x140e45760
// AIProcess::ModDetectionModifierTimer   aiprocess_high.cpp:10795
namespace f4m_140e45770 {
extern float DAT_145b5b6d0;

void AIProcess_ModDetectionModifierTimer(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1 == 0)) {
        const float value2 = *reinterpret_cast<const float*>(value1 + 0x48c);
        const float value3 = DAT_145b5b6d0;
        *reinterpret_cast<float*>(value1 + 0x48c) = (value2 - value3);
    }
}
}   // namespace f4m_140e45770

// @f4 0x140e45790
// AIProcess::GetDetectionModifierTimer   aiprocess_high.cpp:10790
namespace f4m_140e457a0 {
struct HighProcessData
{
    char pad0[0x48c];
    float fDetectionModifierTimer; // 0x48c  // src: PDB 1.10.155
};

struct AIProcess
{
    void* pMiddleLow;       // 0x0   // src: PDB 1.10.155
    void* pMiddleHigh;      // 0x8   // src: PDB 1.10.155
    HighProcessData* pHigh; // 0x10  // src: PDB 1.10.155

    float GetDetectionModifierTimer(); // src: PDB 1.10.155
};

float AIProcess::GetDetectionModifierTimer() // src: PDB 1.10.155
{
    HighProcessData* pHigh = this->pHigh;
    if (pHigh != nullptr)
        return pHigh->fDetectionModifierTimer;
    return 0.0f;
}
}   // namespace f4m_140e457a0

// @f4 0x140e45b60
// AIProcess::RemoveHeadTrackTarget   aiprocess_high.cpp:8945
namespace f4m_140e45b70 {
class Actor;
class HandleManager;
class TESObjectREFR;
struct MiddleLowProcessData;

class BSHandleRefObject {
public:
    void* vtable;
    uint32_t refCount;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& rhs) : handle(rhs.handle) {}
    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

extern "C" ObjectRefHandle BSUntypedPointerHandle_hNull;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static ObjectRefHandle CreateHandle(T* object);
};

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle()
    {
        if (this && !(handleRefObject.refCount & 0x3ff))
            return BSUntypedPointerHandle_hNull;
        return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
    }

    unsigned char baseData[0x20];
    BSHandleRefObject handleRefObject;
};

struct MiddleHighProcessData {
    unsigned char processData[0x234];
    ObjectRefHandle headTrackTargets[6];
    bool headTrackTargetSet[6];
};

extern "C" void OnNewHeadTrackTarget(MiddleHighProcessData* middleHigh, MiddleLowProcessData* middleLow, Actor* actor,
                             BSFaceGenAnimationData* faceAnimationData);

class AIProcess {
public:
    void RemoveHeadTrackTarget(Actor* actor, TESObjectREFR* target);
    BSFaceGenAnimationData* GetFaceAnimationData(Actor& actor);

private:
    void* processData;
    MiddleLowProcessData* middleLow;
    MiddleHighProcessData* middleHigh;
};

// src: symbol map
void AIProcess::RemoveHeadTrackTarget(Actor* actor, TESObjectREFR* target)
{
    if (middleHigh) {
        const uint32_t targetHandle = target->GetHandle().handle.value;
        for (int i = 0; i < 6; ++i) {
            if (middleHigh->headTrackTargets[i].handle.value == targetHandle) {
                middleHigh->headTrackTargets[i] = BSUntypedPointerHandle_hNull;
                middleHigh->headTrackTargetSet[i] = false;
            }
        }
        OnNewHeadTrackTarget(middleHigh, middleLow, actor, GetFaceAnimationData(*actor));
    }
}
}   // namespace f4m_140e45b70

// @f4 0x140e45cb0
// AIProcess::CanSetDefaultHeadTrackTarget   aiprocess_high.cpp:8959
namespace f4m_140e45cc0 {
// State block: per-slot flags (slot 0 unused) and a signed level.
struct SlotState
{
    char pad00[0x24c];
    bool slotFlags[8];
    float level;
};

struct SlotOwner
{
    char pad00[0x10];
    SlotState* state;
};

// True when no slot from 1 to 5 is flagged and the level is negative.
bool AIProcess_CanSetDefaultHeadTrackTarget(SlotOwner* owner)
{
    SlotState* state = owner->state;
    if (state == NULL)
        return false;
    bool flagged = false;
    for (uint32_t slot = 5; slot != 0 && !flagged; --slot)
        flagged = state->slotFlags[slot];
    if (!flagged && state->level < 0.0f)
        return true;
    return false;
}
}   // namespace f4m_140e45cc0

// @f4 0x140e45cf0
// AIProcess::CanSetActionHeadTrackTarget   aiprocess_high.cpp:8974
namespace f4m_140e45d00 {
template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

struct MiddleLowProcessData;
struct MiddleHighProcessData;

struct HighProcessData
{
    typedef bool TargetFlags[6];
    const TargetFlags& HeadTrackTargetsActive() const { return FieldAt<TargetFlags>(this, 0x24c); }
    bool HasHeadTrackTarget(int type) const { return HeadTrackTargetsActive()[type]; }
};

class AIProcess
{
public:
    enum HEAD_TRACK_TYPE { kDefault, kAction, kCombat, kDialog, kScript, kProcedure };
    bool CanSetActionHeadTrackTarget() const;
private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019 0x140e45d00
bool AIProcess::CanSetActionHeadTrackTarget() const
{
    bool canSet = false;
    if (pHigh) {
        bool active = false;
        for (int type = kProcedure; type >= kAction && !active; --type)
            active = pHigh->HasHeadTrackTarget(type);
        canSet = !active;
    }
    return canSet;
}
}   // namespace f4m_140e45d00

// @f4 0x140e45d30
// AIProcess::CanSetCombatHeadTrackTarget   aiprocess_high.cpp:8988
namespace f4m_140e45d40 {
struct TargetStruct
{
    uint8_t unk00[0x10];
    void* ptr;
};

struct DataStruct
{
    uint8_t unk00[0x24f];
    uint8_t flag;
};

extern "C" bool AIProcess_CanSetCombatHeadTrackTarget(TargetStruct* self)
{
    DataStruct* data = (DataStruct*)self->ptr;
    if (data != nullptr)
    {
        if (data->flag == 0)
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_140e45d40

// @f4 0x140e45d50
// AIProcess::GetCurrentHeadTrackTarget   aiprocess_high.cpp:8993
namespace f4m_140e45d60 {
extern unsigned int BSUntypedPointerHandle_hNull;

class TESObjectREFR;

template <unsigned int FreeListBits, unsigned int AgeShift>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(BSUntypedPointerHandle_hNull) {}
    bool operator==(const BSUntypedPointerHandle& other) const { return handle == other.handle; }

private:
    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle {
public:
    bool operator==(const BSPointerHandle& other) const { return handle == other.handle; }

private:
    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
class MiddleLowProcessData;
class MiddleHighProcessData;

class HighProcessData {
public:
    struct HeadTrackingData {
        ObjectRefHandle headTrackingTargets[6];
        bool headTrackingTargetFlags[6];
    };

    const HeadTrackingData& GetHeadTrackingData() const
    {
        return *reinterpret_cast<const HeadTrackingData*>(reinterpret_cast<const char*>(this) + 0x234);
    }
};

class AIProcess {
public:
    ObjectRefHandle GetCurrentHeadTrackTarget() const;

private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019 0x140e45d60
ObjectRefHandle AIProcess::GetCurrentHeadTrackTarget() const
{
    const HighProcessData* high = pHigh;
    const ObjectRefHandle nullHandle;
    ObjectRefHandle target = nullHandle;
    if (high) {
        const HighProcessData::HeadTrackingData& tracking = high->GetHeadTrackingData();
        const ObjectRefHandle* entry = tracking.headTrackingTargets + 6;
        for (int i = 5; i >= 0 && target == nullHandle; --i, --entry) {
            if (tracking.headTrackingTargetFlags[i])
                target = entry[-1];
        }
    }
    return target;
}
}   // namespace f4m_140e45d60

// @f4 0x140e45da0
// AIProcess::GetCurrentHeadTrackTarget   aiprocess_high.cpp:9008
namespace f4m_140e45db0 {
class TESObjectREFR;
template<int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
    unsigned int value;
};
template<class T, class Handle> class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
extern ObjectHandle BSUntypedPointerHandle_hNull;
class AIProcess {
public:
    enum HEAD_TRACK_TYPE { HEAD_TRACK_DEFAULT };
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ObjectHandle GetCurrentHeadTrackTarget(HEAD_TRACK_TYPE aType) const;
};
// src: PC_PDB_2019 0x140e45db0
ObjectHandle AIProcess::GetCurrentHeadTrackTarget(HEAD_TRACK_TYPE aType) const
{
    const ObjectHandle& selected = pHigh ? reinterpret_cast<ObjectHandle*>(pHigh)[static_cast<long long>(aType) + 141] : BSUntypedPointerHandle_hNull;
    return selected;
}
}   // namespace f4m_140e45db0

// @f4 0x140e45de0
// AIProcess::GetCurrentHeadTrackType   aiprocess_high.cpp:9020
namespace f4m_140e45df0 {
struct Data_140e45df0 {
	char pad[0x24d];
	uint8_t flags[5];
};

struct Owner_140e45df0 {
	char pad[0x10];
	Data_140e45df0* data;

	int AIProcess_GetCurrentHeadTrackType();
};

int Owner_140e45df0::AIProcess_GetCurrentHeadTrackType()
{
	int result = 0;
	if (data) {
		for (int i = 5; i > 0; --i) {
			if (data->flags[i - 1]) {
				result = i;
				break;
			}
		}
	}
	return result;
}
}   // namespace f4m_140e45df0

// @f4 0x140e45e20
// AIProcess::GetCurrentHeadTrackTypeString   aiprocess_high.cpp:9036
namespace f4m_140e45e30 {
struct ProcessData {
    uint8_t unk000[0x24c];
    uint8_t priorities[6];
};

struct ProcessHolder {
    const char* AIProcess_GetCurrentHeadTrackTypeString() const;

    uint8_t unk00[0x10];
    ProcessData* process;
};

// The name of the highest active priority level.
const char* ProcessHolder::AIProcess_GetCurrentHeadTrackTypeString() const {
    int32_t level = 0;
    if (process) {
        for (int32_t i = 5; i > 0; --i) {
            if (process->priorities[i]) {
                level = i;
                break;
            }
        }
    }
    switch (level) {
    case 0:
        return "DEFAULT";
    case 1:
        return "ACTION";
    case 2:
        return "COMBAT";
    case 3:
        return "DIALOG";
    case 4:
        return "SCRIPT";
    default:
        return "NONE";
    }
}
}   // namespace f4m_140e45e30

// @f4 0x140e45eb0
// AIProcess::GetForceRotate   aiprocess_high.cpp:9070
namespace f4m_140e45ec0 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset589(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1417]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e45ec0

// @f4 0x140e45ed0
// AIProcess::GetLastHeadTrackTarget   aiprocess_high.cpp:9076
namespace f4m_140e45ee0 {
// name: ref handle with null-handle default

extern uint32_t BSUntypedPointerHandle_hNull;

// src: reasoned name (reads a 32-bit value from a member at +0x270 of the object at +0x10, or a global default, into an out-parameter)
uint32_t* AIProcess_GetHighRefHandle_140e45ee0(void* self, uint32_t* out)
{
    void* owner = *(void**)((char*)self + 0x10);
    uint32_t* source;
    if (owner) {
        source = (uint32_t*)((char*)owner + 0x270);
    } else {
        source = &BSUntypedPointerHandle_hNull;
    }
    *out = *source;
    return out;
}
}   // namespace f4m_140e45ee0

// @f4 0x140e45f00
// AIProcess::GetDeathForce   aiprocess_high.cpp:9083
namespace f4m_140e45f10 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x354.  src: reasoned name
struct Part {
    char unknown000[0x354];
    float value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    float AIProcess_GetDeathForce() const;
};

// The part's value, or the default when there is no part.
float Owner::AIProcess_GetDeathForce() const
{
    return part ? part->value : 1.0f;
}
}   // namespace f4m_140e45f10

// @f4 0x140e45f30
// AIProcess::SetDeathForce   aiprocess_high.cpp:9090
namespace f4m_140e45f40 {
// AIProcess_SetDeathForce: sets the float at +0x354 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e45f40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint32_t unk350;  // 350
    float    value;  // 354
};

struct Object_140e45f40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e45f40* inner;  // 10

    void AIProcess_SetDeathForce(float a_value);
};

void Object_140e45f40::AIProcess_SetDeathForce(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e45f40

// @f4 0x140e45f50
// AIProcess::ClearDeathForce   aiprocess_high.cpp:9096
namespace f4m_140e45f60 {
extern "C" {
    extern float DAT_143794d80;
}

struct FUN_140e45f60_Object {
    uint8_t unk00[0x10];
    void* ptr;
};

extern "C" void AIProcess_ClearDeathForce(FUN_140e45f60_Object* self) {
    void* target = self->ptr;

    if (target != nullptr) {
        float val = DAT_143794d80;
        *reinterpret_cast<float*>(static_cast<uint8_t*>(target) + 0x354) = val;
    }
}
}   // namespace f4m_140e45f60

// @f4 0x140e45f80
// AIProcess::GetDeathForceDirection   aiprocess_high.cpp:9104
namespace f4m_140e45f90 {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member NiPoint3_ZERO;

// The part's member at +0x348.  src: reasoned name
struct Part {
    char unknown000[0x348];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* AIProcess_GetDeathForceDirection() const;
};

// The part's member, or the default when there is no part.
Member* Owner::AIProcess_GetDeathForceDirection() const
{
    return part ? &part->member : &NiPoint3_ZERO;
}
}   // namespace f4m_140e45f90

// @f4 0x140e45fa0
// AIProcess::SetDeathForceDirection   aiprocess_high.cpp:9112
namespace f4m_140e45fb0 {
extern "C" void NiPoint3_Unitize(void* self);

struct Vec3_140e45fb0 {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

struct Obj_140e45fb0 {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* unk10;
};

extern "C" void AIProcess_SetDeathForceDirection(Obj_140e45fb0* self, Vec3_140e45fb0* value)
{
    uint8_t* target = self->unk10;
    if (target != nullptr) {
        *reinterpret_cast<uint32_t*>(target + 0x348) = value->x;
        *reinterpret_cast<uint32_t*>(target + 0x34C) = value->y;
        *reinterpret_cast<uint32_t*>(target + 0x350) = value->z;
        NiPoint3_Unitize(self->unk10 + 0x348);
    }
}
}   // namespace f4m_140e45fb0

// @f4 0x140e45fe0
// AIProcess::GetAllowDeathForce   aiprocess_high.cpp:9122
namespace f4m_140e45ff0 {
struct ContainerStruct
{
    uint8_t unk00[0x10];
    void* unk10;
};

struct DataStruct
{
    uint8_t unk00[0x580];
    uint8_t unk580;
};

extern "C" uint8_t AIProcess_GetAllowDeathForce(ContainerStruct* self)
{
    void* data_ptr = self->unk10;

    if (data_ptr != nullptr)
    {
        DataStruct* data = (DataStruct*)data_ptr;
        return data->unk580;
    }

    return 1;
}
}   // namespace f4m_140e45ff0

// @f4 0x140e46000
// AIProcess::SetAllowDeathForce   aiprocess_high.cpp:9129
namespace f4m_140e46010 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetAllowDeathForce(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x580] = v; }
}   // namespace f4m_140e46010

// @f4 0x140e46020
// AIProcess::GetCurrentProcessIdle   aiprocess_high.cpp:9135
namespace f4m_140e46030 {
// The part's value at +0x410.  src: reasoned name
struct Part {
    char unknown000[0x410];
    void* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* AIProcess_GetCurrentProcessIdle() const;
};

// The part's value, or null when there is no part.
void* Owner::AIProcess_GetCurrentProcessIdle() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140e46030

// @f4 0x140e46040
// AIProcess::SetCurrentProcessIdle   aiprocess_high.cpp:9141
namespace f4m_140e46050 {
struct HandlerTarget
{
    char pad000[0x410];
    void* handler;
};

struct HandlerOwner
{
    char pad00[0x10];
    HandlerTarget* target;
};

// src: reasoned name (stores the handler on the target when one is attached)
void SetTargetHandler(HandlerOwner* owner, void* handler)
{
    if (owner->target)
        owner->target->handler = handler;
}
}   // namespace f4m_140e46050

// @f4 0x140e46060
// AIProcess::GetCurrentProcessIdleTarget   aiprocess_high.cpp:9147
namespace f4m_140e46070 {
// A 32-bit handle with a copy constructor.
struct Handle {
    uint32_t value;

    Handle(const Handle& other) : value(other.value) {}
};

extern const Handle BSUntypedPointerHandle_hNull;  // the empty handle

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    char* linked;

    Handle AIProcess_GetCurrentProcessIdleTarget() const;
};

// AIProcess_GetCurrentProcessIdleTarget: the handle at +0x428 of the linked object, or the empty handle when nothing is linked.  src: reasoned name (placeholder kept)
Handle Owner::AIProcess_GetCurrentProcessIdleTarget() const
{
    const Handle* source = linked ? (const Handle*)(linked + 0x428) : &BSUntypedPointerHandle_hNull;
    return *source;
}
}   // namespace f4m_140e46070

// @f4 0x140e46090
// AIProcess::SetCurrentProcessIdleTarget   aiprocess_high.cpp:9153
namespace f4m_140e460a0 {
struct FUN_140e460a0_Target
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18;
};

extern "C" void AIProcess_SetCurrentProcessIdleTarget(FUN_140e460a0_Target* self, uint32_t* val_rdx)
{
    void* r8_val = self->unk10;
    if (r8_val != nullptr)
    {
        uint32_t rdx_val = *val_rdx;
        int32_t* target = (int32_t*)r8_val;
        target[0x428 / 4] = rdx_val;
    }
}
}   // namespace f4m_140e460a0

// @f4 0x140e460b0
// AIProcess::GetActorLightLevel   aiprocess_high.cpp:9159
namespace f4m_140e460c0 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset490(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[292];
    }
    return 0.0f;
}
}   // namespace f4m_140e460c0

// @f4 0x140e460d0
// AIProcess::SetActorLightLevel   aiprocess_high.cpp:9165
namespace f4m_140e460e0 {
// AIProcess_SetActorLightLevel: sets the float at +0x490 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e460e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    float    value;  // 490
};

struct Object_140e460e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e460e0* inner;  // 10

    void AIProcess_SetActorLightLevel(float a_value);
};

void Object_140e460e0::AIProcess_SetActorLightLevel(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e460e0

// @f4 0x140e461c0
// AIProcess::QFaceGenLoadPending   aiprocess_high.cpp:7528
namespace f4m_140e461d0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x59b.  src: reasoned name
struct Part {
    char unknown000[0x59b];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool AIProcess_QFaceGenLoadPending() const;
};

// The part's value, or the default when there is no part.
bool Owner::AIProcess_QFaceGenLoadPending() const
{
    return part ? part->flag : false;
}
}   // namespace f4m_140e461d0

// @f4 0x140e46260
// AIProcess::ClearFaceGenLoadPending   aiprocess_high.cpp:7550
namespace f4m_140e46270 {
// addr: 0x140e46270
// src: RTTI (BSHandleRefObject); PC_PDB_2019 0x140e46270 (AIProcess::ClearFaceGenLoadPending); Gamebryo (NiPointer<T>)

struct BSHandleRefObject_140e46270
{
	virtual void V00();
	virtual void DeleteThis();  // 08

	uint32_t uiRefCountAndHandle;  // 08
};

struct MiddleHighProcessData_140e46270
{
	uint8_t unk000[0x59B];
	bool bFaceGenLoadPending;  // 59B
};

struct AIProcess_140e46270
{
	uint8_t unk00[0x10];
	MiddleHighProcessData_140e46270* middleHigh;  // 10
};

struct TESObjectREFR_140e46270
{
	uint8_t unk00[0x1A];
	uint8_t formType;                       // 1A
	uint8_t unk1B[5];
	BSHandleRefObject_140e46270 handleRef;  // 20
	uint8_t unk30[0x2D0];
	AIProcess_140e46270* currentProcess;    // 300
};

struct Actor_140e46270 : public TESObjectREFR_140e46270
{
};

template <class T>
struct NiPointer_140e46270
{
	~NiPointer_140e46270()
	{
		if (m_pObject) {
			BSHandleRefObject_140e46270* pRef = &m_pObject->handleRef;
			if (((_InterlockedExchangeAdd(reinterpret_cast<long*>(&pRef->uiRefCountAndHandle), -1) - 1) & 0x3FF) == 0)
				pRef->DeleteThis();
		}
	}
	T* m_pObject;
};

struct BSPointerHandle_140e46270
{
	uint32_t uiHandle;
};

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer(BSPointerHandle_140e46270& arHandle, NiPointer_140e46270<TESObjectREFR_140e46270>& arSmartPointer) throw();

// AIProcess::ClearFaceGenLoadPending
void AIProcess_ClearFaceGenLoadPending(void* apData)
{
	BSPointerHandle_140e46270 href;
	href.uiHandle = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(apData));
	NiPointer_140e46270<TESObjectREFR_140e46270> spref;
	spref.m_pObject = 0;
	BSPointerHandleManagerInterface_GetSmartPointer(href, spref);
	if (spref.m_pObject) {
		Actor_140e46270* pActor = spref.m_pObject->formType == 0x41 ? static_cast<Actor_140e46270*>(spref.m_pObject) : 0;
		if (pActor && pActor->currentProcess && pActor->currentProcess->middleHigh)
			pActor->currentProcess->middleHigh->bFaceGenLoadPending = false;
	}
}
}   // namespace f4m_140e46270

// @f4 0x140e462e0
// AIProcess::GetPathLookAtTarget   aiprocess_high.cpp:9183
namespace f4m_140e462f0 {
extern uint32_t BSUntypedPointerHandle_hNull;

struct Inner_140e462f0
{
    char pad[0x274];
    uint32_t value;
};

struct Holder_140e462f0
{
    char pad[0x10];
    Inner_140e462f0* inner;
};

uint32_t* AIProcess_GetPathLookAtTarget(Holder_140e462f0* self, uint32_t* out)
{
    const uint32_t* p;
    if (self->inner)
        p = &self->inner->value;
    else
        p = &BSUntypedPointerHandle_hNull;
    *out = *p;
    return out;
}
}   // namespace f4m_140e462f0

// @f4 0x140e46310
// AIProcess::SetPathLookAtTarget   aiprocess_high.cpp:9171
namespace f4m_140e46320 {
// src: RTTI (class key)
class TESObjectREFR;

// A handle into the object handle table: index and age bits.  src: modding community (Buffout 4 PDB)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

// A typed handle.  src: modding community (Buffout 4 PDB)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
};

// src: RTTI
class MiddleHighProcessData {
public:
    uint8_t pad000[0x274];
    BSPointerHandle<TESObjectREFR> pathLookAtTarget;
};

// An actor's AI state, in parts that exist only while the actor is processed at that level.  src: RTTI
class AIProcess {
public:
    void SetPathLookAtTarget(BSPointerHandle<TESObjectREFR> handle);

    uint8_t pad00[0x10];
    MiddleHighProcessData* middleHigh;
};

// Stores the handle when the process has its middleHigh part.  src: modding community (Buffout 4 PDB)
void AIProcess::SetPathLookAtTarget(BSPointerHandle<TESObjectREFR> handle)
{
    if (middleHigh) {
        middleHigh->pathLookAtTarget = handle;
    }
}
}   // namespace f4m_140e46320

// @f4 0x140e46330
// AIProcess::ClearPathLookTarget   aiprocess_high.cpp:9176
namespace f4m_140e46340 {
extern uint32_t BSUntypedPointerHandle_hNull;

void AIProcess_ClearPathLookTarget(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value1 + 0x274);
    if (value3 != value2) {
        return;
    }
    const uint32_t value4 = BSUntypedPointerHandle_hNull;
    *reinterpret_cast<uint32_t*>(value1 + 0x274) = value4;
    return;
}
}   // namespace f4m_140e46340

// @f4 0x140e46360
// AIProcess::GetActorKnowledge   aiprocess_high.cpp:9532
namespace f4m_140e46370 {
struct Part;
int GetActorKnowledge_Util_f(Part* part);

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    int AIProcess_GetActorKnowledge();
};

// Hands the part on when there is one.
int Owner::AIProcess_GetActorKnowledge()
{
    if (part)
        return GetActorKnowledge_Util_f(part);
    return 0;
}
}   // namespace f4m_140e46370

// @f4 0x140e46920
// AIProcess::UpdateDetection   aiprocess_high.cpp:9686
namespace f4m_140e46930 {
class Actor;
class DetectionListener;
class HighProcessData;
class ActorKnowledge;
class AIProcess;

enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_0,
    DETECTION_PRIORITY_1,
    DETECTION_PRIORITY_2,
    DETECTION_PRIORITY_3
};

class ProcessLists
{
public:
    char pad[0x30];
    bool bDetectionEnabled;
};

extern ProcessLists* DAT_1458cee98;

class BGSAIOperationsMeter
{
public:
    void BGSAIOperationsMeter_LogUpdateDetection();
};
extern BGSAIOperationsMeter* DAT_145a01710;

class HighProcessData
{
public:
    char pad[0x4c0];
    DetectionListener* pDetectionListener;
};

class ActorKnowledge
{
public:
    void AddDetectionListener(DetectionListener* apListener, DETECTION_PRIORITY aePriority);
    void RemoveDetectionListener(DetectionListener* apListener);

    char pad[0x48];
    uint32_t uiFlags;

    bool IsListening() const { return (uiFlags >> 1) & 1; }
};

class AIProcess
{
public:
    ActorKnowledge* CreateActorKnowledge(Actor* apOwner, Actor* apTarget);
    void UpdateDetection(Actor* apOwner, Actor* apTarget);

    char pad00[0x10];
    HighProcessData* pHigh;
};

class Actor
{
public:
    char pad[0x300];
    AIProcess* pCurrentProcess;
};

ActorKnowledge* GetActorKnowledge_Util_f(HighProcessData* pHigh, Actor* apTarget);
bool CheckShouldListen_f(Actor* apOwner, Actor* apTarget);

// src: PC_PDB_2019 0x140e46930
void AIProcess::UpdateDetection(Actor* apOwner, Actor* apTarget)
{
    if (pHigh && apTarget->pCurrentProcess && apTarget->pCurrentProcess->pHigh && DAT_1458cee98->bDetectionEnabled)
    {
        ActorKnowledge* pKnowledge = GetActorKnowledge_Util_f(pHigh, apTarget);
        if (CheckShouldListen_f(apOwner, apTarget))
        {
            if (!pKnowledge)
            {
                pKnowledge = CreateActorKnowledge(apOwner, apTarget);
                pKnowledge->AddDetectionListener(pHigh->pDetectionListener, DETECTION_PRIORITY_3);
            }
            else if (!pKnowledge->IsListening())
            {
                pKnowledge->AddDetectionListener(pHigh->pDetectionListener, DETECTION_PRIORITY_3);
            }
        }
        else if (pKnowledge)
        {
            pKnowledge->RemoveDetectionListener(pHigh->pDetectionListener);
        }
        DAT_145a01710->BGSAIOperationsMeter_LogUpdateDetection();
    }
}
}   // namespace f4m_140e46930

// @f4 0x140e46a20
// AIProcess::ClearDetection   aiprocess_high.cpp:9716
namespace f4m_140e46a30 {
struct Item_140e46a30 { void* key; void* value; };

struct List_140e46a30
{
    Item_140e46a30* data;
    uint32_t cap; uint32_t pad; uint32_t size;
    Item_140e46a30* begin() { return size == 0 ? 0 : data; }
    Item_140e46a30* end() { return size == 0 ? 0 : data + size; }
};

struct Inner_140e46a30
{
    char pad[0x2e8];
    List_140e46a30 list;        // 0x2e8
};

void ActorKnowledge_ClearDetectionState(void* value);

struct Owner_140e46a30
{
    char pad[0x10];
    Inner_140e46a30* inner;     // 0x10

    void AIProcess_ClearDetection();
};

void Owner_140e46a30::AIProcess_ClearDetection()
{
    Inner_140e46a30* p = inner;
    if (p)
    {
        Item_140e46a30* it = p->list.begin();
        Item_140e46a30* last = p->list.end();
        for (; it != last; ++it)
            ActorKnowledge_ClearDetectionState(it->value);
    }
}
}   // namespace f4m_140e46a30

// @f4 0x140e46d80
// AIProcess::FinishCurrentShout   aiprocess_high.cpp:9799
namespace f4m_140e46d90 {
struct Timer_140e46d90 {
    uint8_t unk00;
};

struct Effect_140e46d90 {
    uint8_t unk00;
};

struct State_140e46d90 {
    uint32_t unk00[0x10];
    uint32_t mode40;              // 0x40
    uint8_t unk44[4];
    uint64_t target48;            // 0x48
    int32_t unk50;                // 0x50
    uint32_t unk54;               // 0x54
    uint8_t unk58[0x2b0];
    Effect_140e46d90 effect308;   // 0x308
    uint8_t unk309[0xc3];
    Timer_140e46d90 timer3cc;     // 0x3cc
    uint8_t unk3cd[0x1b9];
    uint8_t active586;            // 0x586
};

struct Owner_140e46d90 {
    uint8_t unk00[0x10];
    State_140e46d90* state;       // 0x10
};

void BSSoundHandle_Stop(Timer_140e46d90* timer);
void ClearArray_f(Effect_140e46d90* effect, bool flag);

void AIProcess_FinishCurrentShout(Owner_140e46d90* owner, bool reset)
{
    State_140e46d90* state = owner->state;
    if (!state)
        return;
    if (reset) {
        state->target48 = 0;
        owner->state->unk50 = -1;
        owner->state->unk54 = 0;
        owner->state->mode40 = 0;
        if (!owner->state->active586)
            return;
        BSSoundHandle_Stop(&owner->state->timer3cc);
        if (owner->state)
            ClearArray_f(&owner->state->effect308, true);
        owner->state->active586 = 0;
    } else {
        state->mode40 = state->target48 ? 6 : 0;
        BSSoundHandle_Stop(&owner->state->timer3cc);
        if (owner->state)
            ClearArray_f(&owner->state->effect308, true);
    }
}
}   // namespace f4m_140e46d90

// @f4 0x140e46e50
// AIProcess::GetCurrentVoiceState   aiprocess_high.cpp:9833
namespace f4m_140e46e60 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int AIProcess_GetCurrentVoiceState(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x40) : 0; }
}   // namespace f4m_140e46e60

// @f4 0x140e46e70
// AIProcess::SetCurrentVoiceState   aiprocess_high.cpp:9839
namespace f4m_140e46e80 {
// The part's setting at +0x40.  src: reasoned name
struct Part {
    char unknown000[0x40];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_SetCurrentVoiceState(uint32_t value);
};

// Sets the part's setting, if there is a part.
void Owner::AIProcess_SetCurrentVoiceState(uint32_t value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e46e80

// @f4 0x140e46e90
// AIProcess::GetCurrentShout   aiprocess_high.cpp:9845
namespace f4m_140e46ea0 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void* AIProcess_GetCurrentShout(Obj* self) { return self->m_value ? *(void**)(self->m_value + 0x48) : 0; }
}   // namespace f4m_140e46ea0

// @f4 0x140e46eb0
// AIProcess::GetCurrentShoutVariation   aiprocess_high.cpp:9851
namespace f4m_140e46ec0 {
struct BaseStruct
{
    uint8_t unk00[0x10];
    void* unk10;
};

struct DataStruct
{
    uint8_t unk00[0x50];
    uint32_t unk50;
};

extern "C" uint32_t AIProcess_GetCurrentShoutVariation(BaseStruct* self)
{
    void* data_ptr = self->unk10;

    if (data_ptr != nullptr)
    {
        DataStruct* data = (DataStruct*)data_ptr;
        return data->unk50;
    }
    else
    {
        return 0xffffffff;
    }
}
}   // namespace f4m_140e46ec0

// @f4 0x140e46ed0
// AIProcess::SetCurrentShoutVariation   aiprocess_high.cpp:9857
namespace f4m_140e46ee0 {
// The part's setting at +0x50.  src: reasoned name
struct Part {
    char unknown000[0x50];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_SetCurrentShoutVariation(uint32_t value);
};

// Sets the part's setting, if there is a part.
void Owner::AIProcess_SetCurrentShoutVariation(uint32_t value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e46ee0

// @f4 0x140e46ef0
// AIProcess::GetVoiceTimeElapsed   aiprocess_high.cpp:9863
namespace f4m_140e46f00 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset54(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[21];
    }
    return 0.0f;
}
}   // namespace f4m_140e46f00

// @f4 0x140e46f10
// AIProcess::SetVoiceTimeElapsed   aiprocess_high.cpp:9869
namespace f4m_140e46f20 {
// AIProcess_SetVoiceTimeElapsed: sets the float at +0x54 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e46f20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint32_t unk50;  // 50
    float    value;  // 54
};

struct Object_140e46f20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e46f20* inner;  // 10

    void AIProcess_SetVoiceTimeElapsed(float a_value);
};

void Object_140e46f20::AIProcess_SetVoiceTimeElapsed(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e46f20

// @f4 0x140e46f30
// AIProcess::GetVoiceRecoveryTime   aiprocess_high.cpp:9875
namespace f4m_140e46f40 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset58(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[22];
    }
    return 0.0f;
}
}   // namespace f4m_140e46f40

// @f4 0x140e46f50
// AIProcess::SetVoiceRecoveryTime   aiprocess_high.cpp:9881
namespace f4m_140e46f60 {
struct Target_140e46f60
{
    uint8_t unk00[0x58];
    float   value; // 0x58
};

struct Owner_140e46f60
{
    void AIProcess_SetVoiceRecoveryTime(float value);

    uint8_t           unk00[0x10];
    Target_140e46f60* target; // 0x10
};

// Passes the value on to the target, when there is one.
void Owner_140e46f60::AIProcess_SetVoiceRecoveryTime(float value)
{
    if (target)
    {
        target->value = value;
    }
}
}   // namespace f4m_140e46f60

// @f4 0x140e46f70
// AIProcess::GetRegenDelay   aiprocess_high.cpp:9887
namespace f4m_140e46f80 {
extern "C" void* BSTSingletonImplicit_QInstance_2();

struct Cls_140e46f80 {
    uint8_t unk00[0x10];
    uint8_t* unk10;
};

struct Cls_140e46f80_arg {
    uint8_t unk00[0x170];
    uint32_t unk170;
};

extern "C" float AIProcess_GetRegenDelay(Cls_140e46f80* self, Cls_140e46f80_arg* arg)
{
    uint8_t* p = self->unk10;
    if (p == nullptr) {
        return 0.0f;
    }
    if (arg->unk170 == 5U) {
        return *reinterpret_cast<float*>(p + 0x60);
    }
    void* r = BSTSingletonImplicit_QInstance_2();
    if (arg == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0xd8)) {
        return *reinterpret_cast<float*>(self->unk10 + 0x5c);
    }
    r = BSTSingletonImplicit_QInstance_2();
    if (arg == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x240)) {
        return *reinterpret_cast<float*>(self->unk10 + 0x64);
    }
    r = BSTSingletonImplicit_QInstance_2();
    if (arg == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 8)) {
        return *reinterpret_cast<float*>(self->unk10 + 0x68);
    }
    r = BSTSingletonImplicit_QInstance_2();
    if (arg == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x1d0)) {
        return *reinterpret_cast<float*>(self->unk10 + 0x6c);
    }
    return 0.0f;
}
}   // namespace f4m_140e46f80

// @f4 0x140e47040
// AIProcess::UpdateRegenDelay   aiprocess_high.cpp:9966
namespace f4m_140e47050 {
extern "C" void* BSTSingletonImplicit_QInstance_2();

struct Cls_140e47050 {
    uint8_t unk00[0x10];
    uint8_t* unk10;
};

struct Cls_140e47050_arg {
    uint8_t unk00[0x170];
    uint32_t unk170;
};

extern "C" void AIProcess_UpdateRegenDelay(Cls_140e47050* self, Cls_140e47050_arg* arg, float value)
{
    uint8_t* p = self->unk10;
    if (p == nullptr) {
        return;
    }
    if (arg->unk170 == 5U) {
        *reinterpret_cast<float*>(p + 0x60) = value;
        return;
    }
    void* r = BSTSingletonImplicit_QInstance_2();
    if (arg == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0xd8)) {
        *reinterpret_cast<float*>(self->unk10 + 0x5c) = value;
        return;
    }
    r = BSTSingletonImplicit_QInstance_2();
    if (arg == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x240)) {
        *reinterpret_cast<float*>(self->unk10 + 0x64) = value;
        return;
    }
    r = BSTSingletonImplicit_QInstance_2();
    if (arg == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 8)) {
        *reinterpret_cast<float*>(self->unk10 + 0x68) = value;
        return;
    }
    r = BSTSingletonImplicit_QInstance_2();
    if (arg == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x1d0)) {
        *reinterpret_cast<float*>(self->unk10 + 0x6c) = value;
    }
}
}   // namespace f4m_140e47050

// @f4 0x140e47310
// AIProcess::GetAttackData   aiprocess_high.cpp:10005
namespace f4m_140e47320 {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member BGSAttackData_spNull;

// The part's member at +0x320.  src: reasoned name
struct Part {
    char unknown000[0x320];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* AIProcess_GetAttackData() const;
};

// The part's member, or the default when there is no part.
Member* Owner::AIProcess_GetAttackData() const
{
    return part ? &part->member : &BGSAttackData_spNull;
}
}   // namespace f4m_140e47320

// @f4 0x140e47330
// AIProcess::FindAttackData   aiprocess_high.cpp:10015
namespace f4m_140e47340 {
// addr: 0x140e47340
// src: public symbol PC_PDB_2019 0x140e47340
// AIProcess::FindAttackData(Actor*, const BSFixedString&, NiPointer<BGSAttackData>&)

class NiRefObject_140e47340 {
public:
    virtual ~NiRefObject_140e47340();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        long lRef = _InterlockedDecrement(&m_uiRefCount);
        if (lRef == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer_140e47340 {
public:
    NiPointer_140e47340& operator=(const NiPointer_140e47340& arPointer)
    {
        T* pOld = m_pObject;
        T* pNew = arPointer.m_pObject;
        if (pOld != pNew) {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

struct BSFixedString_140e47340 {
    const char* pData;
};

class BGSAttackData_140e47340 : public NiRefObject_140e47340 {
};

class BGSAttackDataMap_140e47340 : public NiRefObject_140e47340 {
public:
    // BGSAttackDataMap::FindAttackData
    bool BGSAttackDataMap_FindAttackData(const BSFixedString_140e47340& arAttackEvent, NiPointer_140e47340<BGSAttackData_140e47340>& arspAttackData) const;
};

struct Actor_140e47340 {
    // Actor::GetAttackDataMap
    const NiPointer_140e47340<BGSAttackDataMap_140e47340>& Actor_GetAttackDataMap() const;
};

struct HighProcessData_140e47340 {
    char pad000[0x320];
    NiPointer_140e47340<BGSAttackData_140e47340> spAttackData;
};

struct AIProcess_140e47340 {
    bool AIProcess_FindAttackData(Actor_140e47340* apActor, const BSFixedString_140e47340& arAttackEvent, NiPointer_140e47340<BGSAttackData_140e47340>& arspAttackData);

    void* pMiddleLow;
    void* pMiddleHigh;
    HighProcessData_140e47340* pHigh;
};

bool AIProcess_140e47340::AIProcess_FindAttackData(Actor_140e47340* apActor, const BSFixedString_140e47340& arAttackEvent, NiPointer_140e47340<BGSAttackData_140e47340>& arspAttackData)
{
    bool bResult = false;
    if (pHigh) {
        bResult = apActor->Actor_GetAttackDataMap()->BGSAttackDataMap_FindAttackData(arAttackEvent, pHigh->spAttackData);
        arspAttackData = pHigh->spAttackData;
    }
    return bResult;
}
}   // namespace f4m_140e47340

// @f4 0x140e473e0
// AIProcess::ClearAttackData   aiprocess_high.cpp:10030
namespace f4m_140e473f0 {
class RefObject_140e473f0
{
public:
    virtual void v0();
    virtual void DeleteThis();      // 0x08
    volatile long refCount;         // 0x08
};

struct Target_140e473f0
{
    char pad000[0x320];
    RefObject_140e473f0* held;      // 0x320
};

struct Owner_140e473f0
{
    char pad00[0x10];
    Target_140e473f0* target;       // 0x10
};

void AIProcess_ClearAttackData(Owner_140e473f0* owner)
{
    Target_140e473f0* target = owner->target;
    if (target)
    {
        RefObject_140e473f0* object = target->held;
        if (object)
        {
            target->held = 0;
            if (_InterlockedDecrement(&object->refCount) == 0)
                object->DeleteThis();
        }
    }
}
}   // namespace f4m_140e473f0

// @f4 0x140e47420
// AIProcess::QAllowForceReadyWeapon   aiprocess_high.cpp:10036
namespace f4m_140e47430 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset57B(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1403]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e47430

// @f4 0x140e47440
// AIProcess::SetAllowForceReadyWeapon   aiprocess_high.cpp:10042
namespace f4m_140e47450 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetAllowForceReadyWeapon(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x57b] = v; }
}   // namespace f4m_140e47450

// @f4 0x140e47460
// AIProcess::QProcedureDoesEquip   aiprocess_high.cpp:10061
namespace f4m_140e47470 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset588(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1416]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e47470

// @f4 0x140e47480
// AIProcess::SetProcedureDoesEquip   aiprocess_high.cpp:10067
namespace f4m_140e47490 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetProcedureDoesEquip(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x588] = v; }
}   // namespace f4m_140e47490

// @f4 0x140e474a0
// AIProcess::GetDialogueQueueEmpty   aiprocess_high.cpp:10073
namespace f4m_140e474b0 {
struct FUN_140e474b0_Data
{
    uint8_t  unk000[0x318];
    uint32_t count; // 0x318
};

// Reasoned: whether there is no data (0x10) or its count is 0.
struct FUN_140e474b0_Owner
{
    bool AIProcess_GetDialogueQueueEmpty() const;

    uint8_t             unk00[0x10];
    FUN_140e474b0_Data* data; // 0x10
};

bool FUN_140e474b0_Owner::AIProcess_GetDialogueQueueEmpty() const
{
    if (!data || data->count == 0)
        return true;
    return false;
}
}   // namespace f4m_140e474b0

// @f4 0x140e474c0
// AIProcess::UpdatePassByCameraEffects   aiprocess_high.cpp:10080
namespace f4m_140e474d0 {
extern void IMovementState_GetDirectionVector(void *component, NiPoint3 *point, bool alternate);
extern void IAnimationGraphManagerHolder_SetGraphVariable_3(void *component, const void *key, const NiPoint3 *point);
extern uint8_t FixedStrings_strMovementDirection;

// src: reasoned update of a reference property from its active motion state.
void UpdateReferenceMotionPoint(const void *capture, void *reference) {
  if (*reinterpret_cast<void *const *>(
          static_cast<const uint8_t *>(capture) + 0x10)) {
    uint8_t *data = static_cast<uint8_t *>(reference);
    void *motion = data + 0x128;
    uint32_t mode = (*reinterpret_cast<const uint32_t *>(
                         static_cast<const uint8_t *>(motion) + 8) >>
                     14) &
                    7;
    if (mode != 0 && mode != 5) {
      NiPoint3 point;
      IMovementState_GetDirectionVector(motion, &point, false);
      IAnimationGraphManagerHolder_SetGraphVariable_3(data + 0x48, &FixedStrings_strMovementDirection, &point);
    }
  }
}
}   // namespace f4m_140e474d0

// @f4 0x140e47520
// AIProcess::GetPlayerActionReactionType   aiprocess_high.cpp:10094
namespace f4m_140e47530 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int AIProcess_GetPlayerActionReactionType(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x2dc) : 0; }
}   // namespace f4m_140e47530

// @f4 0x140e47540
// AIProcess::SetPlayerActionReactionType   aiprocess_high.cpp:10100
namespace f4m_140e47550 {
// The part's setting at +0x2dc.  src: reasoned name
struct Part {
    char unknown000[0x2dc];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_SetPlayerActionReactionType(uint32_t value);
};

// Sets the part's setting, if there is a part.
void Owner::AIProcess_SetPlayerActionReactionType(uint32_t value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e47550

// @f4 0x140e478f0
// AIProcess::SetLastBumpDirection   aiprocess_high.cpp:10183
namespace f4m_140e47900 {
// AIProcess_SetLastBumpDirection: sets the float at +0x174 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e47900 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint32_t unk170;  // 170
    float    value;  // 174
};

struct Object_140e47900 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e47900* inner;  // 10

    void AIProcess_SetLastBumpDirection(float a_value);
};

void Object_140e47900::AIProcess_SetLastBumpDirection(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e47900

// @f4 0x140e47910
// AIProcess::GetLastBumpDirection   aiprocess_high.cpp:10189
namespace f4m_140e47920 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset174(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[93];
    }
    return 0.0f;
}
}   // namespace f4m_140e47920

// @f4 0x140e47930
// AIProcess::QueueUpdateMovmentTypeCache   aiprocess_high.cpp:10195
namespace f4m_140e47940 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_QueueUpdateMovmentTypeCache(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x597] = v; }
}   // namespace f4m_140e47940

// @f4 0x140e47950
// AIProcess::ShouldPerformQueuedMovmentTypeCache   aiprocess_high.cpp:10202
namespace f4m_140e47960 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset597(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1431]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e47960

// @f4 0x140e47970
// AIProcess::GetCachedMovementType   aiprocess_high.cpp:10210
namespace f4m_140e47980 {
extern "C" int BSFixedString_QLength(void* self);
extern "C" void Movement_TypeData_op_assign(void* self, void* other);

struct Cls_140e47980 {
    uint8_t unk00[0x10];
    void* ptr10;
};

extern "C" bool AIProcess_GetCachedMovementType(Cls_140e47980* self, void* arg)
{
    void* p = self->ptr10;
    if (p != nullptr) {
        if (BSFixedString_QLength(static_cast<uint8_t*>(p) + 0x1A0) != 0) {
            Movement_TypeData_op_assign(arg, static_cast<uint8_t*>(self->ptr10) + 0x1A0);
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140e47980

// @f4 0x140e479d0
// AIProcess::GetCachedMovementSpeeds   aiprocess_high.cpp:10220
namespace f4m_140e479e0 {
namespace Movement {
struct MaxSpeeds {
    MaxSpeeds& operator=(const MaxSpeeds& arSpeeds) {
        for (int i = 0; i < 7; ++i) {
            for (int j = 0; j < 4; ++j) {
                Speeds[i][j] = arSpeeds.Speeds[i][j];
            }
        }
        return *this;
    }

    float Speeds[7][4];
};
}  // namespace Movement

// The high-detail process data; only the cached movement type name (+0x1A0) and speeds (+0x1A8) are read here.
class HighProcessData {
public:
    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    BSFixedString CachedMovementTypeName;
    Movement::MaxSpeeds CachedMovementSpeeds;
};

class MiddleLowProcessData;
class MiddleHighProcessData;

class AIProcess {
public:
    bool GetCachedMovementSpeeds(Movement::MaxSpeeds& arOutSpeeds) const;

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019 0x140e479e0
bool AIProcess::GetCachedMovementSpeeds(Movement::MaxSpeeds& arOutSpeeds) const {
    bool bCached = pHigh && pHigh->CachedMovementTypeName.QLength();
    if (bCached) {
        arOutSpeeds = pHigh->CachedMovementSpeeds;
    }
    return bCached;
}
}   // namespace f4m_140e479e0

// @f4 0x140e47a60
// AIProcess::SetCrimeReaction   aiprocess_high.cpp:10228
namespace f4m_140e47a70 {
struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct Crime;

struct HighProcessData
{
    char m_unused[0x550];
    Crime* pCrimeToReactTo; // src: PDB 1.10.155
};

struct AIProcess
{
    MiddleLowProcessData* pMiddleLow;  // src: PDB 1.10.155
    MiddleHighProcessData* pMiddleHigh; // src: PDB 1.10.155
    HighProcessData* pHigh;             // src: PDB 1.10.155

    void AIProcess_SetCrimeReaction(Crime* apCrime);
};

// src: PDB 1.10.155 - AIProcess::SetCrimeReaction
void AIProcess::AIProcess_SetCrimeReaction(Crime* apCrime)
{
    HighProcessData* pHigh = this->pHigh;
    if (pHigh != nullptr)
        pHigh->pCrimeToReactTo = apCrime;
}
}   // namespace f4m_140e47a70

// @f4 0x140e47a80
// AIProcess::GetCrimeReaction   aiprocess_high.cpp:10233
namespace f4m_140e47a90 {
// The part's value at +0x550.  src: reasoned name
struct Part {
    char unknown000[0x550];
    void* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* AIProcess_GetCrimeReaction() const;
};

// The part's value, or null when there is no part.
void* Owner::AIProcess_GetCrimeReaction() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140e47a90

// @f4 0x140e47aa0
// AIProcess::GetFreezeGraphLocomotionChannel   aiprocess_high.cpp:10238
namespace f4m_140e47ab0 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset58C(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1420]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e47ab0

// @f4 0x140e47ac0
// AIProcess::FreezeGraphLocomotionChannel   aiprocess_high.cpp:10246
namespace f4m_140e47ad0 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_FreezeGraphLocomotionChannel(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x58c] = v; }
}   // namespace f4m_140e47ad0

// @f4 0x140e47ae0
// AIProcess::GetFreezeGraphLocomotionEvents   aiprocess_high.cpp:10253
namespace f4m_140e47af0 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset58D(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1421]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e47af0

// @f4 0x140e47b00
// AIProcess::FreezeGraphLocomotionEvents   aiprocess_high.cpp:10260
namespace f4m_140e47b10 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_FreezeGraphLocomotionEvents(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x58d] = v; }
}   // namespace f4m_140e47b10

// @f4 0x140e47b20
// AIProcess::GetLastGraphMotionVariables   aiprocess_high.cpp:10268
namespace f4m_140e47b30 {
// Object probed by the two flags.  src: reasoned name
struct FlagObject {
    char pad000[0x58e];
    uint8_t firstFlag;      // +0x58e
    uint8_t secondFlag;     // +0x58f
};

// Holder of the object pointer.  src: reasoned name
struct FlagHolder {
    char pad000[0x10];
    FlagObject* object;     // +0x10
};

// Reports the two flags of the held object.  src: reasoned name
void AIProcess_GetLastGraphMotionVariables(FlagHolder* self, bool* first, bool* second)
{
    FlagObject* object = self->object;
    *first = object && object->firstFlag;

    FlagObject* object2 = self->object;
    if (object2 && object2->secondFlag)
        *second = true;
    else
        *second = false;
}
}   // namespace f4m_140e47b30

// @f4 0x140e47b60
// AIProcess::SetLastGraphMotionVariables   aiprocess_high.cpp:10277
namespace f4m_140e47b70 {
struct FUN_140e47b70_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* unk10;
};

extern "C" void AIProcess_SetLastGraphMotionVariables(FUN_140e47b70_Struct* self, uint8_t val_dl, uint8_t val_r8b)
{
    uint8_t* p = self->unk10;

    if (p != nullptr)
    {
        p[0x58e] = val_dl;
        p = self->unk10;
        p[0x58f] = val_r8b;
    }
}
}   // namespace f4m_140e47b70

// @f4 0x140e47b90
// AIProcess::GetAbsorbTimer   aiprocess_high.cpp:10288
namespace f4m_140e47ba0 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset53C(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[335];
    }
    return 0.0f;
}
}   // namespace f4m_140e47ba0

// @f4 0x140e47bb0
// AIProcess::SetAbsorbTimer   aiprocess_high.cpp:10295
namespace f4m_140e47bc0 {
// name: clamp >= 0 store

// src: reasoned name (stores a clamped-to-nonnegative float into a node's field when the node exists)
void SetNonNegativeFloat_140e47bc0(void* self, float value)
{
    void* node = *(void**)((char*)self + 0x10);
    if (node) {
        if (!(value > 0.0f))
            value = 0.0f;
        *(float*)((char*)node + 0x53c) = value;
    }
}
}   // namespace f4m_140e47bc0

// @f4 0x140e47be0
// AIProcess::SetFaceGenGeomHandle   aiprocess_high.cpp:10301
namespace f4m_140e47bf0 {
// Forwards to the component at offset 0x448 of the owner object, when there is one.

struct OwnerComponent140e47bf0
{
	void BSResource_RHandleType_op_assign_2();

	uint64_t unk00;  // 00
};

struct Owner140e47bf0
{
	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	uint64_t unk200;  // 200
	uint64_t unk208;  // 208
	uint64_t unk210;  // 210
	uint64_t unk218;  // 218
	uint64_t unk220;  // 220
	uint64_t unk228;  // 228
	uint64_t unk230;  // 230
	uint64_t unk238;  // 238
	uint64_t unk240;  // 240
	uint64_t unk248;  // 248
	uint64_t unk250;  // 250
	uint64_t unk258;  // 258
	uint64_t unk260;  // 260
	uint64_t unk268;  // 268
	uint64_t unk270;  // 270
	uint64_t unk278;  // 278
	uint64_t unk280;  // 280
	uint64_t unk288;  // 288
	uint64_t unk290;  // 290
	uint64_t unk298;  // 298
	uint64_t unk2A0;  // 2A0
	uint64_t unk2A8;  // 2A8
	uint64_t unk2B0;  // 2B0
	uint64_t unk2B8;  // 2B8
	uint64_t unk2C0;  // 2C0
	uint64_t unk2C8;  // 2C8
	uint64_t unk2D0;  // 2D0
	uint64_t unk2D8;  // 2D8
	uint64_t unk2E0;  // 2E0
	uint64_t unk2E8;  // 2E8
	uint64_t unk2F0;  // 2F0
	uint64_t unk2F8;  // 2F8
	uint64_t unk300;  // 300
	uint64_t unk308;  // 308
	uint64_t unk310;  // 310
	uint64_t unk318;  // 318
	uint64_t unk320;  // 320
	uint64_t unk328;  // 328
	uint64_t unk330;  // 330
	uint64_t unk338;  // 338
	uint64_t unk340;  // 340
	uint64_t unk348;  // 348
	uint64_t unk350;  // 350
	uint64_t unk358;  // 358
	uint64_t unk360;  // 360
	uint64_t unk368;  // 368
	uint64_t unk370;  // 370
	uint64_t unk378;  // 378
	uint64_t unk380;  // 380
	uint64_t unk388;  // 388
	uint64_t unk390;  // 390
	uint64_t unk398;  // 398
	uint64_t unk3A0;  // 3A0
	uint64_t unk3A8;  // 3A8
	uint64_t unk3B0;  // 3B0
	uint64_t unk3B8;  // 3B8
	uint64_t unk3C0;  // 3C0
	uint64_t unk3C8;  // 3C8
	uint64_t unk3D0;  // 3D0
	uint64_t unk3D8;  // 3D8
	uint64_t unk3E0;  // 3E0
	uint64_t unk3E8;  // 3E8
	uint64_t unk3F0;  // 3F0
	uint64_t unk3F8;  // 3F8
	uint64_t unk400;  // 400
	uint64_t unk408;  // 408
	uint64_t unk410;  // 410
	uint64_t unk418;  // 418
	uint64_t unk420;  // 420
	uint64_t unk428;  // 428
	uint64_t unk430;  // 430
	uint64_t unk438;  // 438
	uint64_t unk440;  // 440
	OwnerComponent140e47bf0 component;  // 448
};

struct Holder140e47bf0
{
	void AIProcess_SetFaceGenGeomHandle();

	uint64_t unk00;          // 00
	uint64_t unk08;          // 08
	Owner140e47bf0* owner;  // 10
};

void Holder140e47bf0::AIProcess_SetFaceGenGeomHandle()
{
	if (owner)
		owner->component.BSResource_RHandleType_op_assign_2();
}
}   // namespace f4m_140e47bf0

// @f4 0x140e47c00
// AIProcess::QEventID   aiprocess_high.cpp:10306
namespace f4m_140e47c10 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int AIProcess_QEventID(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x388) : -1; }
}   // namespace f4m_140e47c10

// @f4 0x140e47c20
// AIProcess::SetEventID   aiprocess_high.cpp:10311
namespace f4m_140e47c30 {
// AIProcess::SetEventID  // src: PDB 1.10.155
struct HighProcessData
{
    char pad0[0x388];
    unsigned int uiRandomEventID; // src: PDB 1.10.155
};

struct AIProcess
{
    void* pMiddleLow;        // src: PDB 1.10.155
    void* pMiddleHigh;       // src: PDB 1.10.155
    HighProcessData* pHigh;  // src: PDB 1.10.155
};

void AIProcess_SetEventID(AIProcess* aThis, unsigned int aiID)
{
    HighProcessData* pHigh = aThis->pHigh;
    if (pHigh != nullptr)
        pHigh->uiRandomEventID = aiID;
}
}   // namespace f4m_140e47c30

// @f4 0x140e47c40
// AIProcess::SetDialogueTarget   aiprocess_high.cpp:10316
namespace f4m_140e47c50 {
// src: RTTI (class key)
class Actor;

// A handle into the object handle table: index and age bits.  src: modding community (Buffout 4 PDB)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

// A typed handle.  src: modding community (Buffout 4 PDB)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
};

// src: RTTI
class MiddleHighProcessData {
public:
    uint8_t pad000[0x440];
    BSPointerHandle<Actor> dialogueTarget;
};

// An actor's AI state, in parts that exist only while the actor is processed at that level.  src: RTTI
class AIProcess {
public:
    void SetDialogueTarget(BSPointerHandle<Actor> handle);

    uint8_t pad00[0x10];
    MiddleHighProcessData* middleHigh;
};

// Stores the handle when the process has its middleHigh part.  src: modding community (Buffout 4 PDB)
void AIProcess::SetDialogueTarget(BSPointerHandle<Actor> handle)
{
    if (middleHigh) {
        middleHigh->dialogueTarget = handle;
    }
}
}   // namespace f4m_140e47c50

// @f4 0x140e47c60
// AIProcess::InvalidateReanimateData   aiprocess_high.cpp:10321
namespace f4m_140e47c70 {
extern "C" {
    extern uint32_t BSUntypedPointerHandle_hNull;
}

struct FUN_140e47c70_Target
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void AIProcess_InvalidateReanimateData(FUN_140e47c70_Target* self)
{
    uint64_t rdx_val = self->unk10;

    if (rdx_val != 0)
    {
        uint32_t val_eax = BSUntypedPointerHandle_hNull;
        uint32_t* target_u32 = (uint32_t*)rdx_val;
        target_u32[0x180 / 4] = val_eax;
        
        uint64_t* target_u64 = (uint64_t*)rdx_val;
        target_u64[0x188 / 8] = 0;
    }
}
}   // namespace f4m_140e47c70

// @f4 0x140e47c90
// AIProcess::GetReanimateCaster   aiprocess_high.cpp:10327
namespace f4m_140e47ca0 {
class RefBase_140e47ca0
{
public:
	virtual void v0();
	virtual void Destroy();

	volatile long refCount;     // 0x08
};

struct Object_140e47ca0
{
	char pad00[0x20];
	RefBase_140e47ca0 ref;      // 0x20
};

struct Registry_140e47ca0
{
	char pad00[0x180];
	char table[1];              // 0x180
};

struct Owner_140e47ca0
{
	char pad00[0x10];
	Registry_140e47ca0* registry;   // 0x10
};

void BSPointerHandleManagerInterface_GetSmartPointer_3(void* table, Object_140e47ca0** result) throw();

Object_140e47ca0* AIProcess_GetReanimateCaster(Owner_140e47ca0* self)
{
	Object_140e47ca0* result = 0;
	Registry_140e47ca0* registry = self->registry;
	if (registry)
	{
		Object_140e47ca0* object = 0;
		BSPointerHandleManagerInterface_GetSmartPointer_3(registry->table, &object);
		result = object;
		if (object)
		{
			RefBase_140e47ca0* ref = &object->ref;
			if (((_InterlockedExchangeAdd(&ref->refCount, -1) - 1) & 0x3ff) == 0)
				ref->Destroy();
		}
	}
	return result;
}
}   // namespace f4m_140e47ca0

// @f4 0x140e47d00
// AIProcess::GetReanimateSpell   aiprocess_high.cpp:10334
namespace f4m_140e47d10 {
// The part's value at +0x188.  src: reasoned name
struct Part {
    char unknown000[0x188];
    void* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* AIProcess_GetReanimateSpell() const;
};

// The part's value, or null when there is no part.
void* Owner::AIProcess_GetReanimateSpell() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140e47d10

// @f4 0x140e47d20
// AIProcess::SetReanimateData   aiprocess_high.cpp:10340
namespace f4m_140e47d30 {
struct SettingsInner_140e47d30 {
    uint8_t unk00[0x180];   
    uint32_t value180;      
    uint32_t pad184;        
    void* ptr188;           
};

struct SettingsOwner_140e47d30 {
    uint8_t unk00[0x10];             
    SettingsInner_140e47d30* inner;  
};

struct SettingsKey_140e47d30 {
    uint32_t value;   
};

SettingsKey_140e47d30* BSPointerHandleManagerInterface_CreateHandle_2(SettingsKey_140e47d30** out, void* source);

void AIProcess_SetReanimateData(SettingsOwner_140e47d30* owner, uint32_t* keyValue, void* ptr)
{
    if (owner->inner != 0) {
        SettingsKey_140e47d30* key;
        SettingsKey_140e47d30* result = BSPointerHandleManagerInterface_CreateHandle_2(&key, keyValue);
        owner->inner->value180 = result->value;
        owner->inner->ptr188 = ptr;
    }
}
}   // namespace f4m_140e47d30

// @f4 0x140e48300
// AIProcess::SetFarGeometry   aiprocess_high.cpp:10508
namespace f4m_140e48310 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetFarGeometry(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x587] = v; }
}   // namespace f4m_140e48310

// @f4 0x140e48320
// AIProcess::QFarGeometry   aiprocess_high.cpp:10513
namespace f4m_140e48330 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset587(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1415]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e48330

// @f4 0x140e48340
// AIProcess::GetActorHeight   aiprocess_high.cpp:10518
namespace f4m_140e48350 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x2bc.  src: reasoned name
struct Part {
    char unknown000[0x2bc];
    float value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    float AIProcess_GetActorHeight() const;
};

// The part's value, or the default when there is no part.
float Owner::AIProcess_GetActorHeight() const
{
    return part ? part->value : -1.0f;
}
}   // namespace f4m_140e48350

// @f4 0x140e48370
// AIProcess::SetActorHeight   aiprocess_high.cpp:10523
namespace f4m_140e48380 {
// AIProcess_SetActorHeight: sets the float at +0x2BC of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e48380 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint32_t unk2B8;  // 2B8
    float    value;  // 2BC
};

struct Object_140e48380 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e48380* inner;  // 10

    void AIProcess_SetActorHeight(float a_value);
};

void Object_140e48380::AIProcess_SetActorHeight(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e48380

// @f4 0x140e48390
// AIProcess::GetAnimationGraphDelta   aiprocess_high.cpp:10531
namespace f4m_140e483a0 {
struct Target
{
    uint8_t unknown000[0x520];
    uint32_t unknown520;
    uint32_t unknown524;
    uint32_t unknown528;
    uint8_t unknown52c[0xc];
    uint32_t unknown538;
};

struct Source
{
    uint8_t unknown000[0x10];
    Target* target;
};

bool AIProcess_GetAnimationGraphDelta(Source* source, uint32_t* valuesOut, uint32_t* extraOut)
{
    if (source->target != nullptr)
    {
        Target* target = source->target;
        valuesOut[0] = target->unknown520;
        valuesOut[1] = target->unknown524;
        valuesOut[2] = target->unknown528;
        *extraOut = source->target->unknown538;
    }
    return source->target != nullptr;
}
}   // namespace f4m_140e483a0

// @f4 0x140e483e0
// AIProcess::SetAnimationGraphDelta   aiprocess_high.cpp:10542
namespace f4m_140e483f0 {
struct Point3_140e483f0
{
    float x; 
    float y; 
    float z; 
};

struct TargetData_140e483f0
{
    char pad00[0x520];
    Point3_140e483f0 position;   
    char pad2c[0x538 - 0x52c];
    float value;       
};

struct Owner
{
    char pad00[0x10];
    TargetData_140e483f0* target;
};

void AIProcess_SetAnimationGraphDelta(Owner* owner, const Point3_140e483f0* point, float value)
{
    TargetData_140e483f0* target = owner->target;
    if (target != 0)
    {
        target->position = *point;
        owner->target->value = value;
    }
}
}   // namespace f4m_140e483f0

// @f4 0x140e48420
// AIProcess::QAnimationHeadingMod   aiprocess_high.cpp:10560
namespace f4m_140e48430 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset534(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[333];
    }
    return 0.0f;
}
}   // namespace f4m_140e48430

// @f4 0x140e48440
// AIProcess::SetAnimationHeadingMod   aiprocess_high.cpp:10565
namespace f4m_140e48450 {
// AIProcess_SetAnimationHeadingMod: sets the float at +0x534 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e48450 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint32_t unk530;  // 530
    float    value;  // 534
};

struct Object_140e48450 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e48450* inner;  // 10

    void AIProcess_SetAnimationHeadingMod(float a_value);
};

void Object_140e48450::AIProcess_SetAnimationHeadingMod(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e48450

// @f4 0x140e48460
// AIProcess::QAnimationPitchMod   aiprocess_high.cpp:10570
namespace f4m_140e48470 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset52C(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[331];
    }
    return 0.0f;
}
}   // namespace f4m_140e48470

// @f4 0x140e48480
// AIProcess::SetAnimationPitchMod   aiprocess_high.cpp:10575
namespace f4m_140e48490 {
// AIProcess_SetAnimationPitchMod: sets the float at +0x52C of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e48490 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint32_t unk528;  // 528
    float    value;  // 52C
};

struct Object_140e48490 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e48490* inner;  // 10

    void AIProcess_SetAnimationPitchMod(float a_value);
};

void Object_140e48490::AIProcess_SetAnimationPitchMod(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e48490

// @f4 0x140e484a0
// AIProcess::QAnimationRollMod   aiprocess_high.cpp:10580
namespace f4m_140e484b0 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset530(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[332];
    }
    return 0.0f;
}
}   // namespace f4m_140e484b0

// @f4 0x140e484c0
// AIProcess::SetAnimationRollMod   aiprocess_high.cpp:10585
namespace f4m_140e484d0 {
// AIProcess_SetAnimationRollMod: sets the float at +0x530 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e484d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    float    value;  // 530
};

struct Object_140e484d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e484d0* inner;  // 10

    void AIProcess_SetAnimationRollMod(float a_value);
};

void Object_140e484d0::AIProcess_SetAnimationRollMod(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e484d0

// @f4 0x140e484e0
// AIProcess::QAnimationGraphAngleMod   aiprocess_high.cpp:10550
namespace f4m_140e484f0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member NiPoint3_ZERO;

// The part's member at +0x52c.  src: reasoned name
struct Part {
    char unknown000[0x52c];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* AIProcess_QAnimationGraphAngleMod() const;
};

// The part's member, or the default when there is no part.
Member* Owner::AIProcess_QAnimationGraphAngleMod() const
{
    return part ? &part->member : &NiPoint3_ZERO;
}
}   // namespace f4m_140e484f0

// @f4 0x140e48500
// AIProcess::SetAnimationGraphAngleMod   aiprocess_high.cpp:10555
namespace f4m_140e48510 {
struct Point3 {
    float x;
    float y;
    float z;
};

struct Target {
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint32_t unk528;
    Point3 point;
};

struct Owner {
    void AIProcess_SetAnimationGraphAngleMod(const Point3& point);

    uint64_t unk00;
    uint64_t unk08;
    Target* target;
};

// Copies the point into the target at 0x52C, when there is a target.
void Owner::AIProcess_SetAnimationGraphAngleMod(const Point3& point)
{
    if (target) {
        target->point = point;
    }
}
}   // namespace f4m_140e48510

// @f4 0x140e48530
// AIProcess::EndBumpTimer   aiprocess_high.cpp:8285
namespace f4m_140e48540 {
extern float DAT_142c4b1f4;

struct FUN_140e48540_Target
{
    uint8_t  unk00[0x2c0];
    uint32_t bits; // 0x2c0
};

// Reasoned: stores the default value's bits into the target (0x10).
struct FUN_140e48540_Object
{
    void AIProcess_EndBumpTimer();

    uint8_t               unk00[0x10];
    FUN_140e48540_Target* target; // 0x10
};

void FUN_140e48540_Object::AIProcess_EndBumpTimer()
{
    if (target)
    {
        float value = DAT_142c4b1f4;
        target->bits = *(uint32_t*)&value;
    }
}
}   // namespace f4m_140e48540

// @f4 0x140e48560
// AIProcess::ResetBumpTimer   aiprocess_high.cpp:8281
namespace f4m_140e48570 {
extern "C" float AITimer_fTimer;

// The object the value is written through.  src: reasoned name
struct ValueOwner
{
    uint8_t m_auGap00[0x10];
    void* m_pTarget;  // 0x10
};

// The target whose 0x2c0 word receives the bit pattern.  src: reasoned name
struct ValueTarget
{
    uint8_t m_auGap00[0x2c0];
    uint32_t m_uiField2C0;  // 0x2c0
};

// src: reasoned name — copies the global float's bit pattern into the target word.
void AIProcess_ResetBumpTimer(ValueOwner* self)
{
    ValueTarget* target = (ValueTarget*)self->m_pTarget;
    if (target != NULL)
    {
        union
        {
            float m_fValue;
            uint32_t m_uiBits;
        } value;
        value.m_fValue = AITimer_fTimer;
        target->m_uiField2C0 = value.m_uiBits;
    }
}
}   // namespace f4m_140e48570

// @f4 0x140e48590
// AIProcess::SetCachedMovementType   aiprocess_high.cpp:10603
namespace f4m_140e485a0 {
extern "C" {
    extern void Movement_TypeData_op_assign(void* rcx);
}

extern "C" void AIProcess_SetCachedMovementType(void* rcx)
{
    void* unk10 = *(void**)((uint8_t*)rcx + 0x10);

    if (unk10 != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)unk10 + 0x1a0;
        Movement_TypeData_op_assign(adjusted_ptr);
    }
}
}   // namespace f4m_140e485a0

// @f4 0x140e485b0
// AIProcess::SetVoiceTimer   aiprocess_high.cpp:10590
namespace f4m_140e485c0 {
// AIProcess_SetVoiceTimer: sets the float at +0x3F0 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e485c0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    float    value;  // 3F0
};

struct Object_140e485c0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e485c0* inner;  // 10

    void AIProcess_SetVoiceTimer(float a_value);
};

void Object_140e485c0::AIProcess_SetVoiceTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e485c0

// @f4 0x140e485d0
// AIProcess::GetVoiceTimer   aiprocess_high.cpp:10595
namespace f4m_140e485e0 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset3F0(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[252];
    }
    return 0.0f;
}
}   // namespace f4m_140e485e0

// @f4 0x140e485f0
// AIProcess::SetHitReactionTimer   aiprocess_high.cpp:1989
namespace f4m_140e48600 {
// AIProcess_SetHitReactionTimer: sets the float at +0x540 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e48600 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    float    value;  // 540
};

struct Object_140e48600 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e48600* inner;  // 10

    void AIProcess_SetHitReactionTimer(float a_value);
};

void Object_140e48600::AIProcess_SetHitReactionTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e48600

// @f4 0x140e48610
// AIProcess::GetHitReactionTimer   aiprocess_high.cpp:1983
namespace f4m_140e48620 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset540(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[336];
    }
    return 0.0f;
}
}   // namespace f4m_140e48620

// @f4 0x140e48630
// AIProcess::GetSkippedLastUpdate   aiprocess_high.cpp:10658
namespace f4m_140e48640 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset56E(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1390]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e48640

// @f4 0x140e48650
// AIProcess::SetSkippedLastUpdate   aiprocess_high.cpp:10663
namespace f4m_140e48660 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetSkippedLastUpdate(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x56e] = v; }
}   // namespace f4m_140e48660

// @f4 0x140e48670
// AIProcess::QueuePlayerActivation   aiprocess_high.cpp:3999
namespace f4m_140e48680 {
// Sets a flag and optionally copies a dword value from a source structure.
// src: reasoned name
void SetFlagAndCopyValue_140e48680(void* pThis, unsigned char flag, void* pSrc)
{
    void* pTarget = *(void**)((char*)pThis + 0x10);
    if (pTarget == 0)
    {
        return;
    }

    if (pSrc != 0)
    {
        *(uint32_t*)((char*)pTarget + 0x340) = *(uint32_t*)((char*)pSrc + 0x14);
    }

    *(unsigned char*)((char*)*(void**)((char*)pThis + 0x10) + 0x582) = flag;
    *(unsigned char*)((char*)*(void**)((char*)pThis + 0x10) + 0x583) = 1;
}
}   // namespace f4m_140e48680

// @f4 0x140e486b0
// AIProcess::QPlayerActivationQueued   aiprocess_high.cpp:4011
namespace f4m_140e486c0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x583.  src: reasoned name
struct Part {
    char unknown000[0x583];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool AIProcess_QPlayerActivationQueued() const;
};

// The part's value, or the default when there is no part.
bool Owner::AIProcess_QPlayerActivationQueued() const
{
    return part ? part->flag : false;
}
}   // namespace f4m_140e486c0

// @f4 0x140e486d0
// AIProcess::GetAnimationSequencer   aiprocess_high.cpp:10624
namespace f4m_140e486e0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x90.  src: reasoned name
struct Part {
    char unknown000[0x90];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* AIProcess_GetAnimationSequencer() const;
};

// The part's member, or the default when there is no part.
Member* Owner::AIProcess_GetAnimationSequencer() const
{
    return part ? &part->member : 0;
}
}   // namespace f4m_140e486e0

// @f4 0x140e488a0
// AIProcess::SetMaxAlpha   aiprocess_high.cpp:10648
namespace f4m_140e488b0 {
// src: PDB 1.10.155
struct MiddleLowProcessData;
// src: PDB 1.10.155
struct MiddleHighProcessData;

// src: PDB 1.10.155
struct HighProcessData
{
    char pad[0x374];
    float fMaxAlpha;
};

// src: PDB 1.10.155
struct AIProcess
{
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// AIProcess::SetMaxAlpha  // src: PDB 1.10.155
void AIProcess_SetMaxAlpha(AIProcess* process, float afAlpha)
{
    HighProcessData* pHigh = process->pHigh;
    if (pHigh != nullptr)
        pHigh->fMaxAlpha = afAlpha;
}
}   // namespace f4m_140e488b0

// @f4 0x140e488c0
// AIProcess::QMaxAlpha   aiprocess_high.cpp:10653
namespace f4m_140e488d0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x374.  src: reasoned name
struct Part {
    char unknown000[0x374];
    float value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    float AIProcess_QMaxAlpha() const;
};

// The part's value, or the default when there is no part.
float Owner::AIProcess_QMaxAlpha() const
{
    return part ? part->value : 1.0f;
}
}   // namespace f4m_140e488d0

// @f4 0x140e488f0
// AIProcess::GetPlayerActivated   aiprocess_high.cpp:2940
namespace f4m_140e48900 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x593.  src: reasoned name
struct Part {
    char unknown000[0x593];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool AIProcess_GetPlayerActivated() const;
};

// The part's value, or the default when there is no part.
bool Owner::AIProcess_GetPlayerActivated() const
{
    return part ? part->flag : false;
}
}   // namespace f4m_140e48900

// @f4 0x140e48910
// AIProcess::SetPlayerActivated   aiprocess_high.cpp:2951
namespace f4m_140e48920 {
struct HighProcessData
{
    uint8_t& StatusFlag()
    {
        const size_t statusFlagOffset = 0x593;
        return reinterpret_cast<uint8_t*>(this)[statusFlagOffset];
    }
};

struct ActorProcess
{
    void* processDispatch;
    void* middleProcess;
    HighProcessData* highProcess;

    void AIProcess_SetPlayerActivated(uint8_t status);
};

void ActorProcess::AIProcess_SetPlayerActivated(uint8_t status)
{
    HighProcessData* process = highProcess;
    if (process)
        process->StatusFlag() = status;
}
}   // namespace f4m_140e48920

// @f4 0x140e48930
// AIProcess::SetDesiredPathingData   aiprocess_high.cpp:10670
namespace f4m_140e48940 {
struct Point3_140e48940
{
    float x;
    float y;
    float z;
};

struct Source_140e48940
{
    int32_t mode;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    Point3_140e48940 p0;
    uint32_t pad0;
    Point3_140e48940 p1;
    uint32_t pad1;
    Point3_140e48940 p2;
    uint32_t pad2;
    Point3_140e48940 p3;
    uint32_t pad3;
    Point3_140e48940 p4;
    uint32_t pad4;
    Point3_140e48940 p5;
    uint32_t unk6c;
    uint32_t unk70;
    uint32_t unk74;
    uint32_t unk78;
    uint32_t unk7c;
    uint32_t unk80;
    uint32_t unk84;
    uint32_t unk88;
    uint32_t unk8c;
    uint32_t unk90;
    uint32_t unk94;
    uint32_t unk98;
    uint32_t unk9c;
    uint32_t unka0;
    uint32_t unka4;
    uint32_t unka8;
    uint32_t unkac;
    uint32_t unkb0;
    uint32_t unkb4;
    uint32_t unkb8;
    uint32_t unkbc;
    uint32_t unkc0;
    uint32_t unkc4;
    uint32_t unkc8;
    uint32_t unkcc;
    uint32_t unkd0;
    uint32_t unkd4;
    uint32_t unkd8;
    uint32_t unkdc;
    uint8_t flag;
};

struct Target_140e48940
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6c;
    uint32_t unk70;
    uint32_t unk74;
    uint32_t unk78;
    uint32_t unk7c;
    uint32_t unk80;
    uint32_t unk84;
    uint32_t unk88;
    uint32_t unk8c;
    uint32_t unk90;
    uint32_t unk94;
    uint32_t unk98;
    uint32_t unk9c;
    uint32_t unka0;
    uint32_t unka4;
    uint32_t unka8;
    uint32_t unkac;
    uint32_t unkb0;
    uint32_t unkb4;
    uint32_t unkb8;
    uint32_t unkbc;
    uint32_t unkc0;
    uint32_t unkc4;
    Point3_140e48940 p0;
    Point3_140e48940 p1;
    Point3_140e48940 p2;
    Point3_140e48940 p3;
    Point3_140e48940 p4;
    Point3_140e48940 p5;
    uint32_t unk110;
    uint32_t unk114;
    uint32_t unk118;
    uint32_t unk11c;
    uint32_t unk120;
    uint32_t unk124;
    uint32_t unk128;
    uint32_t unk12c;
    uint32_t unk130;
    uint32_t unk134;
    uint32_t unk138;
    uint32_t unk13c;
    uint32_t unk140;
    uint32_t unk144;
    uint32_t unk148;
    uint32_t unk14c;
    uint32_t unk150;
    uint32_t unk154;
    uint32_t unk158;
    uint32_t unk15c;
    uint32_t unk160;
    uint32_t unk164;
    uint32_t unk168;
    uint32_t unk16c;
    uint32_t unk170;
    uint32_t unk174;
    uint32_t unk178;
    uint32_t unk17c;
    uint32_t unk180;
    uint32_t unk184;
    uint32_t unk188;
    uint32_t unk18c;
    uint32_t unk190;
    uint32_t unk194;
    uint32_t unk198;
    uint32_t unk19c;
    uint32_t unk1a0;
    uint32_t unk1a4;
    uint32_t unk1a8;
    uint32_t unk1ac;
    uint32_t unk1b0;
    uint32_t unk1b4;
    uint32_t unk1b8;
    uint32_t unk1bc;
    uint32_t unk1c0;
    uint32_t unk1c4;
    uint32_t unk1c8;
    uint32_t unk1cc;
    uint32_t unk1d0;
    uint32_t unk1d4;
    uint32_t unk1d8;
    uint32_t unk1dc;
    uint32_t unk1e0;
    uint32_t unk1e4;
    uint32_t unk1e8;
    uint32_t unk1ec;
    uint32_t unk1f0;
    uint32_t unk1f4;
    uint32_t unk1f8;
    uint32_t unk1fc;
    uint32_t unk200;
    uint32_t unk204;
    uint32_t unk208;
    uint32_t unk20c;
    uint32_t unk210;
    uint32_t unk214;
    uint32_t unk218;
    uint32_t unk21c;
    uint32_t unk220;
    uint32_t unk224;
    uint32_t unk228;
    uint32_t unk22c;
    uint32_t unk230;
    uint32_t unk234;
    uint32_t unk238;
    uint32_t unk23c;
    uint32_t unk240;
    uint32_t unk244;
    uint32_t unk248;
    uint32_t unk24c;
    uint32_t unk250;
    uint32_t unk254;
    uint32_t unk258;
    uint32_t unk25c;
    uint32_t unk260;
    uint32_t unk264;
    uint32_t unk268;
    uint32_t unk26c;
    uint32_t unk270;
    uint32_t unk274;
    uint32_t unk278;
    uint32_t unk27c;
    uint32_t unk280;
    uint32_t unk284;
    uint32_t unk288;
    uint32_t unk28c;
    uint32_t unk290;
    uint32_t unk294;
    uint32_t unk298;
    uint32_t unk29c;
    uint32_t unk2a0;
    uint32_t unk2a4;
    uint32_t unk2a8;
    uint32_t unk2ac;
    uint32_t unk2b0;
    uint32_t unk2b4;
    uint32_t unk2b8;
    uint32_t unk2bc;
    uint32_t unk2c0;
    uint32_t unk2c4;
    uint32_t unk2c8;
    uint32_t unk2cc;
    uint32_t unk2d0;
    uint32_t unk2d4;
    uint32_t unk2d8;
    uint32_t unk2dc;
    uint32_t unk2e0;
    uint32_t unk2e4;
    uint32_t unk2e8;
    uint32_t unk2ec;
    uint32_t unk2f0;
    uint32_t unk2f4;
    uint32_t unk2f8;
    uint32_t unk2fc;
    uint32_t unk300;
    uint32_t unk304;
    uint32_t unk308;
    uint32_t unk30c;
    uint32_t unk310;
    uint32_t unk314;
    uint32_t unk318;
    uint32_t unk31c;
    uint32_t unk320;
    uint32_t unk324;
    uint32_t unk328;
    uint32_t unk32c;
    uint32_t unk330;
    uint32_t unk334;
    uint32_t unk338;
    uint32_t unk33c;
    uint32_t unk340;
    uint32_t unk344;
    uint32_t unk348;
    uint32_t unk34c;
    uint32_t unk350;
    uint32_t unk354;
    uint32_t unk358;
    uint32_t unk35c;
    uint32_t unk360;
    uint32_t unk364;
    uint32_t unk368;
    uint32_t unk36c;
    uint32_t unk370;
    uint32_t unk374;
    uint32_t unk378;
    uint32_t unk37c;
    uint32_t unk380;
    uint32_t unk384;
    uint32_t unk388;
    uint32_t unk38c;
    uint32_t unk390;
    uint32_t unk394;
    uint32_t unk398;
    uint32_t unk39c;
    uint32_t unk3a0;
    uint32_t unk3a4;
    uint32_t unk3a8;
    uint32_t unk3ac;
    uint32_t unk3b0;
    uint32_t unk3b4;
    uint32_t unk3b8;
    uint32_t unk3bc;
    uint32_t unk3c0;
    uint32_t unk3c4;
    uint32_t unk3c8;
    uint32_t unk3cc;
    uint32_t unk3d0;
    uint32_t unk3d4;
    uint32_t unk3d8;
    uint32_t unk3dc;
    uint32_t unk3e0;
    uint32_t unk3e4;
    uint32_t unk3e8;
    uint32_t unk3ec;
    uint32_t unk3f0;
    uint32_t unk3f4;
    uint32_t unk3f8;
    uint32_t unk3fc;
    uint32_t unk400;
    uint32_t unk404;
    uint32_t unk408;
    uint32_t unk40c;
    uint32_t unk410;
    uint32_t unk414;
    uint32_t unk418;
    uint32_t unk41c;
    uint32_t unk420;
    uint32_t unk424;
    uint32_t unk428;
    uint32_t unk42c;
    uint32_t unk430;
    uint32_t unk434;
    uint32_t unk438;
    uint32_t unk43c;
    uint32_t unk440;
    uint32_t unk444;
    uint32_t unk448;
    uint32_t unk44c;
    uint32_t unk450;
    uint32_t unk454;
    uint32_t unk458;
    uint32_t unk45c;
    uint32_t unk460;
    uint32_t unk464;
    uint32_t unk468;
    uint32_t unk46c;
    uint32_t unk470;
    uint32_t unk474;
    uint32_t unk478;
    uint32_t unk47c;
    uint32_t unk480;
    uint32_t unk484;
    uint32_t unk488;
    uint32_t unk48c;
    uint32_t unk490;
    uint32_t unk494;
    uint32_t unk498;
    uint32_t unk49c;
    uint32_t unk4a0;
    uint32_t unk4a4;
    uint32_t unk4a8;
    uint32_t unk4ac;
    uint32_t unk4b0;
    uint32_t unk4b4;
    uint32_t unk4b8;
    uint32_t unk4bc;
    uint32_t unk4c0;
    uint32_t unk4c4;
    uint32_t unk4c8;
    uint32_t unk4cc;
    uint32_t unk4d0;
    uint32_t unk4d4;
    uint32_t unk4d8;
    uint32_t unk4dc;
    uint32_t unk4e0;
    uint32_t unk4e4;
    uint32_t unk4e8;
    uint32_t unk4ec;
    uint32_t unk4f0;
    uint32_t unk4f4;
    uint32_t unk4f8;
    uint32_t unk4fc;
    uint32_t unk500;
    uint32_t unk504;
    uint32_t unk508;
    uint32_t unk50c;
    uint32_t unk510;
    uint32_t unk514;
    uint32_t unk518;
    uint32_t unk51c;
    uint32_t unk520;
    uint32_t unk524;
    uint32_t unk528;
    uint32_t unk52c;
    uint32_t unk530;
    uint32_t unk534;
    uint32_t unk538;
    uint32_t unk53c;
    uint32_t unk540;
    uint32_t unk544;
    uint32_t unk548;
    uint32_t unk54c;
    uint32_t unk550;
    uint32_t unk554;
    uint32_t unk558;
    uint32_t unk55c;
    uint32_t unk560;
    uint32_t unk564;
    uint32_t unk568;
    uint32_t unk56c;
    uint32_t unk570;
    uint32_t unk574;
    uint32_t unk578;
    uint32_t unk57c;
    uint32_t unk580;
    uint32_t unk584;
    uint32_t unk588;
    uint32_t unk58c;
    uint32_t unk590;
    uint32_t unk594;
    uint32_t unk598;
    uint8_t unk59c;
    uint8_t unk59d;
    uint8_t unk59e;
    uint8_t flag;
};

struct Owner_140e48940
{
    uint64_t unk00;
    uint64_t unk08;
    Target_140e48940* target;
};

void MovementLargeDelta_GenerateIdleSelectionEnums(Source_140e48940*, void*);
void MovementLargeDelta_IdleSelectionData_Clear(void*);

void AIProcess_SetDesiredPathingData(Owner_140e48940* owner, Source_140e48940* source)
{
    Target_140e48940* target = owner->target;
    if (target != nullptr)
    {
        owner->target->p0 = source->p0;
        owner->target->p1 = source->p1;
        owner->target->p2 = source->p2;
        owner->target->p3 = source->p3;
        owner->target->p4 = source->p4;
        owner->target->p5 = source->p5;
        owner->target->flag = source->flag;
        if (source->mode != -1)
            MovementLargeDelta_GenerateIdleSelectionEnums(source, (uint8_t*)owner->target + 0x110);
        else
            MovementLargeDelta_IdleSelectionData_Clear((uint8_t*)owner->target + 0x110);
    }
}
}   // namespace f4m_140e48940

// @f4 0x140e48a40
// AIProcess::SetDesiredPathingDataFromMovementController   aiprocess_high.cpp:10692
namespace f4m_140e48a50 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; return *this; }
    NiPoint3 operator-(const NiPoint3& p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
    NiPoint3& operator*=(float f) { x *= f; y *= f; z *= f; return *this; }
};

extern NiPoint3 NiPoint3_ZERO;
extern char IMovementQueryDesiredDeltas_TypeString;

namespace MovementUtils {
    void ComputeDirectionFromEulerAngles(const NiPoint3& aAngles, NiPoint3& arOutDirection);
}

class IMovementPathingInterface {
public:
    virtual ~IMovementPathingInterface();
    virtual float GetSpeed() const;
    virtual void GetDesiredAngles(NiPoint3& arAngles) const;
    virtual void GetLocation(NiPoint3& arLocation) const;
};

struct BSTSmartPointerIntrusiveRefCount;

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void v1();
    virtual void v2();
    virtual void* QueryInterface(const void* apID) const;
};

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* pObject;
    operator bool() const { return pObject != 0; }
    T* operator->() const { return pObject; }
};

class IMovementState {
public:
    virtual ~IMovementState();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual float GetMovementSpeed() const;
    virtual void v6();
    virtual void v7();
    virtual void GetDesiredLocation(NiPoint3& arLocation) const;
    virtual void GetEulerAngles(NiPoint3& arAngles) const;
};

class ActorBase {
public:
    virtual ~ActorBase();
    char pad[0x120];
};

class Actor : public ActorBase, public IMovementState {
public:
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
};

struct HighProcessData {
    char pad00[0xc8];
    NiPoint3 DesiredMovementDirection;
    NiPoint3 DesiredLocation;
    NiPoint3 PathingVelocity;
    NiPoint3 PathingLocation;
    NiPoint3 PathingDirection;
    NiPoint3 PathingDesiredLocation;
    char pad110[0x59f - 0x110];
    bool bPathingDataDirty;
};

class AIProcess {
public:
    void* pMiddleLow;
    void* pMiddleHigh;
    HighProcessData* pHigh;
    void SetDesiredPathingDataFromMovementController(const Actor& arActor);
};

// src: PC_PDB_2019 0x140e48a50
void AIProcess::SetDesiredPathingDataFromMovementController(const Actor& arActor)
{
    if (pHigh && arActor.QMovementControllerNPC()) {
        IMovementPathingInterface* pPathing = static_cast<IMovementPathingInterface*>(
            arActor.QMovementControllerNPC()->QueryInterface(&IMovementQueryDesiredDeltas_TypeString));
        if (pPathing) {
            NiPoint3 movementEuler;
            arActor.GetEulerAngles(movementEuler);
            MovementUtils::ComputeDirectionFromEulerAngles(movementEuler, pHigh->DesiredMovementDirection);
            pHigh->DesiredMovementDirection *= arActor.GetMovementSpeed();
            arActor.GetDesiredLocation(pHigh->DesiredLocation);
            pHigh->PathingVelocity = NiPoint3_ZERO;
            pPathing->GetLocation(pHigh->PathingLocation);
            NiPoint3 desiredMovementAngle;
            pPathing->GetDesiredAngles(desiredMovementAngle);
            MovementUtils::ComputeDirectionFromEulerAngles(desiredMovementAngle - pHigh->PathingLocation, pHigh->PathingDirection);
            pHigh->PathingDirection *= pPathing->GetSpeed();
            arActor.GetDesiredLocation(pHigh->PathingDesiredLocation);
            pHigh->bPathingDataDirty = false;
        }
    }
}
}   // namespace f4m_140e48a50

// @f4 0x140e48c20
// AIProcess::ClearDesiredPathingData   aiprocess_high.cpp:10729
namespace f4m_140e48c30 {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
};

extern const NiPoint3 NiPoint3_ZERO;

struct MiddleHighProcessData {
    uint8_t unk00[0xC8];
    NiPoint3 unkC8;
    NiPoint3 unkD4;
    NiPoint3 unkE0;
    NiPoint3 unkEC;
    NiPoint3 unkF8;
    NiPoint3 unk104;
    uint8_t unk110[0x48F];
    uint8_t unk59F;
};

class AIProcess {
public:
    uint8_t unk00[0x10];
    MiddleHighProcessData* middleHigh;

    void ClearDesiredPathingData();
};

void AIProcess::ClearDesiredPathingData() {
    if (middleHigh) {
        middleHigh->unkC8 = NiPoint3_ZERO;
        middleHigh->unkD4 = NiPoint3_ZERO;
        middleHigh->unkE0 = NiPoint3_ZERO;
        middleHigh->unkEC = NiPoint3_ZERO;
        middleHigh->unkF8 = NiPoint3_ZERO;
        middleHigh->unk104 = NiPoint3_ZERO;
        middleHigh->unk59F = 0;
    }
}
}   // namespace f4m_140e48c30

// @f4 0x140e48d80
// AIProcess::QPathingCurrentMovementSpeed   aiprocess_high.cpp:10744
namespace f4m_140e48d90 {
// AIProcess::QPathingCurrentMovementSpeed  // src: PDB 1.10.155

struct HighProcessData
{
    char pad[0xc8];
    NiPoint3 PathingCurrentMovementSpeed;
};

struct AIProcess
{
    void* pMiddleLow;
    void* pMiddleHigh;
    HighProcessData* pHigh;
};

extern unsigned char NiPoint3_ZERO[];

const NiPoint3* AIProcess_QPathingCurrentMovementSpeed(AIProcess* apThis)
{
    HighProcessData* pHigh = apThis->pHigh;
    if (pHigh != nullptr)
        return &pHigh->PathingCurrentMovementSpeed;
    return (const NiPoint3*)NiPoint3_ZERO;
}
}   // namespace f4m_140e48d90

// @f4 0x140e48da0
// AIProcess::QPathingCurrentRotationSpeed   aiprocess_high.cpp:10748
namespace f4m_140e48db0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member NiPoint3_ZERO;

// The part's member at +0xd4.  src: reasoned name
struct Part {
    char unknown000[0xd4];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* AIProcess_QPathingCurrentRotationSpeed() const;
};

// The part's member, or the default when there is no part.
Member* Owner::AIProcess_QPathingCurrentRotationSpeed() const
{
    return part ? &part->member : &NiPoint3_ZERO;
}
}   // namespace f4m_140e48db0

// @f4 0x140e48dc0
// AIProcess::QPathingDesiredPosition   aiprocess_high.cpp:10752
namespace f4m_140e48dd0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member NiPoint3_ZERO;

// The part's member at +0xe0.  src: reasoned name
struct Part {
    char unknown000[0xe0];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* AIProcess_QPathingDesiredPosition() const;
};

// The part's member, or the default when there is no part.
Member* Owner::AIProcess_QPathingDesiredPosition() const
{
    return part ? &part->member : &NiPoint3_ZERO;
}
}   // namespace f4m_140e48dd0

// @f4 0x140e48de0
// AIProcess::QPathingDesiredOrientation   aiprocess_high.cpp:10756
namespace f4m_140e48df0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member NiPoint3_ZERO;

// The part's member at +0xec.  src: reasoned name
struct Part {
    char unknown000[0xec];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* AIProcess_QPathingDesiredOrientation() const;
};

// The part's member, or the default when there is no part.
Member* Owner::AIProcess_QPathingDesiredOrientation() const
{
    return part ? &part->member : &NiPoint3_ZERO;
}
}   // namespace f4m_140e48df0

// @f4 0x140e48e00
// AIProcess::QPathingDesiredMovementSpeed   aiprocess_high.cpp:10760
namespace f4m_140e48e10 {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member NiPoint3_ZERO;

// The part's member at +0xf8.  src: reasoned name
struct Part {
    char unknown000[0xf8];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* AIProcess_QPathingDesiredMovementSpeed() const;
};

// The part's member, or the default when there is no part.
Member* Owner::AIProcess_QPathingDesiredMovementSpeed() const
{
    return part ? &part->member : &NiPoint3_ZERO;
}
}   // namespace f4m_140e48e10

// @f4 0x140e48e20
// AIProcess::QPathingDesiredRotationSpeed   aiprocess_high.cpp:10764
namespace f4m_140e48e30 {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member NiPoint3_ZERO;

// The part's member at +0x104.  src: reasoned name
struct Part {
    char unknown000[0x104];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* AIProcess_QPathingDesiredRotationSpeed() const;
};

// The part's member, or the default when there is no part.
Member* Owner::AIProcess_QPathingDesiredRotationSpeed() const
{
    return part ? &part->member : &NiPoint3_ZERO;
}
}   // namespace f4m_140e48e30

// @f4 0x140e48e40
// AIProcess::QPathingIdleSelectionEnums   aiprocess_high.cpp:10768
namespace f4m_140e48e50 {
struct Sub_140e48e50 {
    uint8_t unk000[0x110];
    uint32_t unk110;
    uint32_t unk114;
    uint32_t unk118;
    uint32_t unk11c;
};

struct Obj_140e48e50 {
    uint64_t unk00;
    uint64_t unk08;
    Sub_140e48e50* unk10;
};

extern "C" bool AIProcess_QPathingIdleSelectionEnums(Obj_140e48e50* self, uint32_t* out)
{
    Sub_140e48e50* sub = self->unk10;
    bool result = sub != nullptr;
    if (sub != nullptr) {
        out[0] = sub->unk110;
        out[1] = sub->unk114;
        out[2] = sub->unk118;
        out[3] = sub->unk11c;
    }
    return result;
}
}   // namespace f4m_140e48e50

// @f4 0x140e48e80
// AIProcess::GetPathingRequestedQuickTurn   aiprocess_high.cpp:10777
namespace f4m_140e48e90 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset59F(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1439]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e48e90

// @f4 0x140e49220
// AIProcess::ClearCachedPathingLocation   aiprocess_high.cpp:17334
namespace f4m_140e49230 {
// AIProcess_ClearCachedPathingLocation: 142 bytes.

struct UnkSettings278 {
    float unk00;
    float unk04;
    float unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint16_t unk28;
    uint8_t unk2A;
    uint8_t unk2B;
    uint32_t unk2C;
};

void* BSPathingLocation_ctor(UnkSettings278* self);
void* BSPathingLocation_op_assign(UnkSettings278* self, const UnkSettings278* source);
void BSPathingLocation_dtor(UnkSettings278* self);

struct Outer140e49230 {
    void* unk00;
    void* unk08;
    void* inner10;
};

void AIProcess_ClearCachedPathingLocation(Outer140e49230* self)
{
    char* lock = (char*)self->inner10;
    if (lock == 0) {
        return;
    }

    lock += 0x2B0;
    ((BSSpinLock*)lock)->Lock(0);

    UnkSettings278 temp;
    BSPathingLocation_op_assign((UnkSettings278*)((char*)self->inner10 + 0x278),
                  (UnkSettings278*)BSPathingLocation_ctor(&temp));
    BSPathingLocation_dtor(&temp);

    *(void**)((char*)self->inner10 + 0x2A8) = 0;

    if (lock != 0) {
        ((BSSpinLock*)lock)->Unlock();
    }
}
}   // namespace f4m_140e49230

// @f4 0x140e492c0
// AIProcess::GetApproachingAutoTeleportDoor   aiprocess_high.cpp:18742
namespace f4m_140e492d0 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset57F(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1407]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e492d0

// @f4 0x140e492e0
// AIProcess::SetApproachingAutoTeleportDoor   aiprocess_high.cpp:18749
namespace f4m_140e492f0 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetApproachingAutoTeleportDoor(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x57f] = v; }
}   // namespace f4m_140e492f0

// @f4 0x140e49300
// AIProcess::GetMovementOutputData   aiprocess_high.cpp:18756
namespace f4m_140e49310 {
class __declspec(align(16)) NiPoint3A:public NiPoint3 {public:NiPoint3A& operator=(const NiPoint3A& other){_mm_store_ps(&x,_mm_load_ps(&other.x));return *this;}};
struct MovementData {
    NiPoint3A MovementRotation;
    NiPoint3A RotationSpeed;
    float fMovementSpeed;
    MovementData& operator=(const MovementData& other){MovementRotation=other.MovementRotation;RotationSpeed=other.RotationSpeed;fMovementSpeed=other.fMovementSpeed;return *this;}
};
struct MovementTweenerOutputData {
    NiPoint3 Velocity;
    NiPoint3 RotationSpeed;
    MovementTweenerOutputData& operator=(const MovementTweenerOutputData& other){Velocity=other.Velocity;RotationSpeed=other.RotationSpeed;return *this;}
};
struct ActorMovementData {MovementData HandlerData;MovementTweenerOutputData TweenerData;};
class MiddleLowProcessData;class MiddleHighProcessData;
class HighProcessData {
public:const ActorMovementData& GetMovementOutput()const {return *reinterpret_cast<const ActorMovementData*>(reinterpret_cast<const char*>(this)+288);}
};
class AIProcess {
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
public:bool GetMovementOutputData(ActorMovementData& arOutOutputData)const;
};
// src: PC_PDB_2019 0x140e49310
bool AIProcess::GetMovementOutputData(ActorMovementData& arOutOutputData)const {
    bool available=pHigh!=0;
    if(available)arOutOutputData=pHigh->GetMovementOutput();
    return available;
}
static_assert(sizeof(MovementData)==48,"Movement handler layout");
static_assert(sizeof(ActorMovementData)==80,"Actor movement layout");
}   // namespace f4m_140e49310

// @f4 0x140e49380
// AIProcess::SetMovementOutputData   aiprocess_high.cpp:18765
namespace f4m_140e49390 {
void AIProcess_SetMovementOutputData(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value1 == 0) {
        return;
    }
    const __m128 value2 = _mm_load_ps(reinterpret_cast<const float*>(arg2));
    _mm_store_ps(reinterpret_cast<float*>(value1 + 0x120), value2);
    const __m128 value4 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(value1 + 0x130), value4);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(value1 + 0x140) = value6;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg2 + 0x30);
    *reinterpret_cast<uint32_t*>(value1 + 0x150) = value8;
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(arg2 + 0x34);
    *reinterpret_cast<uint32_t*>(value1 + 0x154) = value10;
    const uint32_t value12 = *reinterpret_cast<const uint32_t*>(arg2 + 0x38);
    *reinterpret_cast<uint32_t*>(value1 + 0x158) = value12;
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(arg2 + 0x3c);
    *reinterpret_cast<uint32_t*>(value1 + 0x15c) = value14;
    const uint32_t value16 = *reinterpret_cast<const uint32_t*>(arg2 + 0x40);
    *reinterpret_cast<uint32_t*>(value1 + 0x160) = value16;
    const uint32_t value18 = *reinterpret_cast<const uint32_t*>(arg2 + 0x44);
    *reinterpret_cast<uint32_t*>(value1 + 0x164) = value18;
    return;
}
}   // namespace f4m_140e49390

// @f4 0x140e493f0
// AIProcess::NotifyGunStateChanged   aiprocess_high.cpp:17467
namespace f4m_140e49400 {
struct FUN_140e49400_Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

extern "C" float AITimer_fTimer;

extern "C" void AIProcess_NotifyGunStateChanged(FUN_140e49400_Object* self)
{
    uint64_t rdx_val = self->unk10;

    if (rdx_val != 0)
    {
        float val = AITimer_fTimer;
        uint32_t* target = (uint32_t*)rdx_val;
        target[0x18 / 4] = *(uint32_t*)&val;
    }
}
}   // namespace f4m_140e49400

// @f4 0x140e49420
// AIProcess::GetTalkIdle   aiprocess_high.cpp:18772
namespace f4m_140e49430 {
// The part's value at +0x418.  src: reasoned name
struct Part {
    char unknown000[0x418];
    void* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* AIProcess_GetTalkIdle() const;
};

// The part's value, or null when there is no part.
void* Owner::AIProcess_GetTalkIdle() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140e49430

// @f4 0x140e49440
// AIProcess::SetTalkIdle   aiprocess_high.cpp:18779
namespace f4m_140e49450 {
class DispatchInterface140e49450_2d {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

void AIProcess_SetTalkIdle(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value131 == 0)) {
        const uint64_t value251 = *reinterpret_cast<const uint64_t*>(value131 + 0x418);
        if (!(value251 == 0)) {
            const uint64_t value371 = *reinterpret_cast<const uint64_t*>(value251);
            reinterpret_cast<DispatchInterface140e49450_2d*>(value251)->Invoke(1);
        }
        const uint64_t value471 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint64_t*>(value471 + 0x418) = arg2;
    }
}
}   // namespace f4m_140e49450

// @f4 0x140e49500
// AIProcess::SetEyeTrackingState   aiprocess_high.cpp:18793
namespace f4m_140e49510 {
extern "C" void* AIProcess_GetFaceAnimationData(void* self, void* a);
extern "C" void SetupEyeTrackingTarget_f(void* self, void* a, uint32_t b, void* c);
extern "C" void EyeTrackingService_RemoveEyeTarget(void* a, void* b);
extern "C" uint32_t EyeTrackingService_uiInvalidEyeHandleC;
extern "C" uint8_t DAT_145ac7500[];

struct Cls_140e49510 {
    uint8_t unk00[0x10];
    uint8_t* unk10;
};

extern "C" void AIProcess_SetEyeTrackingState(Cls_140e49510* self, bool flag, void* arg)
{
    if (flag) {
        if (arg == nullptr) {
            return;
        }
        uint8_t* p = self->unk10;
        if (p == nullptr) {
            return;
        }
        if (*reinterpret_cast<uint32_t*>(p + 0x26c) != EyeTrackingService_uiInvalidEyeHandleC) {
            return;
        }
        void* r = AIProcess_GetFaceAnimationData(self, arg);
        SetupEyeTrackingTarget_f(self->unk10, arg, 0, r);
        return;
    }
    uint8_t* p = self->unk10;
    if (p == nullptr) {
        return;
    }
    uint32_t* slot = reinterpret_cast<uint32_t*>(p + 0x26c);
    if (*slot == EyeTrackingService_uiInvalidEyeHandleC) {
        return;
    }
    EyeTrackingService_RemoveEyeTarget(slot, DAT_145ac7500);
    *reinterpret_cast<uint32_t*>(self->unk10 + 0x26c) = EyeTrackingService_uiInvalidEyeHandleC;
}
}   // namespace f4m_140e49510

// @f4 0x140e495c0
// AIProcess::PlayVoiceFile   aiprocess_high.cpp:18819
namespace f4m_140e495d0 {

class BGSKeyword;
class BGSSoundOutput;
class BGSSoundDescriptorForm;
class TESIdleForm;
class LipSynchAnim;

// An interned string compared case-sensitively.
class BSFixedStringCS
{
public:
    unsigned int QLength() const;
    void* pData;
};


class BSSoundHandle
{
public:
    unsigned int uiID;
    bool bAssumeSuccess;
    int eState;
};

// One line of dialogue: its text, the face animation it uses and its voice file.
class DialogueResponse
{
public:
    BSFixedStringCS cText;                  // 00
    BGSKeyword* pAnimFaceArchType;          // 08
    unsigned short uiPercent;               // 10
    BSFixedString strVoice;                 // 18
    TESIdleForm* pSpeakerIdle;              // 20
    TESIdleForm* pListenIdle;               // 28
    BGSSoundDescriptorForm* pVoiceSound;    // 30
    bool bUseEmotion;                       // 38
    bool bSoundLip;                         // 39
    bool bEndonSceneEnd;                    // 3a
};

struct DialogueItem
{
    char pad00[0x20];
    void* pTopic;   // 20
};

// The high-process data the voice code touches.
struct HighProcessData
{
    char pad000[0x26c];
    unsigned int uiEyeTrackingID;       // 26c
    char pad270[0x158];
    float fVoiceTimer;                  // 3c8
    BSSoundHandle VoiceHandle;          // 3cc
    char pad3d8[0x60];
    DialogueItem* pSayToDialogueItem;   // 438
    char pad440[0x12c];
    bool bSayToPending;                 // 56c
    char pad56d[3];
    bool bVoicePlaying;                 // 570
};

// The process data the voice code reads (layout as in AIProcess.h; declared here for the member function).
class AIProcess
{
public:
    void PlayVoiceFile(DialogueResponse* apResponse, Actor* apActor, BGSSoundOutput* apOutputModel, bool abPCapcall);

    void* pMiddleLow;          // 00
    void* pMiddleHigh;         // 08
    HighProcessData* pHigh;    // 10
    char pad18[0xd0];
};

extern SettingT<INISettingCollection> bBackgroundLoadLipFiles;
extern SettingT<GameSettingCollection> fEyeHoldTimeDuringSpeaking;

namespace EyeTrackingService
{
    void TrackTargetFor(unsigned int auiID, float afDuration);
}

const char* BSFixedString_QString(const BSFixedString* apString);   // BSFixedString::QString
const LipSynchAnim* GetLipAnim_Util_f(HighProcessData& arHigh);   // GetLipAnim_Util, file-local
bool AIProcess_GetWaitingforLipFile(const AIProcess* apProcess);               // AIProcess::GetWaitingforLipFile

float Actor_SpeakSoundFunction(Actor* apActor, const char* apSound, BSSoundHandle& arHandle, BGSKeyword* apKeyword, int aiLength,
                               bool abAlways, BGSSoundOutput* apOutputModel, bool abBackgroundLoad, bool abSoundLip, bool abPCapcall);
void TESObjectREFR_SetSayToTopic(Actor* apActor, void* apTopic);
void TESObjectREFR_SetSayToTopicInfo(Actor* apActor, DialogueItem* apItem, BGSSoundOutput* apOutputModel, int aiFlags);

// src: PC_PDB_2019 0x140e495d0
// Starts the response's voice file on the actor and records its length; unless the player is speaking, also sets the
// actor's emotion flag, starts eye tracking once the lip file is ready and passes on any pending say-to topic.
void AIProcess::PlayVoiceFile(DialogueResponse* apResponse, Actor* apActor, BGSSoundOutput* apOutputModel, bool abPCapcall)
{
    if (!pHigh || !apResponse || !apActor)
        return;

    bool bBackgroundLoad = abPCapcall ? false : bBackgroundLoadLipFiles.uValue.b;
    bool bSoundLip = apResponse->bSoundLip;
    BGSKeyword* pKeyword = apResponse->pAnimFaceArchType;

    const char* pVoice = BSFixedString_QString(&apResponse->strVoice);
    int iLength = apResponse->cText.QLength();
    pHigh->fVoiceTimer = Actor_SpeakSoundFunction(apActor, pVoice, pHigh->VoiceHandle, pKeyword, iLength, true, apOutputModel, bBackgroundLoad, bSoundLip, abPCapcall);

    if (abPCapcall)
        return;

    unsigned int& uFlags = *reinterpret_cast<unsigned int*>(apActor->m_uFlags);
    if (apResponse->bUseEmotion)
        uFlags |= 0x20000000;
    else
        uFlags &= ~0x20000000;

    pHigh->bVoicePlaying = true;
    if (!GetLipAnim_Util_f(*pHigh) && AIProcess_GetWaitingforLipFile(this))
        return;

    EyeTrackingService::TrackTargetFor(pHigh->uiEyeTrackingID, fEyeHoldTimeDuringSpeaking.uValue.f);
    uFlags &= ~0x100;

    if (pHigh->bSayToPending)
    {
        if (pHigh->pSayToDialogueItem)
        {
            TESObjectREFR_SetSayToTopic(apActor, pHigh->pSayToDialogueItem->pTopic);
            TESObjectREFR_SetSayToTopicInfo(apActor, pHigh->pSayToDialogueItem, apOutputModel, 0);
        }
        pHigh->bSayToPending = false;
    }
}
}   // namespace f4m_140e495d0

// @f4 0x140e49f00
// AIProcess::ForceMountToLand   aiprocess_high.cpp:14740
namespace f4m_140e49f10 {
// src: PC_PDB_2019 0x140e49f10
// bool AIProcess::ForceMountToLand(Actor& arActor) (Game/AI/Process/AIProcess.cpp): an actor in combat is flagged
// to dismount instead; otherwise, when the running package is at its flying-mount procedure, the package is told to
// land and the call reports it.

class AIProcess;

// src: PC_PDB_2019 (TESPackage, reduced)
class TESPackage
{
public:
    char unk00[0x2A];
    unsigned short usPackFlags2;   // 2A
    char unk2C[0xC0 - 0x2C];
    int iPackageType;              // C0
};

// src: PC_PDB_2019 (Actor, reduced: the ActorState flags at +0x134, the process at +0x300)
class Actor
{
public:
    bool IsInActiveCombat() const;

    char unk000[0x134];
    unsigned int uiActorStateFlags;   // 134
    char unk138[0x300 - 0x138];
    AIProcess* pCurrentProcess;       // 300
};

// AIProcess::GetPackageThatIsRunning
TESPackage* AIProcess_GetPackageThatIsRunning(const AIProcess* apProcess);

// The procedure list of every package type (indexed by the procedure index).
extern int* Procedure_Action[];

class AIProcess
{
public:
    static bool ForceMountToLand(Actor& arActor);

    int GetProcedureIndexRunning() const;
};

bool AIProcess::ForceMountToLand(Actor& arActor)
{
    bool bLanding = false;
    if (arActor.IsInActiveCombat()) {
        arActor.uiActorStateFlags |= 0x20;
    } else {
        AIProcess* pProcess = arActor.pCurrentProcess;
        if (pProcess) {
            TESPackage* pPackage = AIProcess_GetPackageThatIsRunning(pProcess);
            if (pPackage) {
                int iType = pPackage->iPackageType;
                if (Procedure_Action[iType][pProcess->GetProcedureIndexRunning()] == 0x35) {
                    pPackage->usPackFlags2 |= 0x800;
                    bLanding = true;
                }
            }
        }
    }
    return bLanding;
}
}   // namespace f4m_140e49f10

// @f4 0x140e49fb0
// AIProcess::SetIdleChatterTimer   aiprocess_high.cpp:18874
namespace f4m_140e49fc0 {
// AIProcess_SetIdleChatterTimer: sets the float at +0x36C of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e49fc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint32_t unk368;  // 368
    float    value;  // 36C
};

struct Object_140e49fc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e49fc0* inner;  // 10

    void AIProcess_SetIdleChatterTimer(float a_value);
};

void Object_140e49fc0::AIProcess_SetIdleChatterTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e49fc0

// @f4 0x140e49fd0
// AIProcess::GetIdleChatterTimer   aiprocess_high.cpp:18881
namespace f4m_140e49fe0 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset36C(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[219];
    }
    return 0.0f;
}
}   // namespace f4m_140e49fe0

// @f4 0x140e49ff0
// AIProcess::SetAnimationActiveFlag   aiprocess_high.cpp:4196
namespace f4m_140e4a000 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetAnimationActiveFlag(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x578] = v; }
}   // namespace f4m_140e4a000

// @f4 0x140e4b2a0
// AIProcess::SetDefaultSubgraph   aiprocess_high.cpp:3101
namespace f4m_140e4b2b0 {
uint64_t BSTArray_CopyTo(uint64_t, uint64_t);
uint64_t BSTArray_CopyTo_2(uint64_t, uint64_t);
uint64_t BGSAnimationSystemUtils_ReleaseSubGraph(uint64_t, uint64_t, uint8_t);

uint64_t AIProcess_SetDefaultSubgraph(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value181 == 0) {
        return arg2;
    } else {
        const uint64_t value361 = *reinterpret_cast<const uint64_t*>(value181 + 0x2b8);
        const uint32_t value431 = *reinterpret_cast<const uint32_t*>(value361 + 0x18);
        if (!(value431 == 0)) {
            BGSAnimationSystemUtils_ReleaseSubGraph(arg2, value361, 1);
        }
        const uint64_t value601 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value601 + 0x2b8);
        BSTArray_CopyTo(arg3, value671);
        const uint64_t value791 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t callResult931 = BSTArray_CopyTo_2(arg4, (value791 + 0x2d0));
        return callResult931;
    }
}
}   // namespace f4m_140e4b2b0

// @f4 0x140e4b320
// AIProcess::SetFurnitureSubgraph   aiprocess_high.cpp:3117
namespace f4m_140e4b330 {
uint64_t BSTArray_CopyTo(uint64_t, uint64_t);
uint64_t BGSAnimationSystemUtils_ReleaseSubGraph(uint64_t, uint64_t, uint8_t);

uint64_t AIProcess_SetFurnitureSubgraph(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value131 == 0) {
        return arg2;
    } else {
        const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value131 + 0x2b8);
        const uint32_t value351 = *reinterpret_cast<const uint32_t*>(value281 + 0xb8);
        if (!(value351 == 0)) {
            BGSAnimationSystemUtils_ReleaseSubGraph(arg2, (value281 + 0xa0), 1);
        }
        const uint64_t value621 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value691 = *reinterpret_cast<const uint64_t*>(value621 + 0x2b8);
        const uint64_t callResult831 = BSTArray_CopyTo(arg3, (value691 + 0xa0));
        return callResult831;
    }
}
}   // namespace f4m_140e4b330

// @f4 0x140e4b390
// AIProcess::SetWeaponSubgraph   aiprocess_high.cpp:3133
namespace f4m_140e4b3a0 {
uint64_t BSTArray_CopyTo(uint64_t, uint64_t);
uint64_t BSTArray_CopyTo_2(uint64_t, uint64_t);
uint64_t BGSAnimationSystemUtils_ReleaseSubGraph(uint64_t, uint64_t, uint8_t);

uint64_t AIProcess_SetWeaponSubgraph(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value181 == 0) {
        return arg2;
    } else {
        const uint64_t value361 = *reinterpret_cast<const uint64_t*>(value181 + 0x2b8);
        const uint32_t value431 = *reinterpret_cast<const uint32_t*>(value361 + 0x58);
        if (!(value431 == 0)) {
            BGSAnimationSystemUtils_ReleaseSubGraph(arg2, (value361 + 0x40), 1);
        }
        const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value641 + 0x2b8);
        BSTArray_CopyTo(arg3, (value711 + 0x40));
        const uint64_t value871 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t callResult1011 = BSTArray_CopyTo_2(arg4, (value871 + 0x310));
        return callResult1011;
    }
}
}   // namespace f4m_140e4b3a0

// @f4 0x140e4ba30
// AIProcess::QKnowledgeLock   aiprocess_high.cpp:10610
namespace f4m_140e4ba40 {
// AIProcess_QKnowledgeLock: returns the address of the part at +0x300 of the object held at +0x10.
// src: reasoned (name unknown)
struct Part_140e4ba40 {
    uint64_t unk00;  // 00
};

struct Inner_140e4ba40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    Part_140e4ba40 part;  // 300
};

struct Object_140e4ba40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e4ba40* inner;  // 10

    Part_140e4ba40* AIProcess_QKnowledgeLock();
};

Part_140e4ba40* Object_140e4ba40::AIProcess_QKnowledgeLock()
{
    return &inner->part;
}
}   // namespace f4m_140e4ba40

// @f4 0x140e4ba50
// AIProcess::QKnowledgeArray   aiprocess_high.cpp:10618
namespace f4m_140e4ba60 {
// AIProcess_QKnowledgeArray: returns the address of the part at +0x2E8 of the object held at +0x10.
// src: reasoned (name unknown)
struct Part_140e4ba60 {
    uint64_t unk00;  // 00
};

struct Inner_140e4ba60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    Part_140e4ba60 part;  // 2E8
};

struct Object_140e4ba60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e4ba60* inner;  // 10

    Part_140e4ba60* AIProcess_QKnowledgeArray();
};

Part_140e4ba60* Object_140e4ba60::AIProcess_QKnowledgeArray()
{
    return &inner->part;
}
}   // namespace f4m_140e4ba60

// @f4 0x140e4ba70
// AIProcess::UpdateHitReactionTimer   aiprocess_high.cpp:1975
namespace f4m_140e4ba80 {
void AIProcess_UpdateHitReactionTimer(uint64_t arg1, float arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value1 == 0) {
        return;
    }
    const float value2 = *reinterpret_cast<const float*>(value1 + 0x540);
    if (!(value2 >= _mm_cvtss_f32(_mm_setzero_ps()))) {
        return;
    }
    *reinterpret_cast<float*>(value1 + 0x540) = (value2 - arg2);
    return;
}
}   // namespace f4m_140e4ba80

// @f4 0x140e51c20
// AIProcess::ProcessGreet_High   aiprocess_high.cpp:5187
namespace f4m_140e51c30 {
class BSHandleRefObject : public NiRefObject {
public:
  virtual void DeleteThis() throw();
  void Release() throw() {
    unsigned count =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 1023))
      DeleteThis();
  }
};
class BGSLocation;
class NiPoint3;
class ExtraDataList;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual BGSLocation *GetEditorLocation() const;
  virtual bool GetEditorLocation(NiPoint3 &, NiPoint3 &, TESForm *&, TESForm *);
  virtual bool IsTalking() const;
  virtual void ForceEditorLocation(BGSLocation *);
  virtual void Update3DPosition(bool);
  char referenceData[0x100 - 0x30];
  ExtraDataList *spExtraList;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  operator T *() const { return ptr; }
  T *operator->() const { return ptr; }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &rhs) throw() { value = rhs.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
class HandleManager;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {

        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

class Actor : public TESObjectREFR {
public:
  char actorData[0x37c - sizeof(TESObjectREFR)];
  ObjectRefHandle hDialogueItemTarget;
  static void DialogueConversationCallBack(void *, bool) throw();
};
class PlayerCharacter : public Actor {
public:
  char playerData[0xdfd - sizeof(Actor)];
  unsigned char : 4;
  unsigned char bGreetingPlayer : 1;
};
extern PlayerCharacter *pPlayer_f;

class TESTopicInfo;
class DialogueResponse;
class DialogueItem {
public:
  char responseData[0x3c];
  bool bEndResponse;
  DialogueResponse *GetCurrentResponse() const throw();
  bool FirstResponse() throw();
};
class TESTopic : public TESForm {
public:
  DialogueItem *CreateDialogueItem(TESObjectREFR *, TESObjectREFR *,
                                   TESTopicInfo *, TESTopic *,
                                   BSSimpleList<DialogueItem *> *) throw();
};
class BSSoundHandle {
public:
  unsigned iSoundID;
  bool bAssumeSuccess;
  unsigned char eState;
  bool IsReady() const throw();
};
extern unsigned BSSoundHandle_IsValid(const BSSoundHandle *) throw();
extern BSSoundHandle BSSoundHandle_NullHandle;
class LipSynchAnim;
struct LipSynchEntry {
  char resourceData[12];
  volatile unsigned state;
  bool IsLoading() const {
    unsigned status = state & 0x70000000;
    return status == 0x10000000 || status == 0x20000000;
  }
};
struct HighProcessData {
  char processState[0x308];
  struct Greetings : BSTArrayHeapAllocator, BSTArrayBase {
  } QueueofGreetingsArray;
  char soundData[0x3cc - 0x320];
  BSSoundHandle SoundHandle[2];
  char dialogueData[0x438 - 0x3dc];
  DialogueItem *pGreetTopic;
  ObjectRefHandle hDialogTarget;
  char resourceData[0x4a0 - 0x444];
  LipSynchEntry *hLipSynchAnim;
  char animationState[0x56c - 0x4a8];
  bool bProcessGreetSayTo;
  char greetingState[0x579 - 0x56d];
  bool bStop;
  char dialogueFlags[0x584 - 0x57a];
  bool bIsDoingSayTo;
  char sceneFlags[0x596 - 0x585];
  bool bpCapLineFired;
};
class AIProcess {
public:
  class MiddleLowProcessData *pMiddleLow;
  class MiddleHighProcessData *pMiddleHigh;
  HighProcessData *pHigh;
  const LipSynchAnim *GetLipAnim() const throw();
  bool GetLipFileFailed() const throw();
  void PlayQueuedGreeting(Actor *) throw();
  bool ProcessGreet(Actor *, TESTopic *, TESTopicInfo *, bool, bool, bool,
                    bool) throw();

private:
  void ProcessResponse(DialogueItem *, Actor *, Actor *) throw();

public:
  void CleanUpGreetingInfo() throw();
  bool SoundReady() const {
    const BSSoundHandle &sound = pHigh ? pHigh->SoundHandle[0] : BSSoundHandle_NullHandle;
    return !static_cast<unsigned char>(BSSoundHandle_IsValid(&sound)) ||
           sound.IsReady();
  }
  bool ProcessGreet_High(Actor *, TESTopic *, TESTopicInfo *, bool, bool, bool,
                         bool) throw();
};
extern void TESObjectREFR_SetSayToTopic(TESObjectREFR *, TESTopic *) throw();
extern void ExtraDataList_RemoveSayToInfoExtra(ExtraDataList *) throw();
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {

  unsigned previous;
  explicit MemoryContextScope(unsigned value) : previous(etMemContextS) {
    etMemContextS = value;
  }
  ~MemoryContextScope() { etMemContextS = previous; }
};
// src: PC_PDB_2019 0x140e51c30
bool AIProcess::ProcessGreet_High(Actor *apActor, TESTopic *apGreetTopic,
                                  TESTopicInfo *apGreetTopicInfo, bool,
                                  bool abStop, bool,
                                  bool abSayCallBack) throw() {
  MemoryContextScope context(0x72);
  bool result = true;
  pHigh->bStop = abStop;
  if (abSayCallBack)
    pHigh->bIsDoingSayTo = true;
  NiPointer<TESObjectREFR> spactortarget;
  typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> Handles;
  Handles::GetSmartPointer(ObjectRefHandle(apActor->hDialogueItemTarget),
                           spactortarget);
  if (abSayCallBack)
    pHigh->bProcessGreetSayTo = true;
  Actor *target = 0;
  if ((apGreetTopic || apGreetTopicInfo) && pHigh)
    pHigh->bpCapLineFired = true;
  if (!spactortarget)
    Handles::GetSmartPointer(ObjectRefHandle(pHigh->hDialogTarget),
                             spactortarget);
  if (spactortarget.ptr == pPlayer_f)
    pPlayer_f->bGreetingPlayer = true;
  if ((!pHigh || !pHigh->hLipSynchAnim || !pHigh->hLipSynchAnim->IsLoading()) &&
      SoundReady() && pHigh && pHigh->bpCapLineFired) {
    if (!apActor->IsTalking()) {
      if (apGreetTopic || GetLipAnim() || GetLipFileFailed() ||
          (pHigh->pGreetTopic && pHigh->pGreetTopic->GetCurrentResponse() &&
           !pHigh->pGreetTopic->bEndResponse)) {
        if (spactortarget)
          target = spactortarget->cFormType == 0x41
                       ? static_cast<Actor *>(spactortarget.ptr)
                       : 0;
        DialogueItem *voice;
        if (apGreetTopic) {
          voice = apGreetTopic->CreateDialogueItem(apActor, spactortarget.ptr,
                                                   apGreetTopicInfo, 0, 0);
          if (voice)
            voice->FirstResponse();
        } else {
          voice = pHigh->pGreetTopic;
        }
        if (voice) {
          ProcessResponse(voice, apActor, target);
        } else {
          result = false;
          if (abSayCallBack) {
            TESObjectREFR_SetSayToTopic(apActor, 0);
            ExtraDataList_RemoveSayToInfoExtra(apActor->spExtraList);
            if (pHigh)
              pHigh->bIsDoingSayTo = false;
            CleanUpGreetingInfo();
          } else {
            Actor::DialogueConversationCallBack(
                reinterpret_cast<void *>(static_cast<size_t>(apActor->iFormID)),
                true);
          }
        }
      } else if (pHigh->pGreetTopic &&
                 pHigh->pGreetTopic->GetCurrentResponse() &&
                 !pHigh->pGreetTopic->bEndResponse) {
        ProcessGreet(apActor, 0, 0, false, false, false, false);
      } else if (pHigh->QueueofGreetingsArray.size > 0) {
        PlayQueuedGreeting(apActor);
      }
    }
  } else {
    result = true;
  }
  return result;
}
}   // namespace f4m_140e51c30

// @f4 0x140e54a20
// AIProcess::ProcessFleeNonCombat_High   aiprocess_high.cpp:14998
namespace f4m_140e54a30 {
class TESObjectCELL;
extern void BSFixedString_ctor(BSFixedString *) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
class ActionEventString : public BSFixedString {
public:
  ActionEventString() { BSFixedString_ctor(this); }
  ~ActionEventString() { BSFixedString_dtor(this); }
};
class TESIdleForm;
class BGSAction;
class TESObjectREFR;
class AIProcess;
class Actor;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  volatile long refCount;
  void release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  explicit BSPointerHandle(unsigned v) { this->value = v; }
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  Handle GetHandle() throw();
};
class ActorState {
public:
  void **vtable;
  unsigned flags;
  unsigned GetSitSleepState() {
    return reinterpret_cast<unsigned (*)(ActorState *)>(vtable[36])(this);
  }
};
class Actor : public TESObjectREFR {
public:
  char referenceData[0x128 - 0x30];
  ActorState state;
  char animationData[0x2d0 - 0x138];
  unsigned m_uFlags;
  void InitiateFlee(TESObjectREFR *from, bool once, bool knows, bool combat,
                    void *cell, TESObjectREFR *to, float fromDistance,
                    float toDistance) {
    typedef void (*Flee)(Actor *, TESObjectREFR *, bool, bool, bool, void *,
                         TESObjectREFR *, float, float);
    reinterpret_cast<Flee>((*reinterpret_cast<void ***>(this))[248])(
        this, from, once, knows, combat, cell, to, fromDistance, toDistance);
  }
  bool IsAnimationBlocked() const { return (m_uFlags >> 31) & 1; }
};
class TESBoundObject {
public:
  struct Methods {
    void *formMethods[51];
    TESObjectREFR *(*GetReference)(TESBoundObject *);
  } *methods;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  explicit NiPointer(const Handle &h);
  ~NiPointer() {
    if (ptr)
      ptr->release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->release();
    }
  }
  NiPointer &operator=(const NiPointer &rhs) {
    if (ptr != rhs.ptr) {
      T *old = ptr;
      if (rhs.ptr)
        _InterlockedIncrement(&rhs.ptr->refCount);
      ptr = rhs.ptr;
      if (old)
        old->release();
    }
    return *this;
  }
};
typedef NiPointer<TESObjectREFR> RefPointer;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.value;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        aHandle.value = 0;
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.value;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
template <>
inline NiPointer<TESObjectREFR>::NiPointer(const Handle &h) : ptr(0) {
  RefManager::GetSmartPointer(h, *this);
}
class HighProcessData {
public:
  char state[0x3e4];
  float fIdleTimer;
  char idleSettings[0x410 - 0x3e8];
  void *pIdleToPlay;
  char fileData[8];
  BSFixedString LoadingDynamicIdleFilename;
  unsigned hIdleTarget;
  char idleState[0x571 - 0x42c];
  bool bPickNewIdle, bSkipVoiceEndIdleStop;
};
class AIProcess {
public:
  void AddToProcedureIndexRunning(Actor *, int) throw();
  Handle GetGenericLocation() const throw();

private:
  void ProcessFleeNonCombat_High(Actor *) throw();

public:
  void *pMiddleLow, *pMiddleHigh;
  HighProcessData *pHigh;
  char packageState[0xa8 - 0x18];
  TESBoundObject *pItemBeingUsed;
  char targetState[0xbc - 0xb0];
  Handle hTarget;
};
class TESPackage : public TESForm {
public:
  unsigned iPackFlags;
  bool HasFlag(unsigned bit) const {
    return ((unsigned char)(iPackFlags >> bit) & 1) != 0;
  }
  unsigned char cPackType;
  char conditions[0x40 - 0x25];
  class PackageTarget *pPackTarg;
};
struct DialogueState {
  char state[0x40];
  unsigned mode;
};
class BGSSynchronizedAnimationManager {
public:
  bool IsReferenceInSynchronizedScene(Handle) const throw();
};
extern BGSSynchronizedAnimationManager *DAT_1459d7608;
extern DialogueState *DAT_1458e2a30;
extern Actor *pPlayer_f;
extern unsigned BSUntypedPointerHandle_hNull, Main_iSceneIsComplex;
extern float DAT_14371ace8, DAT_14371acd0;
class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(float value) : f(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class ActionOutput {
public:
  ActionEventString AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() throw() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, Actor *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, Actor *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

class BGSDefaultObjectManager {
public:
  char formData[32];
  BGSAction *objects[394];
};
extern class TESPackage *AIProcess_GetPackageThatIsRunning(AIProcess *self) throw();
extern bool AIProcess_SetTargetForPackage(AIProcess *self, class Actor *apActor) throw();
extern bool Actor_IsKnockedOut(Actor const *self) throw();
extern bool Actor_IsKnockedDown(Actor const *self) throw();
extern class BGSDefaultObjectManager &BSTSingletonImplicit_QInstance() throw();
extern bool BGSAnimationSystemUtils_RunActionOnActorGetFile(class Actor &arActor,
                          class TESActionData &arActionData,
                          class BSFixedString &arDynamicAnimationFilename,
                          bool abAllowActiveButReleasedRoots) throw();
__forceinline bool CanPlayIdle(AIProcess *process, Actor *actor) {
  if (!process->pHigh || (actor == pPlayer_f && DAT_1458e2a30->mode == 1))
    return false;
  BGSSynchronizedAnimationManager *manager = DAT_1459d7608;
  if (manager->IsReferenceInSynchronizedScene(actor->GetHandle()))
    return false;
  switch (actor->state.GetSitSleepState()) {
  case 0:
  case 3:
  case 7:
    break;
  default:
    return false;
  }
  return (actor->state.flags & 0x1e0000) != 0xc0000 &&
         !actor->IsAnimationBlocked() && !Actor_IsKnockedOut(actor) &&
         !Actor_IsKnockedDown(actor);
}

__forceinline void PlayIdle(AIProcess *process, Actor *actor) {
  const Handle invalid(BSUntypedPointerHandle_hNull);
  RefPointer hIdleTarget;
  RefManager::GetSmartPointer(invalid, hIdleTarget);
  {
    RefPointer packageTarget;
    RefManager::GetSmartPointer(process->hTarget, packageTarget);
    hIdleTarget = packageTarget;
  }
  TESObjectREFR *target = process->pItemBeingUsed
                              ? process->pItemBeingUsed->methods->GetReference(
                                    process->pItemBeingUsed)
                              : hIdleTarget.ptr;
  if (process->pHigh->bPickNewIdle) {
    BGSDefaultObjectManager &defaults = BSTSingletonImplicit_QInstance();
    TESActionData action(ActionInput::Normal, actor, defaults.objects[53],
                         target, ActionInput::Data(0));
    if (BGSAnimationSystemUtils_RunActionOnActorGetFile(*actor, action,
                      process->pHigh->LoadingDynamicIdleFilename, false) &&
        (action.pSequence || action.pAnimObjIdle)) {
      process->pHigh->bSkipVoiceEndIdleStop = false;
      process->pHigh->bPickNewIdle = false;
      float timer = Main_iSceneIsComplex ? DAT_14371ace8 : DAT_14371acd0;
      if (process->pHigh)
        process->pHigh->fIdleTimer = timer;
      process->pHigh->pIdleToPlay = 0;
      process->pHigh->hIdleTarget = BSUntypedPointerHandle_hNull;
    } else {
      process->pHigh->bPickNewIdle = true;
    }
  }
}

class PackageTarget {
public:
  friend class AIProcess;

private:
  Handle GetTargReference() const throw();

public:
  int GetTargValue() const throw();
};
class FleePackage : public TESPackage {
public:
  void AddAvoidedRef(Handle) throw();
};
extern bool Actor_IsOverEncumbered(const Actor *) throw();
extern TESObjectREFR *AIProcess_SetLocationForPackage(AIProcess *, Actor *, bool) throw();
extern void AIProcess_SetTarget(AIProcess *, Actor *, const Handle &) throw();
extern unsigned TESPackage_GetLocationRadius(TESPackage *, Actor *) throw();
extern float TESObjectREFR_GetDistanceSqFromReference(const TESObjectREFR *, const TESObjectREFR *, bool,
                           bool, bool) throw();
extern void Actor_EndInterruptPackage(Actor *, bool) throw();
extern Handle BSPointerHandleManagerInterface_GetHandle(TESObjectREFR *) throw();
extern bool Actor_IsPathingComplete(const Actor *) throw();
extern void AIProcess_SetCurrentActionComplete(AIProcess *, bool) throw();
extern bool AIProcess_CheckforNewPackage(AIProcess *, Actor *, bool) throw();

// src: PC_PDB_2019 0x140e54a30
void AIProcess::ProcessFleeNonCombat_High(Actor *apActor) throw() {
  TESPackage *package = AIProcess_GetPackageThatIsRunning(this);
  if (Actor_IsOverEncumbered(apActor)) {
    AddToProcedureIndexRunning(apActor, 1);
    return;
  }
  RefPointer sptarget;
  RefManager::GetSmartPointer(hTarget, sptarget);
  if (!sptarget.ptr) {
    AIProcess_SetTargetForPackage(this, apActor);
    RefManager::GetSmartPointer(hTarget, sptarget);
  }
  AIProcess_SetLocationForPackage(this, apActor, false);
  PackageTarget *target = package->pPackTarg;
  if (!sptarget.ptr && target)
    AIProcess_SetTarget(this, apActor, target->GetTargReference());
  RefPointer sprefFleeTo(GetGenericLocation());
  if (!sptarget.ptr && !sprefFleeTo.ptr) {
    AddToProcedureIndexRunning(apActor, 1);
    return;
  }
  float toRadius = static_cast<float>(TESPackage_GetLocationRadius(package, apActor));
  float fromRadius =
      target ? static_cast<float>(target->GetTargValue()) : -1.0f;
  bool flee = sprefFleeTo.ptr
                  ? TESObjectREFR_GetDistanceSqFromReference(apActor, sprefFleeTo.ptr, false, false,
                                  true) > toRadius * toRadius
                  : TESObjectREFR_GetDistanceSqFromReference(apActor, sptarget.ptr, false, false, true) <
                        fromRadius * fromRadius;
  if (flee) {
    Actor_EndInterruptPackage(apActor, false);
    TESObjectREFR *from = sptarget.ptr;
    apActor->InitiateFlee(from, true, true, false, 0, sprefFleeTo.ptr,
                          fromRadius, toRadius);
    TESPackage *next = AIProcess_GetPackageThatIsRunning(this);
    if (from && next && next->cPackType == 0x16)
      static_cast<FleePackage *>(next)->AddAvoidedRef(BSPointerHandleManagerInterface_GetHandle(from));
  } else if (!Actor_IsPathingComplete(apActor)) {
    if (CanPlayIdle(this, apActor))
      PlayIdle(this, apActor);
  } else if (package->HasFlag(2) || package->HasFlag(1)) {
    AIProcess_SetCurrentActionComplete(this, true);
    AddToProcedureIndexRunning(apActor, 1);
    AIProcess_CheckforNewPackage(this, apActor, false);
  }
}
}   // namespace f4m_140e54a30

// @f4 0x140e59ab0
// AIProcess::ProcessEatOneHour_High   aiprocess_high.cpp:17022
namespace f4m_140e59ac0 {
class Actor;

enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_NORMAL = 0,
    SIT_SLEEP_STATE_IS_SITTING = 3
};

// src: PC_PDB_2019 (ActorState is a base of Actor at +0x128; slot 36 is DoGetSitSleepState).
// Only the slot this function calls is named; the earlier slots keep the layout.
class ActorState
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;
};

inline ActorState* GetActorState(Actor* apActor)
{
    return (ActorState*)((char*)apActor + 0x128);
}

// src: PC_PDB_2019 (TESPackage vtable slot 74 is IsActorAtLocation).
class TESPackage
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual bool IsActorAtLocation(Actor* apActor, bool abUseSecond, float afRadius, bool abExact);
};

class AIProcess
{
public:
    TESPackage* AIProcess_GetPackageThatIsRunning();  // GetPackageThatIsRunning
    void SetCurrentActionComplete(bool abComplete);
    void SetProcedureIndexRunning(int aiIndex);

private:
    bool ProcessEatOneHour_High(Actor* apActor);
};

// src: PC_PDB_2019 0x140e59ac0
bool AIProcess::ProcessEatOneHour_High(Actor* apActor)
{
    TESPackage* pPackage = AIProcess_GetPackageThatIsRunning();
    if (!pPackage)
        return false;
    if (pPackage->IsActorAtLocation(apActor, false, -1.0f, false)
        || GetActorState(apActor)->DoGetSitSleepState() == SIT_SLEEP_STATE_IS_SITTING)
    {
        SetCurrentActionComplete(true);
        return false;
    }
    SetProcedureIndexRunning(0);
    return true;
}
}   // namespace f4m_140e59ac0

// @f4 0x140e5ae90
// AIProcess::ProcessSurfaceOneHour_High   aiprocess_high.cpp:16936
namespace f4m_140e5aea0 {
// AIProcess::ProcessSurfaceOneHour_High  // src: PDB 1.10.155

extern const float DAT_142c5c8d8;
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// BSPathingRequest // src: PDB 1.10.155
struct PathingRequest
{
    virtual void Destroy(int) = 0;  // +0x00 (deleting destructor)
    volatile long uiRefCount;       // +0x08
    unsigned char pad_0x0C[0x7C];
    float fZDelta;                  // +0x88 (Goal.fZDelta)
};

float __fastcall TESObjectREFR_GetRelevantWaterHeight(Actor*);
void __fastcall MemoryManager_UpdateInitState(unsigned char*, unsigned*);
void* __fastcall MemoryManager_Allocate(void*, unsigned __int64, unsigned int, bool);
PathingRequest* __fastcall PathingRequest_ctor(void*);
void* __fastcall TESObjectREFR_GetWorldSpace(Actor*);
void __fastcall Actor_BuildRequest(Actor*, PathingRequest**, NiPoint3*, void*, void*, float, void*, bool);
void __fastcall Actor_SetPathfindingGoal(Actor*, PathingRequest**);
void __fastcall AIProcess_ClearRunOncePackage(void*, Actor*);

void __fastcall AIProcess_ProcessSurfaceOneHour_High(void* this_, Actor* apActor)
{
    if (apActor == nullptr)
        return;

    NiPoint3 surfacepos = apActor->data.Location;
    surfacepos.z = TESObjectREFR_GetRelevantWaterHeight(apActor) + 25.0f;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    PathingRequest* request;
    void* memory = MemoryManager_Allocate(DAT_1438cc980, 0x140, 0, false);
    if (memory != nullptr)
    {
        request = PathingRequest_ctor(memory);
        if (request != nullptr)
            _InterlockedIncrement(&request->uiRefCount);
    }
    else
    {
        request = nullptr;
    }
    PathingRequest* apActora = request;
    if (request != nullptr)
        _InterlockedIncrement(&request->uiRefCount);

    void* parentCell = apActor->pParentCell;
    void* worldSpace = TESObjectREFR_GetWorldSpace(apActor);
    Actor_BuildRequest(apActor, &apActora, &surfacepos, parentCell, worldSpace, 25.0f, nullptr, false);

    PathingRequest* v10 = apActora;
    if (apActora != nullptr && _InterlockedDecrement(&apActora->uiRefCount) == 0)
        v10->Destroy(1);

    request->fZDelta = 25.0f;
    PathingRequest* goal = request;
    _InterlockedIncrement(&goal->uiRefCount);
    Actor_SetPathfindingGoal(apActor, &goal);
    PathingRequest* v11 = goal;
    if (goal != nullptr && _InterlockedDecrement(&goal->uiRefCount) == 0)
        v11->Destroy(1);

    AIProcess_ClearRunOncePackage(this_, apActor);

    if (_InterlockedDecrement(&request->uiRefCount) == 0)
        request->Destroy(1);
}
}   // namespace f4m_140e5aea0

// @f4 0x140e5b530
// AIProcess::ProcessClearPowerArmorExit_High   aiprocess_high.cpp:13633
namespace f4m_140e5b540 {
class IMovementParameters {
public:
  virtual ~IMovementParameters() throw();
  long refCount;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer(T *value) : ptr(value) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  template <class U>
  BSTSmartPointer(const BSTSmartPointer<U, Policy> &rhs) : ptr(rhs.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~BSTSmartPointer() throw() {
    T *old = ptr;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &rhs) throw() {
    T *old = ptr;
    T *value = rhs.ptr;
    if (value != old) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
    return *this;
  }
};
class BSPathingRequest {
public:
  virtual ~BSPathingRequest() throw();
  long refCount;
  char pathData[0x100 - 12];
  BSTSmartPointer<IMovementParameters> spDefaultParameters;
  char meanderSettingsAndOptions[0x140 - 0x108];
  bool IsValid() const throw();
};
void *AllocateDefaultAlignedBytes(size_t) throw();
class PathingRequest : public BSPathingRequest {
public:
  static void *operator new(size_t size) throw() {
    return AllocateDefaultAlignedBytes(size);
  }
  PathingRequest() throw();
};
class TESWorldSpace;
class TESObjectCELL;
class ExtraDataList {
public:
  char GetPowerArmorState() const throw();
};
class TESObjectREFR {
public:
  char referenceData[0xb8];
  TESObjectCELL *parentCell;
  char orientation[0x10];
  NiPoint3 location;
  char bounds[0x100 - 0xdc];
  ExtraDataList *extraList;
  TESWorldSpace *GetWorldspace() throw();
};
class BSPathingAvoidNodeArray;
class Actor : public TESObjectREFR {
public:
  void StopMoving(float) throw();
  void BuildRequest(const BSTSmartPointer<BSPathingRequest> &, const NiPoint3 &,
                    TESObjectCELL *, TESWorldSpace *, float,
                    BSPathingAvoidNodeArray *, bool) throw();
  void
  MakeMovementParametersWalk(BSTSmartPointer<IMovementParameters> &) throw();
  bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest> &) throw();
};
extern bool Actor_GetCurrentPathingRequest(const Actor *,
                          BSTSmartPointer<BSPathingRequest> &) throw();
extern bool Actor_IsPathingComplete(const Actor *) throw();
extern bool Actor_DidPathingFail(const Actor *) throw();
namespace PowerArmor {
bool IsExitLocationClear(const Actor &, TESObjectREFR **) throw();
void SwitchFromPowerArmorStart(Actor &) throw();
} // namespace PowerArmor
class Pathing {
public:
  bool FindPointOnNavMesh(TESWorldSpace *, TESObjectCELL *, const NiPoint3 &,
                          float, NiPoint3 *) throw();
};
extern Pathing *DAT_1458cd038;
class AIProcess {
public:
  void AddToProcedureIndexRunning(Actor *, int) throw();

private:
  void ProcessClearPowerArmorExit_High(Actor *apActor);
};

// src: PC_PDB_2019 0x140e5b540
void AIProcess::ProcessClearPowerArmorExit_High(Actor *apActor) {
  if (!apActor)
    return;
  char state = apActor->extraList->GetPowerArmorState();
  if (state == 6 || state == 7 || state == 0)
    AddToProcedureIndexRunning(apActor, 1);
  else if (state <= 2) {
    TESObjectREFR *prefInWay = 0;
    BSTSmartPointer<BSPathingRequest> spcurrentPathRequest;
    Actor_GetCurrentPathingRequest(apActor, spcurrentPathRequest);
    if (PowerArmor::IsExitLocationClear(*apActor, &prefInWay)) {
      apActor->StopMoving(1.0f);
      PowerArmor::SwitchFromPowerArmorStart(*apActor);
    } else if (!spcurrentPathRequest.ptr ||
               !spcurrentPathRequest.ptr->IsValid() || Actor_IsPathingComplete(apActor) ||
               Actor_DidPathingFail(apActor)) {
      NiPoint3 gotoPoint;
      Pathing *pathing = DAT_1458cd038;
      TESObjectCELL *cell = apActor->parentCell;
      pathing->FindPointOnNavMesh(apActor->GetWorldspace(), cell,
                                  apActor->location, 200.0f, &gotoPoint);
      BSTSmartPointer<PathingRequest> request(new PathingRequest);
      {
        BSTSmartPointer<BSPathingRequest> baseRequest(request);
        TESObjectCELL *goalCell = apActor->parentCell;
        apActor->BuildRequest(baseRequest, gotoPoint, goalCell,
                              apActor->GetWorldspace(), -1.0f, 0, false);
      }
      BSTSmartPointer<IMovementParameters> spparameters;
      apActor->MakeMovementParametersWalk(spparameters);
      request.ptr->spDefaultParameters = spparameters;
      apActor->SetPathfindingGoal(request);
    }
  }
}
}   // namespace f4m_140e5b540

// @f4 0x140e5c820
// AIProcess::ProcessGreetDead_High   aiprocess_high.cpp:14657
namespace f4m_140e5c830 {
// AIProcess::ProcessGreetDead_High  // src: PC_PDB_2019 0x140e5c830

struct Actor;
struct TESObjectREFR;
struct BGSDialogueBranch;

struct NiRefObject  // src: PDB 1.10.155
{
    void* __vftable;
    volatile long m_uiRefCount;  // src: PDB 1.10.155

    void DecRefHandle()  // src: F4SE
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
        {
            void** vtable = static_cast<void**>(__vftable);
            ((void(__fastcall*)(NiRefObject*))vtable[1])(this);
        }
    }
};

struct TESObjectREFR  // src: PDB 1.10.155
{
    void* __vftable;
    unsigned char pad08[0x12];
    unsigned char cFormType;  // src: PDB 1.10.155
    unsigned char formTail[5];
    NiRefObject BSHandleRefObject;  // src: PDB 1.10.155
    unsigned char pad30[0x384 - 0x30];
    unsigned int hDialogueItemTarget;  // src: PDB 1.10.155
};

struct BSPointerHandleSmartPointer  // src: PDB 1.10.155
{
    TESObjectREFR* m_pObject;
};

struct HighProcessData  // src: PDB 1.10.155
{
    unsigned char pad00[0x570];
    unsigned char bIgnoreGreetDead;
};

class AIProcess  // src: PC_PDB_2019 0x140e5c830
{
public:
    void* pMiddleLow;  // src: PDB 1.10.155
    void* pMiddleHigh;  // src: PDB 1.10.155
    HighProcessData* pHigh;  // src: PDB 1.10.155
    unsigned char pad18[0xbc - 0x18];
    unsigned int hTarget;  // src: PDB 1.10.155

private:
    void ProcessGreetDead_High(Actor* apActor);  // src: PC_PDB_2019 0x140e5c830
};

extern unsigned __int64 pPlayer_f;
extern float DAT_14371b8b8;

extern "C" {
bool __fastcall PlayerCharacter_IsSleepingorResting(void* apThis);  // PlayerCharacter::IsSleepingorResting
void __fastcall Actor_EndInterruptPackage(Actor* apActor, bool aSkip);  // Actor::EndInterruptPackage
void __declspec(noalias) __fastcall BSPointerHandleManagerInterface_GetSmartPointer(const void* apHandle, BSPointerHandleSmartPointer* spOut);  // GetSmartPointer
bool __fastcall AIProcess_SetTargetForPackage(AIProcess* apThis, Actor* apActor);  // AIProcess::SetTargetForPackage
void __fastcall AIProcess_AddToProcedureIndexRunning(AIProcess* apThis, Actor* apActor, int aIndex);  // AIProcess::AddToProcedureIndexRunning
float __fastcall TESObjectREFR_GetDistanceSqFromReference(TESObjectREFR* apThis, TESObjectREFR* apTarget, bool aCheck1, bool aCheck2, bool aCheck3);  // TESObjectREFR::GetDistanceSqFromReference
unsigned int* __fastcall TESObjectREFR_GetHandle(TESObjectREFR* apThis, unsigned int* apOut);  // TESObjectREFR::GetHandle
bool __fastcall AIProcess_GetCurrentActionComplete(AIProcess* apThis);  // AIProcess::GetCurrentActionComplete
bool __fastcall AIProcess_ProcessGreet_2(AIProcess* apThis, Actor* apActor, int aType, int aSubType, TESObjectREFR* apTarget, BGSDialogueBranch* apBranch, bool a1, bool a2, bool a3, bool a4);  // AIProcess::ProcessGreet
void __fastcall AIProcess_SetCurrentActionComplete(AIProcess* apThis, bool aComplete);  // AIProcess::SetCurrentActionComplete
bool __fastcall AIProcess_StopCurrentIdle(AIProcess* apThis, Actor* apActor, bool a1, bool a2);  // AIProcess::StopCurrentIdle
}

void AIProcess::ProcessGreetDead_High(Actor* apActor)  // src: PC_PDB_2019 0x140e5c830
{
    if (PlayerCharacter_IsSleepingorResting(reinterpret_cast<void*>(pPlayer_f)))
    {
        Actor_EndInterruptPackage(apActor, false);
        return;
    }

    BSPointerHandleSmartPointer sptarget;
    sptarget.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(&hTarget, &sptarget);
    if (sptarget.m_pObject == nullptr)
        AIProcess_SetTargetForPackage(this, apActor);

    BSPointerHandleManagerInterface_GetSmartPointer(&hTarget, &sptarget);
    TESObjectREFR* target = sptarget.m_pObject;
    if (target == nullptr)
    {
        AIProcess_AddToProcedureIndexRunning(this, apActor, 1);
        return;
    }

    Actor* greetTarget = target->cFormType == 0x41 ? reinterpret_cast<Actor*>(target) : nullptr;
    if (greetTarget != nullptr)
    {
        float maxDistance = DAT_14371b8b8;
        float distanceSq = TESObjectREFR_GetDistanceSqFromReference(reinterpret_cast<TESObjectREFR*>(apActor), reinterpret_cast<TESObjectREFR*>(greetTarget), false, false, true);
        if (distanceSq > maxDistance * maxDistance)
            goto addProcedure;

        unsigned int handleBits;
        unsigned int* handle = TESObjectREFR_GetHandle(reinterpret_cast<TESObjectREFR*>(apActor), &handleBits);
        if (reinterpret_cast<TESObjectREFR*>(greetTarget)->hDialogueItemTarget == *handle)
        {
            AIProcess_StopCurrentIdle(this, apActor, false, true);
        }
        else
        {
            if (!AIProcess_GetCurrentActionComplete(this))
            {
                AIProcess_ProcessGreet_2(this, apActor, 7, 85, target, nullptr, false, false, false, false);
                AIProcess_SetCurrentActionComplete(this, true);
                goto releaseTarget;
            }
            HighProcessData* high = pHigh;
            if (high != nullptr && high->bIgnoreGreetDead)
                goto releaseTarget;
            AIProcess_StopCurrentIdle(this, apActor, false, true);
        }
    }

addProcedure:
    AIProcess_AddToProcedureIndexRunning(this, apActor, 1);

releaseTarget:
    target->BSHandleRefObject.DecRefHandle();
}
}   // namespace f4m_140e5c830

// @f4 0x140e5c9f0
// AIProcess::ProcessGuardInit   aiprocess_high.cpp:11139
namespace f4m_140e5ca00 {
extern "C" void  AIProcess_ProcessGuardStartTravelToLocation(void* self, void* arg2);
extern "C" float DAT_143719450;
extern "C" float DAT_142c5442c;

// src: reasoned name
struct Out
{
    uint8_t m_auGap00[0x10];
    union
    {
        uint64_t m_uField10;  // 0x10
        struct
        {
            uint32_t m_uLo;
            float    m_fField14;  // 0x14
        };
    };
};

// src: reasoned name
void AIProcess_ProcessGuardInit(void* self, void* arg2, Out* out)
{
    AIProcess_ProcessGuardStartTravelToLocation(self, arg2);
    struct Zero { uint64_t m_v; };
    Zero zero = Zero();
    out->m_uField10 = zero.m_v;
    out->m_fField14 = DAT_143719450 - DAT_142c5442c;
}
}   // namespace f4m_140e5ca00

// @f4 0x140e5d4a0
// AIProcess::ProcessMountHorse_High   aiprocess_high.cpp:14707
namespace f4m_140e5d4b0 {
extern "C" long _InterlockedDecrement(volatile long* addend);

extern unsigned __int64 tes_f;  // src: PDB 1.10.155 -- tes

struct Actor;
class AIProcess;
struct TESForm;

// TBO_InstanceData  // src: PDB 1.10.155
struct TBO_InstanceData
{
    void** __vftable;
    volatile long refCount;  // BSIntrusiveRefCounted
};

// BSTSmartPointer<TBO_InstanceData>  // src: PDB 1.10.155
struct TBOInstancePtr
{
    TBO_InstanceData* pPtr;
};

// BGSObjectInstanceT<TESObjectARMO>  // src: PDB 1.10.155
struct BGSObjectInstanceT
{
    void* pad0;
    TBOInstancePtr spInstanceData;
};

// The head of the object returned by GetCurrentShield.  // src: PDB 1.10.155
struct ShieldResult
{
    TESForm* pObject;
};

// An entry of the loaded-subgraph array (0x20 bytes each).  // src: PDB 1.10.155
struct SubgraphEntry
{
    unsigned char data[0x20];
};

// MiddleHighProcessData  // src: PDB 1.10.155
struct MiddleHighProcessData
{
    char pad0[0xd0];
    NiPoint3 ActorMountPosition;  // 0xd0
    char pad1[0x2b8 - 0xd0 - sizeof(NiPoint3)];
    SubgraphEntry* SubGraphHandleA_pBuffer;  // 0x2b8
};

// IKeywordFormBase  // src: PDB 1.10.155
struct IKeywordFormBase
{
    void** __vftable;
};

// Weapon state bitfield at offset 0x134.  // src: PDB 1.10.155
struct WeaponStateBits
{
    unsigned int unused0 : 1;
    unsigned int nWeaponState : 3;
    unsigned int unused1 : 28;
};

// Actor  // src: PDB 1.10.155
struct Actor
{
    void** __vftable;  // 0x00
    char pad0[0x1a - 0x08];
    unsigned char cFormType;  // 0x1a
    char pad1[0x50 - 0x1b];
    IKeywordFormBase keywordForm;  // 0x50
    char pad2[0xb8 - 0x58];
    void* pParentCell;  // 0xb8
    char pad3[0x134 - 0xc0];
    WeaponStateBits weaponBits;  // 0x134
};

// AIProcess  // src: PDB 1.10.155
class AIProcess
{
public:
    void* pMiddleLow;                 // 0x00
    MiddleHighProcessData* pMiddleHigh;  // 0x08

    void ProcessMountHorse_High(Actor* apActor, Actor* apTarget);
};

int TES_GetCellPriority(unsigned __int64 tes, void* cell, void* unused);                       // TES::GetCellPriority  // src: PDB 1.10.155
void* InteractionUtils_GetPassengerMountKeyword();                                                                    // InteractionUtils::GetPassengerMountKeyword  // src: PDB 1.10.155
bool PassengerInteraction_ActorsGettingOnOrOff(Actor* apTarget);                                                      // PassengerInteraction::ActorsGettingOnOrOff  // src: PDB 1.10.155
void Actor_HideShield(Actor* apActor, bool hide);                                            // Actor::HideShield  // src: PDB 1.10.155
void Actor_InitiateMountPackage(Actor* apActor, Actor* apTarget);                                      // Actor::InitiateMountPackage  // src: PDB 1.10.155
ShieldResult* Actor_GetCurrentShield(Actor* apActor, BGSObjectInstanceT* out);                    // Actor::GetCurrentShield  // src: PDB 1.10.155
bool Actor_Mount(Actor* apActor, Actor* apTarget, bool instant);                        // Actor::Mount  // src: PDB 1.10.155
void AIProcess_AddToProcedureIndexRunning(AIProcess* apProc, Actor* apActor, unsigned int auIndex);              // AIProcess::AddToProcedureIndexRunning  // src: PDB 1.10.155
bool BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(Actor* apActor, const void* apSubgraphs, int* apriority);              // BGSAnimationSystemUtils::IsAnimationSubGraphLoaded  // src: PDB 1.10.155

typedef void (__fastcall* DrawWeaponFn)(Actor*, bool);
typedef void (__fastcall* SetPositionFn)(Actor*, NiPoint3*, bool);
typedef bool (__fastcall* HasKeywordFn)(IKeywordFormBase*, const void*, void*);

// AIProcess::ProcessMountHorse_High  // src: PDB 1.10.155
void AIProcess::ProcessMountHorse_High(Actor* apActor, Actor* apTarget)
{
    if (apTarget == nullptr)
        return;
    if (apActor == nullptr)
        return;

    Actor* pHorse = apTarget->cFormType == 65 ? apTarget : nullptr;
    if (pHorse == nullptr)
        return;

    void* parentCell = apActor->pParentCell;
    int priority = TES_GetCellPriority(tes_f, parentCell, nullptr);

    int weaponState = (int)apActor->weaponBits.nWeaponState;
    if (weaponState >= 3)
    {
        ((DrawWeaponFn)apActor->__vftable[0x648 / 8])(apActor, false);
        return;
    }
    if (weaponState != 0)
        return;

    if (!BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(apActor, (const void*)((char*)this->pMiddleHigh->SubGraphHandleA_pBuffer + 0xc0), &priority))
        return;

    const void* keyword = InteractionUtils_GetPassengerMountKeyword();
    if (((HasKeywordFn)pHorse->keywordForm.__vftable[1])(&pHorse->keywordForm, keyword, nullptr)
        && PassengerInteraction_ActorsGettingOnOrOff(pHorse))
        return;

    BGSObjectInstanceT shield;
    ShieldResult* shieldData = Actor_GetCurrentShield(apActor, &shield);
    TBO_InstanceData* inst = shield.spInstanceData.pPtr;
    TESForm* shieldObject = shieldData->pObject;
    if (inst != nullptr && _InterlockedDecrement(&inst->refCount) == 0)
        ((void (__fastcall*)(TBO_InstanceData*, int))inst->__vftable[0])(inst, 1);
    if (shieldObject != nullptr)
        Actor_HideShield(apActor, true);

    ((SetPositionFn)apActor->__vftable[0x650 / 8])(apActor, &this->pMiddleHigh->ActorMountPosition, true);

    if (Actor_Mount(apActor, pHorse, false))
        AIProcess_AddToProcedureIndexRunning(this, apActor, 1);
    else
        Actor_InitiateMountPackage(apActor, pHorse);
}
}   // namespace f4m_140e5d4b0

// @f4 0x140e5d630
// AIProcess::ProcessDismountHorse_High   aiprocess_high.cpp:14776
namespace f4m_140e5d640 {
struct RefObject
{
    struct Table
    {
        void* slot0;
        void (*DeleteThis)(RefObject* object);
    };
    const Table* vtable;
    volatile long refCount;
    uint32_t unk0c;
};

struct Entity
{
    uint8_t unk00[0x20];
    RefObject refBase;
    uint8_t unk30[0x104];
    uint32_t flags;
};

struct Manager;
struct Key;

extern Key* TESObjectREFR_pPlayerRefr;

bool Actor_GetMount(Key* key, Entity** entity);
bool Actor_IsDismountable(Entity* entity);
void Actor_Dismount(Key* key, int32_t flag);
void AIProcess_AddToProcedureIndexRunning(Manager* manager, Key* key, int32_t flag);

struct EntityRef
{
    Entity* entity;

    void Release()
    {
        if (entity)
        {
            RefObject* base = &entity->refBase;
            if ((_InterlockedDecrement(&base->refCount) & 0x3ff) == 0)
            {
                base->vtable->DeleteThis(base);
            }
        }
    }
};

// Detaches the key from the manager unless its entity exists, differs from the default key and is not flagged.
void AIProcess_ProcessDismountHorse_High(Manager* manager, Key* key)
{
    EntityRef ref;
    ref.entity = 0;
    if (!Actor_GetMount(key, &ref.entity) || key == TESObjectREFR_pPlayerRefr || Actor_IsDismountable(ref.entity))
    {
        Actor_Dismount(key, 0);
        AIProcess_AddToProcedureIndexRunning(manager, key, 1);
        if (ref.entity)
        {
            ref.entity->flags &= ~0x20u;
        }
    }
    ref.Release();
}
}   // namespace f4m_140e5d640

// @f4 0x140e5e6e0
// AIProcess::ProcessWarning_High   aiprocess_high.cpp:15433
namespace f4m_140e5e6f0 {
class BSFixedString {
public:
  const char *data;
  BSFixedString() throw();
  ~BSFixedString() throw();
};
class TESIdleForm;
class BGSAction;
class TESObjectREFR;
class AIProcess;
class Actor;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  volatile long refCount;
  void release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  explicit BSPointerHandle(unsigned v) { this->value = v; }
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
class TESForm {
public:
  virtual ~TESForm();
  char formIdentity[0x12];
  unsigned char formType;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  Handle GetHandle() throw();
};
class ActorState {
public:
  void **vtable;
  unsigned flags;
  unsigned GetSitSleepState() {
    return reinterpret_cast<unsigned (*)(ActorState *)>(vtable[36])(this);
  }
};
class Actor : public TESObjectREFR {
public:
  char referenceData[0x128 - 0x30];
  ActorState state;
  char animationData[0x2d0 - 0x138];
  unsigned boolBits;
  char processState[0x300 - 0x2d4];
  AIProcess *currentProcess;
  char actorData[0x43c - 0x308];
  unsigned moreFlags;
  bool IsTrespassing() const { return (moreFlags >> 12) & 1; }
  bool IsAnimationBlocked() const { return (boolBits >> 31) & 1; }
  void FaceTarget(TESObjectREFR *target) {
    reinterpret_cast<void (*)(Actor *, TESObjectREFR *)>(
        (*reinterpret_cast<void ***>(this))[97])(this, target);
  }
};
class TESBoundObject {
public:
  struct Methods {
    void *formMethods[51];
    TESObjectREFR *(*GetReference)(TESBoundObject *);
  } *methods;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->release();
    }
  }
  NiPointer &operator=(const NiPointer &rhs) {
    if (ptr != rhs.ptr) {
      T *old = ptr;
      if (rhs.ptr)
        _InterlockedIncrement(&rhs.ptr->refCount);
      ptr = rhs.ptr;
      if (old)
        old->release();
    }
    return *this;
  }
};
typedef NiPointer<TESObjectREFR> RefPointer;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.value;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        aHandle.value = 0;
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.value;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
class HighProcessData {
public:
  char state[0x3e4];
  float idleTimer;
  char idleSettings[0x410 - 0x3e8];
  void *currentIdle;
  char fileData[8];
  BSFixedString dynamicIdleFilename;
  unsigned idleTarget;
  char idleState[0x571 - 0x42c];
  bool bPlayIdle, bIdleStarted;
};
class AIProcess {
  void ProcessWarning_High(Actor *) throw();

public:
  void *pMiddleLow, *pMiddleHigh;
  HighProcessData *pHigh;
  char packageState[0xa8 - 0x18];
  TESBoundObject *pItemBeingUsed;
  char targetState[0xbc - 0xb0];
  Handle hTarget;
};
class TESPackage {
public:
  char formState[0x24];
  unsigned char type;
};
class TrespassPackage : public TESPackage {
public:
  char warningData[0xc8 - 0x25];
  float warningTimer;
};
struct DialogueState {
  char state[0x40];
  unsigned mode;
};
class BGSSynchronizedAnimationManager {
public:
  bool IsReferenceInSynchronizedScene(Handle) const throw();
};
extern BGSSynchronizedAnimationManager *DAT_1459d7608;
extern DialogueState *DAT_1458e2a30;
extern Actor *pPlayer_f;
extern unsigned BSUntypedPointerHandle_hNull, Main_iSceneIsComplex;
extern float DAT_14371ace8, DAT_14371acd0, DAT_14371b498;
extern __declspec(thread) void *Script_pCrimeVictim;
class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(float value) : f(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class ActionOutput {
public:
  BSFixedString AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() throw() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, Actor *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, Actor *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

class BGSDefaultObjectManager {
public:
  char formData[32];
  BGSAction *objects[394];
};
class BGSDialogueBranch;
extern class TESPackage *AIProcess_GetPackageThatIsRunning(AIProcess *self) throw();
extern bool AIProcess_SetTargetForPackage(AIProcess *self, class Actor *apActor) throw();
extern bool Actor_IsKnockedOut(Actor const *self) throw();
extern bool Actor_IsKnockedDown(Actor const *self) throw();
extern class BGSDefaultObjectManager &BSTSingletonImplicit_QInstance() throw();
extern bool BGSAnimationSystemUtils_RunActionOnActorGetFile(class Actor &arActor,
                          class TESActionData &arActionData,
                          class BSFixedString &arDynamicAnimationFilename,
                          bool abAllowActiveButReleasedRoots) throw();
extern bool AIProcess_ProcessGreet_2(AIProcess *self, class Actor *apActor, int aeType,
                          int aeSubtype, class TESObjectREFR *apTarget,
                          class BGSDialogueBranch *apBranch, bool abForceSub,
                          bool abStop, bool abQue, bool abSayCallBack) throw();
extern void TrespassPackage_ModWarning(TrespassPackage *self, int ainumb) throw();
extern void AIProcess_AddToProcedureIndexRunning(AIProcess *self, class Actor *apActor,
                          int ainumb) throw();

__forceinline bool CanPlayWarningIdle(AIProcess *process, Actor *actor) {
  if (!process->pHigh || (actor == pPlayer_f && DAT_1458e2a30->mode == 1))
    return false;
  BGSSynchronizedAnimationManager *manager = DAT_1459d7608;
  if (manager->IsReferenceInSynchronizedScene(actor->GetHandle()))
    return false;
  switch (actor->state.GetSitSleepState()) {
  case 0:
  case 3:
  case 7:
    break;
  default:
    return false;
  }
  return (actor->state.flags & 0x1e0000) != 0xc0000 &&
         !actor->IsAnimationBlocked() && !Actor_IsKnockedOut(actor) &&
         !Actor_IsKnockedDown(actor);
}

__forceinline void PlayWarningIdle(AIProcess *process, Actor *actor) {
  const Handle invalid(BSUntypedPointerHandle_hNull);
  RefPointer idleTarget;
  RefManager::GetSmartPointer(invalid, idleTarget);
  {
    RefPointer packageTarget;
    RefManager::GetSmartPointer(process->hTarget, packageTarget);
    idleTarget = packageTarget;
  }
  TESObjectREFR *target = process->pItemBeingUsed
                              ? process->pItemBeingUsed->methods->GetReference(
                                    process->pItemBeingUsed)
                              : idleTarget.ptr;
  if (process->pHigh->bPlayIdle) {
    BGSDefaultObjectManager &defaults = BSTSingletonImplicit_QInstance();
    TESActionData action(ActionInput::Normal, actor, defaults.objects[93],
                         target, ActionInput::Data(0));
    if (BGSAnimationSystemUtils_RunActionOnActorGetFile(*actor, action, process->pHigh->dynamicIdleFilename,
                      false) &&
        (action.pSequence || action.pAnimObjIdle)) {
      process->pHigh->bIdleStarted = false;
      process->pHigh->bPlayIdle = false;
      float timer = Main_iSceneIsComplex ? DAT_14371ace8 : DAT_14371acd0;
      if (process->pHigh)
        process->pHigh->idleTimer = timer;
      process->pHigh->currentIdle = 0;
      process->pHigh->idleTarget = BSUntypedPointerHandle_hNull;
    } else {
      process->pHigh->bPlayIdle = true;
    }
  }
}

// src: PC_PDB_2019 0x140e5e6f0
void AIProcess::ProcessWarning_High(Actor *apActor) throw() {
  TESPackage *package = AIProcess_GetPackageThatIsRunning(this);
  RefPointer sptarget;
  RefManager::GetSmartPointer(hTarget, sptarget);
  if (!sptarget.ptr) {
    AIProcess_SetTargetForPackage(this, apActor);
    RefManager::GetSmartPointer(hTarget, sptarget);
    if (!sptarget.ptr)
      return;
  }
  Actor *target =
      sptarget.ptr->formType == 0x41 ? static_cast<Actor *>(sptarget.ptr) : 0;
  if (!target)
    return;
  if (package && package->type == 0x17) {
    TrespassPackage *trespass = static_cast<TrespassPackage *>(package);
    if (target->IsTrespassing()) {
      if (trespass->warningTimer <= 0.0f) {
        Script_pCrimeVictim = 0;
        apActor->FaceTarget(0);
        if (CanPlayWarningIdle(this, apActor))
          PlayWarningIdle(this, apActor);
        AIProcess_ProcessGreet_2(this, apActor, 3, 0x39, pPlayer_f, 0, false, false,
                      false, false);
        trespass->warningTimer += DAT_14371b498;
        TrespassPackage_ModWarning(trespass, 1);
        AIProcess_AddToProcedureIndexRunning(this, apActor, -1);
      }
      return;
    }
  } else {
    apActor->FaceTarget(0);
    int subtype = 0x31;
    if (package && package->type == 0x22)
      subtype = 0x2e;
    AIProcess_ProcessGreet_2(apActor->currentProcess, apActor, 3, subtype, target, 0,
                  false, false, true, false);
  }
  AIProcess_AddToProcedureIndexRunning(this, apActor, 1);
}
}   // namespace f4m_140e5e6f0

// @f4 0x140e601a0
// AIProcess::ProcessSleepOneHour_High   aiprocess_high.cpp:17003
namespace f4m_140e601b0 {
extern "C" float DAT_142c4b1f0;

struct Interface_140e601b0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual int unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual bool unk250(void* arg, int zero, float value, bool flag);
};

struct Context_140e601b0 {
    uint8_t unk000[0x128];              
    Interface_140e601b0 target;         
};

Interface_140e601b0* AIProcess_GetPackageThatIsRunning(void* owner, Context_140e601b0* context);
void AIProcess_SetProcedureIndexRunning(void* owner, int zero);
void AIProcess_SetCurrentActionComplete(void* owner, bool flag);

bool AIProcess_ProcessSleepOneHour_High(void* owner, Context_140e601b0* context)
{
    Interface_140e601b0* obj = AIProcess_GetPackageThatIsRunning(owner, context);
    if (obj == 0)
        return false;
    if (obj->unk250(context, 0, DAT_142c4b1f0, false) || context->target.unk120() == 7)
    {
        AIProcess_SetCurrentActionComplete(owner, true);
        return false;
    }
    AIProcess_SetProcedureIndexRunning(owner, 0);
    return false;
}
}   // namespace f4m_140e601b0

// @f4 0x140e60230
// AIProcess::ProcessPickPocket_High   aiprocess_high.cpp:16660
namespace f4m_140e60240 {
// src: reasoned layout from this function: the second argument (flags at +0x130)
struct GuardedFlagsSubject {
    uint8_t unk000[0x130];
    uint32_t flags;   // 130
};

bool AIProcess_ProcessActivate_High(void* owner, GuardedFlagsSubject* subject, void* extra);   // the guarded work

// src: the function's name is not known. Sets flag 0x40000000 around AIProcess_ProcessActivate_High and clears it again when that succeeds.
void AIProcess_ProcessPickPocket_High(void* owner, GuardedFlagsSubject* subject)
{
    subject->flags |= 0x40000000;
    if (AIProcess_ProcessActivate_High(owner, subject, 0)) {
        subject->flags &= ~0x40000000u;
    }
}
}   // namespace f4m_140e60240

// @f4 0x140e60270
// AIProcess::ProcessKill_High   aiprocess_high.cpp:16669
namespace f4m_140e60280 {
// AIProcess::ProcessKill_High  // src: PDB 1.10.155

struct Actor;
struct TESObjectREFR;

struct BSHandleRefObject  // src: PDB 1.10.155
{
    virtual void slot0();
    virtual void DeleteThis();  // src: PDB 1.10.155
    unsigned int m_uiRefCount;  // src: PDB 1.10.155

    void DecRefHandle()  // src: F4SE
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR  // src: PDB 1.10.155
{
    bool(__fastcall** vtable)(TESObjectREFR*, bool);
    unsigned char pad0[0x12];
    unsigned char cFormType;  // src: PDB 1.10.155
    unsigned char formTail[5];
    BSHandleRefObject BSHandleRefObject;  // src: PDB 1.10.155

    bool IsDead(bool aCheck)  // src: PDB 1.10.155
    {
        return ((bool(__fastcall*)(TESObjectREFR*, bool))vtable[0x600 / 8])(this, aCheck);
    }
};

struct BSPointerHandleSmartPointer  // src: PDB 1.10.155
{
    TESObjectREFR* m_pObject;
};

struct AIProcess  // src: PDB 1.10.155
{
    unsigned char pad0[0xbc];
    unsigned int hTarget;  // src: PDB 1.10.155
};

extern "C" {
void BSPointerHandleManagerInterface_GetSmartPointer(void* apHandle, BSPointerHandleSmartPointer* spOut);  // BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer  // src: PDB 1.10.155
void AIProcess_EnterCombat(AIProcess* apThis, Actor* apActor, Actor* apTarget, void* apUnused);  // AIProcess::EnterCombat  // src: PDB 1.10.155
void AIProcess_ProcessActivate_High(AIProcess* apThis, Actor* apActor, void* apUnused);  // AIProcess::ProcessActivate_High  // src: PDB 1.10.155
}

void AIProcess_ProcessKill_High(AIProcess* this_, Actor* apActor)
{
    BSPointerHandleSmartPointer sptarget;  // src: PDB 1.10.155
    sptarget.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(&this_->hTarget, &sptarget);

    TESObjectREFR* m_pObject = sptarget.m_pObject;
    if (m_pObject != nullptr)
    {
        if (m_pObject->IsDead(false))
        {
            AIProcess_ProcessActivate_High(this_, apActor, nullptr);
        }
        else
        {
            Actor* target = m_pObject->cFormType == 0x41 ? reinterpret_cast<Actor*>(m_pObject) : nullptr;
            AIProcess_EnterCombat(this_, apActor, target, nullptr);
        }
        m_pObject->BSHandleRefObject.DecRefHandle();
    }
}
}   // namespace f4m_140e60280

// @f4 0x140e60320
// AIProcess::ProcessSteal_High   aiprocess_high.cpp:16827
namespace f4m_140e60330 {
// src: reasoned layout from this function: the second argument (flags at +0x130)
struct GuardedFlagsSubject {
    uint8_t unk000[0x130];
    uint32_t flags;   // 130
};

bool AIProcess_ProcessActivate_High(void* owner, GuardedFlagsSubject* subject, void* extra);   // the guarded work

// src: the function's name is not known. Sets flag 0x40000000 around AIProcess_ProcessActivate_High and clears it again when that succeeds.
void AIProcess_ProcessSteal_High(void* owner, GuardedFlagsSubject* subject)
{
    subject->flags |= 0x40000000;
    if (AIProcess_ProcessActivate_High(owner, subject, 0)) {
        subject->flags &= ~0x40000000u;
    }
}
}   // namespace f4m_140e60330

// @f4 0x140e605e0
// AIProcess::ClearData   aiprocess_high.cpp:1819
namespace f4m_140e605f0 {
// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140e605f0 (function name)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases and layouts of the
// stand-in types; untouched ranges are gaps named by their offset)

class TESBoundObject;
class TESObjectREFR;

// src: PDB 1.10.155 (base class, member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 0x140080790 (the destructor); src: PDB 1.10.155 (base; the size, 0x28)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    ~ExtraDataList();

    uint8_t unknown004[0x24];
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignment from a pointer, the dereference,
// getPtr, the comparison with a pointer and the conversion, Acquire and Release)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};

// src: PDB 1.10.155 (enumeration)
enum ACQUIRE_TYPE
{
    ACQUIRE_TYPE_NONE = -1,
    ACQUIRE_TYPE_ALREADY_HELD = 0,
    ACQUIRE_TYPE_NOOWNED_GROUND = 1,
    ACQUIRE_TYPE_NOOWNED_CONTAINER = 2,
    ACQUIRE_TYPE_BUY_NPC = 3,
    ACQUIRE_TYPE_STEALGROUND = 4,
    ACQUIRE_TYPE_PICKPOCKET = 5,
    ACQUIRE_TYPE_KILL = 6,
    ACQUIRE_TYPE_COUNT = 7
};

// src: PDB 1.10.155 (class, members; the size, 0x28)
struct ObjectstoAcquire
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;   // 00
    TESBoundObject* pObject;                                                // 08
    int iamount;                                                            // 10
    int iWantValue;                                                         // 14
    BSTSmartPointer<const ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;   // 18
    ACQUIRE_TYPE eType;                                                     // 20
    bool bSteal;                                                            // 24
    bool bKill;                                                             // 25
    uint8_t unknown026[0x2];
};

// src: PDB 1.10.155 (class template with its members, Remove and RemoveHead with their parameters)
template <class T>
class BSSimpleList
{
public:
    typedef void (*DeallocateFunction)(BSSimpleList* apNode, void* apArgument);

    ~BSSimpleList() { RemoveAll(0, 0); }

    bool IsEmpty() const { return !m_pkNext && !m_item; }
    void RemoveAll(DeallocateFunction apDeallocateFn, void* apArg);
    void Remove(const T& item, DeallocateFunction apDeallocateFn, void* apArg)
    {
        if (IsEmpty())
            return;
        BSSimpleList* pNode = this;
        BSSimpleList* pPrevious = this;
        while (pNode && pNode->m_item != item)
        {
            pPrevious = pNode;
            pNode = pNode->m_pkNext;
        }
        if (pNode)
        {
            if (pNode == this)
            {
                if (m_pkNext)
                {
                    BSSimpleList* pSecond = m_pkNext;
                    m_pkNext = pSecond->m_pkNext;
                    m_item = pSecond->m_item;
                    pSecond->m_pkNext = 0;
                    if (apDeallocateFn)
                        apDeallocateFn(pSecond, apArg);
                    else
                        delete pSecond;
                }
                else
                {
                    m_item = T();
                }
            }
            else
            {
                pPrevious->m_pkNext = pNode->m_pkNext;
                pNode->m_pkNext = 0;
                if (apDeallocateFn)
                    apDeallocateFn(pNode, apArg);
                else
                    delete pNode;
            }
        }
    }

    void RemoveHead(DeallocateFunction apDeallocateFn, void* apArg)
    {
        BSSimpleList* pSecond = m_pkNext;
        if (pSecond)
        {
            m_pkNext = pSecond->m_pkNext;
            m_item = pSecond->m_item;
            pSecond->m_pkNext = 0;
            if (apDeallocateFn)
                apDeallocateFn(pSecond, apArg);
            else
                delete pSecond;
        }
        else
        {
            m_item = T();
        }
    }

    T m_item;                  // 00
    BSSimpleList* m_pkNext;    // 08
};

// src: PDB 1.10.155 (class, the method, members at their offsets; the size, 0xe8, gaps named by their offset)
class AIProcess
{
public:
    void ClearData();

    uint8_t unknown000[0x68];
    BSSimpleList<ObjectstoAcquire*> ObjectList;          // 68
    BSSimpleList<TESObjectREFR*> GenericLocationsList;   // 78
    ObjectstoAcquire* pAcquireObject;                    // 88
    ObjectstoAcquire* pSavedAcquireObject;               // 90
    uint8_t unknown098[0x50];
};

// src: PC_PDB_2019 0x140e605f0
void AIProcess::ClearData()
{
    if (pAcquireObject)
    {
        if (pSavedAcquireObject == pAcquireObject)
            pSavedAcquireObject = 0;
        delete pAcquireObject;
        pAcquireObject = 0;
    }
    if (pSavedAcquireObject)
    {
        delete pSavedAcquireObject;
        pSavedAcquireObject = 0;
    }

    while (!ObjectList.IsEmpty())
    {
        ObjectstoAcquire* pItem = ObjectList.m_item;
        if (pItem)
        {
            ObjectList.Remove(pItem, 0, 0);
            delete pItem;
        }
    }

    while (GenericLocationsList.m_pkNext)
    {
        BSSimpleList<TESObjectREFR*>* pNext = GenericLocationsList.m_pkNext->m_pkNext;
        GenericLocationsList.m_pkNext->m_pkNext = 0;
        delete GenericLocationsList.m_pkNext;
        GenericLocationsList.m_pkNext = pNext;
    }
    GenericLocationsList.m_item = 0;
}
}   // namespace f4m_140e605f0

// @f4 0x140e610e0
// <lambda_953a24146249ab4cc870d4d9baa2b2d5>::operator()   aiprocess.h:1380
namespace f4m_140e610f0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_953a2414_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140e610f0

// @f4 0x140e61110
// <lambda_a0e9cc4bcfd3b73dc5fb3527273f21f9>::operator()   aiprocess.h:1395
namespace f4m_140e61120 {
struct Target;
void BSTArray_Add_3(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_a0e9cc4b_op_call(Target** slot)
{
    BSTArray_Add_3(*slot);
    return 1;
}
}   // namespace f4m_140e61120

// @f4 0x140e61130
// AIProcessPriv::FindDoorsToSendYellAlarm   aiprocess_high.cpp:6827
namespace f4m_140e61140 {
struct Object;
struct Type1_e0;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0xcc];
	Type1_e0* pe0;
};

struct Type1_e0
{
	char pad00[0x1a];
	unsigned char u1a;
};

unsigned __int64 TESObjectREFR_GetTeleport(Object*, unsigned __int64, unsigned int);
void BSTArray_Add_4(unsigned __int64, void*);

unsigned char AIProcessPriv_FindDoorsToSendYellAlarm(Object* apThis, unsigned __int64 auiArg1)
{
	if (apThis)
	{
	unsigned int v0 = apThis->u10;
	if (!((unsigned char)(v0 >> 5) & 1))
	{
	if (!((unsigned char)(v0 >> 0xe) & 1))
	{
	if (apThis->pe0->u1a == 0x20)
	{
	unsigned __int64 r0 = TESObjectREFR_GetTeleport(apThis, auiArg1, v0 >> 0xe);
	if (r0)
	{
	BSTArray_Add_4(auiArg1, &apThis);
	}
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_140e61140

// @f4 0x140e613b0
// PendingHeadTrackQueue::InitSDM   aiprocess_high.cpp:8687
namespace f4m_140e613c0 {
extern uint8_t DAT_145ac7520[0x400];   // the cleared buffer
extern uint32_t DAT_145ac74d0;          // its count

// src: the function's name is not known. Clears the 0x400-byte buffer DAT_145ac7520 and its count DAT_145ac74d0.
void PendingHeadTrackQueue_InitSDM()
{
    memset(DAT_145ac7520, 0, 0x400);
    DAT_145ac74d0 = 0;
}
}   // namespace f4m_140e613c0

// @f4 0x140e613e0
// PendingHeadTrackQueue::KillSDM   aiprocess_high.cpp:8693
namespace f4m_140e613f0 {
extern uint8_t DAT_145ac7520[0x400];   // the cleared buffer
extern uint32_t DAT_145ac74d0;          // its count

// src: the function's name is not known. Clears the 0x400-byte buffer DAT_145ac7520 and its count DAT_145ac74d0.
void PendingHeadTrackQueue_KillSDM()
{
    memset(DAT_145ac7520, 0, 0x400);
    DAT_145ac74d0 = 0;
}
}   // namespace f4m_140e613f0

// @f4 0x140e61410
// PendingHeadTrackQueue::Update   aiprocess_high.cpp:8737
namespace f4m_140e61420 {
struct MiddleHighProcessData
{
    char pad000[0x408];
    NiPoint3 LookAtLocation;
    char pad414[0x96];
    bool bLookAt;
};

struct ActorFlags
{
    unsigned int Flags;
};

struct Actor
{
    char pad00[0x10];
    unsigned int iFormFlags;
    char pad14[0x2bc];
    ActorFlags m_uFlags;
    char pad2d4[0x2c];
    void* pCurrentProcess;
};

struct PendingTrack
{
    Actor* pActor;
    MiddleHighProcessData* pData;
    NiPoint3 TargetLocation;

    PendingTrack& operator=(const PendingTrack& rhs)
    {
        pActor = rhs.pActor;
        pData = rhs.pData;
        TargetLocation.x = rhs.TargetLocation.x;
        TargetLocation.y = rhs.TargetLocation.y;
        TargetLocation.z = rhs.TargetLocation.z;
        return *this;
    }
};

extern float DAT_145ac7450[];
extern unsigned int DAT_145ac74d0;
extern BSSpinLock DAT_145ac7518;
extern PendingTrack DAT_145ac7520[];

// src: PC_PDB_2019 0x140e61420
namespace PendingHeadTrackQueue
{
    void Update(float afTime)
    {
        DAT_145ac7518.Lock();
        for (unsigned int i = 0; i < DAT_145ac74d0; )
        {
            float remaining = DAT_145ac7450[i] - afTime;
            if (!(remaining >= 0.0f))
            {
                MiddleHighProcessData* pData = DAT_145ac7520[i].pData;
                Actor* pActor = DAT_145ac7520[i].pActor;
                if (pData->bLookAt
                    && ((unsigned char)(pActor->m_uFlags.Flags >> 9) & 1) == 0
                    && ((unsigned char)(pActor->iFormFlags >> 21) & 1) == 0
                    && ((unsigned char)(pActor->m_uFlags.Flags >> 1) & 1) != 0
                    && pActor->pCurrentProcess != nullptr)
                {
                    pData->LookAtLocation = DAT_145ac7520[i].TargetLocation;
                }
                if (DAT_145ac74d0 > 1)
                {
                    DAT_145ac7450[i] = DAT_145ac7450[DAT_145ac74d0 - 1];
                    DAT_145ac7520[i] = DAT_145ac7520[DAT_145ac74d0 - 1];
                }
                --DAT_145ac74d0;
            }
            else
            {
                DAT_145ac7450[i] = remaining;
                ++i;
            }
        }
        DAT_145ac7518.Unlock();
    }
}
}   // namespace f4m_140e61420

// @f4 0x140e61590
// PendingHeadTrackQueue::DoLookAt   aiprocess_high.cpp:8698
namespace f4m_140e615a0 {
void PendingHeadTrackQueue_DoLookAt(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x4aa);
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x2d0);
    if ((static_cast<uint8_t>((value2 >> 9)) & 1) != 0) {
        return;
    }
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if ((static_cast<uint8_t>((value3 >> 0x15)) & 1) != 0) {
        return;
    }
    if ((static_cast<uint8_t>((value2 >> 1)) & 1) == 0) {
        return;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x300);
    if (value4 == 0) {
        return;
    }
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg3);
    *reinterpret_cast<uint32_t*>(arg1 + 0x408) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg3 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x40c) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg3 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x410) = value9;
    return;
}
}   // namespace f4m_140e615a0

// @f4 0x140e615f0
// PendingHeadTrackQueue::AddPending   aiprocess_high.cpp:8719
namespace f4m_140e61600 {
struct MiddleHighProcessData {
	char unk000[0x408];
	NiPoint3 LookAtLocation;
	char unk414[0x96];
	bool bLookAt;
};

struct PendingTrackStaticData {
	Actor* pActor;
	MiddleHighProcessData* pData;
	NiPoint3 TargetLocation;
};

extern unsigned int DAT_145ac74d0;
extern BSSpinLock DAT_145ac7518;
extern float DAT_145ac7450[32];
extern PendingTrackStaticData DAT_145ac7520[32];

namespace PendingHeadTrackQueue {
bool CheckPendingAndUpdateTarget(MiddleHighProcessData* apData, const NiPoint3& arTargetLocation);

// src: PC_PDB_2019 0x140e61600
void AddPending(float afTime, Actor* apActor, MiddleHighProcessData* apData, const NiPoint3& arTargetLocation)
{
	DAT_145ac7518.Lock();
	if (DAT_145ac74d0 == 32) {
		if (apData->bLookAt) {
			unsigned int uiFlags = *(unsigned int*)apActor->m_uFlags;
			if (!(bool)((uiFlags >> 9) & 1) && !(bool)((apActor->iFormFlags >> 21) & 1) && (bool)((uiFlags >> 1) & 1) && apActor->pCurrentProcess)
				apData->LookAtLocation = arTargetLocation;
		}
	} else if (!CheckPendingAndUpdateTarget(apData, arTargetLocation)) {
		DAT_145ac7450[DAT_145ac74d0] = afTime;
		DAT_145ac7520[DAT_145ac74d0].pActor = apActor;
		DAT_145ac7520[DAT_145ac74d0].pData = apData;
		DAT_145ac7520[DAT_145ac74d0].TargetLocation = arTargetLocation;
		++DAT_145ac74d0;
	}
	DAT_145ac7518.Unlock();
}
}
}   // namespace f4m_140e61600

// @f4 0x140e61730
// PendingHeadTrackQueue::RemovePending   aiprocess_high.cpp:8753
namespace f4m_140e61740 {
// addr: 0x140e61740
// src: PC_PDB_2019 0x140e61740
// src: reasoned from the global count, the entry array and the order array

struct MiddleHighProcessData;

struct HeadTrackPoint_140e61740 {
    float x;
    float y;
    float z;
    HeadTrackPoint_140e61740& operator=(const HeadTrackPoint_140e61740& a)
    {
        x = a.x;
        y = a.y;
        z = a.z;
        return *this;
    }
};

struct PendingHeadTrackEntry_140e61740 {
    void* ptr00;
    MiddleHighProcessData* data;
    HeadTrackPoint_140e61740 point;
};

extern uint32_t DAT_145ac74d0;
extern PendingHeadTrackEntry_140e61740 DAT_145ac7520[32];
extern uint32_t DAT_145ac7450[32];

void PendingHeadTrackQueue_RemovePending(MiddleHighProcessData* apData)
{
    uint32_t count = DAT_145ac74d0;
    uint32_t i = 0;
    if (count == 0)
        return;
    do {
        if (DAT_145ac7520[i].data == apData) {
            if (count > 1) {
                DAT_145ac7450[i] = DAT_145ac7450[count - 1];
                PendingHeadTrackEntry_140e61740& last = DAT_145ac7520[count - 1];
                DAT_145ac7520[i] = last;
            }
            --count;
            i = count;
        }
        ++i;
    } while (i < count);
    DAT_145ac74d0 = count;
}
}   // namespace f4m_140e61740

// @f4 0x140e617f0
// `anonymous namespace'::SaveGame_AvoidArea   aiprocess_high.cpp:410
namespace f4m_140e61800 {
extern void PathingStreamSaveGame_ctor(void* saveStream, void* stream);
extern void PathingStreamSaveGame_dtor(void* saveStream);
extern void BSPathingAvoidNode_Write(void* source, void* saveStream);
extern void BGSSaveGameBuffer_ExpandBuffer(void* stream, uint32_t newSize);
extern void BGSSaveGameBuffer_SaveFormID_2(void* stream, void* handle, int flags);

// Write stream carrying a byte buffer: data at +8, byte capacity at +0x10,
// current byte count at +0x14.  src: reasoned name.
struct WriteStream
{
    void* vtable;       // +0x00
    char* data;         // +0x08
    uint32_t capacity;  // +0x10
    uint32_t size;      // +0x14
};

// The path object being saved: a float at +0x24 and a trailing handle.
// src: reasoned name.
struct PathSource
{
    char reserved[0x24]; // +0x00
    float value;         // +0x24
    void* handle;        // +0x28
};

// The temporary save-game stream wrapper.  src: reasoned name.
struct SaveStream
{
    void* vtable; // +0x00
    void* stream; // +0x08
};

void SaveGame_AvoidArea_f(PathSource* source, WriteStream* stream)
{
    SaveStream local;
    PathingStreamSaveGame_ctor(&local, stream);
    BSPathingAvoidNode_Write(source, &local);

    uint32_t newSize = stream->size + 4;
    float value = source->value;
    if (newSize > stream->capacity)
        BGSSaveGameBuffer_ExpandBuffer(stream, newSize);

    *(float*)(stream->data + stream->size) = value;
    stream->size = newSize;

    BGSSaveGameBuffer_SaveFormID_2(stream, source->handle, 0);
    PathingStreamSaveGame_dtor(&local);
}
}   // namespace f4m_140e61800

// @f4 0x140e61920
// `anonymous namespace'::ClearAvoidAreas   aiprocess_high.cpp:431
namespace f4m_140e61930 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Node_140e61930 {
    uint8_t unk00[0x30];
    Node_140e61930* next;
};

struct List_140e61930 {
    Node_140e61930* head;
};

extern "C" void ClearAvoidAreas_f(List_140e61930* self)
{
    Node_140e61930* node = self->head;
    if (node != nullptr) {
        do {
            Node_140e61930* cur = node;
            node = node->next;
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, cur, false);
        } while (node != nullptr);
        self->head = node;
    } else {
        self->head = nullptr;
    }
}
}   // namespace f4m_140e61930

// @f4 0x140e61ae0
// `anonymous namespace'::LoadGame_DetectionEvent   aiprocess_high.cpp:456
namespace f4m_140e61af0 {
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* src, uint32_t size, uint32_t align);
extern "C" void AITimeStamp_LoadGame(void* dest, void* src);
extern "C" void BGSLoadGameBuffer_LoadFormID_3(void* dest, void* src);

extern "C" void LoadGame_DetectionEvent_f(void* self, void* src)
{
    BGSLoadGameBuffer_LoadDataEndian(src, self, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(src, reinterpret_cast<uint8_t*>(self) + 4, 12, 4);
    AITimeStamp_LoadGame(reinterpret_cast<uint8_t*>(self) + 0x10, src);
    BGSLoadGameBuffer_LoadFormID_3(src, reinterpret_cast<uint8_t*>(self) + 0x14);
}
}   // namespace f4m_140e61af0

// @f4 0x140e62360
// `anonymous namespace'::SaveGame_ReanimateData   aiprocess_high.cpp:510
namespace f4m_140e62370 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    __forceinline void DecRefHandle() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

struct TESObjectREFR {
    uint8_t unk00[0x1a];
    uint8_t formType;
    uint8_t unk1b[5];
    BSHandleRefObject handleRef;
};

bool BSPointerHandleManagerInterface_GetSmartPointer_3(const uint32_t& handle, TESObjectREFR*& out);


__forceinline TESObjectREFR* LookupRef(uint32_t handle) {
    TESObjectREFR* out = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_3(handle, out);
    return out;
}

struct PackageTarget {
    void BGSSaveGameBuffer_SaveFormID_2(void* object, void* extra);
};

struct TargetPair {
    void SaveGame_ReanimateData_f(PackageTarget* target);

    uint32_t handle;
    uint32_t unk04;
    void* fallback;
};

// Feeds the referenced object, then the fallback, to the target.
void TargetPair::SaveGame_ReanimateData_f(PackageTarget* target) {
    TESObjectREFR* ref = LookupRef(handle);
    target->BGSSaveGameBuffer_SaveFormID_2(ref, 0);
    if (ref) {
        ref->handleRef.DecRefHandle();
    }
    target->BGSSaveGameBuffer_SaveFormID_2(fallback, 0);
}
}   // namespace f4m_140e62370

// @f4 0x140e623f0
// `anonymous namespace'::LoadGame_ReanimateData   aiprocess_high.cpp:518
namespace f4m_140e62400 {
uint64_t BGSLoadGameBuffer_LoadFormID_2(uint64_t, uint64_t);
uint64_t BGSLoadGameBuffer_LoadFormID(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436cec98[];
extern unsigned char DAT_1436cb140[];

uint64_t LoadGame_ReanimateData_f(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    BGSLoadGameBuffer_LoadFormID_2(arg2, arg1);
    outputValue1 = 0;
    BGSLoadGameBuffer_LoadFormID(arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value4 = outputValue1;
    const uint64_t callResult3 = TESForm_GetFormByNumericID(value4);
    const uint64_t callResult4 = RTDynamicCast(callResult3, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436cec98), 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult4;
    return callResult4;
}
}   // namespace f4m_140e62400

// @f4 0x140e62540
// `anonymous namespace'::LoadGame_QueuedDialogType   aiprocess_high.cpp:586
namespace f4m_140e62550 {
// src: RTTI
class TESTopic : public TESForm
{
public:
    virtual ~TESTopic();
};

// src: RTTI
class TESTopicInfo : public TESForm
{
public:
    virtual ~TESTopicInfo();
};

struct Reader;

void BGSLoadGameBuffer_LoadDataEndian(Reader* reader, void* destination, uint32_t size, uint32_t align);
void BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* value);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form ID from the reader and resolves it.
inline TESForm* ReadForm_140e62550(Reader* reader)
{
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &formID);
    return TESForm_GetFormByNumericID(formID);
}

struct TopicLoadData_140e62550
{
    uint32_t        unk00;
    uint32_t        unk04;
    TESTopic*       topic;
    TESTopicInfo*   info;
    TESObjectREFR*  reference;
};

void LoadGame_QueuedDialogType_f(TopicLoadData_140e62550* data, Reader* reader)
{
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->unk00, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->unk04, 4, 4);

    data->topic = dynamic_cast<TESTopic*>(ReadForm_140e62550(reader));
    data->info = dynamic_cast<TESTopicInfo*>(ReadForm_140e62550(reader));
    data->reference = dynamic_cast<TESObjectREFR*>(ReadForm_140e62550(reader));
}
}   // namespace f4m_140e62550

// @f4 0x140e62650
// `anonymous namespace'::SaveGame_QueuedDialogType   aiprocess_high.cpp:597
namespace f4m_140e62660 {
uint64_t BGSSaveGameBuffer_SaveDataEndian(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);
uint64_t BGSSaveGameBuffer_SaveFormID_2(uint64_t, uint64_t, uint32_t);

uint64_t SaveGame_QueuedDialogType_f(uint64_t arg1, uint64_t arg2)
{
    BGSSaveGameBuffer_SaveDataEndian(arg2, arg1, 4, 4, 0);
    BGSSaveGameBuffer_SaveDataEndian(arg2, arg1 + 0x4, 4, 4, 0);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    BGSSaveGameBuffer_SaveFormID_2(arg2, value3, 0);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    BGSSaveGameBuffer_SaveFormID_2(arg2, value5, 0);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    return BGSSaveGameBuffer_SaveFormID_2(arg2, value7, 0);
}
}   // namespace f4m_140e62660

// @f4 0x140e627c0
// `anonymous namespace'::FindActorEyeObject   aiprocess_high.cpp:1219
namespace f4m_140e627d0 {
// Returns the extra-data list at +0xe0.  src: reasoned name
extern "C" void* Actor_GetNPC(void* aSelf);

// Finds the first entry with the given type.  src: reasoned name
extern "C" void* TESNPC_GetHeadPart(void* aList, int aType);

// Finds or creates the named child node.  src: reasoned name
extern "C" void* BSUtilities_GetObjectByName(void* aOwner, void* aName, bool aLookup, bool aCreate);

// The engine's global player object.  src: reasoned name
extern "C" void* pPlayer_f;

// The virtual table of a reference-counted object.  src: reasoned name
struct RefObjectVtbl
{
    void* m_pad000;                    // +0x00
    void (*m_pDestroy)(void* aSelf);   // +0x08
};

// A reference-counted object.  src: reasoned name
struct RefObject
{
    RefObjectVtbl* m_pVtbl;  // +0x00
    long m_iRefs;            // +0x08
};

// A smart pointer to a reference-counted object.  src: reasoned name
struct RefPtr
{
    RefObject* m_pObject;  // +0x00
};

// The part of a reference's virtual table this routine reaches.  src: reasoned name
struct SelfVtbl
{
    char pad000[0x460];
    void* (*m_pfn460)(void* aSelf);  // +0x460
};

// The part of the global player's virtual table this routine reaches.  src: reasoned name
struct GlobalVtbl
{
    char pad000[0x590];
    void* (*m_pfn590)(void* aSelf);  // +0x590
};

// The reference object.  src: reasoned name
struct Self
{
    SelfVtbl* m_pVtbl;   // +0x00
    char pad008[0xd8];
    void* m_pFieldE0;    // +0xe0
};

// Resolves the scene-graph node for the reference's extra data.
// src: reasoned name
void FindActorEyeObject_f(Self* self, RefPtr* out)
{
    if (self == NULL)
        return;

    void* list = Actor_GetNPC(self);
    void* found = TESNPC_GetHeadPart(list, 2);
    if (found == NULL)
        return;

    void* owner;
    if (self == (Self*)pPlayer_f)
        owner = ((GlobalVtbl*)((Self*)pPlayer_f)->m_pVtbl)->m_pfn590(pPlayer_f);
    else
        owner = self->m_pVtbl->m_pfn460(self);

    bool flag = true;
    RefObject* result = (RefObject*)BSUtilities_GetObjectByName(owner, (void*)((char*)found + 0x170), flag, flag);

    RefObject* old = out->m_pObject;
    if (old != result)
    {
        if (result != NULL)
            _InterlockedIncrement(&result->m_iRefs);
        out->m_pObject = result;
        if (old != NULL)
        {
            long refs = _InterlockedDecrement(&old->m_iRefs);
            if (refs == 0)
                old->m_pVtbl->m_pDestroy(old);
        }
    }
}
}   // namespace f4m_140e627d0

// @f4 0x140e62870
// `anonymous namespace'::FindActorEyeGeometry   aiprocess_high.cpp:1229
namespace f4m_140e62880 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual void s140();
    virtual void s141();
    virtual void s142();
    virtual void s143();
    virtual void s144();
    virtual void s145();
    virtual void s146();
    virtual void s147();
    virtual void s148();
    virtual void s149();
    virtual void s150();
    virtual void s151();
    virtual void s152();
    virtual void s153();
    virtual void s154();
    virtual void s155();
    virtual void s156();
    virtual void s157();
    virtual void s158();
    virtual void s159();
    virtual void s160();
    virtual void s161();
    virtual void s162();
    virtual void s163();
    virtual void s164();
    virtual void s165();
    virtual void s166();
    virtual void s167();
    virtual void s168();
    virtual void s169();
    virtual void s170();
    virtual void s171();
    virtual void s172();
    virtual void s173();
    virtual void s174();
    virtual void s175();
    virtual void s176();
    virtual void s177();
    virtual __int64 s178();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual __int64 s140();
};
struct vc2 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual __int64 s8();
};
struct vc3 {
    virtual void s0();
    virtual void s1();
};
struct vc4 {
    virtual void s0();
    virtual void s1();
};

extern unsigned char pPlayer_f[];
__int64 TESNPC_GetHeadPart(__int64, unsigned int);
__int64 Actor_GetNPC();
__int64 BSUtilities_GetObjectByName(__int64, __int64, bool, bool);

void FindActorEyeGeometry_f(__int64 a0, __int64 a1)
{
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1012;
    __int64 v1027;
    __int64 v1036;
    __int64 v1037;
    __int64 v1043;
    __int64 v1053;
    __int64 v1073;
    __int64 v1083;
    __int64 v1088;
    __int64 v1097;
    __int64 v1115;
    __int64 t13;
    __int64 t19;
    __int64 t23;
    int t25;
    __int64 t29;
    int t31;
    v1005 = (unsigned int)((unsigned int)0);
    v1006 = (__int64)((__int64)(a1));
    v1007 = (__int64)((__int64)(a0));
    if ((__int64)(a0) != (__int64)0) {
        v1012 = (__int64)Actor_GetNPC();
        v1027 = (__int64)TESNPC_GetHeadPart((__int64)(v1012), (unsigned int)((unsigned int)(v1005) + (unsigned int)2));
        v1036 = (__int64)(v1027);
        if (v1027 != (__int64)0) {
            v1037 = (__int64)((__int64)(*(__int64*)pPlayer_f));
            if (v1007 == v1037) {
                (*(__int64*)((char*)(v1037)));
                v1043 = (__int64)((vc0*)(v1037))->s178();
            } else {
                (*(__int64*)((char*)(v1007)));
                v1053 = (__int64)(v1007);
                v1043 = (__int64)((vc1*)(v1053))->s140();
            }
            v1073 = (__int64)BSUtilities_GetObjectByName((__int64)(v1043), (__int64)(v1036 + (__int64)368), true, true);
            if (v1073 != (__int64)0) {
                t13 = (__int64)((__int64)&*(int*)((char*)(v1073) + 8));
                _InterlockedIncrement((long*)(t13));
                (*(__int64*)((char*)(v1073)));
                v1083 = (__int64)(v1073);
                v1005 = (__int64)(v1073);
                v1088 = (__int64)((vc2*)(v1083))->s8();
                goto L140e6290c;
            }
        }
    }
    v1088 = (__int64)(v1005);
    L140e6290c:;
    v1097 = (__int64)(*(__int64*)((char*)(v1006)));
    if (v1097 != v1088) {
        if (v1088 != (__int64)0) {
            t19 = (__int64)((__int64)&*(int*)((char*)(v1088) + 8));
            _InterlockedIncrement((long*)(t19));
        }
        *(__int64*)((char*)(v1006)) = (__int64)(v1088);
        if (v1097 != (__int64)0) {
            t23 = (__int64)((__int64)&*(int*)((char*)(v1097) + 8));
            t25 = (int)_InterlockedDecrement((long*)(t23));
            if (t25 == (int)0) {
                (*(__int64*)((char*)(v1097)));
                ((vc3*)(v1097))->s1();
            }
        }
    }
    if (v1005 != (__int64)0) {
        t29 = (__int64)((__int64)&*(int*)((char*)(v1005) + 8));
        t31 = (int)_InterlockedDecrement((long*)(t29));
        if (t31 == (int)0) {
            (*(__int64*)((char*)(v1005)));
            v1115 = (__int64)(v1005);
            ((vc4*)(v1115))->s1();
        }
    }
    return;
}
}   // namespace f4m_140e62880

// @f4 0x140e62950
// `anonymous namespace'::SetupEyeTrackingTarget   aiprocess_high.cpp:1236
namespace f4m_140e62960 {
class Actor;
class BSFixedString;
class NiNode;

class NiPoint2
{
public:
    float x;
    float y;
};

class NiRefObject
{
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();

    void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRefCount() throw()
    {
        long lRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (lRefCount == 0)
            DeleteThis();
        return lRefCount;
    }

    long m_uiRefCount;   // +0x08
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) throw() : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() throw()
    {
        T* pObject = m_pObject;
        if (pObject)
        {
            long lRefCount = _InterlockedDecrement(&pObject->m_uiRefCount);
            if (lRefCount == 0)
                pObject->DeleteThis();
        }
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BSShaderProperty
{
public:
    void SetTexCoordOffset(const NiPoint2& arOffset) throw();
};

class NiAVObject : public NiRefObject
{
public:
    virtual void Unused10() throw();   // placeholder: slot not used here
    virtual void Unused18() throw();   // placeholder: slot not used here
    virtual NiNode* IsNode() throw();  // +0x20

    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    NiNode* m_pkParent;     // +0x28
};

class NiNode : public NiAVObject
{
};

class BSGeometry : public NiAVObject
{
public:
    uint64_t uiUnknown30;    // meaning unknown
    uint64_t uiUnknown38;    // meaning unknown
    uint64_t uiUnknown40;    // meaning unknown
    uint64_t uiUnknown48;    // meaning unknown
    uint64_t uiUnknown50;    // meaning unknown
    uint64_t uiUnknown58;    // meaning unknown
    uint64_t uiUnknown60;    // meaning unknown
    uint64_t uiUnknown68;    // meaning unknown
    uint64_t uiUnknown70;    // meaning unknown
    uint64_t uiUnknown78;    // meaning unknown
    uint64_t uiUnknown80;    // meaning unknown
    uint64_t uiUnknown88;    // meaning unknown
    uint64_t uiUnknown90;    // meaning unknown
    uint64_t uiUnknown98;    // meaning unknown
    uint64_t uiUnknownA0;    // meaning unknown
    uint64_t uiUnknownA8;    // meaning unknown
    uint64_t uiUnknownB0;    // meaning unknown
    uint64_t uiUnknownB8;    // meaning unknown
    uint64_t uiUnknownC0;    // meaning unknown
    uint64_t uiUnknownC8;    // meaning unknown
    uint64_t uiUnknownD0;    // meaning unknown
    uint64_t uiUnknownD8;    // meaning unknown
    uint64_t uiUnknownE0;    // meaning unknown
    uint64_t uiUnknownE8;    // meaning unknown
    uint64_t uiUnknownF0;    // meaning unknown
    uint64_t uiUnknownF8;    // meaning unknown
    uint64_t uiUnknown100;    // meaning unknown
    uint64_t uiUnknown108;    // meaning unknown
    uint64_t uiUnknown110;    // meaning unknown
    uint64_t uiUnknown118;    // meaning unknown
    uint64_t uiUnknown120;    // meaning unknown
    uint64_t uiUnknown128;    // meaning unknown
    uint64_t uiUnknown130;    // meaning unknown
    BSShaderProperty* pShaderProperty;   // +0x138 (name guessed)
};

class BSFaceGenAnimationData : public NiRefObject
{
};

struct HighProcessData
{
    uint64_t uiUnknown000;   // not used here
    uint64_t uiUnknown008;   // not used here
    uint64_t uiUnknown010;   // not used here
    uint64_t uiUnknown018;   // not used here
    uint64_t uiUnknown020;   // not used here
    uint64_t uiUnknown028;   // not used here
    uint64_t uiUnknown030;   // not used here
    uint64_t uiUnknown038;   // not used here
    uint64_t uiUnknown040;   // not used here
    void* pCurrentShout;   // +0x48 (TESShout*)
    uint32_t uiUnknown050;   // not used here
    float fVoiceTimeElapsed;   // +0x54
    float fVoiceRecoveryTime;   // +0x58
    float fHealthRegenDelay;   // +0x5C
    float fConditionRegenDelay;   // +0x60
    float fStaminaRegenDelay;   // +0x64
    float fAPRegenDelay;   // +0x68
    float fRadsRegenDelay;   // +0x6C
    void* pSandBoxLocation;   // +0x70 (const IAIWorldLocation*)
    uint64_t uiUnknown078;   // not used here
    uint64_t uiUnknown080;   // not used here
    uint64_t uiUnknown088;   // not used here
    uint64_t uiUnknown090;   // not used here
    uint64_t uiUnknown098;   // not used here
    uint64_t uiUnknown0A0;   // not used here
    uint64_t uiUnknown0A8;   // not used here
    uint64_t uiUnknown0B0;   // not used here
    uint64_t uiUnknown0B8;   // not used here
    uint64_t uiUnknown0C0;   // not used here
    uint64_t uiUnknown0C8;   // not used here
    uint64_t uiUnknown0D0;   // not used here
    uint64_t uiUnknown0D8;   // not used here
    uint64_t uiUnknown0E0;   // not used here
    uint64_t uiUnknown0E8;   // not used here
    uint64_t uiUnknown0F0;   // not used here
    uint64_t uiUnknown0F8;   // not used here
    uint64_t uiUnknown100;   // not used here
    uint64_t uiUnknown108;   // not used here
    uint64_t uiUnknown110;   // not used here
    uint64_t uiUnknown118;   // not used here
    uint64_t uiUnknown120;   // not used here
    uint64_t uiUnknown128;   // not used here
    uint64_t uiUnknown130;   // not used here
    uint64_t uiUnknown138;   // not used here
    uint64_t uiUnknown140;   // not used here
    uint64_t uiUnknown148;   // not used here
    uint64_t uiUnknown150;   // not used here
    uint64_t uiUnknown158;   // not used here
    uint64_t uiUnknown160;   // not used here
    uint64_t uiUnknown168;   // not used here
    float fMotionFeedbackTimer;   // +0x170
    float fLastBumpDirection;   // +0x174
    uint32_t uiUnknown178;   // not used here
    float fActivationHeight;   // +0x17C
    uint64_t uiUnknown180;   // not used here
    uint64_t uiUnknown188;   // not used here
    uint64_t uiUnknown190;   // not used here
    uint64_t uiUnknown198;   // not used here
    uint64_t uiUnknown1A0;   // not used here
    uint64_t uiUnknown1A8;   // not used here
    uint64_t uiUnknown1B0;   // not used here
    uint64_t uiUnknown1B8;   // not used here
    uint64_t uiUnknown1C0;   // not used here
    uint64_t uiUnknown1C8;   // not used here
    uint64_t uiUnknown1D0;   // not used here
    uint64_t uiUnknown1D8;   // not used here
    uint64_t uiUnknown1E0;   // not used here
    uint64_t uiUnknown1E8;   // not used here
    uint64_t uiUnknown1F0;   // not used here
    uint64_t uiUnknown1F8;   // not used here
    uint64_t uiUnknown200;   // not used here
    uint64_t uiUnknown208;   // not used here
    uint64_t uiUnknown210;   // not used here
    uint64_t uiUnknown218;   // not used here
    uint32_t uiUnknown220;   // not used here
    float fFadeAlpha;   // +0x224
    void* pTeleportFadeRef;   // +0x228 (TESObjectREFR*)
    float fElevatorFadeTimer;   // +0x230
    uint32_t uiUnknown234;   // not used here
    uint64_t uiUnknown238;   // not used here
    uint64_t uiUnknown240;   // not used here
    uint64_t uiUnknown248;   // not used here
    uint32_t uiUnknown250;   // not used here
    float fHeadTrackTargetTimer;   // +0x254
    uint64_t uiUnknown258;   // not used here
    uint32_t uiUnknown260;   // not used here
    float fHeadTrackHoldOffsetHoldTimer;   // +0x264
    float fHeadTrackTargetOffsetTimer;   // +0x268
    uint32_t uiEyeTrackHandle;   // +0x26C
};

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTestScenegraph,
        bool abTestChildren) throw();
};

namespace EyeTrackingService
{
    unsigned int AddEyeTarget(const NiPointer<BSGeometry>& arspGeometry, const NiPointer<NiNode>& arspHead,
        const NiPointer<NiAVObject>& arspTarget, const NiPointer<BSFaceGenAnimationData>& arspFaceGenData) throw();
}

extern unsigned int EyeTrackingService_uiInvalidEyeHandleC;   // invalid eye target handle
extern BSFixedString strLookupHead_f;  // strLookupHead
extern NiPoint2 DAT_145ac7500;       // PlayerEyeSwapUV
extern NiPoint2 NiPoint2_ZERO;
void FindActorEyeGeometry_f(const Actor* apActor, NiPointer<BSGeometry>& arspGeometry) throw();   // FindActorEyeGeometry

namespace
{
// src: PC_PDB_2019 0x140e62960
void SetupEyeTrackingTarget(HighProcessData& arData, const Actor* apActor, NiAVObject* apTarget,
    BSFaceGenAnimationData* apFaceAnimData) throw()
{
    if (arData.uiEyeTrackHandle != EyeTrackingService_uiInvalidEyeHandleC)
        return;

    NiPointer<BSGeometry> spgeo;
    FindActorEyeGeometry_f(apActor, spgeo);
    if (!spgeo)
        return;

    NiAVObject* pRoot = spgeo->m_pkParent->m_pkParent;
    NiAVObject* pHead = BSUtilities::GetObjectByName(pRoot, strLookupHead_f, true, true);
    if (!pHead)
        return;

    void** vt = *(void***)pHead;
    NiNode* pHeadNode = ((NiNode* (*)(NiAVObject*))vt[4])(pHead);
    if (pHeadNode)
    {
        NiPointer<BSFaceGenAnimationData> spfacegen(apFaceAnimData);
        arData.uiEyeTrackHandle = EyeTrackingService::AddEyeTarget(spgeo, pHeadNode, apTarget, spfacegen);
        if (spgeo->pShaderProperty)
        {
            spgeo->pShaderProperty->SetTexCoordOffset(DAT_145ac7500);
            DAT_145ac7500 = NiPoint2_ZERO;
        }
    }
}
}
}   // namespace f4m_140e62960

// @f4 0x140e62e20
// `anonymous namespace'::SetHeadTrackTargetUtil   aiprocess_high.cpp:1327
namespace f4m_140e62e30 {
struct Reference_140e62e30;

extern uint32_t BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle(uint32_t* handle, Reference_140e62e30* reference);
void OnNewHeadTrackTarget(void* self, void* a, void* b, void* c);

struct Reference_140e62e30
{
    uint8_t unk00[0x28];
    uint32_t handleBits;  
};

struct Object_140e62e30
{
    uint8_t unk00[0x234];
    uint32_t handles[6];          
    uint8_t hasRef[6];            
};

void SetHeadTrackTargetUtil_f(Object_140e62e30* self, void* a, void* b, int index, Reference_140e62e30* reference, void* extra)
{
    uint32_t handle;
    if (reference && (reference->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_CreateHandle(&resolved, reference);
        handle = resolved;
    }

    self->handles[index] = handle;
    self->hasRef[index] = reference != 0;

    if (reference)
        OnNewHeadTrackTarget(self, a, b, extra);
}
}   // namespace f4m_140e62e30

// @f4 0x140e62eb0
// `anonymous namespace'::SetHeadTrackTargetActorsOnly   aiprocess_high.cpp:1336
namespace f4m_140e62ec0 {
struct Object;

struct Object
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
    uint8_t pad1b[0xd];
    int m28; // +0x28
};

struct StackObj58
{
    int m0; // +0x0
};

extern int BSUntypedPointerHandle_hNull;
void* BSPointerHandleManagerInterface_CreateHandle(void*, void*, void*, int);
void* OnNewHeadTrackTarget(void*, void*, void*, void*);

void SetHeadTrackTargetActorsOnly_f(void* apArg1, void* apArg2, void* apArg3, int apArg4, Object* apArg5, void* apArg6)
{
    StackObj58 tmp;
    void* result;
    void* result2;
    unsigned char value;
    if (apArg5 != 0)
    {
        if ((apArg5->m1a == 0x41 ? apArg5 : 0) == 0)
        {
            goto L_38;
        }
        value = 1;
    }
    else
    {
        L_38: ;
        value = 0;
    }
    ((unsigned char*)apArg1)[(__int64)apArg4 + 588] = value;
    int value3;
    if (apArg5 != 0 && (apArg5->m28 & 0x3ff) == 0)
    {
        value3 = BSUntypedPointerHandle_hNull;
    }
    else
    {
        result = BSPointerHandleManagerInterface_CreateHandle(&tmp, apArg5, apArg3, apArg4);
        value3 = tmp.m0;
    }
    ((int*)apArg1)[(__int64)apArg4 + 141] = value3;
    if (value != 0)
    {
        result2 = OnNewHeadTrackTarget(apArg1, apArg2, apArg3, apArg6);
    }
}
}   // namespace f4m_140e62ec0

// @f4 0x140e62f80
// `anonymous namespace'::ClearHeadTrackTarget_OptionalDefaultHold   aiprocess_high.cpp:1353
namespace f4m_140e62f90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x234];
    int m234; // +0x234
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct StackObj50
{
    void* m0; // +0x0
};


extern int BSUntypedPointerHandle_hNull;
void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*, void*, int);
void* OnNewHeadTrackTarget(void*, void*, void*, void*);
void* SetHeadTrackTargetUtil_f(void*, void*, void*, int, void*, void*);

void ClearHeadTrackTarget_OptionalDefaultHold_f(void* apArg1, void* apArg2, void* apArg3, int apArg4, unsigned char apArg5, void* apArg6)
{
    StackObj50 tmp;
    Object* sub = (Object*)((uint8_t*)apArg1 + (__int64)apArg4 * 4);
    tmp.m0 = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&sub->m234, &tmp, apArg3, apArg4);
    sub->m234 = BSUntypedPointerHandle_hNull;
    ((unsigned char*)apArg1)[(__int64)apArg4 + 588] = 0;
    Object2* value8;
    if (apArg5 != 0 && tmp.m0 != 0)
    {
        void* value3 = tmp.m0;
        SetHeadTrackTargetUtil_f(apArg1, apArg2, apArg3, 0, tmp.m0, apArg6);
        value8 = (Object2*)value3;
    }
    else
    {
        void* value5 = tmp.m0;
        OnNewHeadTrackTarget(apArg1, apArg2, apArg3, apArg6);
        value8 = (Object2*)value5;
    }
    if (value8 != 0)
    {
        Object3* sub2 = (Object3*)&value8->m20;
        long result4 = _InterlockedExchangeAdd((long*)&sub2->m8, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub2->vf1();
        }
    }
}
}   // namespace f4m_140e62f90

// @f4 0x140e63140
// `anonymous namespace'::GetLipAnim_Util   aiprocess_high.cpp:1587
namespace f4m_140e63150 {
// The flagged object.  src: reasoned name
struct Obj
{
    char pad000[0x0c];
    unsigned int m_u0c;  // 0x0c
    char pad010[0x10];
    void* m_p20;         // 0x20
};

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x4a0];
    volatile Obj* m_p4a0;  // 0x4a0
};

// Returns the object's payload when its state is valid.
// src: reasoned name
void* GetLipAnim_Util_f(Self* self)
{
    if (self->m_p4a0 != NULL)
    {
        unsigned int masked = self->m_p4a0->m_u0c & 0x70000000;
        if ((masked + 0xD0000000u) & 0xEFFFFFFFu)
            return NULL;
        if (self->m_p4a0 != NULL)
            return self->m_p4a0->m_p20;
    }
    return NULL;
}
}   // namespace f4m_140e63150

// @f4 0x140e63180
// `anonymous namespace'::GetWaitingforLipFile   aiprocess_high.cpp:1592
namespace f4m_140e63190 {
bool GetWaitingforLipFile_f(int64_t argument1)
{
  bool result = false;

  if (*(int64_t *)(argument1 + 0x4a0) != 0) {
    uint32_t flags = *(uint32_t *)(*(int64_t *)(argument1 + 0x4a0) + 0xc) & 0x70000000;
    result = flags == 0x10000000 || flags == 0x20000000;
  }
  return result;
}
}   // namespace f4m_140e63190

// @f4 0x140e631b0
// `anonymous namespace'::GetNonMorphFaceManagementHandleIfNecessary   aiprocess_high.cpp:1597
namespace f4m_140e631c0 {
void NonMorphFaceManagement_RequestInstanceHandle(__int64, int, __int64, __int64);

void GetNonMorphFaceManagementHandleIfNecessary_f(__int64 a0, __int64 a1)
{
    ;
    __int64 v1002;
    unsigned int v1003;
    unsigned int v1004;
    unsigned int v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned char t3;
    ;
    if ((__int64)*(__int64*)((char*)((__int64)(a0))) == (__int64)0) {
        v1002 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 1048));
        v1003 = (unsigned int)(*(int*)((char*)(((__int64)(*(__int64*)((char*)((__int64)(a1)) + 1048)))) + 1600));
        if (v1003 == (unsigned int)0) {
            v1004 = (unsigned int)(*(int*)((char*)(v1002) + 416));
            v1005 = (unsigned int)(v1004 >> (int)1);
            t3 = (unsigned char)((unsigned char)(v1005) & (unsigned char)1);
            if (t3 != (unsigned char)0) {
                std::atomic_signal_fence(std::memory_order_seq_cst); v1003 = (unsigned int)((int)43);
            }
            std::atomic_signal_fence(std::memory_order_seq_cst); if (v1003 == (unsigned int)0) goto L140e6320b;
        }
        if ((int)*(int*)((char*)(v1002) + 1600) != (int)0) {
            v1006 = (__int64)(*(__int64*)((char*)(v1002) + 1584));
            v1007 = (__int64)((__int64)72 + (a1));
            NonMorphFaceManagement_RequestInstanceHandle((__int64)(a0), (int)((int)(v1003)), (__int64)(v1006), (__int64)(v1007));
            return;
        }
    }
    L140e6320b:;
    return;
}
}   // namespace f4m_140e631c0

// @f4 0x140e63210
// `anonymous namespace'::PlaySoundFile   aiprocess_high.cpp:1615
namespace f4m_140e63220 {
class LipSynchAnim;
class TESTopic;
class TESIdleForm;
class BGSSoundDescriptorForm;
struct BSSoundHandle {
  unsigned iSoundID;
  bool bAssumeSuccess;
  unsigned char eState;
};
class DialogueItem {
public:
  char responseState[32];
  TESTopic *pTopic;
};
class DialogueResponse {
public:
  char emotionData[24];
  BSFixedString strVoice;
  TESIdleForm *pSpeakerIdle, *pListenIdle;
  BGSSoundDescriptorForm *pVoiceSound;
  bool bUseEmotion, bSoundLip, bEndonSceneEnd;
};
struct LipEntry {
  unsigned NameID[3];
  volatile unsigned Ctrl;
  void *pStream;
  LipEntry *pNext;
  LipSynchAnim *Data;
};
struct LipQueue {
  LipEntry *queueEntries[3];
};
extern void BSResource_EntryQueue_Push(LipQueue *, LipEntry *);
struct ReleaseQueue {
  LipQueue Buckets[2];
  volatile unsigned uiStep;
  void Push(LipEntry *p, unsigned delay) {
    delay += uiStep;
    delay &= 1;
    BSResource_EntryQueue_Push(&Buckets[delay], p);
  }
};
struct LipDatabase {
  char cache[0x2700];
  ReleaseQueue releaseQueue;
};
extern LipDatabase *DAT_1458d0790;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(LipEntry *);

extern void BSResource_Replicate(LipEntry **, LipEntry *const *);
struct LipHandle {
  LipEntry *entry;
  LipHandle() : entry(0) {}
  bool operator!=(const LipHandle &other) const { return entry != other.entry; }
  LipHandle(const LipHandle &rhs) : entry(0) {
    BSResource_Replicate(&entry, &rhs.entry);
  }
  static void Release(LipEntry *p) {
    if (p) {
      LipDatabase *db = DAT_1458d0790;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(p))
        db->releaseQueue.Push(p, 1);
    }
  }
  ~LipHandle() { Release(entry); }
  bool Pending() const {
    if (!entry)
      return false;
    unsigned state = entry->Ctrl & 0x70000000;
    return state == 0x10000000 || state == 0x20000000;
  }
  bool Loaded() const {
    if (!entry)
      return false;
    unsigned state = entry->Ctrl & 0x70000000;
    return state == 0x30000000 || state == 0x40000000;
  }
};
struct HighProcessData {
  void *NonMorphChannelsInstance;
  char trackingState[0x26c - 8];
  unsigned uiEyeTrackHandle;
  char soundState[0x3cc - 0x270];
  BSSoundHandle SoundHandle[2];
  char dialogueState[0x438 - 0x3dc];
  DialogueItem *pGreetTopic;
  char resources[0x4a0 - 0x440];
  LipHandle hLipSynchAnim;
  char lipState[0x56c - 0x4a8];
  bool bProcessGreetSayTo;
  char greetState[3];
  bool bGreetingFlag;
};
class BSFaceGenAnimationData {
public:
  char animationState[0x2c8];
  BSSoundHandle hCurrentSound;
};
extern LipSynchAnim const *GetLipAnim_Util_f(HighProcessData &);
extern bool DAT_1437926e8;
extern const char *BSFixedString_QString(const BSFixedString *);
extern void Actor_LoadLipFile(Actor *, const char *, bool);
extern void EyeTrackingService_TrackTargetFor(unsigned, float);
extern bool AIProcess_StopCurrentIdle(AIProcess *, Actor &, bool, bool);
class SpeakingActor : public Actor {
public:
  BSSoundHandle Actor_PlayASound(const BGSSoundDescriptorForm &, bool);
};
extern bool Actor_PlayTalkIdle(Actor *, TESIdleForm *, const char *);
extern void BSFaceGenAnimationData_SetLipSynchAnimResource(BSFaceGenAnimationData *, LipHandle &);
extern void GetNonMorphFaceManagementHandleIfNecessary_f(HighProcessData &, Actor &);
extern void NonMorphFaceManagement_SpeakSound(void **, const LipHandle &, BSSoundHandle);
extern void TESObjectREFR_SetSayToTopic(TESObjectREFR *, TESTopic *);
extern void TESObjectREFR_SetSayToTopicInfo(TESObjectREFR *, DialogueItem *,
                          const class BGSSoundOutput *,
                          const class BGSSoundCategory *);
// src: PC_PDB_2019 0x140e63220
void PlaySoundFile(HighProcessData &arData, DialogueResponse *apResponse,
                   Actor *apActor, BSFaceGenAnimationData *apFaceAnimData) throw() {
  if (!apResponse || !apActor)
    return;
  if (apResponse->bSoundLip && !arData.hLipSynchAnim.Pending() &&
      !GetLipAnim_Util_f(arData)) {
    bool queue = DAT_1437926e8;
    Actor_LoadLipFile(apActor, BSFixedString_QString(&apResponse->strVoice), queue);
    arData.bGreetingFlag = true;
  }
  if (apResponse->bSoundLip &&
      !(arData.hLipSynchAnim.Loaded() && arData.hLipSynchAnim.entry &&
        arData.hLipSynchAnim.entry->Data) &&
      arData.hLipSynchAnim.Pending())
    return;
  *reinterpret_cast<unsigned *>(apActor->m_uFlags) &= ~128u;
  EyeTrackingService_TrackTargetFor(arData.uiEyeTrackHandle, 3.5f);
  AIProcess_StopCurrentIdle(apActor->pCurrentProcess, *apActor, false, true);
  BSSoundHandle hhandle = static_cast<SpeakingActor *>(apActor)->Actor_PlayASound(
      *apResponse->pVoiceSound, true);
  arData.SoundHandle[0] = hhandle;
  Actor_PlayTalkIdle(apActor, apResponse->pSpeakerIdle,
                BSFixedString_QString(&apResponse->strVoice));
  if (arData.hLipSynchAnim != LipHandle()) {
    if (apFaceAnimData) {
      LipHandle hanim(arData.hLipSynchAnim);
      BSFaceGenAnimationData_SetLipSynchAnimResource(apFaceAnimData, hanim);
      apFaceAnimData->hCurrentSound = hhandle;
    } else {
      GetNonMorphFaceManagementHandleIfNecessary_f(arData, *apActor);
      if (arData.NonMorphChannelsInstance) {
        LipHandle hanim(arData.hLipSynchAnim);
        NonMorphFaceManagement_SpeakSound(&arData.NonMorphChannelsInstance, hanim, hhandle);
      }
    }
  }
  arData.bGreetingFlag = true;
  apActor->cSoundCallBackSet = 3;
  if (arData.bProcessGreetSayTo) {
    TESObjectREFR_SetSayToTopic(apActor, arData.pGreetTopic->pTopic);
    TESObjectREFR_SetSayToTopicInfo(apActor, arData.pGreetTopic, 0, 0);
    arData.bProcessGreetSayTo = false;
  }
}
}   // namespace f4m_140e63220

// @f4 0x140e63490
// AIProcessUtils::UpdateCanDoGreetingIdleChatter   aiprocess_high.cpp:1733
namespace f4m_140e634a0 {
extern long AIProcessUtils_GreetingIdleChatterTicket_NumQueriesAllowed;
extern unsigned char AIProcessUtils_GreetingIdleChatterTicket_bDeniedAnyRequests;
extern unsigned char AIProcessUtils_GreetingIdleChatterTicket_bGrantingTickets;

struct HighProcessData
{
    unsigned char pad00[0x598];
    unsigned char bCanDoGreetingIdleChatter;
};

class AIProcessUtils
{
public:
    static bool UpdateCanDoGreetingIdleChatter(HighProcessData* apHigh);
};

// src: PC_PDB_2019 0x140e634a0
bool AIProcessUtils::UpdateCanDoGreetingIdleChatter(HighProcessData* apHigh)
{
    bool result;

    result = false;
    if (apHigh)
    {
        if (apHigh->bCanDoGreetingIdleChatter)
        {
            if (_InterlockedExchangeAdd(&AIProcessUtils_GreetingIdleChatterTicket_NumQueriesAllowed, 1) + 1 == 1)
            {
                apHigh->bCanDoGreetingIdleChatter = 0;
                result = true;
            }
            else
            {
                AIProcessUtils_GreetingIdleChatterTicket_bDeniedAnyRequests = 1;
                _InterlockedDecrement(&AIProcessUtils_GreetingIdleChatterTicket_NumQueriesAllowed);
            }
        }
        else if (AIProcessUtils_GreetingIdleChatterTicket_bGrantingTickets)
        {
            if (_InterlockedExchangeAdd(&AIProcessUtils_GreetingIdleChatterTicket_NumQueriesAllowed, 1) + 1 == 1)
            {
                apHigh->bCanDoGreetingIdleChatter = 0;
                result = true;
            }
            else
            {
                apHigh->bCanDoGreetingIdleChatter = 1;
                AIProcessUtils_GreetingIdleChatterTicket_bDeniedAnyRequests = 1;
                _InterlockedDecrement(&AIProcessUtils_GreetingIdleChatterTicket_NumQueriesAllowed);
            }
        }
    }
    return result;
}
}   // namespace f4m_140e634a0

// @f4 0x140e63510
// `anonymous namespace'::RequestWeaponSubGraph   aiprocess_high.cpp:2966
namespace f4m_140e63520 {
class BSScrapArrayAllocator {
public:
    void Deallocate() throw();
    void* heap;
    void** data;
    uint32_t capacity;
};

struct ScrapPtrArray_140e63520 : BSScrapArrayAllocator {
    BSTArrayBase entries;
};

struct Owner_140e63520;

void BSTArrayBase_ctor(BSTArrayBase*) throw();
void BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t) throw();
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void MiddleHighUtil_AddActorWeaponsToTargetKeywords(Owner_140e63520* self, ScrapPtrArray_140e63520* found) throw();
bool BGSAnimationSystemUtils_RequestAnimationSubGraph_2(Owner_140e63520* self, void* a, const uint32_t* mode, ScrapPtrArray_140e63520* found, void* b, void* c, void* d) throw();

bool RequestWeaponSubGraph_2(Owner_140e63520* self, void* a, void* b, void* c, void* d)
{
    ScrapPtrArray_140e63520 found;
    found.heap = 0;
    found.data = 0;
    found.capacity = 0;
    BSTArrayBase_ctor(&found.entries);
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&found);
        BSTArrayBase_InitialReserve(&found.entries, allocate, 2, 8);
    }
    MiddleHighUtil_AddActorWeaponsToTargetKeywords(self, &found);
    uint32_t mode = 1;
    bool result = BGSAnimationSystemUtils_RequestAnimationSubGraph_2(self, a, &mode, &found, b, c, d);
    if (found.data)
    {
        found.Deallocate();
        found.entries.size = 0;
    }
    BSTArrayBase_dtor(&found.entries);
    return result;
}
}   // namespace f4m_140e63520

// @f4 0x140e63610
// `anonymous namespace'::RequestWeaponSubGraph   aiprocess_high.cpp:2981
namespace f4m_140e63620 {
struct IO_TASK_PRIORITY;
struct SubGraphHandleArray;
struct SubgraphIdArray;

// src: PDB 1.10.155
struct BSAnimationGraphManager
{
    void* _vftable;          // +0
    volatile long refCount;  // +8
};

// src: PDB 1.10.155
struct AnimGraphManagerPtr
{
    BSAnimationGraphManager* pPtr;  // +0
};

// IAnimationGraphManagerHolder interface subobject.  src: PDB 1.10.155
struct IAnimationGraphManagerHolder
{
    void* _vftable;  // +0
};

// The holder interface subobject sits at offset 0x48.  src: PDB 1.10.155
struct Actor
{
    char pad[0x48];
    IAnimationGraphManagerHolder holder;  // +0x48
};

bool RequestWeaponSubGraph_2(const Actor* arActorC, const BSAnimationGraphManager* arManagerC,
                   const IO_TASK_PRIORITY* arePriorityC,
                   SubGraphHandleArray* arSubGraphHandle, SubgraphIdArray* arSubGraphID);

// RequestWeaponSubGraph  src: PDB 1.10.155
bool RequestWeaponSubGraph_f(const Actor* arActorC, const IO_TASK_PRIORITY* arePriorityC,
                   SubGraphHandleArray* arSubGraphHandle, SubgraphIdArray* arSubGraphID)
{
    AnimGraphManagerPtr spmanager;
    spmanager.pPtr = nullptr;

    void** table = (void**)arActorC->holder._vftable;
    bool succeeded = ((bool (*)(const IAnimationGraphManagerHolder*, AnimGraphManagerPtr*))table[4])(
                         &arActorC->holder, &spmanager)
                  && RequestWeaponSubGraph_2(arActorC, spmanager.pPtr, arePriorityC, arSubGraphHandle, arSubGraphID);

    BSAnimationGraphManager* pPtr = spmanager.pPtr;
    if (pPtr != nullptr && _InterlockedDecrement(&pPtr->refCount) == 0)
    {
        void** releaseTable = (void**)pPtr->_vftable;
        ((void (*)(BSAnimationGraphManager*, int))releaseTable[0])(pPtr, 1);
    }
    return succeeded;
}
}   // namespace f4m_140e63620

// @f4 0x140e636b0
// `anonymous namespace'::RequestDefaultSubGraph   aiprocess_high.cpp:2993
namespace f4m_140e636c0 {
struct QueryContext;
struct QueryKey;
struct QueryFilter;
struct QueryVisitor;
struct QueryOptions;

struct ResultArray
{
    void* allocator;
    void* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    ResultArray();
    void Release();
};

void BSTArrayBase_ctor(uint32_t* count);
void BSTArrayBase_dtor(uint32_t* count);
void BSScrapArrayAllocator_Deallocate(ResultArray* results);
bool BGSAnimationSystemUtils_RequestAnimationSubGraph_2(QueryContext* context, const QueryKey* key,
                   uint32_t* resultCount, ResultArray* results,
                   const QueryFilter* filter, QueryVisitor* visitor,
                   const QueryOptions* options);

inline ResultArray::ResultArray() : allocator(0), entries(0), capacity(0)
{
    BSTArrayBase_ctor(&count);
}

inline void ResultArray::Release()
{
    if (entries)
    {
        BSScrapArrayAllocator_Deallocate(this);
        count = 0;
    }
    BSTArrayBase_dtor(&count);
}

bool RequestDefaultSubGraph_2(QueryContext* context, const QueryKey* key,
                   const QueryFilter* filter, QueryVisitor* visitor,
                   const QueryOptions* options)
{
    ResultArray results;
    uint32_t resultCount = 0;
    const bool found = BGSAnimationSystemUtils_RequestAnimationSubGraph_2(context, key, &resultCount, &results,
                                     filter, visitor, options);
    results.Release();
    return found;
}
}   // namespace f4m_140e636c0

// @f4 0x140e63770
// `anonymous namespace'::RequestDefaultSubGraph   aiprocess_high.cpp:3006
namespace f4m_140e63780 {
char RequestDefaultSubGraph_2(int64_t, uint64_t *, uint64_t, uint64_t, uint64_t);

inline void decref_18(int * v1, uint64_t * home_8)
{
    if (_InterlockedDecrement((long *)&*v1) == 0) {
        (*(void (**)(uint64_t *, uint64_t))*home_8)(home_8,1);
    }
}

bool RequestDefaultSubGraph_f(int64_t a1,uint64_t a2,uint64_t a3,uint64_t a4)
{
    int *v1;
    char v2;
    bool v3;
    uint64_t *home_8;

    home_8 = (uint64_t *)0x0;
    v2 = (*(char (**)(int64_t, uint64_t * *))(*(int64_t *)(a1 + 0x48) + 0x20))(a1 + 0x48,&home_8);
    if (v2 != '\0') {
        v2 = RequestDefaultSubGraph_2(a1,home_8,a2,a3,a4);
        if (v2 != '\0') {
            v3 = 1;
            goto LAB_140e637df;
        }
    }
    v3 = 0;
LAB_140e637df:
    if (home_8 != (uint64_t *)0x0) {
        v1 = (int *)(home_8 + 1);
        decref_18(v1, home_8);
    }
    return v3;
}
}   // namespace f4m_140e63780

// @f4 0x140e63980
// `anonymous namespace'::IsSubgraphFinishedLoading   aiprocess_high.cpp:3186
namespace f4m_140e63990 {
struct FUN_140e63990_List {
    uint8_t base[0x18];
    uint32_t count;
};

struct FUN_140e63990_Owner {
    uint8_t base[0xb8];
    void* source;
};

uint32_t TES_GetCellPriority(void* manager, void* source, int flags);
bool BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(FUN_140e63990_Owner* owner, FUN_140e63990_List* list, uint32_t* value);

extern void* tes_f;

// Looks up a value for the owner's source and hands it, with the list, to the next stage; false when the list is empty.
bool IsSubgraphFinishedLoading_f(FUN_140e63990_Owner* owner, FUN_140e63990_List* list)
{
    uint32_t value = TES_GetCellPriority(tes_f, owner->source, 0);
    if (list->count && BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(owner, list, &value)) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e63990

// @f4 0x140e63b90
// <lambda_a10c58fcf5b62a1500b685660493f9f1>::operator()   aiprocess_high.cpp:3251
namespace f4m_140e63ba0 {
extern "C" void ClipGeneratorData_ForEachEvent(void* self, void* out);
extern "C" void BoundAnimationData_ForEachEvent(void* self, void* out);

struct FUN_140e63ba0_Struct {
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" int lambda_a10c58fc_op_call(FUN_140e63ba0_Struct* self, FUN_140e63ba0_Struct* other)
{
    uint64_t value = self->unk00;
    void* p = reinterpret_cast<void*>(other->unk00);
    if (p != nullptr) {
        ClipGeneratorData_ForEachEvent(p, &value);
    }
    void* q = reinterpret_cast<void*>(other->unk08);
    if (q != nullptr) {
        BoundAnimationData_ForEachEvent(q, &value);
    }
    return 1;
}
}   // namespace f4m_140e63ba0

// @f4 0x140e63bf0
// <lambda_2b9d44756886bc5de9a1f8bcaf88a67f>::operator()   aiprocess_high.cpp:3253
namespace f4m_140e63c00 {
// src: PC_PDB_2019 0x140e63c00
// An animation-event sink: forward "*.something" events to the animation
// system's sinks when the actor's graph manager is available.

extern BSFixedString FixedStrings_strAnimObjLoad;
extern BSFixedString FixedStrings_strAnimObjDraw;

struct BSTSmartPointerIntrusiveRefCount {};

class BSAnimationGraphManager {
public:
    virtual void Release(int) = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual bool GetGraphManager(void*& out) = 0;
    long refCount;
};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        BSAnimationGraphManager* p = ptr;
        if (p && _InterlockedDecrement((long*)&p->refCount) == 0)
            p->Release(1);
    }
};

typedef BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> GraphManagerPtr;

struct GraphHolder {
    virtual void Reserved0() {}
    virtual void Reserved1() {}
    virtual void Reserved2() {}
    virtual void Reserved3() {}
    virtual bool GetGraphManager(GraphManagerPtr& out) { return false; }
};

class TESObjectREFR {
public:
    char reserved[0x48];
    GraphHolder holder;
};

namespace BGSAnimationSystemUtils {
    bool NotifySinksAnimEvent(const GraphManagerPtr& sp,
                              const char* a, const char* b,
                              const TESObjectREFR* refr);
}

struct lambda_2b9d4475_op_call {
    TESObjectREFR* refr;
    __declspec(nothrow) int operator()(const BSFixedString& arEventName, int formal) const;
};

__declspec(nothrow) int lambda_2b9d4475_op_call::operator()(const BSFixedString& arEventName, int formal) const
{
    const char* dot = strchr(arEventName.QString(), '.');
    if (dot) {
    const char* prefix = FixedStrings_strAnimObjLoad.QString();
    const char* name = arEventName.QString();
    if (!_strnicmp(name, prefix, FixedStrings_strAnimObjLoad.QLength())) {
        GraphManagerPtr spgraphManager;
        if (refr->holder.GetGraphManager(spgraphManager)) {
            BGSAnimationSystemUtils::NotifySinksAnimEvent(spgraphManager,
                FixedStrings_strAnimObjLoad.QString(), dot + 1, refr);
            BGSAnimationSystemUtils::NotifySinksAnimEvent(spgraphManager,
                FixedStrings_strAnimObjDraw.QString(), dot + 1, refr);
        }
    }
    }
    return 1;
}
}   // namespace f4m_140e63c00

// @f4 0x140e63d00
// `anonymous namespace'::IsDefaultAnimationChangeNecessary   aiprocess_high.cpp:3356
namespace f4m_140e63d10 {
// Array stand-ins as in the submitted sibling 0x140e63e80 (IsWeaponAnimationChangeNecessary, same unit) and
// submitted/0x140f91980 (same BGSAnimationSystemUtils family).
class Actor;
class IKeywordFormBase;
struct SubgraphIdentifier {
  unsigned __int64 value;
  bool operator==(const SubgraphIdentifier &rhs) const { return value == rhs.value; }
};
namespace BGSAnimationSubGraphDataSingleton {
enum Role { kRole0, kRole1 };
}

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    void *heap;
    char buffer[16];
  };
};

extern void BSTArrayBase_ctor(BSTArrayBase *self) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *self) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore *self) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *self) throw();

template <class T> struct BSScrapArray {
  BSScrapArrayAllocator a;
  BSTArrayBase b;
  BSScrapArray() throw() {
    a.heap = 0;
    a.data = 0;
    a.capacity = 0;
    BSTArrayBase_ctor(&b);
  }
  ~BSScrapArray() throw() {
    if (a.data) {
      BSScrapArrayAllocator_Deallocate(&a);
      b.size = 0;
    }
    BSTArrayBase_dtor(&b);
  }
};

template <class T, unsigned N> struct BSTSmallArray {
  BSTSmallArrayHeapAllocatorCore a;
  BSTArrayBase b;
  BSTSmallArray() throw() {
    a.capacity = 0;
    a.local = 1;
    BSTArrayBase_ctor(&b);
  }
  ~BSTSmallArray() throw() {
    if (a.local ? static_cast<void *>(a.buffer) : a.heap) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(&a);
      b.size = 0;
    }
    BSTArrayBase_dtor(&b);
  }
  unsigned int size() const { return b.size; }
  T &operator[](unsigned int aiIndex) {
    return static_cast<T *>(a.local ? static_cast<void *>(a.buffer) : a.heap)[aiIndex];
  }
};

// The element access the listing calls out of line (folded with BSTArray<DEFAULT_OBJECT,
// BSTSmallArrayHeapAllocator<8> >::operator[]); body as proven EQUAL at its own address for submitted/0x140e63e80.
// The game keeps subGraphIDs' size, heap pointer and flags in registers across the calls, which needs its body.
// @f4-second-body 0x140e6aaf0
const SubgraphIdentifier &BSTArray_op_at(const BSTSmallArray<SubgraphIdentifier, 2> *self, unsigned int aiIndex) {
  return static_cast<const SubgraphIdentifier *>(
      self->a.local ? static_cast<const void *>(self->a.buffer) : self->a.heap)[aiIndex];
}

extern void BGSAnimationSystemUtils_GatherAnimationSubGraph(const Actor &arActorC, const BGSAnimationSubGraphDataSingleton::Role &areRole,
                          const BSScrapArray<const IKeywordFormBase *> &arTargetA,
                          BSTSmallArray<SubgraphIdentifier, 2> &arSubGraphIDA) throw();

// src: PC_PDB_2019 `anonymous namespace'::IsDefaultAnimationChangeNecessary (AIProcess_High.cpp); named FUN_ because
// an anonymous-namespace definition nothing calls is not emitted
bool IsDefaultAnimationChangeNecessary_f(const Actor &arActor, const BSTSmallArray<SubgraphIdentifier, 2> &arCompareSubGraphID) {
  BSScrapArray<const IKeywordFormBase *> targetKeywordBaseA;
  BSTSmallArray<SubgraphIdentifier, 2> subGraphIDs;
  BGSAnimationSubGraphDataSingleton::Role role = BGSAnimationSubGraphDataSingleton::kRole0;
  BGSAnimationSystemUtils_GatherAnimationSubGraph(arActor, role, targetKeywordBaseA, subGraphIDs);  // BGSAnimationSystemUtils::GatherAnimationSubGraph
  bool bsame = false;
  if (subGraphIDs.size() == arCompareSubGraphID.size()) {
    bsame = true;
    for (unsigned int i = 0; i < arCompareSubGraphID.size() && bsame; ++i) {
      bsame = false;
      for (unsigned int j = 0; j < subGraphIDs.size() && !bsame; ++j)
        bsame = BSTArray_op_at(&arCompareSubGraphID, i) == subGraphIDs[j];  // arCompareSubGraphID[i]
    }
  }
  return !bsame;
}
}   // namespace f4m_140e63d10

// @f4 0x140e63e70
// `anonymous namespace'::IsWeaponAnimationChangeNecessary   aiprocess_high.cpp:3370
namespace f4m_140e63e80 {
// Array stand-ins as in the verified sibling submitted/0x140f91980 (same BGSAnimationSystemUtils family).
class Actor;
class IKeywordFormBase;
struct SubgraphIdentifier {
  unsigned __int64 value;
  bool operator==(const SubgraphIdentifier &rhs) const { return value == rhs.value; }
};
namespace BGSAnimationSubGraphDataSingleton {
enum Role { kRole0, kRole1 };
}

extern const void *DAT_142c49db8[];  // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    void *heap;
    char buffer[16];
  };
};

struct ScrapFunctor {
  const void *const *vtable;
  void *allocator;
};

extern void BSTArrayBase_ctor(BSTArrayBase *self) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *self) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *self, ScrapFunctor &arFunctor, unsigned int auiReserveSize,
                          unsigned int auiElemSize) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore *self) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *self) throw();

template <class T> struct BSScrapArray {
  BSScrapArrayAllocator a;
  BSTArrayBase b;
  BSScrapArray(unsigned int auiReserveSize) throw() {
    a.heap = 0;
    a.data = 0;
    a.capacity = 0;
    BSTArrayBase_ctor(&b);
    ScrapFunctor f;
    f.vtable = DAT_142c49db8;
    f.allocator = &a;
    BSTArrayBase_InitialReserve(&b, f, auiReserveSize, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (a.data) {
      BSScrapArrayAllocator_Deallocate(&a);
      b.size = 0;
    }
    BSTArrayBase_dtor(&b);
  }
};

template <class T, unsigned N> struct BSTSmallArray {
  BSTSmallArrayHeapAllocatorCore a;
  BSTArrayBase b;
  BSTSmallArray() throw() {
    a.capacity = 0;
    a.local = 1;
    BSTArrayBase_ctor(&b);
  }
  ~BSTSmallArray() throw() {
    if (a.local ? static_cast<void *>(a.buffer) : a.heap) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(&a);
      b.size = 0;
    }
    BSTArrayBase_dtor(&b);
  }
  unsigned int size() const { return b.size; }
  T &operator[](unsigned int aiIndex) {
    return static_cast<T *>(a.local ? static_cast<void *>(a.buffer) : a.heap)[aiIndex];
  }
};

// The element access the listing calls out of line (folded with BSTArray<DEFAULT_OBJECT,
// BSTSmallArrayHeapAllocator<8> >::operator[]). Its body is in this unit as in the game's: cl's summary of it (reads
// only) is what lets the game keep subGraphIDs' size, heap pointer and flags in registers across the calls and into
// the destructor; with only a declaration every iteration reloads them.
// @f4-second-body 0x140e6aaf0
const SubgraphIdentifier &BSTArray_op_at(const BSTSmallArray<SubgraphIdentifier, 2> *self, unsigned int aiIndex) {
  return static_cast<const SubgraphIdentifier *>(
      self->a.local ? static_cast<const void *>(self->a.buffer) : self->a.heap)[aiIndex];
}

extern void MiddleHighUtil_AddActorWeaponsToTargetKeywords(const Actor &arActor, BSScrapArray<const IKeywordFormBase *> &arKeywordBaseA) throw();
extern void BGSAnimationSystemUtils_GatherAnimationSubGraph(const Actor &arActorC, const BGSAnimationSubGraphDataSingleton::Role &areRole,
                          const BSScrapArray<const IKeywordFormBase *> &arTargetA,
                          BSTSmallArray<SubgraphIdentifier, 2> &arSubGraphIDA) throw();

// src: PC_PDB_2019 `anonymous namespace'::IsWeaponAnimationChangeNecessary (AIProcess_High.cpp); named FUN_ because
// an anonymous-namespace definition nothing calls is not emitted
bool IsWeaponAnimationChangeNecessary_f(const Actor &arActor, const BSTSmallArray<SubgraphIdentifier, 2> &arCompareSubGraphID) {
  BSScrapArray<const IKeywordFormBase *> targetKeywordBaseA(2);
  MiddleHighUtil_AddActorWeaponsToTargetKeywords(arActor, targetKeywordBaseA);  // MiddleHighUtil::AddActorWeaponsToTargetKeywords
  BSTSmallArray<SubgraphIdentifier, 2> subGraphIDs;
  BGSAnimationSubGraphDataSingleton::Role role = BGSAnimationSubGraphDataSingleton::kRole1;
  BGSAnimationSystemUtils_GatherAnimationSubGraph(arActor, role, targetKeywordBaseA, subGraphIDs);  // BGSAnimationSystemUtils::GatherAnimationSubGraph
  bool bsame = false;
  if (subGraphIDs.size() == arCompareSubGraphID.size()) {
    bsame = true;
    for (unsigned int i = 0; i < arCompareSubGraphID.size() && bsame; ++i) {
      bsame = false;
      for (unsigned int j = 0; j < subGraphIDs.size() && !bsame; ++j)
        bsame = BSTArray_op_at(&arCompareSubGraphID, i) == subGraphIDs[j];  // arCompareSubGraphID[i]
    }
  }
  return !bsame;
}
}   // namespace f4m_140e63e80

// @f4 0x140e64080
// <lambda_c5a9f73b3fb051e23fa9a7241309f13d>::operator()   aiprocess_high.cpp:7820
namespace f4m_140e64090 {
class NiAVObject;
class BSSoundHandle
{
public:
    bool Play() throw();
    void SetObjectToFollow(NiAVObject* apObject) throw();
    char data[8];
};
class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;
};
class BSAudioManager
{
public:
    bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afMinTime, unsigned int auiFlags, BSISoundDescriptor::ExtraResolutionData* apData) throw();
};

BSAudioManager* BSAudioManager_QInstance() throw();

class FollowTarget_140e64090
{
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void Dummy13();
    virtual void Dummy14();
    virtual void Dummy15();
    virtual void Dummy16();
    virtual void Dummy17();
    virtual void Dummy18();
    virtual void Dummy19();
    virtual void Dummy20();
    virtual void Dummy21();
    virtual void Dummy22();
    virtual void Dummy23();
    virtual void Dummy24();
    virtual void Dummy25();
    virtual void Dummy26();
    virtual void Dummy27();
    virtual void Dummy28();
    virtual void Dummy29();
    virtual void Dummy30();
    virtual void Dummy31();
    virtual void Dummy32();
    virtual void Dummy33();
    virtual void Dummy34();
    virtual void Dummy35();
    virtual void Dummy36();
    virtual void Dummy37();
    virtual void Dummy38();
    virtual void Dummy39();
    virtual void Dummy40();
    virtual void Dummy41();
    virtual void Dummy42();
    virtual void Dummy43();
    virtual void Dummy44();
    virtual void Dummy45();
    virtual void Dummy46();
    virtual void Dummy47();
    virtual void Dummy48();
    virtual void Dummy49();
    virtual void Dummy50();
    virtual void Dummy51();
    virtual void Dummy52();
    virtual void Dummy53();
    virtual void Dummy54();
    virtual void Dummy55();
    virtual void Dummy56();
    virtual void Dummy57();
    virtual void Dummy58();
    virtual void Dummy59();
    virtual void Dummy60();
    virtual void Dummy61();
    virtual void Dummy62();
    virtual void Dummy63();
    virtual void Dummy64();
    virtual void Dummy65();
    virtual void Dummy66();
    virtual void Dummy67();
    virtual void Dummy68();
    virtual void Dummy69();
    virtual void Dummy70();
    virtual void Dummy71();
    virtual void Dummy72();
    virtual void Dummy73();
    virtual void Dummy74();
    virtual void Dummy75();
    virtual void Dummy76();
    virtual void Dummy77();
    virtual void Dummy78();
    virtual void Dummy79();
    virtual void Dummy80();
    virtual void Dummy81();
    virtual void Dummy82();
    virtual void Dummy83();
    virtual void Dummy84();
    virtual void Dummy85();
    virtual void Dummy86();
    virtual void Dummy87();
    virtual void Dummy88();
    virtual void Dummy89();
    virtual void Dummy90();
    virtual void Dummy91();
    virtual void Dummy92();
    virtual void Dummy93();
    virtual void Dummy94();
    virtual void Dummy95();
    virtual void Dummy96();
    virtual void Dummy97();
    virtual void Dummy98();
    virtual void Dummy99();
    virtual void Dummy100();
    virtual void Dummy101();
    virtual void Dummy102();
    virtual void Dummy103();
    virtual void Dummy104();
    virtual void Dummy105();
    virtual void Dummy106();
    virtual void Dummy107();
    virtual void Dummy108();
    virtual void Dummy109();
    virtual void Dummy110();
    virtual void Dummy111();
    virtual void Dummy112();
    virtual void Dummy113();
    virtual void Dummy114();
    virtual void Dummy115();
    virtual void Dummy116();
    virtual void Dummy117();
    virtual void Dummy118();
    virtual void Dummy119();
    virtual void Dummy120();
    virtual void Dummy121();
    virtual void Dummy122();
    virtual void Dummy123();
    virtual void Dummy124();
    virtual void Dummy125();
    virtual void Dummy126();
    virtual void Dummy127();
    virtual void Dummy128();
    virtual void Dummy129();
    virtual void Dummy130();
    virtual void Dummy131();
    virtual void Dummy132();
    virtual void Dummy133();
    virtual void Dummy134();
    virtual void Dummy135();
    virtual void Dummy136();
    virtual void Dummy137();
    virtual void Dummy138();
    virtual void Dummy139();
    virtual NiAVObject* GetNode();      // 0x460
};

struct SoundOwner_140e64090
{
    char pad00[0x3d4];
    BSSoundHandle handle;               // 0x3d4
};

struct Process_140e64090
{
    char pad00[0x10];
    SoundOwner_140e64090* pOwner;       // 0x10
};

struct Item_140e64090
{
    char pad00[0x20];
    char descriptor[1];                 // 0x20
};

struct EquippedItem_140e64090
{
    char pad00[0x188];
    Item_140e64090* pItem;              // 0x188
};

struct Closure_140e64090
{
    Process_140e64090* pProcess;        // 0x00
    FollowTarget_140e64090** ppFollow;  // 0x08
    int lambda_c5a9f73b_op_call(EquippedItem_140e64090* const* arEquippedItem);
};

int Closure_140e64090::lambda_c5a9f73b_op_call(EquippedItem_140e64090* const* arEquippedItem)
{
    Item_140e64090* item = (*arEquippedItem)->pItem;
    int result = 1;
    if (item)
    {
        BSSoundHandle& handle = pProcess->pOwner->handle;
        BSAudioManager_QInstance()->GetSoundHandle(handle, *(const BSISoundDescriptor*)item->descriptor, 0.0f, 0, 0);
        handle.SetObjectToFollow((*ppFollow)->GetNode());
        handle.Play();
        result = 0;
    }
    return result;
}
}   // namespace f4m_140e64090

// @f4 0x140e641a0
// PendingHeadTrackQueue::CheckPendingAndUpdateTarget   aiprocess_high.cpp:8705
namespace f4m_140e641b0 {
extern BSSpinLock DAT_145ac7518;
extern uint32_t DAT_145ac74d0;

struct Elem140e641b0 {
    uint64_t unk0;
    void* p8;
    uint32_t v[3];
    uint32_t unk1c;
};

extern Elem140e641b0 DAT_145ac7520[];

bool PendingHeadTrackQueue_CheckPendingAndUpdateTarget(void* key, const uint32_t* val) {
    DAT_145ac7518.Lock();
    uint32_t n = DAT_145ac74d0;
    bool found = false;
    for (uint32_t i = 0; i < n; ++i) {
        found = (DAT_145ac7520[i].p8 == key);
        if (found) {
            DAT_145ac7520[i].v[0] = val[0];
            DAT_145ac7520[i].v[1] = val[1];
            DAT_145ac7520[i].v[2] = val[2];
            i = n;
        }
    }
    DAT_145ac7518.Unlock();
    return found;
}
}   // namespace f4m_140e641b0

// @f4 0x140e64260
// `anonymous namespace'::GetActorKnowledge_Util   aiprocess_high.cpp:9192
namespace f4m_140e64270 {
struct Object_140e64270
{
    uint32_t key;
    uint32_t unk04;
    void* value;
};

struct Container_140e64270
{
    uint8_t unk00[0x2e8];
    Object_140e64270* entries;
    uint64_t unk2f0;
    uint32_t count;
    uint32_t unk2fc;
    uint64_t lock;
};

struct Query_140e64270
{
    uint8_t unk00[0x14];
    uint32_t key;
};

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

struct Guard_140e64270
{
    void* lock;
    explicit Guard_140e64270(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~Guard_140e64270() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

void* GetActorKnowledge_Util_f(Container_140e64270* container, Query_140e64270* query)
{
    Guard_140e64270 guard(&container->lock);

    uint32_t count = container->count;
    uint32_t searchKey = query->key;
    int index = -1;
    bool found = false;
    void* result = 0;

    if (count == 0)
        index = 0;
    else
    {
        int high = (int)count - 1;
        int low = 0;
        if (high >= 0)
        {
            while (low <= high && index == -1)
            {
                uint32_t mid = low + ((high - low) >> 1);
                Object_140e64270* entry = &container->entries[mid];
                if (searchKey <= entry->key)
                {
                    int cmp = (searchKey < entry->key) ? -1 : 0;
                    if (cmp > 0)
                        low = mid + 1;
                    else if (cmp < 0)
                        high = mid - 1;
                    else
                    {
                        index = mid;
                        found = true;
                    }
                }
                else
                    low = mid + 1;
            }
        }
        if (index == -1)
            index = low;
    }

    uint32_t chosen = found ? (uint32_t)index : 0xffffffffu;
    if (chosen != 0xffffffffu)
        result = container->entries[chosen].value;
    return result;
}
}   // namespace f4m_140e64270

// @f4 0x140e64350
// `anonymous namespace'::CheckShouldAggro   aiprocess_high.cpp:9203
namespace f4m_140e64360 {
// Global data (from DECLS.txt)
extern "C" float DAT_14371a538;           // fTeammateAggroOnDistancefromPlayer.uValue.f
extern "C" unsigned __int64 pPlayer_f;  // pPlayer.m_pObject

// Actor type - fields at offsets used by this function
struct Actor {
    void* vtable;
    char pad8[0x128];
    unsigned int nLifeState;     // offset 0x130
    char pad134[0x19c];
    unsigned int m_uFlags;       // offset 0x2d0
};

extern "C" Actor* TESObjectREFR_pPlayerRefr;          // TESObjectREFR::pPlayerRefr

// Callee declarations
extern "C" char Actor_IsInCombatantFaction(Actor* apActor);  // Actor::IsInCombatantFaction
extern "C" char Actor_AreCombatTargetsInCombatantFaction(Actor* apActor);  // Actor::AreCombatTargetsInCombatantFaction
extern "C" float TESObjectREFR_GetDistanceSqFromReference(Actor* apTarget, unsigned __int64 pObject, int param1, int param2, char param3);  // TESObjectREFR::GetDistanceSqFromReference
extern "C" char Actor_IsInCombatWithActor(Actor* apOwner, Actor* apTarget);  // Actor::IsInCombatWithActor
extern "C" char Actor_GetShouldAttackActor(Actor* apOwner, Actor* apTarget, unsigned char tag);  // Actor::GetShouldAttackActor

bool CheckShouldAggro_f(Actor* apOwner, Actor* apTarget)  // src: PDB 1.10.155 ('anonymous namespace'::CheckShouldAggro)
{
    unsigned int ownerFlags = apOwner->m_uFlags;

    if (((unsigned char)(ownerFlags >> 0x1a) & 1) == 0 || apTarget == TESObjectREFR_pPlayerRefr)
    {
        if (Actor_IsInCombatantFaction(apOwner)
            || !Actor_IsInCombatantFaction(apTarget)
            || Actor_AreCombatTargetsInCombatantFaction(apTarget) == 0)
        {
            unsigned int targetFlags = apTarget->m_uFlags;
            if (((unsigned char)(targetFlags >> 0x1a) & 1) != 0)
            {
                float f = DAT_14371a538;
                float fSquared = f * f;
                float distance = TESObjectREFR_GetDistanceSqFromReference(apTarget, pPlayer_f, 0, 0, 1);
                if (distance >= fSquared)
                {
                    goto fail;
                }
            }
            if ((char)((char(__fastcall*)(Actor*, int))(*(void***)apTarget)[0x600 / 8])(apTarget, 0))
            {
                goto fail;
            }
            unsigned int lifeState = apTarget->nLifeState;
            if ((lifeState & 0x1e0000) == 0x60000)
            {
                goto fail;
            }
            if (Actor_IsInCombatWithActor(apOwner, apTarget))
            {
                goto fail;
            }
            if (Actor_GetShouldAttackActor(apOwner, apTarget, 255))
            {
                return true;
            }
        }
    }
fail:
    return false;
}
}   // namespace f4m_140e64360

// @f4 0x140e645f0
// `anonymous namespace'::CheckShouldSpectate   aiprocess_high.cpp:9234
namespace f4m_140e64600 {
struct Entity_140e64600
{
    void** vtable;
    uint8_t unk08[0x2c8];
    uint32_t flags2d0;
    uint8_t unk2d4[0x168];
    uint32_t flags43c;
};

extern void* pPlayer_f;

bool Actor_IsInActiveCombat(Entity_140e64600* entity);
bool Actor_IsInCombatWithActor(Entity_140e64600* entity, Entity_140e64600* other);
bool Actor_IsAlarmed(Entity_140e64600* other);

bool CheckShouldSpectate_f(Entity_140e64600* other, Entity_140e64600* entity)
{
    bool result = false;

    if (entity != pPlayer_f) {
        if (!((bool (__fastcall *)(Entity_140e64600*))other->vtable[0x7f0 / 8])(other)) {
            if (Actor_IsInActiveCombat(entity)) {
                if (!((uint8_t)(entity->flags2d0 >> 14) & 1)) {
                    if (!((bool (__fastcall *)(Entity_140e64600*, uint32_t))entity->vtable[0x600 / 8])(entity, 0)) {
                        if (!Actor_IsInCombatWithActor(entity, other)) {
                            if (!Actor_IsAlarmed(other)) {
                                if (!((uint8_t)(other->flags43c >> 3) & 1))
                                    result = true;
                            }
                        }
                    }
                }
            }
        }
    }

    return result;
}
}   // namespace f4m_140e64600

// @f4 0x140e64800
// `anonymous namespace'::CheckAggroRadius   aiprocess_high.cpp:9272
namespace f4m_140e64810 {
// src: PC_PDB_2019 0x140e64810

class TESPackage;
class AIProcess;

class TESAIForm
{
public:
    bool HasAnAggroRadius() const;
};

class TESActorBase
{
public:
    char pad000[0xf8];
    TESAIForm m_aiForm;             // +0x0f8
};

enum ACTOR_AGGRO_RADIUS
{
    AGGRO_RADIUS_NEAR = 2,
    AGGRO_RADIUS_FAR = 3
};

class Actor
{
public:
    void** m_vtbl;                  // +0x000
    char pad008[0x128];
    unsigned int m_stateFlags130;   // +0x130
    char pad134[0x19c];
    unsigned int m_uFlags;          // +0x2d0
    char pad2d4[0x2c];
    AIProcess* pCurrentProcess;     // +0x300
    char pad308[0x134];
    unsigned int uiFlags;           // +0x43c
    char pad440[0x50];

    TESActorBase* GetActorBase() const;
    bool IsKnockedOut() const;
    bool IsInCombatWithActor(Actor* apOther) const;
    bool IsTargetInAggroRadius(Actor* apOther, ACTOR_AGGRO_RADIUS aeRadius);
    bool GetShouldAttackActor(Actor* apOther, char a3);
};

class TESPackage
{
public:
    char pad000[0x24];
    unsigned char m_type24;         // +0x024
};

typedef bool (*VfnTwoArgs)(void*, int);
typedef bool (*VfnOneArg)(void*);

extern Actor* pPlayer_f;

extern "C" TESPackage* AIProcess_GetRunOncePackage(AIProcess* apProcess);

namespace
{
bool CheckAggroRadius(Actor* apOwner, Actor* apTarget)
{
    bool bResult = false;

    if (!apOwner->GetActorBase()->m_aiForm.HasAnAggroRadius())
        goto done;
    if (((VfnTwoArgs*)apTarget->m_vtbl)[0xc0](apTarget, 0))
        goto done;
    if (apTarget->IsKnockedOut())
        goto done;
    {
        unsigned int uHigh = apTarget->m_uFlags >> 31;
        bool bHigh = (uHigh & 1) != 0;
        if (bHigh)
            goto done;
    }
    if ((apTarget->m_stateFlags130 & 0x1e0000) == 0x60000)
        goto done;
    if (apTarget == pPlayer_f)
    {
        unsigned int uHighOwner = apOwner->uiFlags >> 11;
        bool bHighOwner = (uHighOwner & 1) != 0;
        if (bHighOwner)
            goto done;
    }
    bool bFlag = ((VfnOneArg*)apOwner->m_vtbl)[0xfe](apOwner);
    ACTOR_AGGRO_RADIUS eRadius = (ACTOR_AGGRO_RADIUS)(3 + (bFlag ? -1 : 0));
    if (!apOwner->IsTargetInAggroRadius(apTarget, eRadius))
        goto done;
    if (apOwner->IsInCombatWithActor(apTarget))
        goto done;
    if (!apOwner->GetShouldAttackActor(apTarget, 1))
        goto done;
    {
        TESPackage* pPackage = AIProcess_GetRunOncePackage(apOwner->pCurrentProcess);
        bResult = !(pPackage && pPackage->m_type24 == 0xe);
    }
done:
    return bResult;
}
}
}   // namespace f4m_140e64810

// @f4 0x140e64930
// `anonymous namespace'::CheckShouldCallTrespassAlarm   aiprocess_high.cpp:9293
namespace f4m_140e64940 {
class Actor
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual bool IsCommandedActor(bool abFlag) const;

    bool IsProcessingTresPassAlarm();

    char pad8[0x2d0 - 8];
    uint32_t uiBoolBits;
    char pad2d4[0x43c - 0x2d4];
    uint32_t uiBoolFlags;

    bool IsBit26() const { return (uiBoolBits >> 26) & 1; }
    bool IsBit12() const { return (uiBoolFlags >> 12) & 1; }
};

extern Actor* pPlayer_f;

namespace {
bool CheckShouldCallTrespassAlarm(Actor* apOwner, Actor* apTarget)
{
    return !(apTarget == pPlayer_f && apOwner->IsBit26()) && apTarget->IsBit12()
        && !apTarget->IsCommandedActor(false) && !apOwner->IsProcessingTresPassAlarm();
}
}

bool (*g_keep_140e64940)(Actor*, Actor*) = CheckShouldCallTrespassAlarm;
}   // namespace f4m_140e64940

// @f4 0x140e649a0
// `anonymous namespace'::CheckShouldArrest   aiprocess_high.cpp:9301
namespace f4m_140e649b0 {
// Bit flags owned by class Owner (src: PC_PDB_2019 type name; the member names are guesses).
template <class T, class Owner>
class NiTFlags {
public:
    bool GetBit(T auiBit) const { return ((m_uFlags >> auiBit) & 1) != 0; }
    void ClearBit(T auiBit) { m_uFlags &= ~(T(1) << auiBit); }

    T m_uFlags;
};

class TESFaction {
public:
    bool GetPCAnEnemy();
};

// Only the members this function uses are named. Virtual slots 0x00-0xBF, 0xC1-0xD8, 0xDA-0xFD and 0xFF-0x133 are
// unnamed placeholders: they only put the named virtuals at their real vtable offsets (checked against the
// PlayerCharacter vftable).
class Actor {
public:
    virtual void Unk000(); virtual void Unk001(); virtual void Unk002(); virtual void Unk003();
    virtual void Unk004(); virtual void Unk005(); virtual void Unk006(); virtual void Unk007();
    virtual void Unk008(); virtual void Unk009(); virtual void Unk00A(); virtual void Unk00B();
    virtual void Unk00C(); virtual void Unk00D(); virtual void Unk00E(); virtual void Unk00F();
    virtual void Unk010(); virtual void Unk011(); virtual void Unk012(); virtual void Unk013();
    virtual void Unk014(); virtual void Unk015(); virtual void Unk016(); virtual void Unk017();
    virtual void Unk018(); virtual void Unk019(); virtual void Unk01A(); virtual void Unk01B();
    virtual void Unk01C(); virtual void Unk01D(); virtual void Unk01E(); virtual void Unk01F();
    virtual void Unk020(); virtual void Unk021(); virtual void Unk022(); virtual void Unk023();
    virtual void Unk024(); virtual void Unk025(); virtual void Unk026(); virtual void Unk027();
    virtual void Unk028(); virtual void Unk029(); virtual void Unk02A(); virtual void Unk02B();
    virtual void Unk02C(); virtual void Unk02D(); virtual void Unk02E(); virtual void Unk02F();
    virtual void Unk030(); virtual void Unk031(); virtual void Unk032(); virtual void Unk033();
    virtual void Unk034(); virtual void Unk035(); virtual void Unk036(); virtual void Unk037();
    virtual void Unk038(); virtual void Unk039(); virtual void Unk03A(); virtual void Unk03B();
    virtual void Unk03C(); virtual void Unk03D(); virtual void Unk03E(); virtual void Unk03F();
    virtual void Unk040(); virtual void Unk041(); virtual void Unk042(); virtual void Unk043();
    virtual void Unk044(); virtual void Unk045(); virtual void Unk046(); virtual void Unk047();
    virtual void Unk048(); virtual void Unk049(); virtual void Unk04A(); virtual void Unk04B();
    virtual void Unk04C(); virtual void Unk04D(); virtual void Unk04E(); virtual void Unk04F();
    virtual void Unk050(); virtual void Unk051(); virtual void Unk052(); virtual void Unk053();
    virtual void Unk054(); virtual void Unk055(); virtual void Unk056(); virtual void Unk057();
    virtual void Unk058(); virtual void Unk059(); virtual void Unk05A(); virtual void Unk05B();
    virtual void Unk05C(); virtual void Unk05D(); virtual void Unk05E(); virtual void Unk05F();
    virtual void Unk060(); virtual void Unk061(); virtual void Unk062(); virtual void Unk063();
    virtual void Unk064(); virtual void Unk065(); virtual void Unk066(); virtual void Unk067();
    virtual void Unk068(); virtual void Unk069(); virtual void Unk06A(); virtual void Unk06B();
    virtual void Unk06C(); virtual void Unk06D(); virtual void Unk06E(); virtual void Unk06F();
    virtual void Unk070(); virtual void Unk071(); virtual void Unk072(); virtual void Unk073();
    virtual void Unk074(); virtual void Unk075(); virtual void Unk076(); virtual void Unk077();
    virtual void Unk078(); virtual void Unk079(); virtual void Unk07A(); virtual void Unk07B();
    virtual void Unk07C(); virtual void Unk07D(); virtual void Unk07E(); virtual void Unk07F();
    virtual void Unk080(); virtual void Unk081(); virtual void Unk082(); virtual void Unk083();
    virtual void Unk084(); virtual void Unk085(); virtual void Unk086(); virtual void Unk087();
    virtual void Unk088(); virtual void Unk089(); virtual void Unk08A(); virtual void Unk08B();
    virtual void Unk08C(); virtual void Unk08D(); virtual void Unk08E(); virtual void Unk08F();
    virtual void Unk090(); virtual void Unk091(); virtual void Unk092(); virtual void Unk093();
    virtual void Unk094(); virtual void Unk095(); virtual void Unk096(); virtual void Unk097();
    virtual void Unk098(); virtual void Unk099(); virtual void Unk09A(); virtual void Unk09B();
    virtual void Unk09C(); virtual void Unk09D(); virtual void Unk09E(); virtual void Unk09F();
    virtual void Unk0A0(); virtual void Unk0A1(); virtual void Unk0A2(); virtual void Unk0A3();
    virtual void Unk0A4(); virtual void Unk0A5(); virtual void Unk0A6(); virtual void Unk0A7();
    virtual void Unk0A8(); virtual void Unk0A9(); virtual void Unk0AA(); virtual void Unk0AB();
    virtual void Unk0AC(); virtual void Unk0AD(); virtual void Unk0AE(); virtual void Unk0AF();
    virtual void Unk0B0(); virtual void Unk0B1(); virtual void Unk0B2(); virtual void Unk0B3();
    virtual void Unk0B4(); virtual void Unk0B5(); virtual void Unk0B6(); virtual void Unk0B7();
    virtual void Unk0B8(); virtual void Unk0B9(); virtual void Unk0BA(); virtual void Unk0BB();
    virtual void Unk0BC(); virtual void Unk0BD(); virtual void Unk0BE(); virtual void Unk0BF();
    virtual bool IsDead(bool abNotEssential) const;                    // slot 0xC0
    virtual void Unk0C1(); virtual void Unk0C2(); virtual void Unk0C3(); virtual void Unk0C4();
    virtual void Unk0C5(); virtual void Unk0C6(); virtual void Unk0C7(); virtual void Unk0C8();
    virtual void Unk0C9(); virtual void Unk0CA(); virtual void Unk0CB(); virtual void Unk0CC();
    virtual void Unk0CD(); virtual void Unk0CE(); virtual void Unk0CF(); virtual void Unk0D0();
    virtual void Unk0D1(); virtual void Unk0D2(); virtual void Unk0D3(); virtual void Unk0D4();
    virtual void Unk0D5(); virtual void Unk0D6(); virtual void Unk0D7(); virtual void Unk0D8();
    virtual uint32_t GetCrimeGoldValue(const TESFaction* apFaction) const;   // slot 0xD9
    virtual void Unk0DA(); virtual void Unk0DB(); virtual void Unk0DC(); virtual void Unk0DD();
    virtual void Unk0DE(); virtual void Unk0DF(); virtual void Unk0E0(); virtual void Unk0E1();
    virtual void Unk0E2(); virtual void Unk0E3(); virtual void Unk0E4(); virtual void Unk0E5();
    virtual void Unk0E6(); virtual void Unk0E7(); virtual void Unk0E8(); virtual void Unk0E9();
    virtual void Unk0EA(); virtual void Unk0EB(); virtual void Unk0EC(); virtual void Unk0ED();
    virtual void Unk0EE(); virtual void Unk0EF(); virtual void Unk0F0(); virtual void Unk0F1();
    virtual void Unk0F2(); virtual void Unk0F3(); virtual void Unk0F4(); virtual void Unk0F5();
    virtual void Unk0F6(); virtual void Unk0F7(); virtual void Unk0F8(); virtual void Unk0F9();
    virtual void Unk0FA(); virtual void Unk0FB(); virtual void Unk0FC(); virtual void Unk0FD();
    virtual bool Unk0FE();   // slot 0xFE, meaning unknown (the player version returns bit 1 of the byte at +0xDFF)
    virtual void Unk0FF(); virtual void Unk100(); virtual void Unk101(); virtual void Unk102();
    virtual void Unk103(); virtual void Unk104(); virtual void Unk105(); virtual void Unk106();
    virtual void Unk107(); virtual void Unk108(); virtual void Unk109(); virtual void Unk10A();
    virtual void Unk10B(); virtual void Unk10C(); virtual void Unk10D(); virtual void Unk10E();
    virtual void Unk10F(); virtual void Unk110(); virtual void Unk111(); virtual void Unk112();
    virtual void Unk113(); virtual void Unk114(); virtual void Unk115(); virtual void Unk116();
    virtual void Unk117(); virtual void Unk118(); virtual void Unk119(); virtual void Unk11A();
    virtual void Unk11B(); virtual void Unk11C(); virtual void Unk11D(); virtual void Unk11E();
    virtual void Unk11F(); virtual void Unk120(); virtual void Unk121(); virtual void Unk122();
    virtual void Unk123(); virtual void Unk124(); virtual void Unk125(); virtual void Unk126();
    virtual void Unk127(); virtual void Unk128(); virtual void Unk129(); virtual void Unk12A();
    virtual void Unk12B(); virtual void Unk12C(); virtual void Unk12D(); virtual void Unk12E();
    virtual void Unk12F(); virtual void Unk130(); virtual void Unk131(); virtual void Unk132();
    virtual void Unk133();
    virtual uint32_t GetViolentCrimeGold(const TESFaction* apFaction) const;      // slot 0x134 (guessed name)
    virtual uint32_t GetNonViolentCrimeGold(const TESFaction* apFaction) const;   // slot 0x135 (guessed name)

    bool IsFightingOrAlarmed() const;
    bool IsPlayerResistingArrest();
    TESFaction* GetCrimeTrackingFaction() const;

    // Unknown members (placeholders).
    uint64_t uiUnknown008, uiUnknown010, uiUnknown018, uiUnknown020, uiUnknown028, uiUnknown030;
    uint64_t uiUnknown038, uiUnknown040, uiUnknown048, uiUnknown050, uiUnknown058, uiUnknown060;
    uint64_t uiUnknown068, uiUnknown070, uiUnknown078, uiUnknown080, uiUnknown088, uiUnknown090;
    uint64_t uiUnknown098, uiUnknown0A0, uiUnknown0A8, uiUnknown0B0, uiUnknown0B8, uiUnknown0C0;
    uint64_t uiUnknown0C8, uiUnknown0D0, uiUnknown0D8, uiUnknown0E0, uiUnknown0E8, uiUnknown0F0;
    uint64_t uiUnknown0F8, uiUnknown100, uiUnknown108, uiUnknown110, uiUnknown118, uiUnknown120;
    uint64_t uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140, uiUnknown148, uiUnknown150;
    uint64_t uiUnknown158, uiUnknown160, uiUnknown168, uiUnknown170, uiUnknown178, uiUnknown180;
    uint64_t uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0, uiUnknown1A8, uiUnknown1B0;
    uint64_t uiUnknown1B8, uiUnknown1C0, uiUnknown1C8, uiUnknown1D0, uiUnknown1D8, uiUnknown1E0;
    uint64_t uiUnknown1E8, uiUnknown1F0, uiUnknown1F8, uiUnknown200, uiUnknown208, uiUnknown210;
    uint64_t uiUnknown218, uiUnknown220, uiUnknown228, uiUnknown230, uiUnknown238, uiUnknown240;
    uint64_t uiUnknown248, uiUnknown250, uiUnknown258, uiUnknown260, uiUnknown268, uiUnknown270;
    uint64_t uiUnknown278, uiUnknown280, uiUnknown288, uiUnknown290, uiUnknown298, uiUnknown2A0;
    uint64_t uiUnknown2A8, uiUnknown2B0, uiUnknown2B8, uiUnknown2C0, uiUnknown2C8;
    NiTFlags<unsigned int, Actor> m_uFlags;   // +0x2D0
    uint32_t uiUnknown2D4;
};

class PlayerCharacter : public Actor {
public:
    // Unknown members (placeholders).
    uint64_t uiUnknown2D8, uiUnknown2E0, uiUnknown2E8, uiUnknown2F0, uiUnknown2F8, uiUnknown300;
    uint64_t uiUnknown308, uiUnknown310, uiUnknown318, uiUnknown320, uiUnknown328, uiUnknown330;
    uint64_t uiUnknown338, uiUnknown340, uiUnknown348, uiUnknown350, uiUnknown358, uiUnknown360;
    uint64_t uiUnknown368, uiUnknown370, uiUnknown378, uiUnknown380, uiUnknown388, uiUnknown390;
    uint64_t uiUnknown398, uiUnknown3A0, uiUnknown3A8, uiUnknown3B0, uiUnknown3B8, uiUnknown3C0;
    uint64_t uiUnknown3C8, uiUnknown3D0, uiUnknown3D8, uiUnknown3E0, uiUnknown3E8, uiUnknown3F0;
    uint64_t uiUnknown3F8, uiUnknown400, uiUnknown408, uiUnknown410, uiUnknown418, uiUnknown420;
    uint64_t uiUnknown428, uiUnknown430, uiUnknown438, uiUnknown440, uiUnknown448, uiUnknown450;
    uint64_t uiUnknown458, uiUnknown460, uiUnknown468, uiUnknown470, uiUnknown478, uiUnknown480;
    uint64_t uiUnknown488, uiUnknown490, uiUnknown498, uiUnknown4A0, uiUnknown4A8, uiUnknown4B0;
    uint64_t uiUnknown4B8, uiUnknown4C0, uiUnknown4C8, uiUnknown4D0, uiUnknown4D8, uiUnknown4E0;
    uint64_t uiUnknown4E8, uiUnknown4F0, uiUnknown4F8, uiUnknown500, uiUnknown508, uiUnknown510;
    uint64_t uiUnknown518, uiUnknown520, uiUnknown528, uiUnknown530, uiUnknown538, uiUnknown540;
    uint64_t uiUnknown548, uiUnknown550, uiUnknown558, uiUnknown560, uiUnknown568, uiUnknown570;
    uint64_t uiUnknown578, uiUnknown580, uiUnknown588, uiUnknown590, uiUnknown598, uiUnknown5A0;
    uint64_t uiUnknown5A8, uiUnknown5B0, uiUnknown5B8, uiUnknown5C0, uiUnknown5C8, uiUnknown5D0;
    uint64_t uiUnknown5D8, uiUnknown5E0, uiUnknown5E8, uiUnknown5F0, uiUnknown5F8, uiUnknown600;
    uint64_t uiUnknown608, uiUnknown610, uiUnknown618, uiUnknown620, uiUnknown628, uiUnknown630;
    uint64_t uiUnknown638, uiUnknown640, uiUnknown648, uiUnknown650, uiUnknown658, uiUnknown660;
    uint64_t uiUnknown668, uiUnknown670, uiUnknown678, uiUnknown680, uiUnknown688, uiUnknown690;
    uint64_t uiUnknown698, uiUnknown6A0, uiUnknown6A8, uiUnknown6B0, uiUnknown6B8, uiUnknown6C0;
    uint64_t uiUnknown6C8, uiUnknown6D0, uiUnknown6D8, uiUnknown6E0, uiUnknown6E8, uiUnknown6F0;
    uint64_t uiUnknown6F8, uiUnknown700, uiUnknown708, uiUnknown710, uiUnknown718, uiUnknown720;
    uint64_t uiUnknown728, uiUnknown730, uiUnknown738, uiUnknown740, uiUnknown748, uiUnknown750;
    uint64_t uiUnknown758, uiUnknown760, uiUnknown768, uiUnknown770, uiUnknown778, uiUnknown780;
    uint64_t uiUnknown788, uiUnknown790, uiUnknown798, uiUnknown7A0, uiUnknown7A8, uiUnknown7B0;
    uint64_t uiUnknown7B8, uiUnknown7C0, uiUnknown7C8, uiUnknown7D0, uiUnknown7D8, uiUnknown7E0;
    uint64_t uiUnknown7E8, uiUnknown7F0, uiUnknown7F8, uiUnknown800, uiUnknown808, uiUnknown810;
    uint64_t uiUnknown818, uiUnknown820, uiUnknown828, uiUnknown830, uiUnknown838, uiUnknown840;
    uint64_t uiUnknown848, uiUnknown850, uiUnknown858, uiUnknown860, uiUnknown868, uiUnknown870;
    uint64_t uiUnknown878, uiUnknown880, uiUnknown888, uiUnknown890, uiUnknown898, uiUnknown8A0;
    uint64_t uiUnknown8A8, uiUnknown8B0, uiUnknown8B8, uiUnknown8C0, uiUnknown8C8, uiUnknown8D0;
    uint64_t uiUnknown8D8, uiUnknown8E0, uiUnknown8E8, uiUnknown8F0, uiUnknown8F8, uiUnknown900;
    uint64_t uiUnknown908, uiUnknown910, uiUnknown918, uiUnknown920, uiUnknown928, uiUnknown930;
    uint64_t uiUnknown938, uiUnknown940, uiUnknown948, uiUnknown950, uiUnknown958, uiUnknown960;
    uint64_t uiUnknown968, uiUnknown970, uiUnknown978, uiUnknown980, uiUnknown988, uiUnknown990;
    uint64_t uiUnknown998, uiUnknown9A0, uiUnknown9A8, uiUnknown9B0, uiUnknown9B8, uiUnknown9C0;
    uint64_t uiUnknown9C8, uiUnknown9D0, uiUnknown9D8, uiUnknown9E0, uiUnknown9E8, uiUnknown9F0;
    uint64_t uiUnknown9F8, uiUnknownA00, uiUnknownA08, uiUnknownA10, uiUnknownA18, uiUnknownA20;
    uint64_t uiUnknownA28;
    uint32_t uiUnknownA30;   // +0xA30 meaning unknown
    uint32_t uiUnknownA34;
    uint64_t uiUnknownA38, uiUnknownA40, uiUnknownA48, uiUnknownA50, uiUnknownA58, uiUnknownA60;
    uint64_t uiUnknownA68, uiUnknownA70, uiUnknownA78, uiUnknownA80, uiUnknownA88, uiUnknownA90;
    uint64_t uiUnknownA98, uiUnknownAA0, uiUnknownAA8, uiUnknownAB0, uiUnknownAB8, uiUnknownAC0;
    uint64_t uiUnknownAC8, uiUnknownAD0, uiUnknownAD8, uiUnknownAE0, uiUnknownAE8, uiUnknownAF0;
    uint64_t uiUnknownAF8, uiUnknownB00, uiUnknownB08, uiUnknownB10, uiUnknownB18, uiUnknownB20;
    uint64_t uiUnknownB28, uiUnknownB30, uiUnknownB38, uiUnknownB40, uiUnknownB48, uiUnknownB50;
    uint64_t uiUnknownB58, uiUnknownB60, uiUnknownB68, uiUnknownB70, uiUnknownB78, uiUnknownB80;
    uint64_t uiUnknownB88, uiUnknownB90, uiUnknownB98, uiUnknownBA0, uiUnknownBA8, uiUnknownBB0;
    uint64_t uiUnknownBB8, uiUnknownBC0, uiUnknownBC8, uiUnknownBD0, uiUnknownBD8, uiUnknownBE0;
    uint64_t uiUnknownBE8, uiUnknownBF0, uiUnknownBF8, uiUnknownC00, uiUnknownC08, uiUnknownC10;
    uint64_t uiUnknownC18, uiUnknownC20, uiUnknownC28, uiUnknownC30, uiUnknownC38, uiUnknownC40;
    uint64_t uiUnknownC48, uiUnknownC50, uiUnknownC58, uiUnknownC60, uiUnknownC68, uiUnknownC70;
    uint64_t uiUnknownC78, uiUnknownC80, uiUnknownC88, uiUnknownC90, uiUnknownC98, uiUnknownCA0;
    uint64_t uiUnknownCA8, uiUnknownCB0, uiUnknownCB8, uiUnknownCC0, uiUnknownCC8, uiUnknownCD0;
    uint64_t uiUnknownCD8, uiUnknownCE0, uiUnknownCE8, uiUnknownCF0, uiUnknownCF8, uiUnknownD00;
    uint64_t uiUnknownD08, uiUnknownD10, uiUnknownD18, uiUnknownD20, uiUnknownD28, uiUnknownD30;
    uint64_t uiUnknownD38, uiUnknownD40, uiUnknownD48, uiUnknownD50, uiUnknownD58, uiUnknownD60;
    uint64_t uiUnknownD68, uiUnknownD70, uiUnknownD78, uiUnknownD80, uiUnknownD88, uiUnknownD90;
    uint64_t uiUnknownD98, uiUnknownDA0, uiUnknownDA8, uiUnknownDB0, uiUnknownDB8, uiUnknownDC0;
    uint64_t uiUnknownDC8, uiUnknownDD0, uiUnknownDD8, uiUnknownDE0, uiUnknownDE8, uiUnknownDF0;
    uint8_t ucUnknownDF8, ucUnknownDF9, ucUnknownDFA, ucUnknownDFB, ucUnknownDFC, ucUnknownDFD, ucUnknownDFE;
    uint8_t ucUnknownDFF;
    uint8_t ucUnknownE00;   // +0xE00 meaning unknown
};

extern PlayerCharacter* pPlayer_f;   // the player

extern SettingT<GameSettingCollection> iArrestOnSightNonViolent;
extern SettingT<GameSettingCollection> iArrestOnSightViolent;

namespace {

// src: PC_PDB_2019 0x140e649b0
bool CheckShouldArrest(Actor* apOwner, Actor* apTarget)
{
    bool bResult = false;

    if ((pPlayer_f->ucUnknownE00 & 2) == 0 && apOwner->m_uFlags.GetBit(30) && !apTarget->IsDead(false) &&
        !apOwner->IsFightingOrAlarmed() && !apOwner->IsPlayerResistingArrest() && apTarget == pPlayer_f &&
        pPlayer_f->uiUnknownA30 <= 0) {
        if (pPlayer_f->Unk0FE() && pPlayer_f->m_uFlags.GetBit(15)) {
            bResult = true;
            pPlayer_f->m_uFlags.ClearBit(15);
        } else {
            TESFaction* pFaction = apOwner->GetCrimeTrackingFaction();
            if (pFaction) {
                if (pFaction->GetPCAnEnemy() && pPlayer_f->GetCrimeGoldValue(pFaction) != 0) {
                    bResult = true;
                } else {
                    uint32_t uiViolentGold = pPlayer_f->GetViolentCrimeGold(pFaction);
                    uint32_t uiNonViolentGold = pPlayer_f->GetNonViolentCrimeGold(pFaction);
                    if (iArrestOnSightNonViolent.uValue.i > 0 &&
                        uiNonViolentGold > (uint32_t)iArrestOnSightNonViolent.uValue.i) {
                        bResult = true;
                    } else if (iArrestOnSightViolent.uValue.i > 0 &&
                               (uint32_t)iArrestOnSightViolent.uValue.i < uiViolentGold) {
                        bResult = true;
                    }
                }
            }
        }
    }

    return bResult;
}

}  // namespace
}   // namespace f4m_140e649b0

// @f4 0x140e64b30
// `anonymous namespace'::CheckShouldReactToDeadBody   aiprocess_high.cpp:9345
namespace f4m_140e64b40 {
extern uint32_t BSUntypedPointerHandle_hNull;
extern float DAT_14371b8b8;

uint32_t *Actor_GetCommandingActor(void *owner, uint32_t *outHandle);
bool Actor_IsFightingOrAlarmed(void *owner);
bool TESObjectREFR_GetEditorDead(void *target);
float TESObjectREFR_GetDistanceSqFromReference(void *target, void *owner, int unkArg3, int unkArg4, bool flag);
bool Actor_ShouldSkipFallOutBehavior(void *owner, int state);
uint32_t *Actor_GetActorHandle(void *target, uint32_t *outHandle);
bool AIProcess_GetReactedToDeadBody(void *map, uint32_t *handle);

// The owner of the lookup table this check runs against.
struct LookupOwner {
    uint64_t unk000, unk008, unk010, unk018;
    uint64_t unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098;
    uint64_t unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8;
    uint64_t unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158;
    uint64_t unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198;
    uint64_t unk1a0, unk1a8, unk1b0, unk1b8;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218;
    uint64_t unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258;
    uint64_t unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298;
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8;
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8;
    uint64_t unk2e0, unk2e8, unk2f0, unk2f8;
    void *unk300;
};

// The object being checked.
struct LookupTarget {
    void **vtable;
};

typedef bool (__fastcall *TargetCheck)(LookupTarget *, unsigned char);

bool CheckShouldReactToDeadBody_f(LookupOwner *owner, LookupTarget *target)
{
    bool result = false;
    uint32_t handle;

    if (*Actor_GetCommandingActor(owner, &handle) == BSUntypedPointerHandle_hNull &&
        !Actor_IsFightingOrAlarmed(owner) &&
        ((TargetCheck)target->vtable[0xc0])(target, 1) &&
        !TESObjectREFR_GetEditorDead(target))
    {
        float limit = DAT_14371b8b8;
        float distance = TESObjectREFR_GetDistanceSqFromReference(target, owner, 0, 0, true);
        if (!(distance > limit * limit) && !Actor_ShouldSkipFallOutBehavior(owner, 3)) {
            void *map = owner->unk300;
            uint32_t *found = Actor_GetActorHandle(target, &handle);
            if (!AIProcess_GetReactedToDeadBody(map, found))
                result = true;
        }
    }

    return result;
}
}   // namespace f4m_140e64b40

// @f4 0x140e64c40
// `anonymous namespace'::CheckShouldWarnToLeave   aiprocess_high.cpp:9362
namespace f4m_140e64c50 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual void vf192();
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void vf196();
    virtual void vf197();
    virtual void vf198();
    virtual void vf199();
    virtual void vf200();
    virtual void vf201();
    virtual void vf202();
    virtual void vf203();
    virtual void vf204();
    virtual void vf205();
    virtual void vf206();
    virtual void vf207();
    virtual void vf208();
    virtual void vf209();
    virtual void vf210();
    virtual void vf211();
    virtual void vf212();
    virtual void vf213();
    virtual void vf214();
    virtual void vf215();
    virtual void vf216();
    virtual void vf217();
    virtual void vf218();
    virtual void vf219();
    virtual void vf220();
    virtual void vf221();
    virtual void vf222();
    virtual void vf223();
    virtual void vf224();
    virtual void vf225();
    virtual void vf226();
    virtual void vf227();
    virtual void vf228();
    virtual void vf229();
    virtual void vf230();
    virtual void vf231();
    virtual void vf232();
    virtual void vf233();
    virtual void vf234();
    virtual void vf235();
    virtual void vf236();
    virtual void vf237();
    virtual void vf238();
    virtual void vf239();
    virtual void vf240();
    virtual void vf241();
    virtual void vf242();
    virtual void vf243();
    virtual void vf244();
    virtual void vf245();
    virtual void vf246();
    virtual void vf247();
    virtual void vf248();
    virtual void vf249();
    virtual void vf250();
    virtual void vf251();
    virtual void vf252();
    virtual void vf253();
    virtual unsigned char vf254();
    uint8_t pad8[0xb0]; // +0x8
    Object3* mb8; // +0xb8
    uint8_t padc0[0x240]; // +0xc0
    Object2* m300; // +0x300
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual unsigned char vf192(int);
    uint8_t pad8[0x128]; // +0x8
    uint32_t m130; // +0x130
    uint8_t pad134[0x19c]; // +0x134
    uint32_t m2d0; // +0x2d0
};

struct Object3
{
    uint8_t pad0[0x40]; // +0x0
    volatile uint8_t m40; // +0x40
};

extern "C" void* AIProcess_GetRunOncePackage(void*);
extern "C" unsigned char TESObjectCELL_GetActorInLockList(Object3*, Object*);
extern "C" unsigned char Actor_IsKnockedOut(Object2*);
extern "C" unsigned char TESObjectCELL_IsActorCellOwner(Object3*, Object2*);
extern "C" bool Actor_GetShouldAttackActor(Object*, Object2*, unsigned char);

bool CheckShouldWarnToLeave_f(Object* apOwner, Object2* apTarget)
{
    bool result = false;
    void* cellOwner = apOwner->m300;
    Object3* cell = cellOwner != 0 ? (Object3*)AIProcess_GetRunOncePackage(cellOwner) : 0;
    if (apOwner->vf254() == 0 && cell == 0)
    {
        cell = apOwner->mb8;
        unsigned char af1 = (cell != 0) ? (unsigned char)(((uint8_t)cell->m40) & 1) : 0;
        if ((af1) != 0) {
                uint16_t flags16 = *(uint16_t*)&cell->m40;
                if (((uint8_t)(flags16 >> 9) & 1) != 0)
                {
                    if (TESObjectCELL_GetActorInLockList(cell, apOwner) != 0)
                    {
                        if (apTarget->vf192(0) == 0)
                        {
                            uint32_t state = apTarget->m130;
                            state = state & 0x1e0000;
                            if (state != 0x20000)
                            {
                                if (Actor_IsKnockedOut(apTarget) == 0)
                                {
                                    uint32_t state2 = apTarget->m2d0;
                                    state2 = state2 >> 31;
                                    if (((uint8_t)state2 & 1) == 0)
                                    {
                                        uint32_t state3 = apTarget->m130;
                                        state3 = state3 & 0x1e0000;
                                        if (state3 != 0x60000)
                                        {
                                            if (TESObjectCELL_IsActorCellOwner(cell, apTarget) == 0)
                                            {
                                                result = Actor_GetShouldAttackActor(apOwner, apTarget, 1);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
    }
    return result;
}
}   // namespace f4m_140e64c50

// @f4 0x140e64d60
// `anonymous namespace'::CheckShouldListen   aiprocess_high.cpp:9394
namespace f4m_140e64d70 {
struct Actor;

bool CheckShouldSpectate_f(Actor* apOwner, Actor* apTarget);
bool CheckAggroRadius_f(Actor* apOwner, Actor* apTarget);
bool CheckShouldAggro_f(Actor* apOwner, Actor* apTarget);
bool CheckShouldHelp(Actor* apOwner, Actor* apTarget);
bool CheckShouldAvoid(Actor* apOwner, Actor* apTarget);
bool CheckShouldWarnToLeave_f(Actor* apOwner, Actor* apTarget);
bool CheckShouldCallTrespassAlarm_f(Actor* apOwner, Actor* apTarget);
bool CheckShouldArrest_f(Actor* apOwner, Actor* apTarget);
bool CheckShouldReactToDeadBody_f(Actor* apOwner, Actor* apTarget);

// src: PC_PDB_2019 0x140e64d70
bool CheckShouldListen(Actor* apOwner, Actor* apTarget)
{
    bool result = false;
    if (CheckShouldSpectate_f(apOwner, apTarget))
        result = true;
    else if (CheckAggroRadius_f(apOwner, apTarget))
        result = true;
    else if (CheckShouldAggro_f(apOwner, apTarget))
        result = true;
    else if (CheckShouldHelp(apOwner, apTarget))
        result = true;
    else if (CheckShouldAvoid(apOwner, apTarget))
        result = true;
    else if (CheckShouldWarnToLeave_f(apOwner, apTarget))
        result = true;
    else if (CheckShouldCallTrespassAlarm_f(apOwner, apTarget))
        result = true;
    else if (CheckShouldArrest_f(apOwner, apTarget))
        result = true;
    else if (CheckShouldReactToDeadBody_f(apOwner, apTarget))
        result = true;
    return result;
}
}   // namespace f4m_140e64d70

// @f4 0x140e65050
// <lambda_359b4acdaf9e4fb2e2e4c8e705e00c1d>::operator()   aiprocess_high.cpp:9666
namespace f4m_140e65060 {
struct ActorKnowledge;

struct HandleEntry
{
    uint32_t uiIndex : 21;
    uint32_t uiAge : 5;
    uint32_t bInUse : 1;
    uint32_t pad04;
    struct HandleObject { uint64_t unk00; uint32_t uiHandleInfo; }* pObject;
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];
extern float AITimer_fTimer;
extern float DAT_143719c68;

struct DetectionTarget
{
    virtual void DeleteThis0();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount() { if (_InterlockedDecrement(&iRefCount) == 0) DeleteThis(); }

    volatile long iRefCount;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t uiLastSeenTime;
};

struct ActorHandle
{
    uint32_t uiIndex : 21;
    uint32_t uiAge : 5;
};

struct ActorKnowledge
{
    void ClearDetectionState();

    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    ActorHandle hTarget;
    uint64_t unk18;
    uint64_t unk20;
    DetectionTarget* pDetection;
};

struct KnowledgePair
{
    uint64_t key;
    ActorKnowledge* pKnowledge;
};

inline bool IsHandleValid(const ActorHandle& arHandle)
{
    uint32_t index = arHandle.uiIndex;
    HandleEntry& entry = BSPointerHandleManager_HandleEntries[index];
    if (entry.bInUse && entry.uiAge == arHandle.uiAge)
        return (entry.pObject->uiHandleInfo >> 11) == index;
    return false;
}

inline float AsFloat(uint32_t bits)
{
    union { uint32_t u; float f; } value;
    value.u = bits;
    return value.f;
}

enum ForEachResult
{
    kContinue = 1
};

struct KnowledgeUpdater
{
    ForEachResult lambda_359b4acd_op_call(KnowledgePair& arPair, bool& arbRemove) const;
};

// src: PC_PDB_2019 0x140e65060
ForEachResult KnowledgeUpdater::lambda_359b4acd_op_call(KnowledgePair& arPair, bool& arbRemove) const
{
    ActorKnowledge* knowledge = arPair.pKnowledge;
    if (IsHandleValid(knowledge->hTarget))
    {
        DetectionTarget* detection = knowledge->pDetection;
        if (detection)
        {
            detection->IncRefCount();
            if (AITimer_fTimer - AsFloat(detection->uiLastSeenTime) > DAT_143719c68)
                knowledge->ClearDetectionState();
            detection->DecRefCount();
        }
    }
    else
    {
        arbRemove = true;
    }
    return kContinue;
}
}   // namespace f4m_140e65060

// @f4 0x140e65250
// <lambda_6073d2ea3d7e15a6c5abd96ce7da45cc>::operator()   aiprocess_high.cpp:18355
namespace f4m_140e65260 {
extern "C" void Actor_ReparentWeapon(void* a, void* b, uint32_t c, uint32_t d);
extern "C" void EquippedWeaponData_GenerateFireLocationData(void* a, void* b, void* c, uint32_t d);

struct Cls_140e65260 {
    void** unk00;
    uint8_t* unk08;
};

struct Cls_140e65260_b {
    void* unk00;
    uint8_t unk08[0x10];
    uint32_t unk18;
    uint8_t unk1c[0x4];
    void* unk20;
};

extern "C" int lambda_6073d2ea_op_call(Cls_140e65260* self, Cls_140e65260_b* arg)
{
    uint8_t* p = self->unk08;
    uint32_t r8d = arg->unk18;
    void* rcx = *self->unk00;
    uint32_t r9d = *p;
    void* rdx = arg->unk00;
    Actor_ReparentWeapon(rcx, rdx, r8d, r9d);
    void* rdx2 = *self->unk00;
    uint32_t r9d2 = arg->unk18;
    void* rcx2 = arg->unk20;
    EquippedWeaponData_GenerateFireLocationData(rcx2, rdx2, arg, r9d2);
    return 1;
}
}   // namespace f4m_140e65260

// @f4 0x140e652f0
// <lambda_89f621b7a30f6c56ff58af020ba8bf42>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e65300 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_89f621b7_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140e65300

// @f4 0x140e65370
// <lambda_a4a75e857ec82d2e3ebc540e585dbc27>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e65380 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a4a75e85_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e65380

// @f4 0x140e653f0
// <lambda_a6d2d7a49fd9224ee06d137183a5b44a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e65400 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a6d2d7a4_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e65400

// @f4 0x140e654a0
// <lambda_50a3e8bb1a5c319cda48dca8d11a9d45>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e654b0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140e654b0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140e654b0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140e654b0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140e654b0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_50a3e8bb_op_call(void* context, Entry140e654b0** item)
{
    EntryManager140e654b0* manager = DAT_1438ccfd0;
    Entry140e654b0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140e654b0

// @f4 0x140e654f0
// <lambda_50a3e8bb1a5c319cda48dca8d11a9d45>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e65500 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_50a3e8bb(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140e65500

// @f4 0x140e65570
// <lambda_25962b3284c480669cab280b33c27c06>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e65580 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_25962b32_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140e65580

// @f4 0x140e65590
// <lambda_25962b3284c480669cab280b33c27c06>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e655a0 {
extern unsigned __int64 DAT_1438ccfd8;

// BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>::Force  // src: PDB 1.10.155
extern void BSResource_EntryDB_Force(unsigned __int64 entryDb, void* handle);

// <lambda_25962b3284c480669cab280b33c27c06>::<helper_func_cdecl>  // src: PDB 1.10.155
char lambda_25962b32(void* aHandle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, aHandle);
    return 1;
}
}   // namespace f4m_140e655a0

// @f4 0x140e655c0
// <lambda_c7db568be1905ceb0a61a9d821056486>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e655d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c7db568b_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140e655d0

// @f4 0x140e65610
// <lambda_c7db568be1905ceb0a61a9d821056486>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e65620 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c7db568b(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140e65620

// @f4 0x140e656d0
// <lambda_087eb0f05ebb488900329f6655867850>::operator()   aiprocess.h:1441
namespace f4m_140e656e0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_087eb0f0_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140e656e0

// @f4 0x140e65710
// <lambda_60470389511c22331466a2858ae25e8a>::operator()   aiprocess.h:1453
namespace f4m_140e65720 {
void BSTArray_Add_3(void *object);

int lambda_60470389_op_call(void *object) {
  void *first = *reinterpret_cast<void **>(object);
  void *second = *reinterpret_cast<void **>(first);
  BSTArray_Add_3(second);
  return 1;
}
}   // namespace f4m_140e65720

// @f4 0x140e658a0
// <lambda_844387d18d7a6301aedfc759ac60f999>::operator()   projectile.h:361
namespace f4m_140e658b0 {
uint8_t Projectile_Manager_IsProjectileCellAttached(char*);
uint32_t lambda_53ba5a99_op_call(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_844387d1_op_call(char* arg0, char* arg1)
{
    uint8_t result1 = Projectile_Manager_IsProjectileCellAttached(arg1);
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        return lambda_53ba5a99_op_call(value2, arg1);
    }
    return 1;
}
}   // namespace f4m_140e658b0

// @f4 0x140e65900
// <lambda_4fd4d34594a91dff0a4bdac3aff66d87>::operator()   aiprocess.h:1453
namespace f4m_140e65910 {
uint64_t Actor_ReparentWeapon(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t EquippedWeaponData_GenerateFireLocationData(uint64_t, uint64_t, uint64_t, uint32_t);

uint32_t lambda_4fd4d345_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x8);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint8_t value6 = *reinterpret_cast<const uint8_t*>(value3);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value4);
    Actor_ReparentWeapon(value7, value5, value2, static_cast<uint32_t>(value6));
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value1);
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(value9);
    const uint64_t value12 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    EquippedWeaponData_GenerateFireLocationData(value12, value11, arg2, value10);
    return 1;
}
}   // namespace f4m_140e65910

// @f4 0x140e65980
// <lambda_0ad486140cfc120559b41ce795af3c6b>::operator()   aiprocess.h:1441
namespace f4m_140e65990 {
struct Form_140e65990
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140e65990
{
    void* unk00;
};

void BSTArray_Add_3(void* collector, Form_140e65990** form);

struct Functor_140e65990
{
    const uint8_t* formType;
    Collector_140e65990** collector;

    uint32_t operator()(Form_140e65990** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_3((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_0ad48614_op_call(Functor_140e65990* self, Form_140e65990** form)
{
    return (*self)(form);
}
}   // namespace f4m_140e65990

// @f4 0x140e65a20
// <lambda_898fbacaafa2ed142db8ce418d587e45>::operator()   aiprocess.h:1441
namespace f4m_140e65a30 {
struct Info_140e65a30 {
    char pad[0x1a];
    uint8_t kind;
};

struct Item_140e65a30 {
    Info_140e65a30* info;       // 0x00
    char pad08[0x10];
    uint32_t value;             // 0x18
    uint32_t pad1c;
    void* target;               // 0x20
};

struct Ctx_140e65a30 {
    void** first;               // 0x00
    uint8_t* flag;              // 0x08
};

void Actor_ReparentWeapon(void* a, Info_140e65a30* info, uint32_t value, uint32_t flag) throw();
void EquippedWeaponData_GenerateFireLocationData(void* target, void* a, Item_140e65a30* item, uint32_t value) throw();

struct Closure_140e65a30 {
    uint8_t* kind;              // 0x00
    Ctx_140e65a30** ctx;        // 0x08

    int lambda_898fbaca_op_call(Item_140e65a30* item);
};

int Closure_140e65a30::lambda_898fbaca_op_call(Item_140e65a30* item)
{
    if (item->info->kind == *kind) {
        Ctx_140e65a30* c = *ctx;
        Actor_ReparentWeapon(*c->first, item->info, item->value, *c->flag);
        EquippedWeaponData_GenerateFireLocationData(item->target, *c->first, item, item->value);
    }
    return 1;
}
}   // namespace f4m_140e65a30

// @f4 0x140e65c30
// BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment,BSTObjectArenaScrapAlloc,16>::AppendTo<BSTArrayHeapAllocator>   bstobjectarena.h:312
namespace f4m_140e65c40 {
namespace AnimationSpeedInformationTypes {
struct AnimationStateAdjustment {
  union Variable {
    float fVariableValue;
    int iVariableValue;
  };
  BSFixedString AdjustmentName;
  Variable AdjustmentVariable;
  bool bUseFloat;
  bool bIsVariable;
};
}

// Add receives the destination array as its object and the current entry by reference.
extern unsigned int BSTArray_Add_5(
    BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator>* array,
    const AnimationSpeedInformationTypes::AnimationStateAdjustment& value);

class ScrapHeap;
struct BSTObjectArenaScrapAllocBase {
  ScrapHeap *pScrapHeap;
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template <class T, class A, unsigned N>
class BSTObjectArena : public A {
  struct Page {
    T entries[N];
    Page *pNext;
  };
  struct Iterator {
    T *pEntry;
    Page *pPage;
    Iterator(T *p, Page *pg) : pEntry(p), pPage(pg) {}
    Iterator(const Iterator &other) : pEntry(other.pEntry), pPage(other.pPage) {}
    void Next() {
      if (++pEntry >= pPage->entries + N) {
        pPage = pPage->pNext;
        if (pPage)
          pEntry = pPage->entries;
      }
    }
  };
  Page *pHead;
  Page **ppTail;
  Page *pCurr;
  Page *pAvail;
  char *pCurrAddPos;
  char *pCurrHeadPos;
  unsigned int Size;
  Iterator end() const {
    T *limit = reinterpret_cast<T *>(pCurrAddPos);
    if (pCurr && limit >= pCurr->entries + N && pCurr->pNext)
      limit = pCurr->pNext->entries;
    return Iterator(limit, 0);
  }
  Iterator begin() const {
    return pCurrHeadPos == pCurrAddPos ? end() : Iterator(pHead ? reinterpret_cast<T *>(pCurrHeadPos) : 0, pHead);
  }

public:
  template <class B>
  bool AppendTo(BSTArray<T, B> &arDestArray) const;
};

template <>
template <>
// src: PC_PDB_2019 0x140e65c40
bool BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment,
                    BSTObjectArenaScrapAlloc, 16>::
    AppendTo(BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment,
                      BSTArrayHeapAllocator> &arDestArray) const {
  unsigned int uiNewSize = Size + arDestArray.size;
  bool appended = true;
  if (arDestArray.capacity < uiNewSize) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&arDestArray);
    if (!arDestArray.SetAllocSize(functor, arDestArray.capacity, uiNewSize, sizeof(AnimationSpeedInformationTypes::AnimationStateAdjustment)))
      appended = false;
  }
  if (appended) {
    Iterator it = begin();
    Iterator last = end();
    for (; it.pEntry != last.pEntry; it.Next())
      BSTArray_Add_5(&arDestArray, *it.pEntry);
  }
  return appended;
}
}   // namespace f4m_140e65c40

// @f4 0x140e65f40
// ClearArray<QueuedDialogueType,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_140e65f50 {
// ClearArray_f: gives every item of an array of heap blocks back to the heap, then empties the array (its buffer goes
// back too when asked). The array uses include/ BSTArray.h (begin and end after CommonLibF4's BSTArray: null for an
// empty array); MemoryManager::Deallocate is bound by name; the owning struct is a private stand-in.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct BlockArray
{
    void ClearArray_f(bool release);

    bool empty() const { return base.size == 0; }
    void** begin() { return empty() ? 0 : static_cast<void**>(allocator.data); }
    void** end() { return empty() ? 0 : static_cast<void**>(allocator.data) + base.size; }

    void clear(bool release)
    {
        if (allocator.data)
        {
            if (release)
                allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BlockArray::ClearArray_f(bool release)
{
    for (void* block : *this)
        GetMemoryManager().Deallocate(block, false);
    clear(release);
}
}   // namespace f4m_140e65f50

// @f4 0x140e66000
// `anonymous namespace'::ClearUnusedSubgraph<bool __cdecl(Actor const &,BSTSmallArray<SubgraphIdentifier,2> const &)>   aiprocess_high.cpp:3446
namespace f4m_140e66010 {
struct Object_140e66010 {
    uint32_t flags;          
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t count;          
    uint32_t unk1c;
};

void BGSAnimationSystemUtils_SwapSubGraphContainers(void* a, void* b);
void BSTArray_CopyTo_2(Object_140e66010* buffer, void* arg);
void BGSAnimationSystemUtils_ReleaseSubGraph(void* a, void* b, uint8_t c);
void BSTSmallArrayHeapAllocatorCore_Deallocate(Object_140e66010* buffer);

typedef bool (*Callback_140e66010)(void* context, Object_140e66010* buffer);

void ClearUnusedSubgraph_f(void* context, Callback_140e66010 callback, void* arg1, void* arg2, Object_140e66010* buffer, void* arg3)
{
    if (buffer->count != 0)
    {
        if (!callback(context, buffer))
        {
            BGSAnimationSystemUtils_SwapSubGraphContainers(arg3, arg2);
            BSTArray_CopyTo_2(buffer, arg1);
        }

        BGSAnimationSystemUtils_ReleaseSubGraph(context, arg3, 1);

        void* data;
        if (buffer->flags & 0x80000000)
            data = (uint8_t*)buffer + 8;
        else
            data = *(void**)((uint8_t*)buffer + 8);

        if (data != 0)
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate(buffer);
            buffer->count = 0;
        }
    }
}
}   // namespace f4m_140e66010

// @f4 0x140e665c0
// BSTArray<SubgraphHandle,BSTSmallArrayHeapAllocator<16> >::CopyTo<SubgraphHandle,BSTSmallArrayHeapAllocator<16> >   bstarray.inl:166
namespace f4m_140e665d0 {
struct SubgraphHandle
{
    SubgraphHandle& operator=(const SubgraphHandle& arOther)
    {
        uiValue = arOther.uiValue;
        return *this;
    }

    uint64_t uiValue;
};


template <class T, class Allocator>
class BSTArray;

template <>
class BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16> > : public BSTSmallArrayHeapAllocator<16>, public BSTArrayBase
{
    typedef SubgraphHandle T;

public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    uint32_t QAllocFlags() const { return *reinterpret_cast<const uint32_t*>(ExtendedBuffer); }
    uint32_t QCapacity() const { return QAllocFlags() & 0x7FFFFFFF; }
    T* QData() { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<T*>(ExtendedBuffer + 8) : *reinterpret_cast<T**>(ExtendedBuffer + 8); }
    const T* QData() const { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<const T*>(ExtendedBuffer + 8) : *reinterpret_cast<T* const*>(ExtendedBuffer + 8); }

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : QData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : QData() + size); }
    T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140e665d0
template <>
bool BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16> >::CopyTo<SubgraphHandle, BSTSmallArrayHeapAllocator<16> >(BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.QCapacity();
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >(&arDestArray), uiCapacity, size, sizeof(T)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140e665d0

// @f4 0x140e66740
// BSTArray<SubgraphIdentifier,BSTSmallArrayHeapAllocator<16> >::CopyTo<SubgraphIdentifier,BSTSmallArrayHeapAllocator<16> >   bstarray.inl:166
namespace f4m_140e66750 {
struct SubgraphIdentifier
{
    SubgraphIdentifier& operator=(const SubgraphIdentifier& arOther)
    {
        uiValue = arOther.uiValue;
        return *this;
    }

    uint64_t uiValue;
};


template <class T, class Allocator>
class BSTArray;

template <>
class BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16> > : public BSTSmallArrayHeapAllocator<16>, public BSTArrayBase
{
    typedef SubgraphIdentifier T;

public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    uint32_t QAllocFlags() const { return *reinterpret_cast<const uint32_t*>(ExtendedBuffer); }
    uint32_t QCapacity() const { return QAllocFlags() & 0x7FFFFFFF; }
    T* QData() { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<T*>(ExtendedBuffer + 8) : *reinterpret_cast<T**>(ExtendedBuffer + 8); }
    const T* QData() const { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<const T*>(ExtendedBuffer + 8) : *reinterpret_cast<T* const*>(ExtendedBuffer + 8); }

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : QData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : QData() + size); }
    T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140e66750
template <>
bool BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16> >::CopyTo<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16> >(BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.QCapacity();
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >(&arDestArray), uiCapacity, size, sizeof(T)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140e66750

// @f4 0x140e66950
// Find<InteractionUtils::MarkerData,<lambda_f0e3e97d190fb1776c37850eaa44e501>,BSScrapArrayAllocator,unsigned int>   bstarrayalg.h:197
namespace f4m_140e66960 {
struct Entry
{
    uint32_t value;
    uint8_t unknown004[0x24];
};

struct Container
{
    uint8_t unknown000[0x8];
    Entry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

int Find_f(Container* object, uint32_t* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (uint32_t i = startIndex; i < count && result == -1; ++i)
    {
        if (object->entries[i].value == *target)
            result = (int)i;
    }
    return result;
}
}   // namespace f4m_140e66960

// @f4 0x140e669a0
// Find<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >   bstarrayalg.h:220
namespace f4m_140e669b0 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride4(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140e669b0

// @f4 0x140e66b10
// FindFirstGreaterEqualSorted<BSTTuple<unsigned int,NiPointer<ActorKnowledge> >,`anonymous namespace'::FindSortedActorKnowledgeFunctor,BSTArrayHeapAllocator,unsigned int>   bstarrayalg.inl:210
namespace f4m_140e66b20 {
// src: PC_PDB_2019 0x140e66b20
class ActorKnowledge;

// src: PC_PDB_2019 0x140e66b20
template <class T>
class NiPointer {
    T* object; // src: Reasoned name for the stored pointer.
};

// src: PC_PDB_2019 0x140e66b20
template <class First, class Second>
struct BSTTuple {
    First first;   // src: Reasoned name for the first tuple element.
    Second second; // src: Reasoned name for the second tuple element.
};

// src: PC_PDB_2019 0x140e66b20
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

namespace {

// src: PC_PDB_2019 0x140e66b20
struct FindSortedActorKnowledgeFunctor {
    int operator()(unsigned int key, const BSTTuple<unsigned int, NiPointer<ActorKnowledge>>& entry) const
    {
        if (key > entry.first) {
            return 1;
        }
        return key < entry.first ? -1 : 0;
    }
};

} // namespace

// src: Reasoned name for an actor knowledge entry.
typedef BSTTuple<unsigned int, NiPointer<ActorKnowledge>> ActorKnowledgeEntry;

// src: PC_PDB_2019 0x140e66b20
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue,
                                         const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    const unsigned int count = arArray.size;
    int foundIndex = -1;
    int low;
    if (count == 0) {
        low = 0;
    } else {
        low = 0;
        int high = static_cast<int>(count - 1);
        while (low <= high) {
            if (foundIndex != -1) {
                return static_cast<unsigned int>(foundIndex);
            }
            const int middle = low + ((high - low) >> 1);
            const int comparison = arFunctor(arValue, arArray[middle]);
            if (comparison > 0) {
                low = middle + 1;
            } else if (comparison < 0) {
                high = middle - 1;
            } else {
                foundIndex = middle;
                arbFoundExact = true;
            }
        }
        if (foundIndex != -1) {
            return static_cast<unsigned int>(foundIndex);
        }
    }
    return static_cast<unsigned int>(low);
}

template unsigned int FindFirstGreaterEqualSorted(
    const BSTArray<ActorKnowledgeEntry, BSTArrayHeapAllocator>&, const unsigned int&,
    const FindSortedActorKnowledgeFunctor&, bool&);
}   // namespace f4m_140e66b20

// @f4 0x140e66f80
// BSTArray<QueuedDialogueType *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<QueuedDialogueType> >   bstarray.h:676
namespace f4m_140e66f90 {
// BSTArray_ForEach: gives every item of an array of heap blocks back to the heap (the array itself is left as it is) and
// returns 1. The array uses include/ BSTArray.h (begin and end after CommonLibF4's BSTArray: null for an
// empty array); MemoryManager::Deallocate is bound by name; the owning struct is a private stand-in.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct BlockArray
{
    uint32_t BSTArray_ForEach();

    bool empty() const { return base.size == 0; }
    void** begin() { return empty() ? 0 : static_cast<void**>(allocator.data); }
    void** end() { return empty() ? 0 : static_cast<void**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BlockArray::BSTArray_ForEach()
{
    for (void* block : *this)
        GetMemoryManager().Deallocate(block, false);
    return 1;
}
}   // namespace f4m_140e66f90

// @f4 0x140e67000
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::RandomDialogueFunctor>   bstarray.h:688
namespace f4m_140e67010 {
class Visitor
{
public:
    uint32_t RandomDialogueFunctor_op_call(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach_2(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach_2(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->RandomDialogueFunctor_op_call(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e67010

// @f4 0x140e67080
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_087eb0f05ebb488900329f6655867850> >   bstarray.h:712
namespace f4m_140e67090 {
struct Form
{
    const void* const* methods;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadOrder;
    uint8_t type;
};

struct FormMatchEntry
{
    Form* form;
    void* extraData;
    void* context;
    uint32_t count;
    void* reference;
};

struct ScratchMatchArray;

struct FormTypeFilter
{
    const uint8_t* type;
    ScratchMatchArray** matches;
};

uint32_t BSTArray_Add_2(ScratchMatchArray* matches, const FormMatchEntry* entry);

struct FormMatchArray
{
    FormMatchEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t length;

    const FormMatchEntry* GetIterator(uint32_t index, uint32_t count) const
    {
        const FormMatchEntry* iterator = 0;
        if (count)
            iterator = entries + index;
        return iterator;
    }

    uint32_t BSTArray_ForEach_3(const FormTypeFilter& filter) const;
};

uint32_t FormMatchArray::BSTArray_ForEach_3(const FormTypeFilter& filter) const
{
    const uint32_t count = length;
    const FormMatchEntry* entry = GetIterator(0, count);
    const FormMatchEntry* end = GetIterator(count, count);

    for (; entry != end; ++entry)
    {
        if (entry->form->type == *filter.type)
            BSTArray_Add_2(*filter.matches, entry);
    }
    return 1;
}
}   // namespace f4m_140e67090

// @f4 0x140e67100
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::ForEach<<lambda_4d9f81dd2da5755563063688e415a0f6> >   bstarray.h:712
namespace f4m_140e67110 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_ForEach_4(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e67110

// @f4 0x140e67190
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_7b855bfbf2bda4f84a50e7c601b1b213> >   bstarray.h:712
namespace f4m_140e671a0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// The base object of an equipped item; only the form type byte is read here.
struct EquippedObject
{
    uint8_t pad00[0x1a];
    uint8_t formType;
};

// One entry of the equipped item list (40 bytes).
struct EquippedItem
{
    EquippedObject* pObject;
    uint8_t pad08[0x20];
};

struct EquipVisitContext;

// Visits one equipped item that passed the form type filter.
BSContainer::ForEachResult lambda_c5a9f73b_op_call(EquipVisitContext* pContext, const EquippedItem* pItem);

// The closure that forwards every equipped item of the requested form type.
struct EquippedItemLambda7b855bfb
{
    const uint8_t* pFormType;
    EquipVisitContext* pContext;

    BSContainer::ForEachResult operator()(const EquippedItem& item) const
    {
        if (item.pObject->formType == *pFormType)
            return lambda_c5a9f73b_op_call(pContext, &item);
        return BSContainer::kContinue;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const T* pEntry;
    };

    const_iterator begin() const { return size == 0 ? 0 : static_cast<const T*>(data); }
    const_iterator end() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 0x140e671a0
template <>
template <>
BSContainer::ForEachResult BSTArray<EquippedItem, BSTArrayHeapAllocator>::ForEach<EquippedItemLambda7b855bfb>(const EquippedItemLambda7b855bfb& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const EquippedItem& item : *this)
    {
        eResult = functor(item);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_140e671a0

// @f4 0x140e67230
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,BSTArrayHeapAllocator>::ForEach<<lambda_844387d18d7a6301aedfc759ac60f999> >   bstarray.h:676
namespace f4m_140e67240 {
class FilteredElement;
class FilterVisitor;

bool Projectile_Manager_IsProjectileCellAttached(FilteredElement** element);                         // whether the element takes part
uint32_t lambda_53ba5a99_op_call(FilterVisitor* visitor, FilteredElement** element);  // visits it; returns 1 to go on

// A BSTArray of element pointers.
struct FilteredElementArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

inline FilteredElement** BeginOf(FilteredElementArray* array)
{
    return array->size == 0 ? 0 : static_cast<FilteredElement**>(array->data);
}

inline FilteredElement** EndOf(FilteredElementArray* array)
{
    return array->size == 0 ? 0 : static_cast<FilteredElement**>(array->data) + array->size;
}

// Visits the element when it passes the filter; returns 1 (go on) for one that does not.
inline uint32_t VisitIfKept(FilterVisitor** visitor, FilteredElement** element)
{
    uint32_t result = 1;
    if (Projectile_Manager_IsProjectileCellAttached(element)) {
        result = lambda_53ba5a99_op_call(*visitor, element);
    }
    return result;
}

// src: reasoned name (one instance of a filtered walk template). Hands each element that passes the filter to the
// visitor until it asks to stop, and returns its last answer (1 when the walk reached the end).
uint32_t BSTArray_ForEach_5(FilteredElementArray* array, FilterVisitor** visitor)
{
    FilteredElement** it = BeginOf(array);
    FilteredElement** end = EndOf(array);
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = VisitIfKept(visitor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140e67240

// @f4 0x140e672d0
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_898fbacaafa2ed142db8ce418d587e45> >   bstarray.h:712
namespace f4m_140e672e0 {
// src: PC_PDB_2019 0x140e672e0

namespace BSContainer {
    enum ForEachResult {
        STOP = 0,
        CONTINUE = 1
    };
}

class TESObjectWEAP {
public:
    char pad[0x1a];
    unsigned char type;
};

class BGSEquipIndex {
public:
    unsigned int index;
};

class Actor {
public:
    void ReparentWeapon(TESObjectWEAP const*, BGSEquipIndex, bool);
};

template <class T>
class BGSObjectInstanceT {
};

class EquippedWeaponData {
public:
    void GenerateFireLocationData(Actor const&, BGSObjectInstanceT<TESObjectWEAP> const&, BGSEquipIndex);
};

class EquippedItem {
public:
    TESObjectWEAP* object;
    char pad[0x10];
    BGSEquipIndex equipIndex;
    char pad2[4];
    EquippedWeaponData* weaponData;
};

class WeaponHolder {
public:
    Actor** actor;
    bool const* flag;
};

class LambdaFunctor {
public:
    unsigned char const* type;
    WeaponHolder** holder;
};

template <class T, class Allocator>
class BSTArrayT : public Allocator, public BSTArrayBase {
public:
    T* begin() const { return size == 0 ? nullptr : (T*)data; }
    T* end() const { return size == 0 ? nullptr : (T*)data + size; }
};

BSContainer::ForEachResult BSTArray_ForEach_6(BSTArrayT<EquippedItem, BSTArrayHeapAllocator> const* self, LambdaFunctor const& functor)
{
    EquippedItem* it = self->begin();
    EquippedItem* last = self->end();
    for (; it != last; ++it) {
        if (it->object->type == *functor.type) {
            WeaponHolder* h = *functor.holder;
            (*h->actor)->ReparentWeapon(it->object, it->equipIndex, *h->flag);
            it->weaponData->GenerateFireLocationData(**h->actor, *(BGSObjectInstanceT<TESObjectWEAP> const*)it, it->equipIndex);
        }
    }
    return BSContainer::CONTINUE;
}
}   // namespace f4m_140e672e0

// @f4 0x140e67380
// BSTArray<AnimationSystemUtils::UtilsClipData,BSScrapArrayAllocator>::ForEach<<lambda_a10c58fcf5b62a1500b685660493f9f1> >   bstarray.h:700
namespace f4m_140e67390 {
struct Arg_140e67390 { void* value; };
struct NodeA_140e67390;
struct NodeB_140e67390;
void ClipGeneratorData_ForEachEvent(NodeA_140e67390* node, Arg_140e67390* arg);
void BoundAnimationData_ForEachEvent(NodeB_140e67390* node, Arg_140e67390* arg);

struct Entry_140e67390
{
    NodeA_140e67390* a;
    NodeB_140e67390* b;
    char pad[0x10];
};

struct Owner_140e67390
{
    char pad0[8];
    Entry_140e67390* data;   // 0x08
    char pad1[8];
    uint32_t size;           // 0x18

    Entry_140e67390* begin() { return size == 0 ? 0 : data; }
    Entry_140e67390* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach_7(Arg_140e67390* argp);
};

int Owner_140e67390::BSTArray_ForEach_7(Arg_140e67390* argp)
{
    Entry_140e67390* it = begin();
    Entry_140e67390* last = end();
    for (; it != last; ++it)
    {
        Arg_140e67390 arg = *argp;
        if (it->a)
            ClipGeneratorData_ForEachEvent(it->a, &arg);
        if (it->b)
            BoundAnimationData_ForEachEvent(it->b, &arg);
    }
    return 1;
}
}   // namespace f4m_140e67390

// @f4 0x140e67400
// BSTArray<BSTTuple<unsigned int,NiPointer<ActorKnowledge> >,BSTArrayHeapAllocator>::ForEach<<lambda_acacc0051400573fcbaaa84539bd0943> >   bstarray.h:700
namespace f4m_140e67410 {
struct Element
{
    uint32_t unknown000;
    uint8_t unknown004[0x4];
    uint8_t unknown008[0x8];
};

class Visitor
{
public:
    uint32_t GuardUtils_FindActorToWarn_op_call(uint32_t value, uint8_t* data);
};

struct Context
{
    Visitor* visitor;
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_8(Context* context);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_8(Context* context)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        uint32_t value = element->unknown000;
        result = context->visitor->GuardUtils_FindActorToWarn_op_call(value, element->unknown008);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e67410

// @f4 0x140e67480
// BGSEquipSlot::ForEachBaseSlot<<lambda_f5ba1f7d6efa8939a6db043f65556208>,<lambda_f9b33f71dcfdd05eaf13820221c82c11> >   bgsequipslot.h:126
namespace f4m_140e67490 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_140e67490

// @f4 0x140e67550
// AIProcess::ForEachEquippedItem<<lambda_4fd4d34594a91dff0a4bdac3aff66d87> >   aiprocess.h:1438
namespace f4m_140e67560 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_ForEach_6(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_2(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_ForEach_6(target, &pair);
    } else {
        result = 1;
    }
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
    return result;
}
}   // namespace f4m_140e67560

// @f4 0x140e67600
// AIProcess::ForEachEquippedItem<<lambda_953a24146249ab4cc870d4d9baa2b2d5> >   aiprocess.h:1438
namespace f4m_140e67610 {
struct EntryTarget {
    char field_00[0x1a];
    uint8_t kind;
};

struct ListEntry {
    EntryTarget* target;
    char field_08[0x20];
};

// A BSTArray<ListEntry> laid out as the engine's arrays are.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ListEntry* begin() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data);
    }
    ListEntry* end() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data) + base.size;
    }
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* container);
EntryArray* AIProcess_GetEquippedItemArray(void* container);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_Add_2(void* target, ListEntry* entry);

int AIProcess_ForEachEquippedItem_3(void* container, uint8_t kind, void* const* context)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(container);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    EntryArray* entries = AIProcess_GetEquippedItemArray(container);
    if (entries) {
        for (ListEntry& entry : *entries) {
            if (entry.target->kind == kind) {
                BSTArray_Add_2(*context, &entry);
            }
        }
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        uint32_t newCount = lockCount - 1;
        if (newCount == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            return newCount + 1;
        }
        _InterlockedDecrement((long*)&lock->lockCount);
    }
    return 1;
}
}   // namespace f4m_140e67610

// @f4 0x140e676e0
// AIProcess::ForEachEquippedItem<<lambda_c5a9f73b3fb051e23fa9a7241309f13d> >   aiprocess.h:1438
namespace f4m_140e676f0 {
// addr: 0x140e676f0
// src: PC_PDB_2019 0x140e676f0
// src: public symbol name, PC_PDB_2019 0x140e676f0
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

struct EquippedItemInfo_140e676f0 {
    uint8_t unknown00[0x1a];
    uint8_t formType;
};

struct EquippedItem_140e676f0 {
    EquippedItemInfo_140e676f0* pInfo;
    uint8_t unknown08[0x20];
};

struct EquippedItemArray_140e676f0 {
    EquippedItem_140e676f0* pData;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;
};

struct Functor_140e676f0;
struct AIProcess_140e676f0;

uint32_t lambda_c5a9f73b_op_call(const Functor_140e676f0& arFunctor, EquippedItem_140e676f0* apItem);
BSSpinLock* AIProcess_GetEquippedItemArrayLock(const AIProcess_140e676f0* apProcess);
EquippedItemArray_140e676f0* AIProcess_GetEquippedItemArray(const AIProcess_140e676f0* apProcess);

uint32_t AIProcess_ForEachEquippedItem(const AIProcess_140e676f0* apProcess, uint8_t aeFormType, const Functor_140e676f0& arFunctor)
{
    BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(apProcess);
    if (pLock)
        pLock->Lock();
    EquippedItemArray_140e676f0* pArray = AIProcess_GetEquippedItemArray(apProcess);
    uint32_t eResult;
    if (!pArray) {
        eResult = 1;
    } else {
        eResult = 1;
        EquippedItem_140e676f0* pIter = 0;
        if (pArray->uiSize)
            pIter = pArray->pData;
        EquippedItem_140e676f0* pEnd = !pArray->uiSize ? 0 : pArray->pData + pArray->uiSize;
        for (; pIter != pEnd; ++pIter) {
            if (pIter->pInfo->formType == aeFormType) {
                eResult = lambda_c5a9f73b_op_call(arFunctor, pIter);
                if (eResult != 1)
                    break;
            } else {
                eResult = 1;
            }
        }
    }
    if (pLock)
        pLock->Unlock();
    return eResult;
}
}   // namespace f4m_140e676f0

// @f4 0x140e677d0
// AIProcess::ForEachEquippedWeapon<<lambda_6073d2ea3d7e15a6c5abd96ce7da45cc> >   aiprocess.h:1452
namespace f4m_140e677e0 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140e677e0 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_ForEach_6(void*, void**);

int AIProcess_ForEachEquippedWeapon(Rel140e677e0* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140e677e0* obj = (Rel140e677e0*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_ForEach_6(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace f4m_140e677e0

// @f4 0x140e67870
// BoundAnimationData::ForEachEvent<<lambda_2b9d44756886bc5de9a1f8bcaf88a67f> >   animationclipdatasingleton.h:357
namespace f4m_140e67880 {
struct NameString {
    const char* text;
    uint64_t extra;
};

struct SharedObject {
    virtual void Destroy(int deleteFlag);
    volatile long refCount;
};

struct Resolver {
    virtual void Vfunc0();
    virtual void Vfunc1();
    virtual void Vfunc2();
    virtual void Vfunc3();
    virtual bool Resolve(SharedObject** result);
};

struct Context {
    char pad[0x48];
    Resolver resolver;
};

struct NameList {
    char pad[0x34];
    uint8_t count;
    char pad35[3];
    NameString names[1];
};

extern NameString FixedStrings_strAnimObjLoad;
extern NameString FixedStrings_strAnimObjDraw;

const char* BSFixedString_QString(const void* str);
uint32_t BSFixedString_QLength(const void* str);
void BGSAnimationSystemUtils_NotifySinksAnimEvent(SharedObject** target, const char* key, const char* value, Context* context);

void BoundAnimationData_ForEachEvent(NameList* list, Context** pContext)
{
    for (uint32_t i = 0; i < list->count; ++i) {
        const char* dot = strchr(BSFixedString_QString(&list->names[i]), '.');
        if (!dot)
            continue;
        const char* prefix = BSFixedString_QString(&FixedStrings_strAnimObjLoad);
        const char* name = BSFixedString_QString(&list->names[i]);
        if (_strnicmp(name, prefix, BSFixedString_QLength(&FixedStrings_strAnimObjLoad)) != 0)
            continue;
        SharedObject* object = 0;
        if ((*pContext)->resolver.Resolve(&object)) {
            BGSAnimationSystemUtils_NotifySinksAnimEvent(&object, BSFixedString_QString(&FixedStrings_strAnimObjLoad), dot + 1, *pContext);
            BGSAnimationSystemUtils_NotifySinksAnimEvent(&object, BSFixedString_QString(&FixedStrings_strAnimObjDraw), dot + 1, *pContext);
        }
        SharedObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            held->Destroy(1);
    }
}
}   // namespace f4m_140e67880

// @f4 0x140e67af0
// AnimationSystemUtils::UtilsClipData::ForEachEvent<<lambda_2b9d44756886bc5de9a1f8bcaf88a67f> >   animationsystemutils.h:63
namespace f4m_140e67b00 {
// src: reasoned name — a small holder with two optional callback/pointer slots.
void ClipGeneratorData_ForEachEvent(void* a);
void BoundAnimationData_ForEachEvent(void* a, void* b);

struct CallbackHolder {
    void* first;   // offset 0
    void* second;  // offset 8
};

void AnimationSystemUtils_UtilsClipData_ForEachEvent(CallbackHolder* self, void* arg) {
    if (self->first)
        ClipGeneratorData_ForEachEvent(self->first);
    if (self->second)
        BoundAnimationData_ForEachEvent(self->second, arg);
}
}   // namespace f4m_140e67b00

// @f4 0x140e67c20
// Projectile::Manager::ForEachProjectile<<lambda_53ba5a99b26e1012ca675fe7277392a1> >   projectile.h:354
namespace f4m_140e67c30 {
// src: PC_PDB_2019 (projectile array element type)
class Projectile;
class HandleManager;
class TESObjectREFR;

template <class Object, class Manager>
class BSPointerHandleManagerInterface;

template <class HandleInterface>
class BSPointerHandleSmartPointer {
public:
    TESObjectREFR* const& GetReference() const { return reference; }

private:
    TESObjectREFR* reference;
};

// src: PC_PDB_2019 (iterator type returned by array removal)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}

    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

private:
    T* item;
};

// src: PC_PDB_2019 (collector result type, continuation value inferred from traversal)
enum class ForEachResult { Continue = 1 };

// src: PC_PDB_2019 (projectile array layout and ForEach member)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size)
            first = static_cast<T*>(this->data);
        return BSTArrayIterator<T>(first);
    }

    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(!size ? nullptr : static_cast<T*>(this->data) + size);
    }

    template <class Functor>
    ForEachResult ForEach(Functor& visit)
    {
        // Q14: Bind the starting iterator to its temporary for the duration of the traversal.
        auto&& current = begin();
        const auto last = end();
        for (; current != last; ++current) {
            const auto result = visit(*current);
            if (result != ForEachResult::Continue)
                return result;
        }
        return ForEachResult::Continue;
    }
};

// src: PC_PDB_2019 (manager base)
template <class T>
struct BSTSingletonSDM {
    uint8_t singletonBasePad;
};

// Q14: the functor is a lambda in the original (its type name cannot be spelled); this stand-in calls its
// operator() at 0x140e65170 by the placeholder name.
class Lambda_140e65170 {
public:
    ForEachResult lambda_53ba5a99_op_call(TESObjectREFR* const& reference) const throw(); // Q14: The lambda has no unwind path.
    ForEachResult operator()(TESObjectREFR* const& reference) const throw() { return lambda_53ba5a99_op_call(reference); }
};

class Projectile {
public:
    class Manager;
};

// src: PC_PDB_2019 (manager fields)
class Projectile::Manager : public BSTSingletonSDM<Projectile::Manager> {
public:
    template <class Functor>
    void ForEachProjectile(
        const Functor& arFunctor, bool abIncludeUnlimited, bool abIncludeLimited, bool abIncludePending);

    typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectilePointer;

    static bool IsProjectileCellAttached(const ProjectilePointer& projectile) throw(); // Q14: The attachment check has no unwind path.

private:

    BSTArray<ProjectilePointer> UnlimitedA;
    BSTArray<ProjectilePointer> LimitedA;
    BSTArray<ProjectilePointer> PendingA;
    BSSpinLock ProjectileLock;
};

// src: PC_PDB_2019 0x140e67c30
template <>
void Projectile::Manager::ForEachProjectile(
    const Lambda_140e65170& arFunctor, bool abIncludeUnlimited, bool abIncludeLimited, bool abIncludePending)
{
    BSAutoLock<BSSpinLock> lock(ProjectileLock);

    const auto visitAttached = [&arFunctor](const ProjectilePointer& projectile) throw() {
        if (IsProjectileCellAttached(projectile))
            return arFunctor(projectile.GetReference());
        return ForEachResult::Continue;
    };

    if (abIncludeUnlimited)
        UnlimitedA.ForEach(visitAttached);
    if (abIncludeLimited)
        LimitedA.ForEach(visitAttached);
    if (abIncludePending)
        PendingA.ForEach(visitAttached);
}
}   // namespace f4m_140e67c30

// @f4 0x140e67dc0
// LoadedReferenceMap::ForEachRef<<lambda_ce48759b82db5b174c4cf4cb276f15a1> >   bgsloadedreferencecollection.h:59
namespace f4m_140e67dd0 {
class LockedKeyCollection;
class KeyTable140e67dd0;

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTScatterTableBase_ForEachImpl(KeyTable140e67dd0* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable_140e67dd0(LockedKeyCollection* collection, uintptr_t key)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    BSReadWriteLock_LockForRead(lock);

    const uintptr_t requestedKey = key;
    KeyTable140e67dd0* table = reinterpret_cast<KeyTable140e67dd0*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    BSTScatterTableBase_ForEachImpl(table, &requestedKey);

    if (lock) {
        BSReadWriteLock_UnlockRead(lock);
    }
}
}   // namespace f4m_140e67dd0

// @f4 0x140e68460
// `anonymous namespace'::RequestLoadSubgraphChange<bool (__cdecl*)(Actor const &,BSTSmallArray<SubgraphIdentifier,2> const &),bool (__cdecl*)(Actor const &,enum IO_TASK_PRIORITY const &,BSTSmallArray<Su   aiprocess_high.cpp:3389
namespace f4m_140e68470 {
// src: PC_PDB_2019 0x140e68470

class NiPoint3;

enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_INVALID = 0
};

// The storage of a small array: the elements live in the inline buffer until they outgrow it.
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    uint32_t capacity;                      // 0x00 bit 31: the elements are in the inline buffer
    uint32_t pad;                           // 0x04
};

template <uint32_t Size>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    enum
    {
        InlineFlag = 0x80000000u
    };

    void* GetData()
    {
        return (capacity & InlineFlag) ? (void*)m_storage.buffer : m_storage.data;
    }

private:
    union Storage
    {
        void*   data;                       // 0x08 the heap block
        uint8_t buffer[Size];               // 0x08 the inline elements
    } m_storage;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class T, int Count>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * Count> >
{
};

struct SubgraphIdentifier
{
    uint64_t value;
};

struct SubgraphHandle
{
    uint64_t value;
};

class TES
{
public:
    IO_TASK_PRIORITY GetCellPriority(TESObjectCELL const* pCell, NiPoint3* pPos);
};

namespace BGSAnimationSystemUtils
{
    void ReleaseSubGraph(Actor const& arActor, BSTSmallArray<SubgraphHandle, 2>& arSubGraphHandle, bool abFlag);
}

extern void* TESObjectREFR_pPlayerRefr;
extern TES*  tes_f;

bool RequestLoadSubgraphChange_f(Actor const& arActor,
                   bool (*const& arNeedChangeFunctor)(Actor const&, BSTSmallArray<SubgraphIdentifier, 2> const&),
                   bool (*const& arRequestFunctor)(Actor const&, IO_TASK_PRIORITY const&, BSTSmallArray<SubgraphHandle, 2>&, BSTSmallArray<SubgraphIdentifier, 2>&),
                   BSTSmallArray<SubgraphIdentifier, 2>& arCurrentSubGraphID,
                   BSTSmallArray<SubgraphIdentifier, 2>& arLoadingSubGraphID,
                   BSTSmallArray<SubgraphHandle, 2>& arLoadingSubGraphHandle)
{
    if (arNeedChangeFunctor(arActor, arCurrentSubGraphID))
    {
        if (arLoadingSubGraphHandle.size != 0)
        {
            if (!arNeedChangeFunctor(arActor, arLoadingSubGraphID))
                return true;

            BGSAnimationSystemUtils::ReleaseSubGraph(arActor, arLoadingSubGraphHandle, true);

            if (arLoadingSubGraphID.GetData() != 0)
            {
                arLoadingSubGraphID.Deallocate();
                arLoadingSubGraphID.size = 0;
            }
        }

        IO_TASK_PRIORITY epriority;
        if ((void*)&arActor == TESObjectREFR_pPlayerRefr)
            epriority = IO_TASK_PRIORITY_INVALID;
        else
            epriority = tes_f->GetCellPriority(arActor.pParentCell, 0);

        return arRequestFunctor(arActor, epriority, arLoadingSubGraphHandle, arLoadingSubGraphID);
    }

    return false;
}
}   // namespace f4m_140e68470

// @f4 0x140e68540
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *,AITimeStamp,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:438
namespace f4m_140e68550 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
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

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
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
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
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
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140e68550

// @f4 0x140e686b0
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *,AITimeStamp,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1058
namespace f4m_140e686c0 {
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
}   // namespace f4m_140e686c0

// @f4 0x140e68740
// SortedFind<BSTTuple<unsigned int,NiPointer<ActorKnowledge> >,`anonymous namespace'::FindSortedActorKnowledgeFunctor,BSTArrayHeapAllocator,unsigned int>   bstarrayalg.inl:372
namespace f4m_140e68750 {
class ActorKnowledge;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t QSize() const { return size; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

typedef BSTTuple<unsigned int, NiPointer<ActorKnowledge> > ActorKnowledgeEntry;

namespace
{
    // Compares a target handle key against a sorted actor knowledge tuple.
    struct FindSortedActorKnowledgeFunctor
    {
        int operator()(const unsigned int& arValue, const ActorKnowledgeEntry& arEntry) const
        {
            return (arValue > arEntry.first) ? 1 : ((arValue < arEntry.first) ? -1 : 0);
        }
    };
}

template <class T, class Functor, class Allocator, class Key>
unsigned int SortedFind(const BSTArray<T, Allocator>& arArray, const Key& arValue, const Functor& arFunctor);

// Binary search over a sorted array of actor knowledge entries; returns the matching index or 0xFFFFFFFF.
// src: PC_PDB_2019 0x140e68750
template <>
unsigned int SortedFind<ActorKnowledgeEntry, FindSortedActorKnowledgeFunctor, BSTArrayHeapAllocator, unsigned int>(
    const BSTArray<ActorKnowledgeEntry, BSTArrayHeapAllocator>& arArray,
    const unsigned int& arValue,
    const FindSortedActorKnowledgeFunctor& arFunctor)
{
    bool bFound = false;
    unsigned int uiIndex = 0xFFFFFFFF;
    unsigned int uiCount = arArray.QSize();
    if (uiCount == 0)
    {
        uiIndex = 0;
    }
    else
    {
        int iLow = 0;
        int iHigh = uiCount - 1;
        while (iLow <= iHigh && uiIndex == 0xFFFFFFFF)
        {
            unsigned int uiMid = ((iHigh - iLow) >> 1) + iLow;
            int iCmp = arFunctor(arValue, arArray[uiMid]);
            if (iCmp > 0)
            {
                iLow = uiMid + 1;
            }
            else if (iCmp < 0)
            {
                iHigh = uiMid - 1;
            }
            else
            {
                uiIndex = uiMid;
                bFound = true;
            }
        }
        if (uiIndex == 0xFFFFFFFF)
        {
            uiIndex = iLow;
        }
    }
    return bFound ? uiIndex : 0xFFFFFFFF;
}
}   // namespace f4m_140e68750

// @f4 0x140e68810
// BSVisit::TraverseScenegraphNPCollision<<lambda_f0f7eb1d871c61accc2c84391fe89a81> >   bsnodevisitation.h:241
namespace f4m_140e68820 {
// BSVisit_TraverseScenegraphNPCollision: walks a scene graph depth first from an object: an object whose collision object is a
// bhkNPCollisionObject has that collision object marked (bit 0x40 of its word at +0x18) by the visitor, which then
// asks to go on; a node's children (up to its array's free index) are walked in turn until a walk answers 1 (stop),
// and the last answer is returned. Slot names and member offsets after CommonLibF4 (NiObject.h, NiAVObject.h,
// NiNode.h, NiTArray.h, NiCollisionObject.h); private stand-ins until include/ has them.

class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

class NiAVObject;

// src: RTTI (class name); member after CommonLibF4 NiCollisionObject.h
class NiCollisionObject : public NiObject
{
public:
    NiAVObject* sceneObject;   // 10
    uint16_t unknown018;
};

// src: RTTI (class name); member after CommonLibF4 NiAVObject.h
class NiAVObject : public NiObject
{
public:
    uint8_t unknown010[0xf0];
    NiCollisionObject* collisionObject;   // 100
    uint8_t unknown108[0x18];
};

// The children array of a node, after CommonLibF4 NiTArray.h.
struct NiChildArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;   // 08
    uint16_t _capacity;   // 10
    uint16_t _freeIdx;    // 12
    uint16_t _size;       // 14
    uint16_t _growthSize; // 16
};

// src: RTTI (class name); member after CommonLibF4 NiNode.h
class NiNode : public NiAVObject
{
public:
    NiChildArray children;   // 120
};

struct CollisionMarker
{
    // Marks the collision object and asks to go on.
    uint32_t operator()(NiCollisionObject* collision) const
    {
        collision->unknown018 |= 0x40;
        return 0;
    }
};

uint32_t BSVisit_TraverseScenegraphNPCollision(NiAVObject* object, const CollisionMarker& visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiCollisionObject* collision = object->collisionObject;
        if (collision && collision->IsbhkNPCollisionObject())
            result = visitor(collision);
        if (result == 0)
        {
            NiNode* node = object->IsNode();
            if (node)
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    result = BSVisit_TraverseScenegraphNPCollision(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140e68820

// @f4 0x140e688f0
// BSPathfindingTemporary<PathingRequestCover>::BSPathfindingTemporary<PathingRequestCover>   bspathfind.h:76
namespace f4m_140e68900 {
extern unsigned char DAT_142d42548[];

struct Object
{
    unsigned char* unknown000;
    long refCount;
};

void PathingRequestCover_ctor(void* object);

Object* BSPathfindingTemporary_ctor(Object* object)
{
    PathingRequestCover_ctor(object);
    object->unknown000 = DAT_142d42548;
    InterlockedIncrement(&object->refCount);
    return object;
}
}   // namespace f4m_140e68900

// @f4 0x140e68920
// BSScrapArray<`anonymous namespace'::AttractData>::BSScrapArray<`anonymous namespace'::AttractData>   bsscraparray.inl:35
namespace f4m_140e68930 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<`anonymous_namespace'::AttractData>: a BSTArray<`anonymous_namespace'::AttractData, BSScrapArrayAllocator>.
class Anonymous_namespace_AttractDataScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    Anonymous_namespace_AttractDataScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
Anonymous_namespace_AttractDataScrapArray* Anonymous_namespace_AttractDataScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(`anonymous_namespace'::AttractData) */);
    return this;
}
}   // namespace f4m_140e68930

// @f4 0x140e68a30
// BSTArray<QueuedDialogueType *,BSTArrayHeapAllocator>::BSTArray<QueuedDialogueType *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140e68a40 {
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
}   // namespace f4m_140e68a40

// @f4 0x140e68a90
// BSTArray<`anonymous namespace'::AttractData,BSScrapArrayAllocator>::BSTArray<`anonymous namespace'::AttractData,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_140e68aa0 {
extern const void* const DAT_142c49db8[];
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes scrap-backed storage and reserves the requested element count.
uint8_t* InitializeScrapArrayFor10ByteEntries(uint8_t* fields, uint32_t count) {
    *reinterpret_cast<uint64_t*>(fields) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 0x10) = 0;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {DAT_142c49db8, fields};
    BSTArrayBase_InitialReserve(entries, callback, count, 0x10);
    return fields;
}
}   // namespace f4m_140e68aa0

// @f4 0x140e69020
// `anonymous namespace'::FindActorsToRespondCrimeAlarmVisitor::FindActorsToRespondCrimeAlarmVisitor   aiprocess_high.cpp:6856
namespace f4m_140e69030 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_4(void* a, void* b);

struct Cls_140e69030 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    uint8_t unk20;
};

extern "C" Cls_140e69030* FindActorsToRespondCrimeAlarmVisitor_ctor(Cls_140e69030* self, void* a, void* b, void* c)
{
    self->unk00 = a;
    self->unk08 = b;
    self->unk10 = c;
    uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(b) + 0xC);
    self->unk18 = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_4(&v, &self->unk18);
    self->unk20 = 0;
    return self;
}
}   // namespace f4m_140e69030

// @f4 0x140e69080
// `anonymous namespace'::HandlePlayerPerspectiveSwitchForEyeTracking::HandlePlayerPerspectiveSwitchForEyeTracking   aiprocess_high.cpp:1390
namespace f4m_140e69090 {
extern void* DAT_142d42430[];
void FirstThirdPersonSwitch_RegisterForEvent(void* apThis);

void** HandlePlayerPerspectiveSwitchForEyeTracking_ctor(void** apThis)
{
	*apThis = DAT_142d42430;
	FirstThirdPersonSwitch_RegisterForEvent(apThis);
	return apThis;
}
}   // namespace f4m_140e69090

// @f4 0x140e69a00
// AIProcess::PendingActorHeadData::PendingActorHeadData   aiprocess_high.cpp:7453
namespace f4m_140e69a10 {
uint64_t BSFaceGenPendingHeadData_ctor(uint64_t, uint64_t, uint64_t, uint64_t, uint8_t, uint8_t, uint32_t, uint64_t);

extern unsigned char DAT_142d424a8[];

uint64_t AIProcess_PendingActorHeadData_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg3);
    outputValue1 = value1;
    BSFaceGenPendingHeadData_ctor(arg1, arg2, reinterpret_cast<uintptr_t>(&outputValue1), arg4, 1, static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg5))), 0, static_cast<uint64_t>(0));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d424a8);
    *reinterpret_cast<uint16_t*>(arg1 + 0x88) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg6)));
    return arg1;
}
}   // namespace f4m_140e69a10

// @f4 0x140e69a60
// `anonymous namespace'::PendingTrack::PendingTrack
namespace f4m_140e69a70 {
void* PendingTrack_ctor(void* value)
{
    return value;
}
}   // namespace f4m_140e69a70

// @f4 0x140e69a70
// QueuedDialogueType::QueuedDialogueType   aiprocess_high.cpp:578
namespace f4m_140e69a80 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" TargetStruct* QueuedDialogueType_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;

    return self;
}
}   // namespace f4m_140e69a80

// @f4 0x140e69a90
// `anonymous namespace'::RandomDialogueFunctor::RandomDialogueFunctor   aiprocess_high.cpp:466
namespace f4m_140e69aa0 {
struct Pointer {
    void* ptr;
};

Pointer* RandomDialogueFunctor_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_140e69aa0

// @f4 0x140e69aa0
// `anonymous namespace'::RandomDialogueStoryEventProcessor::RandomDialogueStoryEventProcessor   aiprocess_high.cpp:1502
namespace f4m_140e69ab0 {
struct Object
{
	void** pVtable;
	unsigned char u8;
};
extern void* DAT_142d42460[];

Object* RandomDialogueStoryEventProcessor_ctor(Object* apThis)
{
	apThis->u8 = 0;
	apThis->pVtable = DAT_142d42460;
	return apThis;
}
}   // namespace f4m_140e69ab0

// @f4 0x140e69ac0
// `anonymous namespace'::ReanimateData::ReanimateData   aiprocess_high.cpp:499
namespace f4m_140e69ad0 {
// Samples the process-wide value at BSUntypedPointerHandle_hNull into the object's first field, gives the
// pointer-width field that follows it the value zero, and hands the object back. Nothing here reads
// the object, checks a bound, or calls anything: the field records a reading of the global taken at
// this moment, not a copy of anything the caller supplied. The two writes happen in that order and
// only those two fields are touched, which is why they are two writes rather than one wide store.

// The process-wide value being sampled. Declared rather than defined: a definition here would create
// a separate object of ours, and the reference would stop reaching the game's value. The read is a
// dword, which fixes the width; nothing shifts, masks or compares the value, so the bytes carry no
// evidence about its signedness and none is claimed.
extern unsigned int BSUntypedPointerHandle_hNull;

// The object, as far as this reaches: the two fields written here and nothing else. The four bytes
// between them are left alone, and whatever precedes and follows this pair is not seen from here.
struct Sampled
{
    unsigned int sample;             // +0x00 takes the reading of the global
    unsigned long long clearedField; // +0x08 is given the value zero
};

// Records the current reading of the global and gives the field that follows it the value zero.
//
// The reading is written through a name bound to the field. That is load-bearing, not decoration:
// written as two plain member assignments - in either statement order, and the same through a member
// of this class - this compiler schedules the wide zero first and the reading second, which is the
// opposite of the order the two stores happen in here. Reaching either field through a bound name is
// enough to keep the order as written, and the bytes do not say which of the two was bound, so only
// one is bound rather than claiming both.
Sampled* ReanimateData_ctor(Sampled* object)
{
    unsigned int& sample = object->sample;
    sample = BSUntypedPointerHandle_hNull;
    object->clearedField = 0;
    return object;
}
}   // namespace f4m_140e69ad0

// @f4 0x140e69ae0
// `anonymous namespace'::StandardDetectionListener::StandardDetectionListener
namespace f4m_140e69af0 {
extern uint8_t NiRefObject_ms_uiObjects[];
extern void* const DAT_142c4cc38[];
extern void* const DAT_142d423e8[];

// src: RTTI
struct NiRefObject {
    void* vfptr;
    long refCount;
};

struct StandardDetectionListener : NiRefObject {
    int unk10;
};

StandardDetectionListener* StandardDetectionListener_ctor(StandardDetectionListener* self)
{
    self->refCount = 0;
    self->vfptr = (void*)DAT_142c4cc38;
    _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    self->vfptr = (void*)DAT_142d423e8;
    return self;
}
}   // namespace f4m_140e69af0

// @f4 0x140e69b10
// `anonymous namespace'::RandomDialogueStoryEventProcessor::VisitHighProcesses::VisitHighProcesses   aiprocess_high.cpp:1444
namespace f4m_140e69b20 {
// A 32-bit value at +0x0 and an 8-bit value at +0x4.
struct IntAndByte_140e69b20
{
	int m_value;          // 00
	unsigned char m_tag;  // 04

	IntAndByte_140e69b20* RandomDialogueStoryEventProcessor_VisitHighProcesses_ctor(int a_value, unsigned char a_tag);
};

// Sets both and returns the object.
IntAndByte_140e69b20* IntAndByte_140e69b20::RandomDialogueStoryEventProcessor_VisitHighProcesses_ctor(int a_value, unsigned char a_tag)
{
	m_value = a_value;
	m_tag = a_tag;
	return this;
}
}   // namespace f4m_140e69b20

// @f4 0x140e69b20
// BSPathfindingTemporary<PathingRequestCover>::~BSPathfindingTemporary<PathingRequestCover>   bspathfind.h:92
namespace f4m_140e69b30 {
struct FUN_140e69b30_Object {
    void** vtable;
    volatile long count;
};

void PathingRequest_dtor(FUN_140e69b30_Object* object);

extern void* DAT_142d42548[];

// Destructor: installs the vtable, drops the live-instance count and runs the base destructor.
void BSPathfindingTemporary_dtor(FUN_140e69b30_Object* object)
{
    object->vtable = DAT_142d42548;
    _InterlockedDecrement(&object->count);
    PathingRequest_dtor(object);
}
}   // namespace f4m_140e69b30

// @f4 0x140e69b40
// BSScrapArray<`anonymous namespace'::AttractData>::~BSScrapArray<`anonymous namespace'::AttractData>
namespace f4m_140e69b50 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140e69b50

// @f4 0x140e69b70
// BSScrapArray<PathingCoverLocation>::~BSScrapArray<PathingCoverLocation>
namespace f4m_140e69b80 {
struct Entry
{
    virtual void unknown000(int value);
    uint8_t unknown008[0x60];
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSScrapArray_dtor_2(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                entry->unknown000(0);
                ++entry;
            } while (--remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace f4m_140e69b80

// @f4 0x140e69bd0
// BSTArray<QueuedDialogueType *,BSTArrayHeapAllocator>::~BSTArray<QueuedDialogueType *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140e69be0 {
struct QueuedDialogueType;  // QueuedDialogueType
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<QueuedDialogueType*, BSTArrayHeapAllocator>
struct QueuedDialogueTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void QueuedDialogueTypePtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140e69be0

// @f4 0x140e69d00
// BSTArray<`anonymous namespace'::AttractData,BSScrapArrayAllocator>::~BSTArray<`anonymous namespace'::AttractData,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140e69d10 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_3();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_3()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140e69d10

// @f4 0x140e69fc0
// BSTSmallArray<IDLE_REPLAY_DELAY,1>::~BSTSmallArray<IDLE_REPLAY_DELAY,1>
namespace f4m_140e69fd0 {
// BSTSmallArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140e69fd0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140e69fd0 {
    void BSTSmallArray_dtor();

    SmallArrayAllocator_140e69fd0 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_140e69fd0::BSTSmallArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_140e69fd0

// @f4 0x140e6a000
// BSTSmallArray<enum DEFAULT_OBJECT,2>::~BSTSmallArray<enum DEFAULT_OBJECT,2>
namespace f4m_140e6a010 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTSmallArray_dtor_2();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTSmallArray_dtor_2()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_140e6a010

// @f4 0x140e6a820
// NiPointer<`anonymous namespace'::StandardDetectionListener>::operator=   nismartpointer.h:155
namespace f4m_140e6a830 {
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
}   // namespace f4m_140e6a830

// @f4 0x140e6ab30
// NiPointer<ActorKnowledge>::operator ActorKnowledge *   nismartpointer.h:125
namespace f4m_140e6ab40 {
__int64 NiPointer_op_convert(const __int64* value)
{
    return *value;
}
}   // namespace f4m_140e6ab40

// @f4 0x140e6ab40
// NiPointer<`anonymous namespace'::StandardDetectionListener>::operator `anonymous namespace'::StandardDetectionListener *   nismartpointer.h:125
namespace f4m_140e6ab50 {
__int64 NiPointer_op_convert_2(const __int64* value)
{
    return *value;
}
}   // namespace f4m_140e6ab50

// @f4 0x140e6ab70
// BSTArrayIterator<QueuedDialogueType *>::operator*   bstarray.inl:1707
namespace f4m_140e6ab80 {
__int64 BSTArrayIterator_op_times(const __int64* value)
{
    return *value;
}
}   // namespace f4m_140e6ab80

// @f4 0x140e6ab90
// BSTArrayIterator<AnimationSystemUtils::UtilsClipData>::operator*   bstarray.inl:1707
namespace f4m_140e6aba0 {
// Returns the pointer stored in the first slot of the object it is given.
void* BSTArrayIterator_op_times_3(void** object)
{
    return *object;
}
}   // namespace f4m_140e6aba0

// @f4 0x140e6abd0
// BSTArrayIterator<QueuedDialogueType *>::operator++   bstarray.inl:1729
namespace f4m_140e6abe0 {
struct Self140e6abe0 { long long value; };

Self140e6abe0* BSTArrayIterator_op_increment(Self140e6abe0* self)
{
    self->value += 8;
    return self;
}
}   // namespace f4m_140e6abe0

// @f4 0x140e6abf0
// BSTArrayIterator<AnimationSystemUtils::UtilsClipData>::operator++   bstarray.inl:1729
namespace f4m_140e6ac00 {
struct Self140e6ac00 { long long value; };

Self140e6ac00* BSTArrayIterator_op_increment_3(Self140e6ac00* self)
{
    self->value += 32;
    return self;
}
}   // namespace f4m_140e6ac00

// @f4 0x140e6ac50
// BSContainer::ArrayElementDeleter<QueuedDialogueType>::operator()   bstarrayalg.h:114
namespace f4m_140e6ac60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_ArrayElementDeleter_op_call(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
    return 1;
}
}   // namespace f4m_140e6ac60

// @f4 0x140e6b360
// BSPathfindingTemporary<PathingRequestCover>::`scalar deleting destructor'
namespace f4m_140e6b370 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142d42548[];
extern unsigned char DAT_1438cc980[];
void* PathingRequest_dtor(Object*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BSPathfindingTemporary_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d42548;
    _InterlockedDecrement((long*)&apArg1->m8);
    PathingRequest_dtor(apArg1, apArg2);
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
}   // namespace f4m_140e6b370

// @f4 0x140e6b3d0
// BSTEventSink<BGSEventProcessedEvent>::`scalar deleting destructor'
namespace f4m_140e6b3e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct BGSEventProcessedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBGSEventProcessedEvent@@@@)
template <>
class BSTEventSink<BGSEventProcessedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BGSEventProcessedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BGSEventProcessedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BGSEventProcessedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140e6b3e0

// @f4 0x140e6b420
// BSTEventSink<FirstThirdPersonSwitch::Event>::`scalar deleting destructor'
namespace f4m_140e6b430 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace FirstThirdPersonSwitch {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@FirstThirdPersonSwitch@@@@)
template <>
class BSTEventSink<FirstThirdPersonSwitch::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<FirstThirdPersonSwitch::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<FirstThirdPersonSwitch::Event>* object, unsigned int flags)
{
    object->BSTEventSink<FirstThirdPersonSwitch::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140e6b430

// @f4 0x140e6b590
// CachedValues::`scalar deleting destructor'
namespace f4m_140e6b5a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CachedValues_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CachedValues_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CachedValues_dtor(apArg1, apArg2);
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
}   // namespace f4m_140e6b5a0

// @f4 0x140e6b5f0
// Crime::`scalar deleting destructor'
namespace f4m_140e6b600 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void Crime_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Crime_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Crime_dtor(apArg1, apArg2);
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
}   // namespace f4m_140e6b600

// @f4 0x140e6b650
// DetectionListener::`scalar deleting destructor'
namespace f4m_140e6b660 {
extern char DAT_142c4cc38;
extern long NiRefObject_ms_uiObjects;
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140e6b660 {
public:
    void* vtbl;         // +0x00

    Cls140e6b660* DetectionListener_scalar_deleting_destructor(int flags);
};

Cls140e6b660* Cls140e6b660::DetectionListener_scalar_deleting_destructor(int flags)
{
    vtbl = &DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140e6b660

// @f4 0x140e6b6b0
// `anonymous namespace'::HandlePlayerPerspectiveSwitchForEyeTracking::`scalar deleting destructor'
namespace f4m_140e6b6c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace FirstThirdPersonSwitch {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@FirstThirdPersonSwitch@@@@)
template <>
class BSTEventSink<FirstThirdPersonSwitch::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUHandlePlayerPerspectiveSwitchForEyeTracking@?A0x4d4c0cb0@@; in an anonymous namespace in the original)
struct HandlePlayerPerspectiveSwitchForEyeTracking : public BSTEventSink<FirstThirdPersonSwitch::Event> {
public:
    virtual ~HandlePlayerPerspectiveSwitchForEyeTracking() {}
};

// src: RTTI (slot 0 of HandlePlayerPerspectiveSwitchForEyeTracking's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(HandlePlayerPerspectiveSwitchForEyeTracking* object, unsigned int flags)
{
    object->HandlePlayerPerspectiveSwitchForEyeTracking::~HandlePlayerPerspectiveSwitchForEyeTracking();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140e6b6c0

// @f4 0x140e6b700
// HighProcessData::`scalar deleting destructor'
namespace f4m_140e6b710 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HighProcessData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HighProcessData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HighProcessData_dtor(apArg1, apArg2);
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
}   // namespace f4m_140e6b710

// @f4 0x140e6b760
// MiddleHighProcessData::`scalar deleting destructor'
namespace f4m_140e6b770 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MiddleHighProcessData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MiddleHighProcessData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MiddleHighProcessData_dtor(apArg1, apArg2);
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
}   // namespace f4m_140e6b770

// @f4 0x140e6b7c0
// AIProcess::PendingActorHeadData::`scalar deleting destructor'
namespace f4m_140e6b7d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BSFaceGenPendingHeadData_dtor(void* object);

namespace AIProcess
{
// src: RTTI (AIProcess::PendingActorHeadData, vtable slot 0 is its scalar deleting destructor)
	class PendingActorHeadData
	{
	public:
		virtual ~PendingActorHeadData() { BSFaceGenPendingHeadData_dtor(this); }

		void* AIProcess_PendingActorHeadData_scalar_deleting_destructor(unsigned int flags);
	};

	void* PendingActorHeadData::AIProcess_PendingActorHeadData_scalar_deleting_destructor(unsigned int flags)
	{
		this->PendingActorHeadData::~PendingActorHeadData();
		if (flags & 1) {
			if (DAT_1438cce00 != 2)
				MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
			MemoryManager_Deallocate(&DAT_1438cc980, this, false);
		}
		return this;
	}
}
}   // namespace f4m_140e6b7d0

// @f4 0x140e6b820
// `anonymous namespace'::RandomDialogueStoryEventProcessor::`scalar deleting destructor'
namespace f4m_140e6b830 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct BGSEventProcessedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBGSEventProcessedEvent@@@@)
template <>
class BSTEventSink<BGSEventProcessedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AURandomDialogueStoryEventProcessor@?A0x4d4c0cb0@@; in an anonymous namespace in the original)
struct RandomDialogueStoryEventProcessor : public BSTEventSink<BGSEventProcessedEvent> {
public:
    virtual ~RandomDialogueStoryEventProcessor() {}
};

// src: RTTI (slot 0 of RandomDialogueStoryEventProcessor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(RandomDialogueStoryEventProcessor* object, unsigned int flags)
{
    object->RandomDialogueStoryEventProcessor::~RandomDialogueStoryEventProcessor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140e6b830

// @f4 0x140e6b870
// `anonymous namespace'::StandardDetectionListener::`scalar deleting destructor'
namespace f4m_140e6b880 {
extern char DAT_142c4cc38;
extern long NiRefObject_ms_uiObjects;
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140e6b880 {
public:
    void* vtbl;         // +0x00

    Cls140e6b880* StandardDetectionListener_scalar_deleting_destructor(int flags);
};

Cls140e6b880* Cls140e6b880::StandardDetectionListener_scalar_deleting_destructor(int flags)
{
    vtbl = &DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140e6b880

// @f4 0x140e6b910
// BSTArray<QueuedDialogueType *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140e6b920 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_6(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140e6b920

// @f4 0x140e6ba20
// BSTArray<`anonymous namespace'::AttractData,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_140e6ba30 {
// `anonymous_namespace'::AttractData
struct Anonymous_namespace_AttractData {
    Anonymous_namespace_AttractData(const Anonymous_namespace_AttractData& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint64_t value1;
};
class ScrapHeap;

// BSTArray<`anonymous_namespace'::AttractData, BSScrapArrayAllocator>
struct Anonymous_namespace_AttractDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(Anonymous_namespace_AttractData&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t Anonymous_namespace_AttractDataArrayScrap::Add(Anonymous_namespace_AttractData&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Anonymous_namespace_AttractData));
    new (&static_cast<Anonymous_namespace_AttractData*>(data)[index]) Anonymous_namespace_AttractData(static_cast<Anonymous_namespace_AttractData&&>(item));
    return index;
}
}   // namespace f4m_140e6ba30

// @f4 0x140e6bbe0
// BSSimpleList<ObjectstoAcquire *>::AddTail   bssimplelist.inl:237
namespace f4m_140e6bbf0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode140e6bbf0 {
    explicit ListNode140e6bbf0(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode140e6bbf0* next;  // 08

    void BSSimpleList_AddTail(void* const& value, ListNode140e6bbf0* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode140e6bbf0::BSSimpleList_AddTail(void* const& value, ListNode140e6bbf0* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode140e6bbf0* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(DAT_1438cc980, sizeof(ListNode140e6bbf0), 0, false);
        node->next = memory ? new (memory) ListNode140e6bbf0(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_140e6bbf0

// @f4 0x140e6bcb0
// BSTArray<QueuedDialogueType *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140e6bcc0 {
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
}   // namespace f4m_140e6bcc0

// @f4 0x140e6bd30
// BSTArray<`anonymous namespace'::AttractData,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140e6bd40 {
struct Anonymous_namespace_AttractData;  // `anonymous_namespace'::AttractData
class ScrapHeap;

// BSTArray<`anonymous_namespace'::AttractData, BSScrapArrayAllocator>
struct Anonymous_namespace_AttractDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_AttractDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(`anonymous_namespace'::AttractData) */);
}
}   // namespace f4m_140e6bd40

// @f4 0x140e6bec0
// BSTArray<QueuedDialogueType *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140e6bed0 {
struct QueuedDialogueType;  // QueuedDialogueType

// BSTArray<QueuedDialogueType*, BSTArrayHeapAllocator>
struct QueuedDialogueTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void QueuedDialogueTypePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140e6bed0

// @f4 0x140e6bfe0
// BSTArray<`anonymous namespace'::AttractData,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140e6bff0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140e6bff0

// @f4 0x140e6c310
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140e6c320 {
void BGSObjectInstance_ctor(void* item, uint32_t zero0, uint32_t zero1);

struct Slot_140e6c320
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t unk18;
    uint32_t pad1C;
    uint64_t unk20;
};

struct SlotTable_140e6c320
{
    Slot_140e6c320* slots;
};

void BSTArray_ConstructDefaultItems_2(SlotTable_140e6c320* table, uint32_t startIndex, uint32_t count)
{
    Slot_140e6c320* slot = &table->slots[startIndex];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slot != nullptr)
        {
            BGSObjectInstance_ctor(slot, 0, 0);
            slot->unk10 = 0;
            slot->unk18 = -1;
            slot->unk20 = 0;
        }
        ++slot;
    }
}
}   // namespace f4m_140e6c320

// @f4 0x140e6c500
// `anonymous namespace'::StandardDetectionListener::DetectionListenerAdded   aiprocess_high.cpp:492
namespace f4m_140e6c510 {
// Virtual function slot 3 of the standard detection listener (RTTI): raises the
// "detected" bit at +0x48 of the listener it is handed.
// src: RTTI

class StandardDetectionListener
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void MarkDetected(void* listener);
};

void StandardDetectionListener::MarkDetected(void* listener)
{
    unsigned int* state = static_cast<unsigned int*>(listener);
    state[0x48 / 4] |= 2;
}
}   // namespace f4m_140e6c510

// @f4 0x140e6c510
// `anonymous namespace'::StandardDetectionListener::DetectionListenerRemoved   aiprocess_high.cpp:493
namespace f4m_140e6c520 {
// Virtual function slot 3 of the standard detection listener (RTTI): clears the
// "detected" bit at +0x48 of the listener it is handed.
// src: RTTI

class StandardDetectionListener
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void ClearDetected(void* listener);
};

void StandardDetectionListener::ClearDetected(void* listener)
{
    unsigned int* state = static_cast<unsigned int*>(listener);
    state[0x48 / 4] &= 0xfffffffd;
}
}   // namespace f4m_140e6c520

// @f4 0x140e6c520
// `anonymous namespace'::StandardDetectionListener::DetectionUpdated   aiprocess_high.cpp:478
namespace f4m_140e6c530 {
class RefCounted
{
public:
    virtual void unknown000();
    virtual void unknown008();

    long refCount;
    uint8_t unknown00C[0x40];
    int16_t unknown04C;
    int16_t unknown04E;
};

struct Holder
{
    uint8_t unknown000[0x28];
    RefCounted* object;
};

bool HandleDetection(Holder* holder);

int StandardDetectionListener_DetectionUpdated(void* context, Holder* holder)
{
    RefCounted* object = holder->object;
    int result = 3;
    if (object != NULL)
    {
        _InterlockedIncrement(&object->refCount);
        int16_t value = object->unknown04E;
        if (object->unknown04C > value)
            value = object->unknown04C;
        if (value >= 0)
        {
            if (!HandleDetection(holder))
                result = 0;
        }
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unknown008();
    }
    return result;
}
}   // namespace f4m_140e6c530

// @f4 0x140e6c580
// AIProcess::PendingActorHeadData::DoOnTaskFinished   aiprocess_high.cpp:7520
namespace f4m_140e6c590 {
extern void* TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueActorHeadPostLoad(void*, void*);

void AIProcess_PendingActorHeadData_DoOnTaskFinished(void* apArg1)
{
    TaskQueueInterface_QueueActorHeadPostLoad(TaskQueueInterface_pInstance, apArg1);
}
}   // namespace f4m_140e6c590

// @f4 0x140e6c5d0
// AIProcess::EndMoveMessage   aiprocess.h:789
namespace f4m_140e6c5e0 {
// Does nothing (an empty override or callback).
void AIProcess_EndMoveMessage()
{
}
}   // namespace f4m_140e6c5e0

// @f4 0x140e6c5e0
// TESPackage::FlyGetUseHeightOffset   package.h:256
namespace f4m_140e6c5f0 {
struct Object_140e6c5f0
{
    bool TESPackage_FlyGetUseHeightOffset() const;

    uint8_t unk00[0x2A];
    uint16_t unkBits : 12; // 0x2A
    uint16_t flag : 1;    // bit 12
};

// Returns flag bit 12.
bool Object_140e6c5f0::TESPackage_FlyGetUseHeightOffset() const
{
    return flag;
}
}   // namespace f4m_140e6c5f0

// @f4 0x140e6c5f0
// BSTArray<QueuedDialogueType *,BSTArrayHeapAllocator>::GetAt   bstarray.inl:481
namespace f4m_140e6c600 {
// BSTArray_GetAt: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_140e6c600 {
    uint64_t* data;  // 00

    uint64_t* BSTArray_GetAt(uint32_t a_index);
};

uint64_t* Object_140e6c600::BSTArray_GetAt(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_140e6c600

// @f4 0x140e6c730
// TESRace::GetChatterMaxValue   tesrace.h:928
namespace f4m_140e6c740 {
// src: RTTI (class key)
class TESRace;

// Two values kept together in the chatter range table.  src: reasoned (8 bytes, copied whole)
struct ChatterRange {
    float minValue;
    float maxValue;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the chatter-range hash table.  src: reasoned (key, value, next: 24 bytes)
struct ChatterRangeEntry {
    const TESRace* key;
    ChatterRange value;
    ChatterRangeEntry* next;
};

// A hash table from race to chatter range.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct ChatterRangeMap {
    ChatterRangeEntry* Find(const TESRace* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        ChatterRangeEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    ChatterRangeEntry* sentinel;
    uint64_t pad20;
    ChatterRangeEntry* entries;
};

// The chatter range of each race.  src: reasoned (read by GetChatterMaxValue)
extern ChatterRangeMap TESRace_AllIdleChatterMinMaxMap;

// src: RTTI
class TESRace {
public:
    float GetChatterMaxValue() const;
};

// The largest chatter value of this race, or 0.  src: modding community (Buffout 4 PDB)
float TESRace::GetChatterMaxValue() const
{
    float result = 0.0f;
    ChatterRangeEntry* entry = TESRace_AllIdleChatterMinMaxMap.Find(this);
    if (entry) {
        ChatterRange values = entry->value;
        result = values.maxValue;
    }
    return result;
}
}   // namespace f4m_140e6c740

// @f4 0x140e6c7c0
// TESRace::GetChatterMinValue   tesrace.h:921
namespace f4m_140e6c7d0 {
// src: RTTI (class key)
class TESRace;

// Two values kept together in the chatter range table.  src: reasoned (8 bytes, copied whole)
struct ChatterRange {
    float minValue;
    float maxValue;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the chatter-range hash table.  src: reasoned (key, value, next: 24 bytes)
struct ChatterRangeEntry {
    const TESRace* key;
    ChatterRange value;
    ChatterRangeEntry* next;
};

// A hash table from race to chatter range.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct ChatterRangeMap {
    ChatterRangeEntry* Find(const TESRace* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        ChatterRangeEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    ChatterRangeEntry* sentinel;
    uint64_t pad20;
    ChatterRangeEntry* entries;
};

// The chatter range of each race.  src: reasoned (read by GetChatterMinValue)
extern ChatterRangeMap TESRace_AllIdleChatterMinMaxMap;

// src: RTTI
class TESRace {
public:
    float GetChatterMinValue() const;
};

// The smallest chatter value of this race, or 0.  src: modding community (Buffout 4 PDB)
float TESRace::GetChatterMinValue() const
{
    float result = 0.0f;
    ChatterRangeEntry* entry = TESRace_AllIdleChatterMinMaxMap.Find(this);
    if (entry) {
        ChatterRange values = entry->value;
        result = values.minValue;
    }
    return result;
}
}   // namespace f4m_140e6c7d0

// @f4 0x140e6caf0
// BSTArray<`anonymous namespace'::AttractData,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140e6cb00 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 16);
}
}   // namespace f4m_140e6cb00

// @f4 0x140e6cca0
// BSPathingLocation::IsLoaded   bspathinglocation.h:137
namespace f4m_140e6ccb0 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual bool Check() = 0;  // vtable +0x50
};

// An object with an optional part at +0x20.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Part* part;

    bool BSPathingLocation_IsLoaded() const;
};

// True when there is a part and it says yes.
bool Owner::BSPathingLocation_IsLoaded() const
{
    return part && part->Check();
}
}   // namespace f4m_140e6ccb0

// @f4 0x140e6cd80
// BSTArray<QueuedDialogueType *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140e6cd90 {
struct QueuedDialogueType;  // QueuedDialogueType

// BSTArray<QueuedDialogueType*, BSTArrayHeapAllocator>
struct QueuedDialogueTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void QueuedDialogueTypePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(QueuedDialogueType*));
}
}   // namespace f4m_140e6cd90

// @f4 0x140e6d260
// `anonymous namespace'::RandomDialogueStoryEventProcessor::ProcessEvent   aiprocess_high.cpp:1505
namespace f4m_140e6d270 {
uint64_t ProcessLists_ForHighProcessArray(uint64_t, uint64_t);

extern uint64_t DAT_1458cee98;

uint32_t RandomDialogueStoryEventProcessor_ProcessEvent(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint8_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t value2 = DAT_1458cee98;
    localState1.value1 = value1;
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg2 + 0x4);
    localState1.value2 = static_cast<uint8_t>(static_cast<uint32_t>(value4));
    if (value2 == 0) {
        return 0;
    }
    ProcessLists_ForHighProcessArray(value2, reinterpret_cast<uintptr_t>(&localState1));
    return 0;
}
}   // namespace f4m_140e6d270

// @f4 0x140e6d700
// BSSimpleList<Crime *>::Remove   bssimplelist.inl:125
namespace f4m_140e6d710 {
struct ListNode {
    void* item;
    ListNode* next;
};

void BSSimpleList_dtor_3(ListNode* node);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

typedef void (*NodeCallback)(ListNode* node, void* context);

// Removes the first node holding the given item from a singly linked list whose head node is embedded.
void BSSimpleList_Remove(ListNode* list, void** itemPointer, NodeCallback callback, void* context)
{
    void* item = *itemPointer;
    if (item == 0)
        return;
    ListNode* second = list->next;
    if (second == 0 && list->item == 0)
        return;
    ListNode* previous = list;
    ListNode* node = list;
    do {
        if (node->item == item)
            break;
        previous = node;
        node = node->next;
    } while (node);
    if (node == 0)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (callback) {
                callback(second, context);
                return;
            }
            BSSimpleList_dtor_3(second);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, second, false);
        } else {
            list->item = 0;
        }    } else {
        previous->next = node->next;
        node->next = 0;
        if (callback) {
            callback(node, context);
            return;
        }
        BSSimpleList_dtor_3(node);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, node, false);
    }
}
}   // namespace f4m_140e6d710

// @f4 0x140e6d830
// BSTArray<QueuedDialogueType *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140e6d840 {
void BSTArray_Remove_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140e6d840

// @f4 0x140e6dfc0
// BSTArray<QueuedDialogueType *,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140e6dfd0 {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_140e6dfd0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_SetSize_4(PointerArray_140e6dfd0* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_140e6dfd0

// @f4 0x140e6e240
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140e6e250 {
// addr: 0x140e6e250

// src: PC_PDB_2019 0x140e6e250
// src: reasoned from the shipped executable
// SetSize of the equipped-item array.
void BSTArray_ConstructDefaultItems_2(void* self, uint32_t auiStart, uint32_t auiCount);     // ConstructDefaultItems
void BSTArray_DestructItems_4(void* self, uint32_t auiStart, uint32_t auiCount);
bool BSTArrayHeapAllocator_Allocate(void* self, uint32_t auiCount, uint32_t auiItemSize);  // BSTArrayHeapAllocator::Allocate
bool BSTArrayHeapAllocator_Reallocate(void* self, uint32_t auiMinCount, uint32_t auiFrontCount, uint32_t auiShiftCount,
                   uint32_t auiBackCount, uint32_t auiItemSize);         // BSTArrayHeapAllocator::Reallocate

// The reference-counted form that is released by deleting it once its count reaches zero.
class EquipCountedObject_140e6e250
{
public:
    virtual ~EquipCountedObject_140e6e250();

    long lRefCount;             // 0x08
};

// The reference-counted form that releases itself through its own virtual call.
class EquipInstanceObject_140e6e250
{
public:
    virtual void Unused00();
    virtual void DeleteThis();  // 0x08

    long lRefCount;             // 0x08
};

// A counted pointer to an owned object; the last reference deletes it.
class EquipOwningPointer_140e6e250
{
public:
    void DecRefCount_140e6e250()
    {
        EquipCountedObject_140e6e250* pObject = m_pObject;
        if (pObject != NULL)
        {
            long lNewCount = _InterlockedDecrement(&pObject->lRefCount);
            if (lNewCount == 0)
                delete pObject;
        }
    }

    EquipCountedObject_140e6e250* m_pObject;
};

// A counted pointer to a shared instance; the last reference lets the instance go.
class EquipInstancePointer_140e6e250
{
public:
    void DecRefCount_140e6e250()
    {
        EquipInstanceObject_140e6e250* pObject = m_pObject;
        if (pObject != NULL)
        {
            long lNewCount = _InterlockedDecrement(&pObject->lRefCount);
            if (lNewCount == 0)
                pObject->DeleteThis();
        }
    }

    EquipInstanceObject_140e6e250* m_pObject;
};

// One thing an actor can have equipped.  Only the two counted pointers own a reference.
class EquippedItem_140e6e250
{
public:
    void Destroy_140e6e250()
    {
        pInstance.DecRefCount_140e6e250();
        pOwner.DecRefCount_140e6e250();
    }

    uint32_t uiUnk00;               // 0x00
    uint32_t uiUnk04;               // 0x04
    EquipOwningPointer_140e6e250 pOwner;      // 0x08
    uint32_t uiUnk10;               // 0x10
    uint32_t uiUnk14;               // 0x14
    uint32_t uiUnk18;               // 0x18
    uint32_t uiUnk1C;               // 0x1C
    EquipInstancePointer_140e6e250 pInstance; // 0x20
};

class EquippedArray_140e6e250 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool BSTArray_SetSize_2(uint32_t aiNewSize);

    __forceinline void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        EquippedItem_140e6e250* pItem = static_cast<EquippedItem_140e6e250*>(data) + aiStartIndex;
        if (aiCount == 0)
            return;
        size_t uiLeft = aiCount;
        do
        {
            pItem->Destroy_140e6e250();
            ++pItem;
        } while (--uiLeft);
    }
    
};

bool EquippedArray_140e6e250::BSTArray_SetSize_2(uint32_t aiNewSize)
{
    bool bResult = true;

    if (aiNewSize == 0)
    {
        if (data != NULL)
        {
            DestructItems(0, size);
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bResult = true;
    }
    else
    {
        if (aiNewSize > capacity)
        {
            if (capacity == 0)
                bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(EquippedItem_140e6e250));
            else
                bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(EquippedItem_140e6e250));

            if (bResult)
                BSTArray_ConstructDefaultItems_2(this, size, aiNewSize - size);
        }
        else if (aiNewSize < size)
        {
            BSTArray_DestructItems_4(this, aiNewSize, size - aiNewSize);
        }
        else
        {
            BSTArray_ConstructDefaultItems_2(this, size, aiNewSize - size);
        }
    }

    if (bResult)
        size = aiNewSize;
    return bResult;
}
}   // namespace f4m_140e6e250

// @f4 0x140e6e3c0
// Actor::ShouldAIProcessActor   actor.h:1323
namespace f4m_140e6e3d0 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x2bc];
	unsigned int u2d0;
	char pad2d4[0x2c];
	unsigned __int64 u300;
};



unsigned char Actor_ShouldAIProcessActor(Object* apThis)
{
	unsigned int v0 = apThis->u2d0;
	if (!((unsigned char)(v0 >> 9) & 1))
	{
	unsigned int v1 = apThis->u10 >> 0x15;
	if (!((unsigned char)(v1) & 1))
	{
	if (((unsigned char)(v0 >> 1) & 1))
	{
	if (apThis->u300)
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_140e6e3d0

// @f4 0x142aa7f00
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aa7f10 {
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
}   // namespace f4m_142aa7f10

// @f4 0x142aa7f30
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aa7f40 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aa7f40

// @f4 0x142aa7f40
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstscattertable.h:163
namespace f4m_142aa7f50 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142aa7f50()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142aa7f50

// @f4 0x142aa7f90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aa7fa0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aa7fa0

// @f4 0x142aa7fa0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142aa7fb0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142aa7fb0

// @f4 0x142aa7fb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aa7fc0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142aa7fc0

// @f4 0x142aa7fc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142aa7fd0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142aa7fd0

// @f4 0x142aa7fd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142aa7fe0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142aa7fe0

// @f4 0x142aa7fe0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aa7ff0 {
// At-exit destructor of a global.
void destroy_MaxKeyValue_6();
// atexit
int atexit_f(void (*function)());

// Static initializer: schedule the destructor of a global that needs no dynamic construction.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142aa7ff0

// @f4 0x142aa7ff0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142aa8000 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName();

void init_ProcedureTypeName()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName);
    atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142aa8000

// @f4 0x142aa8010
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSandboxParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142aa8020 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_2[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_2();

void init_ProcedureTypeName_2()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_2);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142aa8020

// @f4 0x142aa8030
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142aa8040 {
extern unsigned char BGSTypedItem_TypeName[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName();

void init_TypeName()
{
    BSFixedString_ctor(BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_142aa8040

// @f4 0x142aa8050
// `dynamic initializer for 'BGSTypedItem<BGSProcedureSandboxExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142aa8060 {
extern unsigned char BGSTypedItem_TypeName_2[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_2();

void init_TypeName_2()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142aa8060

// @f4 0x142aa8070
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142aa8080 {
extern unsigned char BGSTypedItem_TypeName_3[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_3();

void init_TypeName_3()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_3);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142aa8080

// @f4 0x142aa8090
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142aa80a0 {
extern unsigned char BGSTypedItem_TypeName_4[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_4();

void init_TypeName_4()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142aa80a0

// @f4 0x142aa80b0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142aa80c0 {
extern unsigned char BGSTypedItem_TypeName_5[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_5();

void init_TypeName_5()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142aa80c0

// @f4 0x142aa80d0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142aa80e0 {
extern unsigned char BGSTypedItem_TypeName_6[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_6();

void init_TypeName_6()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142aa80e0

// @f4 0x142aa80f0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142aa8100 {
extern unsigned char BGSTypedItem_TypeName_7[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_7();

void init_TypeName_7()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142aa8100

// @f4 0x142aa8110
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142aa8120 {
extern unsigned char BGSTypedItem_TypeName_8[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_8();

void init_TypeName_8()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142aa8120

// @f4 0x142aa8130
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142aa8140 {
extern unsigned char BGSTypedItem_TypeName_9[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_9();

void init_TypeName_9()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_9);
    atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142aa8140

// @f4 0x142aa8150
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142aa8160 {
extern unsigned char BGSTypedItem_TypeName_10[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_10();

void init_TypeName_10()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142aa8160

// @f4 0x142aa8170
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142aa8180 {
extern unsigned char BGSTypedItem_TypeName_11[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_11();

void init_TypeName_11()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_11);
    atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_142aa8180

// @f4 0x142aa8190
// `anonymous namespace'::`dynamic initializer for 'AttractionKeywordDelayMap''   aiprocess_high.cpp:557
namespace f4m_142aa81a0 {
// At-exit destructor of a global.
void destroy_AttractionKeywordDelayMap();
// atexit
int atexit_f(void (*function)());

// Static initializer: schedule the destructor of a global that needs no dynamic construction.
void init_AttractionKeywordDelayMap()
{
    atexit_f(destroy_AttractionKeywordDelayMap);
}
}   // namespace f4m_142aa81a0

// @f4 0x142aa81f0
// `anonymous namespace'::`dynamic initializer for 'PendingLock''   aiprocess_high.cpp:8660
namespace f4m_142aa8200 {
extern int DAT_145ac751c;

void init_PendingLock()
{
    DAT_145ac751c = 0;
}
}   // namespace f4m_142aa8200

// @f4 0x142aa8200
// `anonymous namespace'::`dynamic initializer for 'PendingTrackStaticDataA''   aiprocess_high.cpp:8670
namespace f4m_142aa8210 {
struct Entry_142aa8210 {
    char data[0x20];
};
extern Entry_142aa8210 DAT_145ac7520[32];
void PendingTrack_ctor(Entry_142aa8210* entry);

// Constructs each of the 32 entries of the table at 0x145ac7520.
void init_PendingTrackStaticDataA()
{
    Entry_142aa8210* entry = DAT_145ac7520;
    int count = 31;
    do {
        PendingTrack_ctor(entry);
        ++entry;
    } while (--count >= 0);
}
}   // namespace f4m_142aa8210

// @f4 0x142aa8240
// `anonymous namespace'::`dynamic initializer for 'PlayerEyeSwapUV''   aiprocess_high.cpp:391
namespace f4m_142aa8250 {
extern void* DAT_145ac7500;
extern void* NiPoint2_ZERO;

void* init_PlayerEyeSwapUV()
{
    DAT_145ac7500 = NiPoint2_ZERO;
    return NiPoint2_ZERO;
}
}   // namespace f4m_142aa8250

// @f4 0x142aa8250
// `anonymous namespace'::`dynamic initializer for 'PlayerPerspectiveHandler''   aiprocess_high.cpp:1436
namespace f4m_142aa8260 {
extern unsigned char DAT_143794e20[];
void FirstThirdPersonSwitch_RegisterForEvent(void*);
void atexit_f(void (*)());
void destroy_PlayerPerspectiveHandler();

void init_PlayerPerspectiveHandler()
{
    FirstThirdPersonSwitch_RegisterForEvent(DAT_143794e20);
    atexit_f(destroy_PlayerPerspectiveHandler);
}
}   // namespace f4m_142aa8260

// @f4 0x142aa82d0
// `anonymous namespace'::`dynamic initializer for 'eventProcessor''   aiprocess_high.cpp:1517
namespace f4m_142aa82e0 {
void destroy_eventProcessor();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143794e28 is statically initialised with the `anonymous namespace'::RandomDialogueStoryEventProcessor vtable)
// Registers the exit-time destructor of that `anonymous namespace'::RandomDialogueStoryEventProcessor object.
int RegisterExitDestructor_RandomDialogueStoryEventProcessor()
{
    return atexit_f(destroy_eventProcessor);
}
}   // namespace f4m_142aa82e0

// @f4 0x142aa8350
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aa8360 {
// Ratio of two globals stored into a third global (leaf function).
extern "C" {
extern float DAT_142c48d60;
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;
}

void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = DAT_142c48d60 / fHk2BSScaleSC;
}
}   // namespace f4m_142aa8360

// @f4 0x142aa83e0
// `dynamic initializer for 'fFlightLandingSearchStartDist''   aiprocess_high.cpp:341
namespace f4m_142aa83f0 {
struct Object_142aa83f0;

struct Object_142aa83f0
{
    virtual void unk0();
    virtual void unk8(void*);
};

extern Object_142aa83f0* SettingT_pCollection;
extern __declspec(thread) int etMemContextS;
extern float DAT_143794db0;
extern unsigned char fFlightLandingSearchStartDist_f[];
void SettingT_InitCollection();
void atexit_f(void (*)());
void destroy_fFlightLandingSearchStartDist();

void init_fFlightLandingSearchStartDist()
{
    DAT_143794db0 = 4096.0f;
    int value = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->unk8(fFlightLandingSearchStartDist_f);
    etMemContextS = value;
    atexit_f(destroy_fFlightLandingSearchStartDist);
}
}   // namespace f4m_142aa83f0

// @f4 0x142aa8780
// `anonymous namespace'::`dynamic initializer for 'hNullLipHandleC''   aiprocess_high.cpp:390
namespace f4m_142aa8790 {
void destroy_hNullLipHandleC();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_hNullLipHandleC()
{
    atexit_f(destroy_hNullLipHandleC);
}
}   // namespace f4m_142aa8790

// @f4 0x142aa87f0
// `anonymous namespace'::`dynamic initializer for 'strLookupHead''   aiprocess_high.cpp:1216
namespace f4m_142aa8800 {
class BSFixedString;

extern BSFixedString strLookupHead_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void destroy_strLookupHead();
extern int atexit_f(void (*cleanup)());

void init_strLookupHead()
{
    BSFixedString_ctor_2(&strLookupHead_f, "Head");
    atexit_f(destroy_strLookupHead);
}
}   // namespace f4m_142aa8800

// @f4 0x142aa8820
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aa8830 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ac7934;
extern float DAT_145ac7938;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ac7934 = fBS2HkScaleSC_f;
	DAT_145ac7938 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aa8830

// @f4 0x142aa8850
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aa8860 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ac7924;
extern float DAT_145ac7928;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ac7924 = fHk2BSScaleSC;
	DAT_145ac7928 = fHk2BSScaleSC;
}
}   // namespace f4m_142aa8860

// @f4 0x142bdf460
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bdf470 {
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
void DestroyNiPtrArray_142bdf470() {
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
}   // namespace f4m_142bdf470

// @f4 0x142bdf4c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bdf4d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bdf4d0

// @f4 0x142bdf4d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bdf4e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bdf4e0

// @f4 0x142bdf4e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bdf4f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bdf4f0

// @f4 0x142bdf4f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bdf500 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bdf500

// @f4 0x142bdf500
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bdf510 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bdf510

// @f4 0x142bdf510
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bdf520 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bdf520

// @f4 0x142bdf520
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bdf530 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bdf530

// @f4 0x142bdf530
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSandboxParamTypes>::ProcedureTypeName''
namespace f4m_142bdf540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bdf540

// @f4 0x142bdf540
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bdf550 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bdf550

// @f4 0x142bdf550
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureSandboxExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bdf560 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bdf560

// @f4 0x142bdf560
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bdf570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_3() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bdf570

// @f4 0x142bdf570
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bdf580 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bdf580

// @f4 0x142bdf580
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bdf590 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bdf590

// @f4 0x142bdf590
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bdf5a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bdf5a0

// @f4 0x142bdf5a0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bdf5b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bdf5b0

// @f4 0x142bdf5b0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bdf5c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_8() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bdf5c0

// @f4 0x142bdf5c0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bdf5d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_9() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bdf5d0

// @f4 0x142bdf5d0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bdf5e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bdf5e0

// @f4 0x142bdf5e0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bdf5f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_11() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bdf5f0

// @f4 0x142bdf5f0
// `anonymous namespace'::`dynamic atexit destructor for 'AttractionKeywordDelayMap''
namespace f4m_142bdf600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143794df8;
void BSTScatterTableBase_dtor(void *object);

void destroy_AttractionKeywordDelayMap_2() { BSTScatterTableBase_dtor(&DAT_143794df8); }
}   // namespace f4m_142bdf600

// @f4 0x142bdf600
// `anonymous namespace'::`dynamic atexit destructor for 'PlayerPerspectiveHandler''
namespace f4m_142bdf610 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d42418;
extern void* DAT_143794e20;

void destroy_PlayerPerspectiveHandler()
{
    DAT_143794e20 = &DAT_142d42418;
}
}   // namespace f4m_142bdf610

// @f4 0x142bdf650
// `anonymous namespace'::`dynamic atexit destructor for 'eventProcessor''
namespace f4m_142bdf660 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d42448;
extern void* DAT_143794e28;

void destroy_eventProcessor_2()
{
    DAT_143794e28 = &DAT_142d42448;
}
}   // namespace f4m_142bdf660

// @f4 0x142bdf8a0
// `anonymous namespace'::`dynamic atexit destructor for 'hNullLipHandleC''
namespace f4m_142bdf8b0 {
// BSResource entry-DB stand-ins: include/ does not define these types.
// Source shape of EntryBucketQueue::Push is the one recorded in technique L0545
// (a 32-bit add, then a size_t mask), which keeps the +1 add alive.
class LipSynchAnim;

namespace LipSynchAnimDB
{
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase
    {
    };

    template <class Traits> class EntryDB;

    template <class Traits, class DB> struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class CArgs> class Entry : public EntryBase
    {
    };

    template <class EntryT> struct EntryQueue
    {
        void Push(EntryT* apEntry);

        unsigned int Lock;
        EntryT* pHead;
        EntryT** ppTail;
    };

    template <class EntryT, unsigned int BUCKETS> struct EntryBucketQueue
    {
        EntryQueue<EntryT> Buckets[BUCKETS];
        volatile unsigned int uiStep;

        void Push(EntryT* apEntry)
        {
            unsigned int s = uiStep + (BUCKETS - 1U);
            Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
        }
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* pEntry);
    };

    typedef Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> LipSynchEntry;

    template <class Traits> class EntryDB
    {
    public:
        unsigned long long unk0000[0x4e0];

        EntryBucketQueue<LipSynchEntry, 2> ReleaseQueue;
    };
}

// The static lip-synch handle, whose destruction this function performs.
struct RHandleType
{
    BSResource::LipSynchEntry* pEntry;
};

extern BSResource::EntryDB<LipSynchAnimDB::DBTraits>* DAT_1458d0790;
extern RHandleType DAT_145ac74f8;

// src: PC_PDB_2019 0x142bdf8b0
void destroy_hNullLipHandleC()
{
    BSResource::LipSynchEntry* pEntry = DAT_145ac74f8.pEntry;
    if (pEntry)
    {
        BSResource::EntryDB<LipSynchAnimDB::DBTraits>* pDB = DAT_1458d0790;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pEntry))
        {
            pDB->ReleaseQueue.Push(pEntry);
        }
    }
}
}   // namespace f4m_142bdf8b0

// @f4 0x142bdf940
// `anonymous namespace'::`dynamic atexit destructor for 'strLookupHead''
namespace f4m_142bdf950 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strLookupHead_f;
void BSFixedString_dtor(void *object);

void destroy_strLookupHead() { BSFixedString_dtor(&strLookupHead_f); }
}   // namespace f4m_142bdf950
