#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTEventSource.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <type_traits>
#include <windows.h>
#include <stdint.h>
#include <algorithm>
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "Setting.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "MemoryManager.h"
#include <string.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <new>
#include <emmintrin.h>
#include <stddef.h>
#include <atomic>
#include <cstdint>
#include <locale.h>

// @f4 0x14161b6a0
// BSAnimationGraphEventUtils::QStateEnterPayload   bshkbanimationgraph.cpp:99
namespace f4m_14161b6b0 {
extern int DAT_145b02e88;
extern unsigned char StateEnterPayloadNameSC_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QStateEnterPayload_2_destroy_StateEnterPayloadNameSC();

void* BSAnimationGraphEventUtils_QStateEnterPayload()
{
    if ((DAT_145b02e88 & 1) == 0)
    {
        DAT_145b02e88 = DAT_145b02e88 | 1;
        BSFixedString_ctor(StateEnterPayloadNameSC_f, "Enter");
        atexit_f(QStateEnterPayload_2_destroy_StateEnterPayloadNameSC);
    }
    return StateEnterPayloadNameSC_f;
}
}   // namespace f4m_14161b6b0

// @f4 0x14161b700
// BSAnimationGraphEventUtils::QStateExitPayload   bshkbanimationgraph.cpp:105
namespace f4m_14161b710 {
struct FixedString
{
    const char* text;
};

extern FixedString StateExitPayloadNameSC_f;
extern uint32_t DAT_145b02e98;
void QStateExitPayload_2_destroy_StateExitPayloadNameSC();

void BSFixedString_ctor(FixedString* destination, const char* text);
int atexit_f(void (*cleanup)());

FixedString* BSAnimationGraphEventUtils_QStateExitPayload()
{
    const uint32_t initialized = 1;
    if (!(DAT_145b02e98 & initialized))
    {
        DAT_145b02e98 |= initialized;
        BSFixedString_ctor(&StateExitPayloadNameSC_f, "Exit");
        atexit_f(QStateExitPayload_2_destroy_StateExitPayloadNameSC);
    }
    return &StateExitPayloadNameSC_f;
}
}   // namespace f4m_14161b710

// @f4 0x14161baf0
// BShkbAnimationGraph::~BShkbAnimationGraph   bshkbanimationgraph.cpp:630
namespace f4m_14161bb00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned char m10;
    uint8_t pad11[0x57];
    unsigned char m68;
    uint8_t pad69[0x57];
    unsigned char mc0;
    uint8_t padc1[0x57];
    unsigned char m118;
    uint8_t pad119[0x57];
    unsigned char m170;
    uint8_t pad171[0x57];
    unsigned char m1c8;
    uint8_t pad1c9[0xb7];
    Object2* m280;
    uint8_t pad288[0x18];
    unsigned char m2a0;
    uint8_t pad2a1[0x17];
    void* m2b8;
    uint8_t pad2c0[0x8];
    int m2c8;
    uint8_t pad2cc[0x4];
    void* m2d0;
    uint8_t pad2d8[0x8];
    int m2e0;
    uint8_t pad2e4[0x4];
    unsigned char m2e8;
    uint8_t pad2e9[0xf];
    unsigned char m2f8;
    uint8_t pad2f9[0x7];
    int m300;
    uint8_t pad304[0x4];
    void* m308;
    uint8_t pad310[0x10];
    int m320;
    uint8_t pad324[0x4];
    unsigned char m328;
    uint8_t pad329[0x37];
    unsigned char m360;
    uint8_t pad361[0x7];
    void* m368;
    uint8_t pad370[0x8];
    Object8* m378;
    uint8_t pad380[0x8];
    Object7* m388;
    Object3* m390;
    Object6* m398;
};

struct Object2
{
    uint8_t pad0[0xc];
    void* mc;
    uint8_t pad14[0x4];
    int m14;
};

struct Object3
{
    void* m0;
    unsigned char m8;
};

struct Object4
{
    uint8_t pad0[0x58];
    Object5* m58;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*, int);
};

struct Object6
{
    void* m0;
    unsigned char m8;
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object8
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3();
    int m8;
    unsigned short ma;
};

struct Object9
{
    uint8_t pad0[0x22a00];
    uint32_t m22a00;
};

extern Object9* DAT_1438ccfd0;
extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142dbed28[];
extern unsigned char DAT_142dbee58[];
extern void* DAT_145a58600;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
void BSResource_EntryQueue_Push(void*, void*);
void hkMemoryRouter_easyFree(void*, void*);
void BShkbAnimationGraph_KillNonTransControllers(void*);
void SetRagdollInterfaceOnCharacter_f(void*, int);
void BSTArray_dtor(void*);
void BSTArray_dtor_2(void*);
void BSTEventSource_dtor(void*);
void BSTEventSource_dtor_2(void*);
void BSTEventSource_dtor_3(void*);
void BSTEventSource_dtor_4(void*);
void BSTEventSource_dtor_5(void*);
void BSTArray_Clear(void*, bool);
void BSBehaviorGraphSwapSingleton_ReleaseAllSubGraphs(void*, void*);
void hkbCharacter_dtor(void*);
void hkbCharacter_deactivate(void*, int);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
void BSFixedString_dtor(void*);
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void*);

void* BShkbAnimationGraph_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142dbee58;
    if (apArg1->m378 != 0)
    {
        hkbCharacter_deactivate(&apArg1->m1c8, 0);
        if (apArg1->m280 != 0)
        {
            Object2* value2 = apArg1->m280;
            *(void**)((uint8_t*)value2 + 0xc) = 0;
            *(int*)((uint8_t*)value2 + 0x14) = 0;
        }
    }
    if (DAT_145a58600 != 0)
    {
        BSBehaviorGraphSwapSingleton_ReleaseAllSubGraphs(DAT_145a58600, apArg1);
    }
    void* value11 = apArg1->m390;
    if (apArg1->m390 != 0)
    {
        void* value8 = apArg1->m390;
        if (apArg1->m390->m8 != 0)
        {
            void* value4 = apArg1->m390;
            void* value5 = apArg1->m390->m0;
            Object4* result3 = (Object4*)TlsGetValue((unsigned long)hkMemoryRouter_s_memoryRouter);
            hkMemoryRouter_easyFree(result3->m58, value5);
            value8 = value4;
        }
        {
            Object4* result5 = (Object4*)TlsGetValue((unsigned long)hkMemoryRouter_s_memoryRouter);
            result5->m58->vf2(value8, 0x10);
        }
        value11 = value8;
    }
    if (apArg1->m398 != 0)
    {
        void* value16 = apArg1->m398;
        if (apArg1->m398->m8 != 0)
        {
            void* value12 = apArg1->m398;
            void* value13 = apArg1->m398->m0;
            Object4* result7 = (Object4*)TlsGetValue((unsigned long)hkMemoryRouter_s_memoryRouter);
            hkMemoryRouter_easyFree(result7->m58, value13);
            value16 = value12;
        }
        Object4* result9 = (Object4*)TlsGetValue((unsigned long)hkMemoryRouter_s_memoryRouter);
        result9->m58->vf2(value16, 0x10);
    }
    apArg1->m398 = 0;
    apArg1->m390 = 0;
    SetRagdollInterfaceOnCharacter_f(&apArg1->m1c8, 0);
    BShkbAnimationGraph_KillNonTransControllers(apArg1);
    if (apArg1->m388 != 0)
    {
        Object7* value22 = apArg1->m388;
        long newRefCount22 = _InterlockedDecrement((long*)&apArg1->m388->m8);
        if (newRefCount22 == 0)
        {
            value22->vf1();
        }
    }
    if (apArg1->m378 != 0 && *(uint16_t*)((uint8_t*)apArg1->m378 + 0xa) != 0)
    {
        Object8* value24 = apArg1->m378;
        long* refCount = (long*)&value24->m8;
        long oldRefCount;
        long newRefCount;
        do
        {
            oldRefCount = *refCount;
            newRefCount = (oldRefCount & 0xffff0000) | ((oldRefCount - 1) & 0xffff);
        } while (_InterlockedCompareExchange(refCount, newRefCount, oldRefCount) != oldRefCount);
        if ((newRefCount & 0xffff) == 0)
        {
            value24->vf3();
        }
    }
    (&apArg1->m378)[0] = 0;
    void* handle = apArg1->m368;
    if (handle != 0)
    {
        Object9* value26 = DAT_1438ccfd0;
        unsigned char result15 = BSResource_EntryDBBaseUtil_ReleaseEntryAction(handle);
        if (result15 != 0)
        {
            const uint32_t& q = value26->m22a00 + 0x1f;
            uint64_t slot = q % 32;
            uint64_t offset = slot * 3;
            offset = offset + 0x44e0;
            BSResource_EntryQueue_Push((uint8_t*)value26 + offset * 8, handle);
        }
    }
    BSFixedString_dtor(&apArg1->m360);
    BSTArray_dtor((uint8_t*)apArg1 + 0x328);
    uint8_t* queue = (uint8_t*)apArg1 + 0x300;
    void* value35 = ((*(uint32_t*)queue & 0x80000000) != 0) ? (void*)(queue + 8) : *(void**)(queue + 8);
    if (value35 != 0)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(queue);
        *(uint32_t*)(queue + 0x20) = 0;
    }
    BSTArrayBase_dtor(queue + 0x20);
    BSTArray_Clear(&apArg1->m2e8, true);
    BSTArrayBase_dtor(&apArg1->m2f8);
    if (apArg1->m2d0 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m2d0);
        apArg1->m2e0 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m2e0);
    BSTArrayHeapAllocator_dtor(&apArg1->m2d0);
    if (apArg1->m2b8 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m2b8);
        apArg1->m2c8 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m2c8);
    BSTArrayHeapAllocator_dtor(&apArg1->m2b8);
    BSTArray_dtor_2(&apArg1->m2a0);
    hkbCharacter_dtor(&apArg1->m1c8);
    BSTEventSource_dtor_5(&apArg1->m170);
    BSTEventSource_dtor_4(&apArg1->m118);
    BSTEventSource_dtor_3(&apArg1->mc0);
    BSTEventSource_dtor_2(&apArg1->m68);
    BSTEventSource_dtor(&apArg1->m10);
    apArg1->m0 = DAT_142dbed28;
    return DAT_142dbed28;
}
}   // namespace f4m_14161bb00

// @f4 0x14161bdf0
// BShkbAnimationGraph::GetVariableSlot   bshkbanimationgraph.cpp:1751
namespace f4m_14161be00 {
// A Havok behavior variable value (one word).
class hkbVariableValue {
public:
    int m_value;
};

class hkbBehaviorGraph;

// src: RTTI and Havok variable value storage.
class hkbVariableValueSet : public hkReferencedObject {
public:
    hkArray<hkbVariableValue> m_wordVariableValues;
};

namespace BShkbUtils {
    // src: PC_PDB_2019 0x1417043a0
    hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph* graph);
}

namespace BSCRC32 {
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

// src: reasoned names from the string-to-index scatter table.
class VariableIndexMap {
public:
    struct Entry {
        BSFixedString key;
        int index;
        const Entry* next;
    };

    bool GetAt(const BSFixedString& key, int& index) const
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uintptr_t>(key.pData), 0);
        const Entry* result = nullptr;
        const Entry* entry = entries ? &entries[crc & (capacity - 1)] : nullptr;
        if (entry && entry->next) {
            const BSStringPool::Entry* keyData = key.pData;
            do {
                if (entry->key.pData == keyData) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        const bool found = result != nullptr;
        if (found) {
            index = result->index;
        }
        return found;
    }

private:
    unsigned int mutationCount;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    const Entry* sentinel;
    void* allocator;
    Entry* entries;
};

namespace BShkbHkxDB {
    // src: RTTI. The loader and project metadata precede the variable index map.
    class ProjectDBData {
        std::aligned_storage<0x80, 8>::type projectMetadata;
    public:
        VariableIndexMap variableIndices;
    };
}

// Bases and members of BShkbAnimationGraph (layout from the 2019 PC symbols; unmodelled members are opaque storage).
class BSIRagdollDriver {
public:
    virtual ~BSIRagdollDriver();
};

struct BSIntrusiveRefCounted {
    unsigned int refCount;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
struct BSTransformDeltaEvent;
struct BSFlattenedBoneRef;
class BShkNonTransformController;
struct BSBoneLODSetting;

class BShkbAnimationGraph :
    public BSIRagdollDriver,
    public BSIntrusiveRefCounted,
    public BSTEventSource<BSActiveGraphIfInactiveEvent>,
    public BSTEventSource<BSAnimationGraphEvent>,
    public BSTEventSource<BSMovementDataChangedEvent>,
    public BSTEventSource<BSSubGraphActivationUpdate>,
    public BSTEventSource<BSTransformDeltaEvent> {
    std::aligned_storage<216, 8>::type CharacterInstance;
    BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator> BoneMappingA;
    BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator> NonTransControllerA;
    BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator> BoneLODA;
    std::aligned_storage<24, 8>::type LoadedEventPayloadA;
    std::aligned_storage<40, 8>::type iStateQueueA;
    std::aligned_storage<40, 8>::type SpeedContourQueueA;
    float fInterpolationTimeOffsetA[2];
    BSSpinLock SwapDataLock;
    BSFixedString ProjectName;
    void* ProjectHandle;
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;

public:
    hkbVariableValue* GetVariableSlot(const BSFixedString& arVarName) const;
};

// src: PC_PDB_2019 0x14161be00
hkbVariableValue* BShkbAnimationGraph::GetVariableSlot(const BSFixedString& arVarName) const
{
    hkbVariableValue* slot = nullptr;
    hkbVariableValueSet* variables = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph.val());
    int index;
    if (variables && pProjectDBData->variableIndices.GetAt(arVarName, index) &&
        index >= 0 && index < variables->m_wordVariableValues.getSize()) {
        slot = &variables->m_wordVariableValues[index];
    }
    return slot;
}
}   // namespace f4m_14161be00

// @f4 0x14161bed0
// BShkbAnimationGraph::VisitGraph   bshkbanimationgraph.cpp:1764
namespace f4m_14161bee0 {
struct Object;
class Arg1;

struct Member1c8_Object
{
	char data[0x1b0];
};

struct Object
{
	char pad00[0x1c8];
	Member1c8_Object k1c8;
	unsigned __int64 u378;
};

class Arg1
{

public:
	virtual void V0();
	virtual void V1(unsigned __int64);
};

void BSAnimGraphVisit_BShkbVisitor_SetCharacter(Arg1*, void*);

void BShkbAnimationGraph_VisitGraph(Object* apThis, Arg1* apArg1)
{
	BSAnimGraphVisit_BShkbVisitor_SetCharacter(apArg1, &apThis->k1c8);
	apArg1->V1(apThis->u378);
}
}   // namespace f4m_14161bee0

// @f4 0x14161bf10
// BShkbAnimationGraph::PushiState   bshkbanimationgraph.cpp:1790
namespace f4m_14161bf20 {
struct StateMachine_14161bf20 {
    uint64_t unk00;                               
};

struct PushedState_14161bf20 {
    int key;                                      
    uint32_t unk04;                               
    const StateMachine_14161bf20* machine;        
    int stateId;                                  
    uint32_t unk14;                               
};

union StateStorage_14161bf20 {
    PushedState_14161bf20* data;                  
    PushedState_14161bf20 inlineState;            
};

struct PushedStateArray_14161bf20 {
    uint32_t flags;                               
    uint32_t unk04;                               
    StateStorage_14161bf20 storage;               
    uint32_t count;                               
};

static __forceinline PushedState_14161bf20* stateData_14161bf20(PushedStateArray_14161bf20* array)
{
    return (array->flags & 0x80000000u) ? &array->storage.inlineState : array->storage.data;
}

struct Object_14161bf20 {
    uint8_t unk00;                                
};

struct MovementEvent_14161bf20 {
    uint32_t unk00;                               
};

struct Object2_14161bf20 {
    const char* text;                             
};

struct Graph_14161bf20 {
    uint8_t unk00[0xc0];                          
    Object_14161bf20 eventSource;            
    uint8_t unkC1[0x23f];                         
    PushedStateArray_14161bf20 pushedStates;      
    uint8_t unk328[0x9b];                         
    uint8_t flag3c3;                              
};

extern Object2_14161bf20 StateIDVariableNameSC_f;

bool BSTArray_Insert(PushedStateArray_14161bf20* array, uint32_t index, const PushedState_14161bf20& value);
bool BShkbAnimationGraph_SetWordVariableImplHelper(Graph_14161bf20* graph, const Object2_14161bf20& name, int value);
void BSTEventSource_Notify(Object_14161bf20* source, const MovementEvent_14161bf20& event);

void BShkbAnimationGraph_PushiState(Graph_14161bf20* self, int stateId, int key, const StateMachine_14161bf20* machine)
{
    int low = 0;
    int previousStateId;
    if (self->pushedStates.count > 0)
        previousStateId = stateData_14161bf20(&self->pushedStates)[0].stateId;
    else
        previousStateId = 0;

    PushedStateArray_14161bf20* states = &self->pushedStates;

    PushedState_14161bf20 entry;
    entry.machine = machine;
    int insertionIndex = -1;
    entry.key = key;
    entry.stateId = stateId;

    if (states->count == 0) {
        insertionIndex = low;
    } else {
        int high = (int)states->count - 1;
        while (low <= high) {
            if (insertionIndex != -1)
                break;
            int mid = low + ((high - low) >> 1);
            int midKey = stateData_14161bf20(states)[(uint32_t)mid].key;
            if (key >= midKey) {
                if (midKey < key)
                    high = mid - 1;
                else
                    insertionIndex = mid;
            } else {
                low = mid + 1;
            }
        }
    }
    if (insertionIndex == -1)
        insertionIndex = low;

    if (insertionIndex != -1)
        BSTArray_Insert(states, (uint32_t)insertionIndex, entry);

    if (self->pushedStates.count == 1 || previousStateId != stateData_14161bf20(states)[0].stateId) {
        int newStateId = stateData_14161bf20(states)[0].stateId;
        BShkbAnimationGraph_SetWordVariableImplHelper(self, StateIDVariableNameSC_f, newStateId);
        if (!self->flag3c3) {
            MovementEvent_14161bf20 event;
            BSTEventSource_Notify(&self->eventSource, event);
        }
    }
}
}   // namespace f4m_14161bf20

// @f4 0x14161c060
// BShkbAnimationGraph::PopiState   bshkbanimationgraph.cpp:1832
namespace f4m_14161c070 {
class hkbStateMachine;
struct BSFixedString;

struct BSMovementDataChangedEvent
{
    char data[8];
};

struct PushediStateInfo
{
    const hkbStateMachine* pMachine;
    int iStateToSet;
    int iPriority;
};

struct StateQueueEntry
{
    int first;
    PushediStateInfo second;
};

struct StateQueue
{
    uint32_t flags;
    union
    {
        void* data_;
        char inlineBuffer[24];
    };
    uint32_t size;
};

class BShkbAnimationGraph
{
public:
    char pad0[0x300];
    StateQueue iStateQueueA;
    char pad328[0x3c3 - 0x328];
    bool bIsInLoad;

    void PopiState(int aiiStateToSet, int aiPriority, hkbStateMachine const& arStateMachine);
};

extern BSFixedString StateIDVariableNameSC_f;

extern "C" void BSTArray_Remove(StateQueue* array, uint32_t index, uint32_t count);
extern "C" bool BShkbAnimationGraph_SetWordVariableImplHelper(BShkbAnimationGraph* graph, const BSFixedString& name, int value);
extern "C" void BSTEventSource_Notify(void* source, const BSMovementDataChangedEvent& event);


// src: PC_PDB_2019 0x14161c070
void BShkbAnimationGraph::PopiState(int aiiStateToSet, int aiPriority, hkbStateMachine const& arStateMachine)
{
    if (iStateQueueA.size > 0)
    {
        StateQueue* queue = &iStateQueueA;
        StateQueueEntry* entries = (queue->flags >> 31) ? (StateQueueEntry*)queue->inlineBuffer : (StateQueueEntry*)queue->data_;
        int oldState = entries[0].second.iStateToSet;
        uint32_t found = 0xffffffff;
        uint32_t index = 0;

        while (index < queue->size && found == 0xffffffff)
        {
            StateQueueEntry* entry = ((queue->flags >> 31) ? (StateQueueEntry*)queue->inlineBuffer : (StateQueueEntry*)queue->data_) + index;
            if (entry->first == aiPriority && entry->second.iStateToSet == aiiStateToSet && entry->second.pMachine == &arStateMachine)
                found = index;
            ++index;
        }

        if (found != 0xffffffff)
            BSTArray_Remove(queue, found, 1);

        bool notify = false;
        if (iStateQueueA.size > 0)
        {
            if (oldState == ((queue->flags >> 31) ? (StateQueueEntry*)queue->inlineBuffer : (StateQueueEntry*)queue->data_)[0].second.iStateToSet)
                return;
            BShkbAnimationGraph_SetWordVariableImplHelper(this, StateIDVariableNameSC_f, ((queue->flags >> 31) ? (StateQueueEntry*)queue->inlineBuffer : (StateQueueEntry*)queue->data_)[0].second.iStateToSet);
            notify = true;
        }
        else
        {
            BShkbAnimationGraph_SetWordVariableImplHelper(this, StateIDVariableNameSC_f, 0);
            notify = oldState != 0;
        }

        if (notify && !bIsInLoad)
        {
            BSMovementDataChangedEvent event;
            BSTEventSource_Notify((uint8_t*)this + 0xc0, event);
        }
    }
}
}   // namespace f4m_14161c070

// @f4 0x14161c400
// BShkbAnimationGraph::PopSpeedContour   bshkbanimationgraph.cpp:1891
namespace f4m_14161c410 {
struct Object;

struct Object
{
    uint8_t pad0[0xc0];
    unsigned char mc0; // +0xc0
    uint8_t padc1[0x267];
    unsigned char m328; // +0x328
    uint8_t pad329[0x1f];
    int m348; // +0x348
    uint8_t pad34c[0x77];
    unsigned char m3c3; // +0x3c3
};

struct StackObj28
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void SubgraphIdentifier_ctor(void*, void*, void*);
unsigned char BShkbAnimationGraph_RemoveStateMachineFromContourQueue(void*, void*, void*, void*);
void BSTArray_Add(void*, void*);
void BSTEventSource_Notify(void*, void*);
void BSFixedString_ctor_2(void*);
void BSFixedString_dtor(void*);

void BShkbAnimationGraph_PopSpeedContour(Object* apArg1, void* apArg2, void* apArg3)
{
    unsigned char tmp[8];
    StackObj28 tmp2;
    int tmp3;
    SubgraphIdentifier_ctor(tmp, apArg2, apArg3);
    BSFixedString_ctor_2(&tmp2);
    tmp2.m8 = 1;
    if ((BShkbAnimationGraph_RemoveStateMachineFromContourQueue(apArg1, apArg2, apArg3, tmp)) != 0)
    {
        if (apArg1->m348 == 0)
        {
            tmp2.m8 = 0;
            BSTArray_Add(&apArg1->m328, tmp);
        }
        else
        {
            if (apArg1->m3c3 == 0)
            {
                BSTEventSource_Notify(&apArg1->mc0, &tmp3);
            }
        }
    }
    BSFixedString_dtor(&tmp2);
}
}   // namespace f4m_14161c410

// @f4 0x14161c4b0
// BShkbAnimationGraph::GetCurrentSpeedContourData   bshkbanimationgraph.cpp:1909
namespace f4m_14161c4c0 {
void BSFixedString_op_assign(void* destination, void* source);

struct Object
{
    uint8_t unknown000[0x328];
    uint32_t flags;
    uint8_t unknown32c[0x4];
    void* first;
    void* second;
    uint8_t unknown340[0x8];
    uint32_t count;
};

bool BShkbAnimationGraph_GetCurrentSpeedContourData(Object* object, void* out, void* destination)
{
    bool active = object->count != 0;
    if (active)
    {
        void* source = (object->flags & 0x80000000) != 0 ? &object->first : object->first;
        *static_cast<void**>(out) = *static_cast<void**>(source);
        void* next = static_cast<uint8_t*>(source) + 8;
        BSFixedString_op_assign(destination, next);
    }
    return active;
}
}   // namespace f4m_14161c4c0

// @f4 0x14161c510
// BShkbAnimationGraph::BeforeWholePhysicsUpdate   bshkbanimationgraph.cpp:3463
namespace f4m_14161c520 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern float bhkWorld_fPhysicsUpdateTimeS;
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Object_14161c520 {
    uint32_t unk00;             
    int32_t refCount;           
    uint8_t unk08[0x30];        
    float duration;             
    uint8_t flags;              
    uint8_t unk3d[3];           
};

struct GeneratorOutput_14161c520 {
    Object_14161c520* object; 
    uint8_t flag;               
};

inline bool IsOutputValid_14161c520(GeneratorOutput_14161c520* output)
{
    Object_14161c520* object = output->object;
    if (object->refCount <= 2)
        return false;
    if (object->flags & 0x10)
        return false;
    return !(0.0f >= object->duration);
}

struct HkbCharacter_14161c520 {
    uint8_t unk00[8];        
};

struct PhysicsWorld_14161c520 {
    uint8_t unk00[0x30];     
    void* physicsInterface;  
};

struct ScratchResult_14161c520 {
    void* ptr;               
    uint8_t flag;            
};

struct HkbContext_14161c520 {
    uint8_t unk00[0x60];     
};

struct Graph_14161c520 {
    uint8_t unk000[0x1c8];                    
    HkbCharacter_14161c520 characterInstance; 
    uint8_t unk1d0[0x38];                     
    void* ragdollDriver;                      
    uint8_t unk210[0x168];                    
    void* behaviorGraph;                      
    uint8_t unk380[0x10];                     
    GeneratorOutput_14161c520* pOutput;       
    GeneratorOutput_14161c520* pLastOutput;   
    uint8_t unk3a0[0xc];                      
    float currentWeight;                      
    uint8_t unk3b0[8];                        
    PhysicsWorld_14161c520* physicsWorld;     
};

struct ThreadStorage_14161c520 {
    uint8_t unk00[0x58];     
    void* allocator;         
};

struct Heap_14161c520;
void MemoryManager_UpdateInitState(void*,void*);
Heap_14161c520* MemoryManager_GetThreadScrapHeap(uint64_t* heap);
void ScrapHeap_Deallocate(Heap_14161c520* heap, void* ptr);
void hkbContext_ctor(HkbContext_14161c520* context, HkbCharacter_14161c520* character, void* physicsInterface, void* attachmentManager);
void BShkbAutoScrapTracks_ctor(ScratchResult_14161c520* result, HkbCharacter_14161c520* character, void* behaviorGraph, void* workingMemory);
uint16_t BShkbAnimationGraph_BlendPoses(Graph_14161c520* graph, float weight, GeneratorOutput_14161c520& output, uint16_t index);
void hkbRagdollDriver_driveToPose(void* driver, float weight, const HkbContext_14161c520& context, GeneratorOutput_14161c520& output);
void hkMemoryRouter_easyFree(void* allocator, void* ptr);
void hkbContext_dtor(HkbContext_14161c520* context);


// src: PC_PDB_2019 0x14161c520
void BShkbAnimationGraph_BeforeWholePhysicsUpdate(Graph_14161c520* graph, void* workingMemory)
{
    PhysicsWorld_14161c520* physicsWorld = graph->physicsWorld;
    if (!physicsWorld)
        return;

    GeneratorOutput_14161c520* output = graph->pOutput;
    if (!output || !IsOutputValid_14161c520(output))
        return;

    GeneratorOutput_14161c520 blendedOutput;
    ScratchResult_14161c520 scratch;
    HkbContext_14161c520 context;

    hkbContext_ctor(&context, &graph->characterInstance, physicsWorld->physicsInterface, 0);
    BShkbAutoScrapTracks_ctor(&scratch, &graph->characterInstance, graph->behaviorGraph, workingMemory);

    GeneratorOutput_14161c520* lastOutput = graph->pLastOutput;
    void* scratchPtr = scratch.ptr;
    blendedOutput.object = (Object_14161c520 *)(scratchPtr);
    blendedOutput.flag = 0;

    GeneratorOutput_14161c520* selected = output;
    if (lastOutput && graph->pOutput && IsOutputValid_14161c520(lastOutput) && IsOutputValid_14161c520(graph->pOutput)) {
        BShkbAnimationGraph_BlendPoses(graph, graph->currentWeight, blendedOutput, 0xffff);
        selected = &blendedOutput;
    }

    hkbRagdollDriver_driveToPose(graph->ragdollDriver, bhkWorld_fPhysicsUpdateTimeS, context, *selected);

    if (blendedOutput.flag) {
        void* held = blendedOutput.object;
        void* allocator = ((ThreadStorage_14161c520*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->allocator;
        hkMemoryRouter_easyFree(allocator, held);
    }

    if (!scratch.flag) {
        if ((*reinterpret_cast<int*>(&DAT_1438cce00)) != 2)
            MemoryManager_UpdateInitState((void*)(reinterpret_cast<uint64_t*>(&DAT_1438cc980)), (void*)(reinterpret_cast<int*>(&DAT_1438cce00)));
        Heap_14161c520* heap =MemoryManager_GetThreadScrapHeap(reinterpret_cast<uint64_t*>(&DAT_1438cc980));
        ScrapHeap_Deallocate(heap, scratchPtr);
    }

    hkbContext_dtor(&context);
}
}   // namespace f4m_14161c520

// @f4 0x14161ca10
// BShkbAnimationGraph::PerformDeferredMove   bshkbanimationgraph.cpp:3580
namespace f4m_14161ca20 {
struct Object;
struct Type1_208;

struct Object
{
	char pad00[0x208];
	Type1_208* p208;
};

struct Type1_208
{
	char pad00[0x1e];
	unsigned char u1e;
};

void BShkbAnimationGraph_MoveCharacter();

void BShkbAnimationGraph_PerformDeferredMove(Object* apThis)
{
	BShkbAnimationGraph_MoveCharacter();
	Type1_208* v0 = apThis->p208;
	apThis->p208->u1e = 0;
}
}   // namespace f4m_14161ca20

// @f4 0x14161ccc0
// BShkbAnimationGraph::PostGenerate   bshkbanimationgraph.cpp:934
namespace f4m_14161ccd0 {
uint64_t BShkbAnimationGraph_InterpPose(uint64_t, uint32_t, uint32_t);
class DispatchInterface14161ccd0_43 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BShkbUtils_SyncSceneGraphs(uint64_t, uint64_t, uint32_t, uint64_t);
uint64_t BShkbAnimationGraph_SyncNonTransControllers(uint64_t, uint64_t);

uint64_t BShkbAnimationGraph_PostGenerate(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value141 = *reinterpret_cast<const uint64_t*>(arg1 + 0x390);
        const uint64_t value211 = *reinterpret_cast<const uint64_t*>(value141);
        *reinterpret_cast<uint32_t*>(value211 + 0x38) = 0x3f800000;
        const uint64_t value311 = *reinterpret_cast<const uint64_t*>(arg1 + 0x390);
        BShkbAnimationGraph_SyncNonTransControllers(arg1, value311);
    }
    const uint16_t value431 = *reinterpret_cast<const uint16_t*>(arg1 + 0x3c0);
    BShkbAnimationGraph_InterpPose(arg1, static_cast<uint32_t>(value431), 0);
    const uint64_t callResult671 = reinterpret_cast<DispatchInterface14161ccd0_43*>(arg1)->Invoke();
    if (static_cast<uint8_t>(callResult671) != 0) {
        return callResult671;
    } else {
        const uint16_t value771 = *reinterpret_cast<const uint16_t*>(arg1 + 0x3c0);
        if (static_cast<uint16_t>(static_cast<uint32_t>(value771)) == 0) {
            return callResult671;
        } else {
            const uint64_t value891 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1f8);
            const uint64_t value1071 = *reinterpret_cast<const uint64_t*>(value891);
            const int16_t value1171 = *reinterpret_cast<const int16_t*>(value1071 + 0x34);
            return BShkbUtils_SyncSceneGraphs((static_cast<uint64_t>(static_cast<int64_t>(value1171)) + value1071), arg1 + 0x2a0, static_cast<uint32_t>(static_cast<uint16_t>(static_cast<uint32_t>(value771))), arg1 + 0x360);
        }
    }
}
}   // namespace f4m_14161ccd0

// @f4 0x14161d2c0
// BShkbAnimationGraph::KillNonTransControllers   bshkbanimationgraph.cpp:656
namespace f4m_14161d2d0 {
class BShkNonTransformController
{
public:
    virtual ~BShkNonTransformController();
};

template <class T>
class BSTArray_14161d2d0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
    uint32_t QSize() const { return size; }
    void Clear() { if (data) { Deallocate(); size = 0; } }
};

class BShkbAnimationGraph
{
public:
    void KillNonTransControllers();

    char pad000[0x2b8];
    BSTArray_14161d2d0<BShkNonTransformController*> NonTransControllerA;  // 0x2b8
};

// src: PC_PDB_2019 0x14161d2d0
void BShkbAnimationGraph::KillNonTransControllers()
{
    for (uint32_t i = 0; i < NonTransControllerA.QSize(); ++i)
    {
        BShkNonTransformController* controller = NonTransControllerA[i];
        if (controller)
            delete controller;
    }
    NonTransControllerA.Clear();
}
}   // namespace f4m_14161d2d0

// @f4 0x14161d340
// BShkbAnimationGraph::OutputToGamebryo   bshkbanimationgraph.cpp:1592
namespace f4m_14161d350 {
extern void BShkbUtils_SyncSceneGraphs(uint64_t, uint64_t, uint64_t, uint64_t);

short BShkbAnimationGraph_OutputToGamebryo(int64_t argument1, uint16_t argument2)
{
  if (argument2 != 0) {
    BShkbUtils_SyncSceneGraphs((uint64_t)((int64_t)*(short *)(**(int64_t **)(argument1 + 0x1f8) + 0x34) +
                  **(int64_t **)(argument1 + 0x1f8)), (uint64_t)(argument1 + 0x2a0), (uint64_t)(argument2), (uint64_t)(argument1 + 0x360));
  }
  return argument2;
}
}   // namespace f4m_14161d350

// @f4 0x14161d390
// BShkbAnimationGraph::SyncNonTransControllers   bshkbanimationgraph.cpp:3359
namespace f4m_14161d3a0 {
struct hkbGeneratorOutput {
    void* m_tracks;
    bool m_deleteTracks;
};

struct NonTransformControllerVTable {
    void* pad00[2];
    void (*Sync)(void* controller, hkbGeneratorOutput& arOutput);
};

struct NonTransformController {
    NonTransformControllerVTable* vtable;
};

struct BShkbAnimationGraph {
    uint8_t pad00[0x2b8];
    BSTArrayHeapAllocator NonTransControllerA_allocator;
    BSTArrayBase NonTransControllerA_base;
    uint8_t pad2c8[0xf6];
    bool bDirtyNonTransTargets;
    uint8_t pad3c3[0x1ad];

    void SyncNonTransControllers(hkbGeneratorOutput& arOutput);
};

void BShkbAnimationGraph_RescanNonTransTargets(BShkbAnimationGraph* graph);

// src: PC_PDB_2019 0x14161d3a0
void BShkbAnimationGraph::SyncNonTransControllers(hkbGeneratorOutput& arOutput)
{
    if (bDirtyNonTransTargets)
        BShkbAnimationGraph_RescanNonTransTargets(this);

    NonTransformController** begin = NonTransControllerA_base.size == 0 ? nullptr : static_cast<NonTransformController**>(NonTransControllerA_allocator.data);
    NonTransformController** end = NonTransControllerA_base.size == 0 ? nullptr : static_cast<NonTransformController**>(NonTransControllerA_allocator.data) + NonTransControllerA_base.size;
    for (NonTransformController** it = begin; it != end; ++it) {
        NonTransformController* controller = *it;
        if (controller)
            controller->vtable->Sync(controller, arOutput);
    }
}
}   // namespace f4m_14161d3a0

// @f4 0x14161d420
// BShkbAnimationGraph::RescanNonTransTargets   bshkbanimationgraph.cpp:3435
namespace f4m_14161d430 {
uint64_t BSTArray_ForEach(int64_t *a1, int64_t *a2);
int64_t * NonTransControllerTargetFinder_ctor(int64_t *a1, int64_t *a2, int64_t a3);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void BShkbAnimationGraph_RescanNonTransTargets(int64_t a1)
{
    int64_t l2 = *(int64_t *)(a1 + 0x240);
    int64_t l3 = *(int64_t *)(l2 + 0x20);
    if (l3 != 0) {
        HkAddReference((void *)l3);
    }
    int64_t *pl4 = *(int64_t **)(l2 + 0x20);
    if (pl4 != (int64_t *)0x0) {
        uint64_t u5 = *(uint64_t *)(a1 + 0x388);
        HkAddReference((void *)pl4);
        int64_t *h8 = pl4;
        int64_t *s28[4];
        NonTransControllerTargetFinder_ctor((int64_t *)s28, (int64_t *)&h8, u5);
        BSTArray_ForEach((int64_t *)(a1 + 0x2b8), (int64_t *)s28);
        *(uint8_t *)(a1 + 0x3c2) = 0;
        if (s28[0] != (int64_t *)0x0) {
            HkReferencedObject* o = (HkReferencedObject*)s28[0];
            if (((o->m8 >> 16) & 0xffff) != 0)
            {
                long* word = (long*)&o->m8;
                long oldVal, newVal;
                do
                {
                    oldVal = *word;
                    newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
                } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
                if ((newVal & 0xffff) == 0)
                {
                    ((HkReferencedObject*)s28[0])->vf3();
                }
            }
        }
        HkRemoveReference((void *)pl4);
    }
}
}   // namespace f4m_14161d430

// @f4 0x14161e400
// BShkbAnimationGraph::BlendPoses   bshkbanimationgraph.cpp:1418
namespace f4m_14161e410 {
class hkaSkeleton;
class hkbGeneratorOutput { public: char* m_tracks; bool m_deleteTracks;
    int boneCount() const { return *(int*)(m_tracks+4)>2 && !(m_tracks[0x3c]&16) ? *(short*)(m_tracks+0x32) : 0; }
    hkQsTransformf* pose() const { return (hkQsTransformf*)(m_tracks+*(short*)(m_tracks+0x34)); }
};
class hkaSkeletonUtils { public: static void blendPoses(unsigned,const hkQsTransformf* __restrict,const hkQsTransformf*,float,hkQsTransformf*); };
class hkbGeneratorOutputUtils { public: static void blendOutputs(const hkaSkeleton*,const hkbGeneratorOutput&,const hkbGeneratorOutput&,float,hkbGeneratorOutput&); };
void SetNumData(hkbGeneratorOutput&,unsigned,const hkaSkeleton*);
class BShkbAnimationGraph { unsigned short BlendPoses(float,hkbGeneratorOutput&,unsigned short) const;
    const hkaSkeleton* skeleton() const { return *(const hkaSkeleton**)(*(char**)((char*)this+0x240)+0x20); }
    hkbGeneratorOutput& previous() const { return **(hkbGeneratorOutput**)((char*)this+0x398); }
    hkbGeneratorOutput& current() const { return **(hkbGeneratorOutput**)((char*)this+0x390); }
};
// src: PC_PDB_2019 0x14161e410
unsigned short BShkbAnimationGraph::BlendPoses(float afPercent,hkbGeneratorOutput& arBlendedOutput,unsigned short ausNumBones) const {
    int oldCount=previous().boneCount();
    int newCount=current().boneCount();
    unsigned short available=(unsigned short)(newCount<oldCount?newCount:oldCount);
    unsigned short count=ausNumBones<available?ausNumBones:available;
    SetNumData(arBlendedOutput,0,skeleton());
    hkbGeneratorOutputUtils::blendOutputs(skeleton(),previous(),current(),afPercent,arBlendedOutput);
    hkaSkeletonUtils::blendPoses(count,previous().pose(),current().pose(),afPercent,arBlendedOutput.pose());
    SetNumData(arBlendedOutput,count,skeleton());
    *(float*)(arBlendedOutput.m_tracks+0x38)=1.0f;
    float* weights=(float*)(arBlendedOutput.pose()+*(short*)(arBlendedOutput.m_tracks+0x32));
    for(int i=0;i<count+1;++i) weights[i]=1.0f;
    return count;
}
}   // namespace f4m_14161e410

// @f4 0x14161eaf0
// BShkbAnimationGraph::ResetGeneratingInternals   bshkbanimationgraph.cpp:1535
namespace f4m_14161eb00 {
struct Inner_14161eb00
{
    char pad00[0x20];
    void* handle;                     // 0x20
};

struct Owner_14161eb00
{
    char pad00[0x240];
    Inner_14161eb00* inner;           // 0x240
    char pad248[0x350 - 0x248];
    float minX;                       // 0x350
    float minY;                       // 0x354
    char pad358[0x390 - 0x358];
    void* first;                      // 0x390
    void* second;                     // 0x398
    char pad3a0[0x3ac - 0x3a0];
    uint32_t cleared[2];               // 0x3ac

    void BShkbAnimationGraph_ResetGeneratingInternals();
};

void SetNumData(void* object, void* arg, void* handle);

void Owner_14161eb00::BShkbAnimationGraph_ResetGeneratingInternals()
{
    cleared[0] = cleared[1] = 0;
    minX = -3.402823466e+38f;
    minY = -3.402823466e+38f;
    if (first)
        SetNumData(first, 0, inner->handle);
    if (second)
        SetNumData(second, 0, inner->handle);
}
}   // namespace f4m_14161eb00

// @f4 0x141620ea0
// BShkbAnimationGraph::GetProjectNameImpl   bshkbanimationgraph.cpp:898
namespace f4m_141620eb0 {
struct Obj { char m_pad[1]; };
Obj* BShkbAnimationGraph_GetProjectNameImpl(Obj* self) { return (Obj*)((char*)self + 0x360); }
}   // namespace f4m_141620eb0

// @f4 0x141621370
// BShkbAnimationGraph::BroadcastQueuedEventsImpl   bshkbanimationgraph.cpp:1134
namespace f4m_141621380 {
// src: PC_PDB_2019 0x141621380

class BSFixedString {
public:
    BSFixedString(const BSFixedString& src) throw();
    ~BSFixedString() throw();
    const char* data;
};

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <class T>
class BSScrapArray {
public:
    char pad00[8];
    T* m_data;
    char pad10[8];
    unsigned int m_count;
    char pad1c[4];
};

struct BSAnimationGraphEvent {
    void* type;
    BSFixedString name;
    BSFixedString argument;
};

template <class T>
class BSTEventSource {
public:
    void Notify(const T& event);
    char pad[0x58];
};

class BShkbAnimationGraph {
private:
    void BroadcastQueuedEventsImpl(const BSScrapArray<BSTTuple<BSFixedString, BSFixedString> >& arEvents) throw();
    void* vptr;
    char pad08[0x68 - 8];
    BSTEventSource<BSAnimationGraphEvent> eventSource;
    char padc0[0x380 - 0x68 - 0x58];
    void* type380;
};

void BShkbAnimationGraph::BroadcastQueuedEventsImpl(const BSScrapArray<BSTTuple<BSFixedString, BSFixedString> >& arEvents) throw()
{
    for (unsigned int i = 0; i < arEvents.m_count; ++i) {
        const BSTTuple<BSFixedString, BSFixedString>& tuple = arEvents.m_data[i];
        BSAnimationGraphEvent animEvent = { type380, tuple.first, tuple.second };
        eventSource.Notify(animEvent);
    }
}
}   // namespace f4m_141621380

// @f4 0x141621420
// BShkbAnimationGraph::GenerateImpl   bshkbanimationgraph.cpp:906
namespace f4m_141621430 {
// The server's unit declares these two globals.
extern unsigned __int64 DAT_145a58600;   // BSBehaviorGraphSwapSingleton* pinstanceS
extern unsigned tls_index;           // _tls_index (etMemContextS comes from Setting.h)

class hkaSkeleton;
enum MEM_CONTEXT
{
    MC_HAVOK_BEHAVIOR = 0x73
};

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    AutoMemContext() {}

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        const MEM_CONTEXT previous = static_cast<MEM_CONTEXT>(etMemContextS); iOldMemContext = previous;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

class hkbCharacterSetup;
class hkbBehaviorGraph;
class bhkWorld;
class BSFlattenedBoneRef;
class hkbPhysicsInterface;

// hkbCharacter: m_generatorOutput at 0x30, m_setup at 0x78, size 0xD8 (BoneMappingA follows at 0x2A0-0x1C8).
// src: PDB 1.10.155
class hkbCharacter
{
public:
    uint8_t pad00[0x30];
    hkbGeneratorOutput* m_generatorOutput;   // 0x30
    uint8_t pad38[0x78 - 0x38];
    void* m_setup;                            // 0x78  (hkRefPtr<hkbCharacterSetup>::m_pntr)
    uint8_t pad80[0xD8 - 0x80];
};

// hkbCharacterSetup: m_animationSkeleton at 0x20.  src: PDB 1.10.155
class hkbCharacterSetup
{
public:
    uint8_t pad00[0x20];
    void* m_animationSkeleton;                // 0x20  (hkRefPtr<hkaSkeleton const>::m_pntr)
};

// hkbBehaviorGraph: m_isActive at 0x1AA.  src: PDB 1.10.155
class hkbBehaviorGraph
{
public:
    uint8_t pad000[0x1AA];
    bool m_isActive;                          // 0x1AA
};

// bhkWorld: spBehaviorInterface at 0x30.  src: reasoned
class bhkWorld
{
public:
    uint8_t pad00[0x30];
    hkbPhysicsInterface* spBehaviorInterface; // 0x30
};

// The tracks block hkbGeneratorOutput points at: the pose track's header carries its data offset at 0x34.
// src: reasoned (disassembly)
struct GeneratorOutputTracks
{
    uint8_t pad00[0x34];
    short m_dataOffset;                       // 0x34: signed byte offset of the pose data in this block
};

// BSTTuple: the pair the event queue holds.  src: PC_PDB_2019 (decorated name)
template <class T0, class T1>
struct BSTTuple
{
    T0 first;
    T1 second;
};

// BSScrapArray<T>: a BSTArray on the scrap-heap allocator.  src: PC_PDB_2019 (decorated name)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// ---------------------------------------------------------------------------------------------------------------
// BShkbAnimationGraph.  The vtable is BSIRagdollDriver's: IsPhysicsDrivenImpl sits at slot 19 (0x98).  Fields at
// their PC_PDB_2019 offsets.
// ---------------------------------------------------------------------------------------------------------------
class BShkbAnimationGraph
{
public:
    virtual ~BShkbAnimationGraph();           // slot 0
    virtual void vf01(); virtual void vf02(); virtual void vf03(); virtual void vf04();
    virtual void vf05(); virtual void vf06(); virtual void vf07(); virtual void vf08();
    virtual void vf09(); virtual void vf10(); virtual void vf11(); virtual void vf12();
    virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual void vf16();
    virtual void vf17(); virtual void vf18();
    virtual bool IsPhysicsDrivenImpl() const;  // slot 19 -> 0x98

    uint8_t pad008[0x1C8 - 0x08];
    hkbCharacter CharacterInstance;                                  // 0x1C8
    BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator> BoneMappingA; // 0x2A0
    uint8_t pad2B8[0x360 - 0x2B8];
    BSFixedString ProjectName;                                       // 0x360
    uint8_t pad368[0x378 - 0x368];
    hkbBehaviorGraph* sphkbBehaviorGraph;                            // 0x378
    uint8_t pad380[0x3B8 - 0x380];
    bhkWorld* pPhysicsWorld;                                         // 0x3B8
    unsigned short usNumBones;                                       // 0x3C0
    uint8_t pad3C2[0x3C6 - 0x3C2];
    bool bGenerate;                                                  // 0x3C6
    uint8_t pad3C7[0x3CA - 0x3C7];
    bool bQueuedRelinkGlobalTransitions;                              // 0x3CA

    void GenerateImpl(BSScrapArray<BSTTuple<BSFixedString, BSFixedString> >* apEventQueue);
};

// ---------------------------------------------------------------------------------------------------------------
// Callees (real names from the pack's callee_names).
// ---------------------------------------------------------------------------------------------------------------
void BShkbAnimationGraph_GenerateHavokBones();   // BShkbAnimationGraph::GenerateHavokBones
void BShkbAnimationGraph_InterpPose(BShkbAnimationGraph* apThis, unsigned short ausNumBones, void* apDeferredMove);   // BShkbAnimationGraph::InterpPose
void BShkbAnimationGraph_UseContextEventQueue(BShkbAnimationGraph* apThis, hkbContext* apContext, BSScrapArray<BSTTuple<BSFixedString, BSFixedString> >* apEventQueue);   // BShkbAnimationGraph::UseContextEventQueue
void BSBehaviorGraphSwapSingleton_PerformQueuedGlobalTransitionRelink(void* apSingleton, BShkbAnimationGraph* apThis);   // BSBehaviorGraphSwapSingleton::PerformQueuedGlobalTransitionRelink
void BShkbUtils_SyncSceneGraphs(const hkQsTransformf* apPose, BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>* arBoneMappingA, int aiNumBones, const BSFixedString* arProjectName);   // BShkbUtils::SyncSceneGraphs
void hkbContext_ctor(hkbContext* apContext, hkbCharacter* apCharacter, hkbPhysicsInterface* apPhysics, void* apAttachments);   // hkbContext::hkbContext
void hkbContext_dtor(hkbContext* apContext);   // hkbContext::~hkbContext

// src: PC_PDB_2019 0x141621430
void BShkbAnimationGraph::GenerateImpl(BSScrapArray<BSTTuple<BSFixedString, BSFixedString> >* apEventQueue)
{
    AutoMemContext memContext;
    memContext.Enter(MC_HAVOK_BEHAVIOR, false, __FILE__, __LINE__);
    float fLocal = 1.0f;
    (void)fLocal;

    hkbCharacterSetup* pSetup = static_cast<hkbCharacterSetup*>(CharacterInstance.m_setup);
    if (pSetup && pSetup->m_animationSkeleton)
    {
        hkbBehaviorGraph* pGraph = sphkbBehaviorGraph;
        if (pGraph && pGraph->m_isActive)
        {
            if (bGenerate)
            {
                BShkbAnimationGraph_GenerateHavokBones();
            }
            else
            {
                BShkbAnimationGraph_InterpPose(this, usNumBones, 0);
                if (!IsPhysicsDrivenImpl() && usNumBones != 0)
                {
                    GeneratorOutputTracks* pTracks = reinterpret_cast<GeneratorOutputTracks*>(CharacterInstance.m_generatorOutput->m_tracks);
                    const hkQsTransformf* pPose = reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<const char*>(pTracks) + pTracks->m_dataOffset);
                    BShkbUtils_SyncSceneGraphs(pPose, &BoneMappingA, usNumBones, &ProjectName);
                }
            }

            hkbPhysicsInterface* pPhysics = pPhysicsWorld ? pPhysicsWorld->spBehaviorInterface : 0;
            // The context lives in a raw block: its real constructor and destructor are the FUN_ calls, so the
            // compiler emits no hkRefPtr member code of its own.  src: reasoned
            __declspec(align(16)) char contextStorage[0x60];
            hkbContext* pContext = reinterpret_cast<hkbContext*>(contextStorage);
            hkbContext_ctor(pContext, &CharacterInstance, pPhysics, 0);
            BShkbAnimationGraph_UseContextEventQueue(this, pContext, apEventQueue);
            if (bQueuedRelinkGlobalTransitions)
            {
                BSBehaviorGraphSwapSingleton_PerformQueuedGlobalTransitionRelink(reinterpret_cast<void*>(DAT_145a58600), this);
                bQueuedRelinkGlobalTransitions = false;
            }
            hkbContext_dtor(pContext);
        }
    }

    memContext.Leave();
}
}   // namespace f4m_141621430

// @f4 0x141621590
// BShkbAnimationGraph::ReceiveChannelsImpl   bshkbanimationgraph.cpp:1636
namespace f4m_1416215a0 {
namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned __int64, unsigned int); }

class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<int> words;
};

class hkbBehaviorGraph
{
public:
    unsigned char pad00[0x110];
    hkbVariableValueSet* m_variableValueSet; // +0x110
    unsigned char pad118[0x92];
    bool m_isActive; // +0x1aa
};

namespace BShkbHkxDB {
struct VariableEntry
{
    BSStringPool::Entry* name;
    int index;
    VariableEntry* next;
};
class ProjectDBData
{
public:
    unsigned char state[0x84];
    unsigned int capacity;
    unsigned char tableState[8];
    VariableEntry* sentinel;
    unsigned char allocator[8];
    VariableEntry* entries;

    bool GetVariableIndex(const BSFixedString& arName, int& arIndex) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uintptr_t>(arName.pData), 0);
        VariableEntry* found = 0;
        if (entries)
        {
            VariableEntry* it = entries + (hash & (capacity - 1));
            if (it && it->next)
            {
                do
                {
                    if (it->name == arName.pData) { found = it; break; }
                    it = it->next;
                } while (it && it != sentinel);
            }
        }
        bool ok = found != 0;
        if (ok)
        {
            arIndex = found->index;
        }
        return ok;
    }
};
}

class BSAnimationGraphChannel
{
public:
    unsigned char pad00[0x10];
    BSFixedString kName; // +0x10
    int iValue;          // +0x18
};

template<class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int idx) const { return static_cast<const T*>(this->data)[idx]; }
};

class BShkbAnimationGraph
{
public:
    void ReceiveChannelsImpl(const BSTArray<NiPointer<BSAnimationGraphChannel> >& arChannels);

private:
    unsigned char state[0x370];
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;
};

// src: PC_PDB_2019 0x1416215a0
void BShkbAnimationGraph::ReceiveChannelsImpl(const BSTArray<NiPointer<BSAnimationGraphChannel> >& arChannels)
{
    hkbBehaviorGraph* pGraph = sphkbBehaviorGraph.val();
    if (!pGraph || !pGraph->m_isActive || !pGraph->m_variableValueSet)
        return;

    for (unsigned int i = 0; i < arChannels.size; ++i)
    {
        int iIndex;
        unsigned int uiIdx = i;
        if (pProjectDBData->GetVariableIndex(arChannels[uiIdx]->kName, iIndex))
        {
            sphkbBehaviorGraph.val()->m_variableValueSet->words[iIndex] = arChannels[uiIdx]->iValue;
        }
    }
}
}   // namespace f4m_1416215a0

// @f4 0x1416218c0
// BShkbAnimationGraph::ClearCachedEventImpl   bshkbanimationgraph.cpp:1676
namespace f4m_1416218d0 {
// BShkbAnimationGraph::ClearCachedEventImpl (0x1416218d0): drops a queued behaviour event by name; true if one was
// queued.

extern __declspec(thread) unsigned int etMemContextS;   // the thread's memory context id

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    unsigned int uiPrevious;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

template <>
struct BSTScatterTableDefaultHashPolicy<unsigned int>
{
    unsigned int operator()(const unsigned int& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    __forceinline bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    entry_type* FindIn(entry_type* apEntries, unsigned int uiHash, const key_type& kKey) const
    {
        entry_type* pFound = 0;
        if (apEntries)
        {
            entry_type* pEntry = &apEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

public:
    template <class V>
    __forceinline bool GetValueData(const key_type& kKey, unsigned __int64 aulData, V& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        return GetValueImpl(kKey, uiHash, rValue);
    }

protected:

    template <class V>
    __forceinline bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindIn(pEntries, uiHash, kKey);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    // Copies out the key's value; false when the key is not there.
    template <class V>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& akKey, V& arValue) const;

    template <class V>
    __forceinline bool GetAt(const key_type& akKey, V& arValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        return GetAt(this->pEntries, uiHash, akKey, arValue);
    }

    // Removes whatever entry the key has.
    struct AlwaysMatchFunctor
    {
    };

    __forceinline void Remove(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchFunctor kFunctor;
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    // Hands the removed value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(value_type* apValue) : pValue(apValue) {}

        value_type* pValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor);

    __forceinline void RemoveAtData(const key_type& akKey, unsigned __int64 aulData, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void RemoveAtHash(const key_type& akKey, unsigned int auiHash, value_type& arValue)
    {
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, auiHash, akKey, kFunctor);
    }

    __forceinline value_type RemoveAndGet(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        value_type kValue;
        AlwaysMatchExtractValueFunctor kFunctor(&kValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
        return kValue;
    }

    __forceinline void RemoveAt(const key_type& akKey, value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
public:
    bool BSTHashMapBase_Remove(const Key& akKey);     // BSTHashMapBase<...>::Remove
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr && !pPtr->DecRef())
            delete pPtr;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        if (pPtr == arRhs.pPtr)
            return *this;
        T* pNew = arRhs.pPtr;
        if (pNew)
            pNew->IncRef();
        T* pOld = pPtr;
        pPtr = pNew;
        if (pOld && !pOld->DecRef())
            delete pOld;
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T>
struct BSTScatterTableDefaultHashPolicy<BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> >
{
    unsigned int operator()(const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pPtr, 0);
        return uiHash;
    }
};

struct hkbEventPayload;
class hkbNode;

class hkbEvent
{
public:
    hkbEvent() {}
    hkbEvent(const hkbEvent& arEvent) : m_id(arEvent.m_id), m_payload(arEvent.m_payload), m_sender(arEvent.m_sender) {}

    int m_id;                       // 00
    hkbEventPayload* m_payload;     // 08
    hkbNode* m_sender;              // 10
};

template <class T>
class hkQueue
{
public:
    int getSize() const { return m_elementsInUse; }
    void dequeue(T& data)
    {
        data = m_data[m_head];
        if (++m_head == m_capacity)
            m_head = 0;
        m_elementsInUse--;
    }
    void enqueue(const T& element);

    T* m_data;              // 00
    int m_capacity;         // 08
    int m_head;             // 0c
    int m_tail;             // 10
    int m_elementsInUse;    // 14
};

class hkbBehaviorGraph
{
public:
    char cPad000[0x1aa];
    bool m_isActive;        // 1aa
};

class hkbCharacter
{
public:
    char cPad00[0xb8];
    hkQueue<hkbEvent>* m_eventQueue;    // b8
};

namespace BShkbHkxDB
{
    struct ProjectDBData
    {
        char cPad000[0xa8];
        BSTHashMap<BSFixedString, int> kEventNameToID;     // a8 (table at b0)
        char cPad0d8[0x78];
        void* pCharacterData;                               // 150
    };
}

class BShkbAnimationGraph
{
public:
    bool ClearCachedEventImpl(const BSFixedString& arEvent);

    char cPad000[0x1c8];
    hkbCharacter CharacterInstance;                 // 1c8
    char cPad288[0xe8];
    BShkbHkxDB::ProjectDBData* pProjectDBData;      // 370
    hkbBehaviorGraph* sphkbBehaviorGraph;           // 378
};

// src: PC_PDB_2019 0x1416218d0
bool BShkbAnimationGraph::ClearCachedEventImpl(const BSFixedString& arEvent)
{
    bool bCleared = false;
    if (sphkbBehaviorGraph && sphkbBehaviorGraph->m_isActive)
    {
        BShkbHkxDB::ProjectDBData* pData = pProjectDBData;
        int iEventID;
        if (pData->pCharacterData && pData->kEventNameToID.GetValue(arEvent, iEventID))
        {
            hkQueue<hkbEvent>* pQueue = CharacterInstance.m_eventQueue;
            if (pQueue)
            {
                unsigned int uiCount = pQueue->getSize();
                for (unsigned int i = 0; i < uiCount; ++i)
                {
                    hkbEvent kEvent;
                    pQueue->dequeue(kEvent);
                    if (kEvent.m_id != iEventID)
                        pQueue->enqueue(hkbEvent(kEvent));
                    else
                        bCleared = true;
                }
            }
        }
    }
    return bCleared;
}
}   // namespace f4m_1416218d0

// @f4 0x141621a40
// BShkbAnimationGraph::PublishChannelsImpl   bshkbanimationgraph.cpp:1726
namespace f4m_141621a50 {
// src: PC_PDB_2019 0x141621a50
// BShkbAnimationGraph::PublishChannelsImpl releases the fixed-string arena and
// publishes the character's channels through the scatter table.

extern "C" void BSFixedString_dtor(void* pItem);
extern "C" void BSTScatterTableBase_ForEachImpl(void* pTable, void* pFunctor);

struct BSTObjectArenaScrapAlloc {
    void* allocatorData;
};

template <class T, class Alloc, int N>
class BSTObjectArena {
public:
    struct Page {
        char data[N * 8];
        Page* next;
    };

    Alloc scrapAlloc;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};

typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> ChannelArena;
typedef ChannelArena::Page ArenaPage;

struct PublishChannelsFunctor {
    ChannelArena* arena;
};

class BShkbAnimationGraph {
public:
    char pad[0x370];
    void* pProjectDBData;

private:
    void PublishChannelsImpl(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arChannelsA);
};

void BShkbAnimationGraph::PublishChannelsImpl(ChannelArena& arChannelsA)
{
    while (arChannelsA.Size != 0) {
        BSFixedString_dtor(arChannelsA.pCurrHeadPos);
        ArenaPage* page = arChannelsA.pHead;
        arChannelsA.pCurrHeadPos = arChannelsA.pCurrHeadPos + 8;
        if (arChannelsA.pCurrHeadPos >= reinterpret_cast<char*>(&arChannelsA.pHead->next)) {
            ArenaPage* next = page->next;
            if (page == arChannelsA.pCurr) {
                arChannelsA.pCurrAddPos = 0;
                arChannelsA.pCurrHeadPos = 0;
                arChannelsA.ppTail = &arChannelsA.pHead;
                arChannelsA.pCurr = 0;
            } else {
                arChannelsA.pCurrHeadPos = reinterpret_cast<char*>(next);
            }
            ArenaPage* available = arChannelsA.pAvail;
            page->next = available;
            ArenaPage* oldHead = arChannelsA.pHead;
            arChannelsA.pHead = next;
            arChannelsA.pAvail = oldHead;
        }
        --arChannelsA.Size;
    }

    ArenaPage** tail = &arChannelsA.pHead;
    if (arChannelsA.pHead != 0) {
        ArenaPage* next;
        do {
            ArenaPage* page = arChannelsA.pHead;
            ArenaPage* released = *tail;
            next = page->next;
            if (page == arChannelsA.pCurr) {
                arChannelsA.pCurrAddPos = 0;
                arChannelsA.pCurrHeadPos = 0;
                arChannelsA.ppTail = tail;
                arChannelsA.pCurr = 0;
            } else {
                arChannelsA.pCurrHeadPos = reinterpret_cast<char*>(next);
            }
            ArenaPage* available = arChannelsA.pAvail;
            released->next = available;
            ArenaPage* oldHead = *tail;
            *tail = next;
            arChannelsA.pAvail = oldHead;
        } while (next != 0);
    }
    arChannelsA.pCurr = 0;
    arChannelsA.pCurrAddPos = 0;
    arChannelsA.pCurrHeadPos = 0;
    arChannelsA.ppTail = tail;

    if (pProjectDBData != 0) {
        PublishChannelsFunctor functor;
        functor.arena = &arChannelsA;
        BSTScatterTableBase_ForEachImpl(reinterpret_cast<char*>(pProjectDBData) + 0x80, &functor);
    }
}
}   // namespace f4m_141621a50

// @f4 0x141622170
// BShkbAnimationGraph::GetTargetImpl   bshkbanimationgraph.cpp:2224
namespace f4m_141622180 {
struct Obj {
    char m_pad_0x0[0x388];
    void* m_value;
};

void* BShkbAnimationGraph_GetTargetImpl(Obj* self) { return self->m_value; }
}   // namespace f4m_141622180

// @f4 0x141622180
// BShkbAnimationGraph::SyncFromTargetImpl   bshkbanimationgraph.cpp:3787
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141622190 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class NiMatrix3 {
public:
    float entry[3][4];
};

class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiQuaternion {
public:
    float m_fW, m_fX, m_fY, m_fZ;
    void FromRotation(const NiMatrix3 &rot);
};

class NiAVObject {
public:
    char header[0x30];
    NiTransform m_kLocal;
    char rest[0x148 - 0x70];
    struct BoneEntry *m_pBones;
};

struct BoneEntry {
    NiTransform m_kLocal;
    char pad[0x88 - sizeof(NiTransform)];
    NiAVObject *m_pObject;
    char tail[0xa0 - 0x90];
};

extern const NiTransform NiTransform_IDENTITY;

struct BSFlattenedBoneRef {
    NiAVObject *pObject;
    int iIndex;
    inline const NiTransform *GetLocalTransform() const {
        const NiTransform *result = &NiTransform_IDENTITY;
        if (pObject) {
            if (iIndex >= 0) {
                BoneEntry &entry = pObject->m_pBones[iIndex];
                result = &entry.m_kLocal;
                if (entry.m_pObject)
                    result = &entry.m_pObject->m_kLocal;
            } else {
                result = &pObject->m_kLocal;
            }
        }
        return result;
    }
};

struct hkbGeneratorOutput {
    struct Tracks {
        char masterHeader[0x10];
        struct {
            short capacity, numData, dataOffset, elementSizeBytes;
            float onFraction;
            char flags, type;
            char pad[2];
        } trackHeaders[3];
    } *m_tracks;
    hkQsTransformf *accessPoseLocal() {
        return reinterpret_cast<hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) + m_tracks->trackHeaders[2].dataOffset);
    }
};

struct hkbCharacter {
    char header[0x30];
    hkbGeneratorOutput *m_generatorOutput;
    char rest[0xd8 - 0x38];
};

extern void NiQuaternion_FromRotation(NiQuaternion *self, const NiMatrix3 &rot);

class BShkbAnimationGraph {
public:
    char header[0x1c8];
    hkbCharacter CharacterInstance;
    BSTArrayHeapAllocator BoneMappingAlloc;
    BSTArrayBase BoneMappingBase;
    void SyncFromTargetImpl();
    const BSFlattenedBoneRef &BoneRef(unsigned i) const { return static_cast<const BSFlattenedBoneRef *>(BoneMappingAlloc.data)[i]; }
};

// src: PC_PDB_2019 0x141622190
void BShkbAnimationGraph::SyncFromTargetImpl() {
    hkQsTransformf *pose = CharacterInstance.m_generatorOutput->accessPoseLocal();
    for (unsigned i = 0; i < BoneMappingBase.size; ++i) {
        if (!BoneRef(i).pObject)
            continue;
        const NiTransform *local = BoneRef(i).GetLocalTransform();
        NiQuaternion niquat;
        NiQuaternion_FromRotation(&niquat, local->m_Rotate);
        hkVector4f pos;
        pos(3) = 0.0f;
        hkQuaternionf &rot = pose[i].m_rotation;
        rot.m_vec(0) = niquat.m_fX;
        rot.m_vec(1) = niquat.m_fY;
        rot.m_vec(2) = niquat.m_fZ;
        rot.m_vec(3) = niquat.m_fW;
        rot.normalize<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
        pos(0) = local->m_Translate.x;
        pos(1) = local->m_Translate.y;
        pos(2) = local->m_Translate.z;
        pose[i].m_translation = pos;
    }
}
}   // namespace f4m_141622190
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141622300
// BShkbAnimationGraph::GetStateImpl   bshkbanimationgraph.cpp:2232
namespace f4m_141622310 {
struct BSFixedString_141622310
{
    const char* data;
};

void BSCRC32_GenerateCRC(uint32_t* hash, const char* key, uint32_t seed) throw();
void BSFixedString_op_assign(BSFixedString_141622310* self, const BSFixedString_141622310* other) throw();     // BSFixedString::operator=

extern BSFixedString_141622310 StateIDVariableNameSC_f;

struct Entry_141622310
{
    const char* key;
    int value;
    Entry_141622310* next;
};

struct Table_141622310
{
    uint32_t pad00;
    uint32_t capacity;          // 0x04
    uint32_t free;              // 0x08
    uint32_t pad0c;
    Entry_141622310* sentinel;  // 0x10
    uint64_t pad18;
    Entry_141622310* entries;   // 0x20

    Entry_141622310* Find(const BSFixedString_141622310& key) throw()
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key.data, 0);
        Entry_141622310* found = 0;
        if (entries)
        {
            Entry_141622310* e = &entries[hash & (capacity - 1)];
            if (e && e->next)
            {
                do
                {
                    if (e->key == key.data)
                    {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return found;
    }
};

inline Entry_141622310* Find_141622310(Table_141622310* table, Entry_141622310* entries, uint32_t hash, const char* const* key)
{
    Entry_141622310* result = 0;
    if (entries)
    {
        Entry_141622310* entry = &entries[hash & (table->capacity - 1)];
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

struct NameData_141622310
{
    char pad00[0x80];
    Table_141622310 table;                  // 0x80
    char padA8[0xf0 - 0xa8];
    BSFixedString_141622310* names;         // 0xf0
    uint64_t padF8;
    uint32_t nameCount;                     // 0x100
};

struct IndexData_141622310
{
    char pad00[0x10];
    int* indices;           // 0x10
    int count;              // 0x18
};

IndexData_141622310* BShkbUtils_GetCurrentVariableSetFromGraph(void* source) throw();

struct Owner_141622310
{
    char pad000[0x370];
    NameData_141622310* data;       // 0x370
    void* source;                   // 0x378

    bool BShkbAnimationGraph_GetStateImpl(BSFixedString_141622310* out);
};

bool Owner_141622310::BShkbAnimationGraph_GetStateImpl(BSFixedString_141622310* out)
{
    IndexData_141622310* indexData = BShkbUtils_GetCurrentVariableSetFromGraph(source);
    if (indexData)
    {
        Table_141622310* table = &data->table;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, StateIDVariableNameSC_f.data, 0);
        Entry_141622310* found = Find_141622310(table, table->entries, hash, &StateIDVariableNameSC_f.data);
        int index = 0;
        bool ok = found != 0;
        if (ok)
            index = found->value;
        if (ok && index >= 0 && index < indexData->count)
        {
            int nameIndex = indexData->indices[index];
            if (nameIndex >= 0 && (uint32_t)nameIndex < data->nameCount)
            {
                BSFixedString_op_assign(out, &data->names[(uint32_t)nameIndex]);
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_141622310

// @f4 0x141626990
// BShkbAnimationGraph::GetGraphTypeImpl   bshkbanimationgraph.cpp:3036
namespace f4m_1416269a0 {
extern char BShkbAnimationGraph_GraphTypeName;

class BGSProcedureRangeExecState
{
public:
    const void* BShkbAnimationGraph_GetGraphTypeImpl() const;
};

const void* BGSProcedureRangeExecState::BShkbAnimationGraph_GetGraphTypeImpl() const
{
    return &BShkbAnimationGraph_GraphTypeName;
}
}   // namespace f4m_1416269a0

// @f4 0x1416269a0
// BShkbAnimationGraph::GetRootTransformImpl   bshkbanimationgraph.cpp:3645
namespace f4m_1416269b0 {
void HK2NINS(void* target, void* data);

struct Block_1416269b0 {
    char unk00[0x14];
    short offset;  // 14
};

struct Holder_1416269b0 {
    Block_1416269b0* block;  // 00
};

struct Object_1416269b0 {
    char unk000[0x1f8];
    Holder_1416269b0* holder;  // 1f8
};

// src: reasoned; HK2NINS on the target with the block data at its +0x14 offset; returns true. Name unknown.
bool BShkbAnimationGraph_GetRootTransformImpl(const Object_1416269b0* object, void* target)
{
    Block_1416269b0* block = object->holder->block;
    HK2NINS(target, (char*)block + block->offset);
    return true;
}
}   // namespace f4m_1416269b0

// @f4 0x1416269f0
// BShkbAnimationGraph::SetVariableImpl   bshkbanimationgraph.cpp:3092
namespace f4m_141626a00 {
void BShkbAnimationGraph_SetWordVariableImplHelper_2();

void BShkbAnimationGraph_SetVariableImpl(void)
{
    BShkbAnimationGraph_SetWordVariableImplHelper_2();
    return;
}
}   // namespace f4m_141626a00

// @f4 0x141626a00
// BShkbAnimationGraph::SetVariableImpl   bshkbanimationgraph.cpp:3100
namespace f4m_141626a10 {
void BShkbAnimationGraph_SetWordVariableImplHelper_3();

void BShkbAnimationGraph_SetVariableImpl_2(void)
{
    BShkbAnimationGraph_SetWordVariableImplHelper_3();
    return;
}
}   // namespace f4m_141626a10

// @f4 0x141626a10
// BShkbAnimationGraph::SetVariableImpl   bshkbanimationgraph.cpp:3108
namespace f4m_141626a20 {
void BShkbAnimationGraph_SetWordVariableImplHelper();

void BShkbAnimationGraph_SetVariableImpl_3(void)
{
    BShkbAnimationGraph_SetWordVariableImplHelper();
    return;
}
}   // namespace f4m_141626a20

// @f4 0x141626a20
// BShkbAnimationGraph::SetVariableImpl   bshkbanimationgraph.cpp:3116
namespace f4m_141626a30 {
struct Vector4
{
    Vector4(const NiPoint3& point) : x(point.x), y(point.y), z(point.z), w(0.0f) {}

    float x;
    float y;
    float z;
    float w;
};

struct VectorTarget;
void BShkbAnimationGraph_SetQuadVariableImplHelper(VectorTarget* target, void* key, const Vector4& value);

// Forwards a point as a four-component vector with w = 0.
void BShkbAnimationGraph_SetVariableImpl_4(VectorTarget* target, void* key, const NiPoint3& point)
{
    BShkbAnimationGraph_SetQuadVariableImplHelper(target, key, Vector4(point));
}
}   // namespace f4m_141626a30

// @f4 0x141626a70
// BShkbAnimationGraph::SetVariableImpl   bshkbanimationgraph.cpp:3126
namespace f4m_141626a80 {
struct PhysicsPose;
struct BoneName;

struct ScalarFirstQuaternion
{
    float w, x, y, z;
};

struct __declspec(align(16)) PhysicsQuaternion
{
    float x, y, z, w;
};

bool BShkbAnimationGraph_SetQuadVariableImplHelper_2(PhysicsPose* pose, const BoneName& bone,
                  const PhysicsQuaternion& rotation);

bool BShkbAnimationGraph_SetVariableImpl_5(PhysicsPose* pose, const BoneName& bone,
                  const ScalarFirstQuaternion& rotation)
{
    PhysicsQuaternion converted;
    converted.x = rotation.x;
    converted.y = rotation.y;
    converted.z = rotation.z;
    converted.w = rotation.w;
    return BShkbAnimationGraph_SetQuadVariableImplHelper_2(pose, bone, converted);
}
}   // namespace f4m_141626a80

// @f4 0x141626ae0
// BShkbAnimationGraph::GetVariableImpl   bshkbanimationgraph.cpp:3186
namespace f4m_141626af0 {
void BShkbAnimationGraph_GetWordVariableImplHelper();

void BShkbAnimationGraph_GetVariableImpl(void)
{
    BShkbAnimationGraph_GetWordVariableImplHelper();
    return;
}
}   // namespace f4m_141626af0

// @f4 0x141626af0
// BShkbAnimationGraph::GetVariableImpl   bshkbanimationgraph.cpp:3194
namespace f4m_141626b00 {
void BShkbAnimationGraph_GetWordVariableImplHelper_2();

void BShkbAnimationGraph_GetVariableImpl_2(void)
{
    BShkbAnimationGraph_GetWordVariableImplHelper_2();
    return;
}
}   // namespace f4m_141626b00

// @f4 0x141626b00
// BShkbAnimationGraph::GetVariableImpl   bshkbanimationgraph.cpp:3202
namespace f4m_141626b10 {
void BShkbAnimationGraph_GetWordVariableImplHelper_3();

void BShkbAnimationGraph_GetVariableImpl_3(void)
{
    BShkbAnimationGraph_GetWordVariableImplHelper_3();
    return;
}
}   // namespace f4m_141626b10

// @f4 0x141626b10
// BShkbAnimationGraph::GetVariableImpl   bshkbanimationgraph.cpp:3210
namespace f4m_141626b20 {
__declspec(align(16)) struct hkVector4
{
    __m128 quad;
};

// Lane masks selecting x, y and z.
extern const hkVector4 DAT_142dbeb30;
extern const hkVector4 DAT_142dbeb40;
extern const hkVector4 DAT_142dbeb60;

// Picks the lane selected by mask and returns it as a scalar.
inline float SelectLane(const __m128& value, const hkVector4& mask)
{
    __m128 masked = _mm_and_ps(mask.quad, value);
    __m128 pair = _mm_or_ps(_mm_shuffle_ps(masked, masked, 0x4e), masked);
    __m128 lane = _mm_or_ps(_mm_shuffle_ps(pair, pair, 0xb1), pair);
    return _mm_cvtss_f32(lane);
}

struct CharacterProxy
{
    bool BShkbAnimationGraph_GetQuadVariableImplHelper(void* key, hkVector4& position);
    bool BShkbAnimationGraph_GetVariableImpl_4(void* key, NiPoint3& position);
};

bool CharacterProxy::BShkbAnimationGraph_GetVariableImpl_4(void* key, NiPoint3& position)
{
    hkVector4 value;
    bool found = BShkbAnimationGraph_GetQuadVariableImplHelper(key, value);
    if (found)
    {
        position.x = SelectLane(value.quad, DAT_142dbeb30);
        position.y = SelectLane(value.quad, DAT_142dbeb40);
        position.z = SelectLane(value.quad, DAT_142dbeb60);
    }
    return found;
}
}   // namespace f4m_141626b20

// @f4 0x141626ba0
// BShkbAnimationGraph::GetVariableImpl   bshkbanimationgraph.cpp:3222
namespace f4m_141626bb0 {
extern "C" bool BShkbAnimationGraph_GetQuadVariableImplHelper_2(void* self, void* a2, void* out);

extern "C" void BShkbAnimationGraph_GetVariableImpl_5(void* self, void* a2, float* out)
{
    float tmp[4];
    if (BShkbAnimationGraph_GetQuadVariableImplHelper_2(self, a2, tmp)) {
        out[1] = tmp[0];
        out[2] = tmp[1];
        out[3] = tmp[2];
        out[0] = tmp[3];
    }
}
}   // namespace f4m_141626bb0

// @f4 0x141626c00
// BShkbAnimationGraph::GetVariableImpl   bshkbanimationgraph.cpp:3242
namespace f4m_141626c10 {
void BShkbAnimationGraph_GetQuadVariableImplHelper_2();

void BShkbAnimationGraph_GetVariableImpl_6(void)
{
    BShkbAnimationGraph_GetQuadVariableImplHelper_2();
    return;
}
}   // namespace f4m_141626c10

// @f4 0x141626c10
// BShkbAnimationGraph::HasRagdollImpl   bshkbanimationgraph.cpp:3653
namespace f4m_141626c20 {
struct Obj {
    char m_pad_0x0[0x210];
    void* m_value;
};

bool BShkbAnimationGraph_HasRagdollImpl(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_141626c20

// @f4 0x141626c30
// BShkbAnimationGraph::GetWroteTransformToCharacterImpl   bshkbanimationgraph.cpp:3660
namespace f4m_141626c40 {
struct AnimationGraphFlag_141626c40 {
    uint8_t value;

    AnimationGraphFlag_141626c40(uint8_t value) : value(value) {}
    bool IsSet() const { return value != 0; }
};

struct AnimationGraphState_141626c40 {
    char unknown[0x1e];
    AnimationGraphFlag_141626c40 flag;
};

struct BShkbAnimationGraph {
    char unknown[0x208];
    const AnimationGraphState_141626c40* state;

    bool BShkbAnimationGraph_GetWroteTransformToCharacterImpl() const;
};

bool BShkbAnimationGraph::BShkbAnimationGraph_GetWroteTransformToCharacterImpl() const
{
    const AnimationGraphFlag_141626c40 flag = state
        ? state->flag : AnimationGraphFlag_141626c40(0);
    return flag.IsSet();
}
}   // namespace f4m_141626c40

// @f4 0x141627170
// BShkbAnimationGraph::SetPhysicsWorldImpl   bshkbanimationgraph.cpp:3774
namespace f4m_141627180 {
struct Obj {
    char m_pad_0x0[0x3b8];
    void* m_value;
};

void BShkbAnimationGraph_SetPhysicsWorldImpl(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_141627180

// @f4 0x141627180
// BShkbAnimationGraph::ResetRagdollImpl   bshkbanimationgraph.cpp:3780
namespace f4m_141627190 {
struct Part;
void hkbRagdollDriver_reset(Part* part);

// An object with an optional part at +0x208.  src: reasoned name
struct Owner {
    char unknown000[0x208];
    Part* part;

    void BShkbAnimationGraph_ResetRagdollImpl();
};

// Hands the part on when there is one.
void Owner::BShkbAnimationGraph_ResetRagdollImpl()
{
    if (part)
        hkbRagdollDriver_reset(part);
}
}   // namespace f4m_141627190

// @f4 0x141627350
// BShkbAnimationGraph::UpdateRagdollConstraintsImpl   bshkbanimationgraph.cpp:3829
namespace f4m_141627360 {
class BShkbAnimationGraph;

void BShkbAnimationGraph_UpdateRagdollConstraintsImpl(BShkbAnimationGraph*)
{
}
}   // namespace f4m_141627360

// @f4 0x1416277b0
// BShkbAnimationGraph::RemoveAttachmentsFromWorldImpl   bshkbanimationgraph.cpp:3984
namespace f4m_1416277c0 {
class BShkbAnimationGraph;

void BShkbAnimationGraph_RemoveAttachmentsFromWorldImpl(BShkbAnimationGraph*)
{
}
}   // namespace f4m_1416277c0

// @f4 0x1416277c0
// BShkbAnimationGraph::RestoreOriginalMassInRagdollImpl   bshkbanimationgraph.cpp:3990
namespace f4m_1416277d0 {
struct hkbPhysicsInterface;
struct RagdollData;
struct RagdollDriver;
struct bhkWorld;

struct RagdollData
{
    uint8_t pad0[0x30];
    short NumBones;
};

struct RagdollDriver
{
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void* GetBone(int) = 0;
    virtual void vf8() = 0;
    virtual void vf9() = 0;
    virtual RagdollData* GetRagdollData() = 0;
};

struct hkbPhysicsInterface
{
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual void vf9() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void vf13() = 0;
    virtual void vf14() = 0;
    virtual void vf15() = 0;
    virtual void vf16() = 0;
    virtual void vf17() = 0;
    virtual void vf18() = 0;
    virtual void vf19() = 0;
    virtual void vf20() = 0;
    virtual void vf21() = 0;
    virtual void RestoreOriginalMass(void*, int, void*) = 0;
};

struct bhkWorld
{
    uint8_t pad0[0x30];
    hkbPhysicsInterface* mPhysicsInterface;
};

struct BShkbAnimationGraph
{
    uint8_t pad0[0x1c8];
    uint8_t CharacterInstance[1];
    uint8_t pad1c9[0x47];
    RagdollDriver* pRagdollDriver;
    uint8_t pad218[0x1a0];
    bhkWorld* pPhysicsWorld;

    void BShkbAnimationGraph_RestoreOriginalMassInRagdollImpl();
    __forceinline BShkbAnimationGraph(const BShkbAnimationGraph& rhs_) : pRagdollDriver((&rhs_.pRagdollDriver)[0]), pPhysicsWorld(rhs_.pPhysicsWorld) { memcpy(pad0, rhs_.pad0, sizeof(pad0)); memcpy(CharacterInstance, rhs_.CharacterInstance, sizeof(CharacterInstance)); memcpy(pad1c9, rhs_.pad1c9, sizeof(pad1c9)); memcpy(pad218, rhs_.pad218, sizeof(pad218)); }
    BShkbAnimationGraph() {}
};

extern "C" void* hkbContext_ctor(void*, void*, void*, void*) throw();
extern "C" hkbPhysicsInterface* hkbContext_getPhysicsInterface(void*) throw();
extern "C" void hkbContext_dtor(void*) throw();

void BShkbAnimationGraph::BShkbAnimationGraph_RestoreOriginalMassInRagdollImpl()
{
    
    hkbPhysicsInterface* physicsFromWorld = pPhysicsWorld != 0 ? pPhysicsWorld->mPhysicsInterface : 0;
    int i = 0;
    uint8_t context[0x60];
    hkbContext_ctor(context, CharacterInstance, physicsFromWorld, 0);
    {
      hkbPhysicsInterface* physicsInterface = hkbContext_getPhysicsInterface(context);
      RagdollDriver* ragdoll = pRagdollDriver;
      if (physicsInterface != 0 && ragdoll != 0)
      {
          RagdollData* ragdollData = ragdoll->GetRagdollData();
          auto* fieldPtr1 = &ragdollData->NumBones;
          const int& numBones = (fieldPtr1)[0];
          if (numBones > 0)
          {
              for (; i < numBones; ++i)
              {
                  void* bone = ragdoll->GetBone(i);
                  physicsInterface->RestoreOriginalMass(bone, 1, ragdoll);
              }
          }
      }
      hkbContext_dtor(context);
    }
}
}   // namespace f4m_1416277d0

// @f4 0x1416278a0
// BShkbAnimationGraph::SetRagdollTargetSyncImpl   bshkbanimationgraph.cpp:3905
namespace f4m_1416278b0 {
struct BodyId
{
    int32_t index;
};

struct CollisionBody
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint16_t flags;

    enum { Disabled = 0x80 };
};

struct PhysicsWorld;
struct BodyList
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    PhysicsWorld* world;
    BodyId* ids;
    int32_t count;

    BodyId* Begin() const { return ids; }
};

struct PhysicsCollection
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    BodyList* bodies;
};

PhysicsCollection* BSRagdollUtils_GetNPRagdollInterface(PhysicsCollection* collection);
CollisionBody* bhkNPCollisionObject_Getbhk(PhysicsWorld* world, const BodyId& id);

inline CollisionBody* ResolveBody(PhysicsCollection* collection, const BodyId& source)
{
    BodyId id = source;
    BodyList* bodies = collection->bodies;
    PhysicsWorld* world = bodies->world;
    return bhkNPCollisionObject_Getbhk(world, id);
}

struct PhysicsOwner
{
    PhysicsCollection* GetCollection() const
    {
        const size_t collectionOffset = 0x210;
        return *reinterpret_cast<PhysicsCollection* const*>(reinterpret_cast<const char*>(this) + collectionOffset);
    }

    void BShkbAnimationGraph_SetRagdollTargetSyncImpl(bool enabled);
};

void PhysicsOwner::BShkbAnimationGraph_SetRagdollTargetSyncImpl(bool enabled)
{
    PhysicsCollection* collection = BSRagdollUtils_GetNPRagdollInterface(GetCollection());
    if (collection && collection->bodies)
    {
        BodyList* bodies = collection->bodies;
        BodyId* body = bodies->Begin();
        BodyId* end = body + bodies->count;
        for (; body != end; ++body)
        {
            CollisionBody* entry = ResolveBody(collection, *body);
            if (entry)
            {
                if (!enabled)
                {
                    entry->flags |= CollisionBody::Disabled;
                }
                else
                {
                    entry->flags &= static_cast<uint16_t>(~CollisionBody::Disabled);
                }
            }
        }
    }
}
}   // namespace f4m_1416278b0

// @f4 0x141627960
// BShkbAnimationGraph::EaseInConstraintsImpl   bshkbanimationgraph.cpp:3950
namespace f4m_141627970 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}
    hkResult(const hkResult& other) : m_enum(other.m_enum) {}

    int m_enum;
};

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    void* m_stack[11];          // 00 hkMemoryRouter::Stack, not used here
    hkMemoryAllocator* m_heap;  // 58
};

// src: Havok (hkReferencedObject, reduced)
class hkReferencedObject
{
public:
    static void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
    static void operator delete(void* p, size_t numBytes) { hkMemoryRouter::getInstance().heap().blockFree(p, (int)numBytes); }

    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const;   // slot 3

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hkHandle)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

class hknpWorld
{
};

// src: PC_PDB_2019 (hknpBSWorld)
class hknpBSWorld : public hknpWorld
{
};

class hknpAction : public hkReferencedObject
{
};

// src: Havok (hknpActionManager)
class hknpActionManager
{
public:
    hkResult addAction(hknpAction* action);
};

// hknpBSWorld::getActionManager (src: PC_PDB_2019; not bound in the symbol map yet)
hknpActionManager* hknpBSWorld_getActionManager(hknpBSWorld* apWorld) throw();

// src: Havok (hknpEaseConstraintsAction)
class hknpEaseConstraintsAction : public hknpAction
{
public:
    void loosenConstraints(const hknpWorld& world);
    void restoreConstraints(const hknpWorld& world, float duration);
};

// src: PC_PDB_2019 (hknpSafeEaseConstraintsAction)
class hknpSafeEaseConstraintsAction : public hknpEaseConstraintsAction
{
public:
    hknpSafeEaseConstraintsAction(hknpBSWorld* apWorld, const hknpConstraintId* apConstraintIds, int aiNumConstraints);

    char unk10[0x58 - 0x10];    // fields of the action, not used here (0x58 bytes in all)
};

// src: Havok (hknpRagdoll, reduced)
class hknpRagdoll
{
public:
    char unk00[0x18];
    hknpBSWorld* m_world;                       // 18
    char unk20[0x10];
    hknpConstraintId* m_constraintIds;          // 30 (hkArray data)
    int m_numConstraintIds;                     // 38 (hkArray size)
};

class hkbRagdollInterface;

// src: Havok (hkbnpRagdollInterface, reduced)
class hkbnpRagdollInterface
{
public:
    char unk00[0x18];
    hknpRagdoll* m_ragdoll;                     // 18
};

// src: PC_PDB_2019 (BSRagdollUtils)
namespace BSRagdollUtils
{
    hkbnpRagdollInterface* GetNPRagdollInterface(hkbRagdollInterface* apInterface);
}

// src: Havok (hkbCharacter, reduced)
class hkbCharacter
{
public:
    char unk00[0x48];
    hkbRagdollInterface* m_ragdollInterface;    // 48
};

// src: PC_PDB_2019 (BShkbAnimationGraph, reduced)
class BShkbAnimationGraph
{
private:
    virtual void EaseInConstraintsImpl(float afDuration) throw();

public:
    char unk08[0x1c8 - 0x08];
    hkbCharacter CharacterInstance;             // 1c8
};

// src: PC_PDB_2019 0x141627970
// Eases the ragdoll's constraints back in over the given time through a one-shot physics action.
void BShkbAnimationGraph::EaseInConstraintsImpl(float afDuration) throw()
{
    hkbnpRagdollInterface* pInterface = BSRagdollUtils::GetNPRagdollInterface(CharacterInstance.m_ragdollInterface);
    if (pInterface)
    {
        hknpRagdoll* pRagdoll = pInterface->m_ragdoll;
        if (pRagdoll)
        {
            hknpBSWorld* pWorld = pRagdoll->m_world;
            if (pWorld)
            {
                hknpSafeEaseConstraintsAction* pAction =
                    new hknpSafeEaseConstraintsAction(pWorld, pRagdoll->m_constraintIds, pRagdoll->m_numConstraintIds);
                pAction->loosenConstraints(*pWorld);
                pAction->restoreConstraints(*pWorld, afDuration);
                hknpBSWorld_getActionManager(pWorld)->addAction(pAction);
                pAction->removeReference();
            }
        }
    }
}
}   // namespace f4m_141627970

// @f4 0x141627a60
// BShkbAnimationGraph::SetConstraintsEnabledForUnlockedBonesImpl   bshkbanimationgraph.cpp:3974
namespace f4m_141627a70 {
class BShkbAnimationGraph;

void BShkbAnimationGraph_SetConstraintsEnabledForUnlockedBonesImpl(BShkbAnimationGraph*)
{
}
}   // namespace f4m_141627a70

// @f4 0x141627a70
// BShkbAnimationGraph::UpdateRagdollConstraintStateImpl   bshkbanimationgraph.cpp:3979
namespace f4m_141627a80 {
class BShkbAnimationGraph;

void BShkbAnimationGraph_UpdateRagdollConstraintStateImpl(BShkbAnimationGraph*)
{
}
}   // namespace f4m_141627a80

// @f4 0x141627a80
// BShkbAnimationGraph::GetRagdollPoseAABBImpl   bshkbanimationgraph.cpp:4008
namespace f4m_141627a90 {
// src: RTTI / symbols in the executable
extern "C" void* BSRagdollUtils_GetNPRagdollInterface(void* ragdoll);
extern "C" void hknpWorld_getBodyAabb(void* world, uint32_t bodyId, void* aabb);

struct Aabb
{
    __m128 min;
    __m128 max;
};
struct RagdollData
{
    char        pad[0x18];
    void*       world;
    uint32_t*   bodyIds;
    int32_t     count;
};
struct Interface
{
    char pad[0x18];
    RagdollData* data;
};
struct Graph
{
    char pad[0x210];
    void* ragdoll;
};

void BShkbAnimationGraph_GetRagdollPoseAABBImpl(Graph* self, Aabb& out)
{
    void* iface = BSRagdollUtils_GetNPRagdollInterface(self->ragdoll);
    if (!iface)
        return;
    RagdollData* data = ((Interface*)iface)->data;
    if (!data)
        return;
    uint32_t* begin = data->bodyIds;
    void* world = data->world;
    uint32_t* end = begin + data->count;
    for (; begin != end; ++begin) {
        Aabb body;
        hknpWorld_getBodyAabb(world, *begin, &body);
        out.min = _mm_min_ps(out.min, body.min);
        out.max = _mm_max_ps(out.max, body.max);
    }
}
}   // namespace f4m_141627a90

// @f4 0x141627b20
// BShkbAnimationGraph::GetRagdollPhysicsWorldImpl   bshkbanimationgraph.cpp:4025
namespace f4m_141627b30 {
extern "C" void* BSRagdollUtils_GetNPRagdollInterface(void*);
void BShkbAnimationGraph_GetRagdollPhysicsWorldImpl(const void* self, void** outWorld, void** outBh) {
    void* rag = *(void**)((const char*)self + 0x210);
    void* iface = BSRagdollUtils_GetNPRagdollInterface(rag);
    if (iface && *(void**)((char*)iface + 0x18)) {
        void* vt = *(void**)iface;
        void** v2 = (void**)vt;
        if (((bool(__fastcall*)(void*))v2[4])(iface)) {
            void* p = *(void**)((char*)iface + 0x18);
            *outWorld = *(void**)((char*)p + 0x18);
        }
    }
    *outBh = *(void**)((const char*)self + 0x3b8);
}
}   // namespace f4m_141627b30

// @f4 0x141627ba0
// BShkbAnimationGraph::RagdollInstanceCreatedImpl   bshkbanimationgraph.cpp:4035
namespace f4m_141627bb0 {
// src: reasoned layout from this function's three offsets
struct Owner_141627bb0 {
    char unk000[0x1c8];
    char first[0xd8];    // 1c8
    char second[0xe8];   // 2a0
    void* value;         // 388
};

void* ReplaceRagdoll(void* first, void* value, void* second);

// src: reasoned; ReplaceRagdoll on the +0x1c8 part with the +0x388 pointer and the +0x2a0 part. Name unknown.
void* BShkbAnimationGraph_RagdollInstanceCreatedImpl(Owner_141627bb0* owner)
{
    return ReplaceRagdoll(owner->first, owner->value, owner->second);
}
}   // namespace f4m_141627bb0

// @f4 0x141627bc0
// BShkbAnimationGraph::IsPhysicsDrivenImpl   bshkbanimationgraph.cpp:3635
namespace f4m_141627bd0 {
struct Object;
class Type1_210;

struct Object
{
	char pad00[0x210];
	Type1_210* p210;
	char pad218[0x1a0];
	unsigned __int64 u3b8;
};

class Type1_210
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual unsigned char V4();
};

unsigned __int64 BSRagdollUtils_GetNPRagdollInterface(Type1_210*);

unsigned char BShkbAnimationGraph_IsPhysicsDrivenImpl(Object* apThis)
{
	if (apThis->u3b8)
	{
	unsigned __int64 r0 = BSRagdollUtils_GetNPRagdollInterface(apThis->p210);
	if (r0)
	{
	unsigned char r1 = apThis->p210->V4();
	unsigned __int64 v0 = r1;
	if ((unsigned char)v0)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_141627bd0

// @f4 0x141627c10
// BShkbAnimationGraph::ReleaseRagdollImpl   bshkbanimationgraph.cpp:4044
namespace f4m_141627c20 {
// src: PC_PDB_2019 0x141627c20

extern "C" __declspec(thread) char bhkAutoWorldMark_UseEmptyMarks;
extern "C" unsigned long hkMemoryRouter_s_memoryRouter; // hkMemoryRouter::s_memoryRouter slot

class hkbRagdollInterface;
class hknpRagdollData;
class hkbnpRagdollInterface;

extern "C" {
hkbnpRagdollInterface* __cdecl BSRagdollUtils_GetNPRagdollInterface(void* p);
hknpRagdollData* __cdecl hkbnpRagdollInterface_getRagdollData(hkbnpRagdollInterface* p);
void __cdecl hknpBSWorld_markForWrite(void* p);
void __cdecl hknpBSWorld_unmarkForWrite(void* p);
void __cdecl hknpBSWorld_unmarkForRead(void* p);
void __cdecl hkbCharacter_setRagdollInterface(void* character, hkbRagdollInterface* iface);
}

struct PhysicsInterface
{
    char m_pad00[0x18];
    void* m_world;
};

class hkbnpRagdollInterface
{
public:
    char m_pad00[0x18];
    PhysicsInterface* m_physicsInterface;
};

class hkbnpSerializedRagdollInterface : public hkReferencedObject
{
};
extern "C" hkbnpSerializedRagdollInterface* __cdecl hkbnpSerializedRagdollInterface_ctor(void* mem, hknpRagdollData* data);

struct Character
{
    char m_pad00[0x48];
    void* m_physicsWorld;
};

class BShkbAnimationGraph
{
    char m_pad00[0x1c0];
public:
    Character m_character;
private:
    virtual void ReleaseRagdollImpl();
};

// src: PC_PDB_2019 0x141627c20
void BShkbAnimationGraph::ReleaseRagdollImpl()
{
    hkbnpRagdollInterface* iface = BSRagdollUtils_GetNPRagdollInterface(m_character.m_physicsWorld);
    if (!iface || !iface->m_physicsInterface)
        return;

    hknpRagdollData* data = hkbnpRagdollInterface_getRagdollData(iface);

    void* worldForLock = iface->m_physicsInterface->m_world;
    int mode = 1;

    if (!bhkAutoWorldMark_UseEmptyMarks)
    {
        if (worldForLock)
            hknpBSWorld_markForWrite(worldForLock);
    }
    else
    {
        worldForLock = 0;
        mode = 2;
    }

    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator& allocator = router->heap();
    void* mem = 0;
    void* newIface = 0;
    if ((mem = allocator.blockAlloc(0x18)) != 0)
        newIface = hkbnpSerializedRagdollInterface_ctor(mem, data);

    hkbCharacter_setRagdollInterface(&m_character, (hkbRagdollInterface*)newIface);

    hkbnpSerializedRagdollInterface* ser = (hkbnpSerializedRagdollInterface*)newIface;
    if (ser->getMemorySizeAndFlags() != 0)
        ser->removeReference();

    if (worldForLock)
    {
        if (mode == 0)
            hknpBSWorld_unmarkForRead(worldForLock);
        else
            hknpBSWorld_unmarkForWrite(worldForLock);
    }
}
}   // namespace f4m_141627c20

// @f4 0x141627d50
// BShkbAnimationGraph::SetRagdollInWorldCacheValueImpl   bshkbanimationgraph.cpp:4060
namespace f4m_141627d60 {
void* BSRagdollUtils_GetNPRagdollInterface(void* source);
void hkbnpRagdollInterface_setAddedToWorld(void* item, bool flag);

struct Object_141627d60 {
    char unk000[0x210];
    void* source;  // 210
};

// src: reasoned; hkbnpRagdollInterface_setAddedToWorld with the flag on what BSRagdollUtils_GetNPRagdollInterface finds for the +0x210 source. Name unknown.
void BShkbAnimationGraph_SetRagdollInWorldCacheValueImpl(const Object_141627d60* object, bool flag)
{
    void* item = BSRagdollUtils_GetNPRagdollInterface(object->source);
    if (item) {
        hkbnpRagdollInterface_setAddedToWorld(item, flag);
    }
}
}   // namespace f4m_141627d60

// @f4 0x141627d90
// BShkbAnimationGraphHelpers::GetGraphFromContext   bshkbanimationgraph.cpp:4070
namespace f4m_141627da0 {
class BShkbAnimationGraph;
class hkbBehaviorGraph { public: uint8_t pad[0x30]; BShkbAnimationGraph* m_userData; };
class hkbCharacter { public: uint8_t pad[0x80]; hkbBehaviorGraph* m_behaviorGraph; };
class hkbContext { public: hkbCharacter* m_character; hkbBehaviorGraph* m_behavior; };
namespace BShkbAnimationGraphHelpers {
// src: PC_PDB_2019 0x141627da0
BShkbAnimationGraph* GetGraphFromContext(const hkbContext& arContext) {
hkbBehaviorGraph* p = arContext.m_behavior ? arContext.m_behavior : arContext.m_character->m_behaviorGraph; return p ? p->m_userData : 0;
}
}
}   // namespace f4m_141627da0

// @f4 0x141627dc0
// BShkbAnimationGraphHelpers::GetGraphFromRootBehavior   bshkbanimationgraph.cpp:4078
namespace f4m_141627dd0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* BShkbAnimationGraphHelpers_GetGraphFromRootBehavior(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_141627dd0

// @f4 0x141627dd0
// BShkbAnimationGraphHelpers::GetMinimumInterpolationDistance   bshkbanimationgraph.cpp:4085
namespace f4m_141627de0 {
extern float DAT_14382b518;

float BShkbAnimationGraphHelpers_GetMinimumInterpolationDistance()
{
    return DAT_14382b518;
}
}   // namespace f4m_141627de0

// @f4 0x141627de0
// BShkbAnimationGraphHelpers::GetStringEventPayloadFromPayload   bshkbanimationgraph.cpp:4092
namespace f4m_141627df0 {
void* BShkbAnimationGraphHelpers_GetStringEventPayloadFromPayload(void* value)
{
    return value;
}
}   // namespace f4m_141627df0

// @f4 0x141627ee0
// `anonymous namespace'::FindRootRagdollBoneChain   bshkbanimationgraph.cpp:401
namespace f4m_141627ef0 {
// Layout of the Havok 2014 skeleton and skeleton mapper (only the used fields are named).
class hkaSkeleton
{
public:
    char pad00[0x18];
    hkArray<short, hkContainerHeapAllocator> m_parentIndices; // 0x18
};

struct hkaSkeletonMapperData
{
    struct SimpleMapping
    {
        short m_boneA;
        short m_boneB;
        __m128 m_aFromBTransform[3];
    };

    const hkaSkeleton* m_skeletonA;                                      // 0x00
    const hkaSkeleton* m_skeletonB;                                      // 0x08
    char pad10[0x30];
    hkArray<SimpleMapping, hkContainerHeapAllocator> m_simpleMappings;   // 0x40
};

class hkaSkeletonMapper
{
public:
    char pad00[0x10];
    hkaSkeletonMapperData m_mapping; // 0x10
};

namespace BShkbUtils
{
    bool GetRootIndex(const hkaSkeleton& arSkeleton, short& arRootIdx);
}

class hkaSkeletonUtils
{
public:
    static hkBool getBoneChain(const hkaSkeleton& arSkeleton, short asStart, short asEnd,
                               hkArray<short, hkContainerHeapAllocator>& arBoneChain);
};

// Returns the bone that the first matching simple mapping assigns to asBone, or -1.
static inline short FindMappedBone(const hkaSkeletonMapperData& arData, short asBone)
{
    short sResult = -1;
    for (int i = 0; i < arData.m_simpleMappings.getSize() && sResult == -1; ++i)
    {
        if (arData.m_simpleMappings[i].m_boneA == asBone)
            sResult = arData.m_simpleMappings[i].m_boneB;
    }
    return sResult;
}

namespace
{
    // src: PC_PDB_2019 0x141627ef0
    bool FindRootRagdollBoneChain(const hkaSkeletonMapper& arRagdollToAnimMapper,
                                  hkArray<short, hkContainerHeapAllocator>& arBoneChainOutA)
    {
        short sragdollRootIdx = -1;
        short sAnimBone = -1;
        const hkaSkeletonMapperData& data = arRagdollToAnimMapper.m_mapping;
        if (!data.m_skeletonA || !data.m_skeletonB)
            return false;
        if (!BShkbUtils::GetRootIndex(*data.m_skeletonA, sragdollRootIdx) || sragdollRootIdx == -1)
            return false;
        sAnimBone = FindMappedBone(data, sragdollRootIdx);
        if (sAnimBone == -1)
            return false;
        const hkaSkeleton* pAnim = data.m_skeletonB;
        short sRoot = sAnimBone;
        for (short sParent = pAnim->m_parentIndices[sAnimBone]; sParent != -1; sParent = pAnim->m_parentIndices[sParent])
        {
            sRoot = sParent;
        }
        // Q14: explicit true/false returns instead of returning the hkBool conversion directly.
        if (hkaSkeletonUtils::getBoneChain(*pAnim, sRoot, sAnimBone, arBoneChainOutA))
            return true;
        return false;
    }
}
}   // namespace f4m_141627ef0

// @f4 0x141627ff0
// `anonymous namespace'::SetRagdollInterfaceOnCharacter   bshkbanimationgraph.cpp:478
namespace f4m_141628000 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern __declspec(thread) char bhkAutoWorldMark_UseEmptyMarks;       // thread already holds the world lock

void hknpBSWorld_markForWrite(void* target) throw();   // lock for read
void hknpBSWorld_unmarkForWrite(void* target) throw();   // unlock read
void hknpBSWorld_unmarkForRead(void* target) throw();   // unlock write

struct ScopedMemoryContext_141628000
{
    explicit ScopedMemoryContext_141628000(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141628000() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct World_141628000
{
    char pad00[0x18];
    void* lock;                 // 0x18
};

struct Cell_141628000
{
    char pad00[0x18];
    World_141628000* world;     // 0x18
};

// Holds the world lock for reading unless this thread already holds it.
struct WorldLock_141628000
{
    void* target;
    int mode;

    explicit WorldLock_141628000(Cell_141628000* cell) throw()
    {
        target = 0;
        mode = 2;
        if (cell)
        {
            World_141628000* world = cell->world;
            if (world)
            {
                void* lock = world->lock;
                if (!bhkAutoWorldMark_UseEmptyMarks && lock)
                {
                    hknpBSWorld_markForWrite(lock);
                    target = lock;
                    mode = 1;
                }
            }
        }
    }

    ~WorldLock_141628000() throw()
    {
        if (target)
        {
            if (mode == 0)
                hknpBSWorld_unmarkForRead(target);
            else
                hknpBSWorld_unmarkForWrite(target);
        }
    }
};

Cell_141628000* BSRagdollUtils_GetNPRagdollInterface(void* object) throw();

struct Owner_141628000
{
    char pad00[0x48];
    void* object;               // 0x48

    void hkbCharacter_setRagdollInterface(void* arg) throw();
    void SetRagdollInterfaceOnCharacter_f(void* arg);
};

void Owner_141628000::SetRagdollInterfaceOnCharacter_f(void* arg)
{
    Cell_141628000* cell = BSRagdollUtils_GetNPRagdollInterface(object);
    WorldLock_141628000 lock(cell);
    ScopedMemoryContext_141628000 context(0x73);
    hkbCharacter_setRagdollInterface(arg);
}
}   // namespace f4m_141628000

// @f4 0x1416280d0
// `anonymous namespace'::WriteSavedHavokVectorData   bshkbanimationgraph.cpp:492
namespace f4m_1416280e0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 16-byte value block
struct Block_1416280e0 {
    char data[16];
};

class Object_1416280e0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void* Slot04(const Block_1416280e0* block);
};

// src: CRT import (memcpy_s); copies the value into a local block and hands it to vtable slot 4. Name unknown.
void* WriteSavedHavokVectorData_f(Object_1416280e0* object, const void* value)
{
    Block_1416280e0 block;
    memcpy_s(&block, 16, value, 16);
    return object->Slot04(&block);
}
}   // namespace f4m_1416280e0

// @f4 0x141628110
// `anonymous namespace'::ReadSavedHavokVectorData   bshkbanimationgraph.cpp:502
namespace f4m_141628120 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 16-byte value block
struct Block_141628120 {
    char data[16];
};

class Object_141628120 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05(Block_141628120* block);
};

// src: CRT import (memcpy_s); reads the value through vtable slot 5 into a local block and copies it out. Name unknown.
int ReadSavedHavokVectorData_f(Object_141628120* object, void* result)
{
    Block_141628120 block;
    object->Slot05(&block);
    return memcpy_s(result, 16, &block, 16);
}
}   // namespace f4m_141628120

// @f4 0x141628150
// `anonymous namespace'::WriteSavedHavokQuaternionData   bshkbanimationgraph.cpp:512
namespace f4m_141628160 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 16-byte value block
struct Block_141628160 {
    char data[16];
};

class Object_141628160 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* Slot03(const Block_141628160* block);
};

// src: CRT import (memcpy_s); copies the value into a local block and hands it to vtable slot 3. Name unknown.
void* WriteSavedHavokQuaternionData_f(Object_141628160* object, const void* value)
{
    Block_141628160 block;
    memcpy_s(&block, 16, value, 16);
    return object->Slot03(&block);
}
}   // namespace f4m_141628160

// @f4 0x141628190
// `anonymous namespace'::ReadSavedHavokQuaternionData   bshkbanimationgraph.cpp:522
namespace f4m_1416281a0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 16-byte value block
struct Block_1416281a0 {
    char data[16];
};

class Object_1416281a0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04(Block_1416281a0* block);
};

// src: CRT import (memcpy_s); reads the value through vtable slot 4 into a local block and copies it out. Name unknown.
int ReadSavedHavokQuaternionData_f(Object_1416281a0* object, void* result)
{
    Block_1416281a0 block;
    object->Slot04(&block);
    return memcpy_s(result, 16, &block, 16);
}
}   // namespace f4m_1416281a0

// @f4 0x1416281d0
// `anonymous namespace'::WriteSavedHavokQsTransformData   bshkbanimationgraph.cpp:532
namespace f4m_1416281e0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 48-byte value block
struct Block_1416281e0 {
    char data[48];
};

class Object_1416281e0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void* Slot02(const Block_1416281e0* block);
};

// src: CRT import (memcpy_s); copies the value into a local block and hands it to vtable slot 2. Name unknown.
void* WriteSavedHavokQsTransformData_f(Object_1416281e0* object, const void* value)
{
    Block_1416281e0 block;
    memcpy_s(&block, 48, value, 48);
    return object->Slot02(&block);
}
}   // namespace f4m_1416281e0

// @f4 0x141628210
// `anonymous namespace'::ReadSavedHavokQsTransformData   bshkbanimationgraph.cpp:542
namespace f4m_141628220 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 48-byte value block
struct Block_141628220 {
    char data[48];
};

class Object_141628220 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03(Block_141628220* block);
};

// src: CRT import (memcpy_s); reads the value through vtable slot 3 into a local block and copies it out. Name unknown.
int ReadSavedHavokQsTransformData_f(Object_141628220* object, void* result)
{
    Block_141628220 block;
    object->Slot03(&block);
    return memcpy_s(result, 48, &block, 48);
}
}   // namespace f4m_141628220

// @f4 0x141628250
// `anonymous namespace'::WriteSavedLookAtModifierBoneData   bshkbanimationgraph.cpp:552
namespace f4m_141628260 {
struct hkVector4
{
    float x;
    float y;
    float z;
    float w;
};

typedef hkVector4 hkQuaternion;

struct hkMatrix3
{
    float m00;
    float m01;
    float m02;
    float m03;
    float m10;
    float m11;
    float m12;
    float m13;
    float m20;
    float m21;
    float m22;
    float m23;
};

struct SavedLookAtModifierBoneData
{
    hkVector4 translation;       // 0x00
    hkQuaternion rotation;       // 0x10
    float f20;                   // 0x20
    float f24;                   // 0x24
    float f28;                   // 0x28
    hkMatrix3 matrix0;           // 0x2c
    hkMatrix3 matrix1;           // 0x5c
    float f8c;                   // 0x8c
    float f90;                   // 0x90
    hkMatrix3 matrix2;           // 0x94
    hkMatrix3 matrix3;           // 0xc4
    float fF4;                   // 0xf4
    float fF8;                   // 0xf8
};

struct IAnimationStreamWrite
{
    virtual void WriteBool(bool value) = 0;                                // 0x00
    virtual void WriteInt32(int32_t value) = 0;                            // 0x08
    virtual void WriteMatrix3(const hkMatrix3& value) = 0;                 // 0x10
    virtual void WriteQuaternion(const hkQuaternion& value) = 0;           // 0x18
    virtual void WriteVector4(const hkVector4& value) = 0;                 // 0x20
    virtual void WriteUnknown(const void* value) = 0;                      // 0x28
    virtual void WriteFloat(const float& value) = 0;                       // 0x30
};

// src: PC_PDB_2019 0x141628260
void WriteSavedLookAtModifierBoneData(IAnimationStreamWrite& arWriteTo, const SavedLookAtModifierBoneData& arBoneDataC)
{
    {
        hkVector4 vec;
        hkMatrix3 mat;

        memcpy_s(&vec, sizeof(vec), &arBoneDataC.translation, sizeof(vec));
        arWriteTo.WriteVector4(vec);

        memcpy_s(&vec, sizeof(vec), &arBoneDataC.rotation, sizeof(vec));
        arWriteTo.WriteQuaternion(vec);

        arWriteTo.WriteFloat(arBoneDataC.f20);
        arWriteTo.WriteFloat(arBoneDataC.f24);
        arWriteTo.WriteFloat(arBoneDataC.f28);

        memcpy_s(&mat, sizeof(mat), &arBoneDataC.matrix0, sizeof(mat));
        arWriteTo.WriteMatrix3(mat);

        memcpy_s(&mat, sizeof(mat), &arBoneDataC.matrix1, sizeof(mat));
        arWriteTo.WriteMatrix3(mat);

        arWriteTo.WriteFloat(arBoneDataC.f8c);
        arWriteTo.WriteFloat(arBoneDataC.f90);

        memcpy_s(&mat, sizeof(mat), &arBoneDataC.matrix2, sizeof(mat));
        arWriteTo.WriteMatrix3(mat);

        memcpy_s(&mat, sizeof(mat), &arBoneDataC.matrix3, sizeof(mat));
        arWriteTo.WriteMatrix3(mat);
    }

    arWriteTo.WriteFloat(arBoneDataC.fF4);
    arWriteTo.WriteFloat(arBoneDataC.fF8);
}
}   // namespace f4m_141628260

// @f4 0x1416283c0
// `anonymous namespace'::ReadSavedLookAtModifierBoneData   bshkbanimationgraph.cpp:572
namespace f4m_1416283d0 {
class Stream_FUN_1416283d0
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void ReadMatrix(void *out);
    virtual void ReadVector4(void *out);
    virtual void ReadQuaternion(void *out);
    virtual void Unk_06();
    virtual void ReadFloat(void *out);
};

struct Quad_FUN_1416283d0 { uint8_t bytes[16]; };
struct Mat_FUN_1416283d0 { uint8_t bytes[48]; };

inline void ReadQuat(Stream_FUN_1416283d0 *s, uint8_t *dst)
{
    Quad_FUN_1416283d0 tmp;
    s->ReadQuaternion(&tmp);
    memcpy_s(dst, sizeof(tmp), &tmp, sizeof(tmp));
}

inline void ReadVec(Stream_FUN_1416283d0 *s, uint8_t *dst)
{
    Quad_FUN_1416283d0 tmp;
    s->ReadVector4(&tmp);
    memcpy_s(dst, sizeof(tmp), &tmp, sizeof(tmp));
}

inline void ReadMat(Stream_FUN_1416283d0 *s, uint8_t *dst)
{
    Mat_FUN_1416283d0 tmp;
    s->ReadMatrix(&tmp);
    memcpy_s(dst, sizeof(tmp), &tmp, sizeof(tmp));
}

void ReadSavedLookAtModifierBoneData_f(Stream_FUN_1416283d0 *a1, uint8_t *a2)
{
    ReadQuat(a1, a2);
    ReadVec(a1, a2 + 0x10);
    a1->ReadFloat(a2 + 0x20);
    a1->ReadFloat(a2 + 0x24);
    a1->ReadFloat(a2 + 0x28);
    ReadMat(a1, a2 + 0x2c);
    ReadMat(a1, a2 + 0x5c);
    a1->ReadFloat(a2 + 0x8c);
    a1->ReadFloat(a2 + 0x90);
    ReadMat(a1, a2 + 0x94);
    ReadMat(a1, a2 + 0xc4);
    a1->ReadFloat(a2 + 0xf4);
    a1->ReadFloat(a2 + 0xf8);
}
}   // namespace f4m_1416283d0

// @f4 0x141628530
// `anonymous namespace'::AssignBoneWeights   bshkbanimationgraph.cpp:1198
namespace f4m_141628540 {
// The owner.  src: reasoned name
struct Self
{
    char* m_p0;  // 0x00
};

// Fills the indexed 32-bit run with the value's bits.
// src: reasoned name
void AssignBoneWeights_f(Self* self, float value, int count)
{
    char* base = self->m_p0;
    long long row = *(short*)(base + 0x32);
    long long col = *(short*)(base + 0x34);
    int* p = (int*)(base + row * 0x30 + col);

    for (int i = 0; i < count; ++i)
        p[i] = *(int*)&value;
}
}   // namespace f4m_141628540

// @f4 0x1416296b0
// <lambda_e1b71fb1cdf27b100deba815625fcc16>::operator()   bshkbanimationgraph.cpp:1973
namespace f4m_1416296c0 {
// Find functor: when the item's object at +0x20 is of the RTTI type bhkRagdollSystem_ms_RTTI (or derived from it), stores the
// object in the result slot; returns whether a result has been found.

struct NiRTTI
{
	const char* name;      // 00
	const NiRTTI* base;    // 08
};

extern NiRTTI bhkRagdollSystem_ms_RTTI;

class NiObject
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual const NiRTTI* GetRTTI();  // 10
};

struct Item1416296c0
{
	uint64_t unk00;    // 00
	uint64_t unk08;    // 08
	uint64_t unk10;    // 10
	uint64_t unk18;    // 18
	NiObject* object;  // 20
};

struct FindObjectFunctor
{
	bool lambda_e1b71fb1_op_call(Item1416296c0* a_item);

	NiObject** result;  // 00
};

bool FindObjectFunctor::lambda_e1b71fb1_op_call(Item1416296c0* a_item)
{
	NiObject* object = a_item->object;
	if (object) {
		for (const NiRTTI* rtti = object->GetRTTI(); rtti; rtti = rtti->base) {
			if (rtti == &bhkRagdollSystem_ms_RTTI) {
				*result = a_item->object;
				break;
			}
		}
	}
	return *result != 0;
}
}   // namespace f4m_1416296c0

// @f4 0x14162a3a0
// BSTObjectArena<LoadedBehavior,BSTObjectArenaScrapAlloc,32>::CopyTo<BSTSmallArrayHeapAllocator<8> >   bstobjectarena.h:259
namespace f4m_14162a3b0 {
class hkbBehaviorGraph;

template <class T>
struct BSTSmartPointerHavokRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>; operator= is out of line, 0x1416391f0)
template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS);

    T* pPtr;
};

// src: PC_PDB_2019 (LoadedBehavior: the loaded behavior graph)
struct LoadedBehavior
{
    BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount> spBehaviorGraph;
};

struct BSTObjectArenaScrapAlloc
{
    void* pAllocator;
};

// A heap allocator with a local buffer of N bytes, used until the array outgrows it (top bit of the size).
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return (uiAllocSize & 0x80000000) ? static_cast<void*>(cLocalBuffer) : pHeapBuffer; }
    uint32_t QAllocSize() const { return uiAllocSize & 0x7FFFFFFF; }

    uint32_t uiAllocSize;
    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    // Grows the buffer to hold auiCount items.
    bool Reserve(uint32_t auiCount)
    {
        const uint32_t uiCapacity = this->QAllocSize();
        return uiCapacity >= auiCount || BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), uiCapacity, auiCount, sizeof(T));
    }
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T aItems[N];
        Page* pNext;
    };

    class const_iterator
    {
    public:
        const_iterator(const T* apCurrent, const Page* apPage) : pCurrent(apCurrent), pPage(apPage) {}
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const_iterator& operator++()
        {
            const T* pPageEnd = pPage->aItems + N;
            ++pCurrent;
            if (pCurrent >= pPageEnd) {
                pPage = pPage->pNext;
                if (pPage)
                    pCurrent = pPage->aItems;
            }
            return *this;
        }
        const T& operator*() const { return *pCurrent; }
        const T* pCurrent;
        const Page* pPage;
    };

    const_iterator end() const
    {
        const T* p = reinterpret_cast<const T*>(pCurrAddPos);
        if (pCurr) {
            if (p >= pCurr->aItems + N && pCurr->pNext)
                p = pCurr->pNext->aItems;
        }
        return const_iterator(p, 0);
    }

    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? reinterpret_cast<const T*>(pCurrHeadPos) : 0, pHead);
    }

    template <class A>
    bool CopyTo(BSTArray<T, A>& arDestArray) const;

    Page* pHead;          // +08
    Page** ppTail;        // +10
    Page* pCurr;          // +18
    Page* pAvail;         // +20
    char* pCurrAddPos;    // +28
    char* pCurrHeadPos;   // +30
    unsigned int Size;    // +38
};

// src: PC_PDB_2019 0x14162a3b0
template <>
template <>
bool BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::CopyTo<BSTSmallArrayHeapAllocator<8> >(BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= Size)
    {
        uint32_t uiIndex = 0;
        for (const_iterator kIter = begin(), kEnd = end(); kIter != kEnd; ++kIter)
            arDestArray[uiIndex++] = *kIter;
        arDestArray.SetSize(Size);
        bResult = true;
    }
    else if (arDestArray.Reserve(Size))
    {
        uint32_t uiIndex = 0;
        const uint32_t uiDestSize = arDestArray.size;
        for (const_iterator kIter = begin(), kEnd = end(); kIter != kEnd; ++kIter)
        {
            if (uiIndex < uiDestSize)
                arDestArray[uiIndex++] = *kIter;
            else
                arDestArray.Add(*kIter);
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_14162a3b0

// @f4 0x14162a5f0
// Find<BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>,`anonymous namespace'::iStateComparison,BSTSmallArrayHeapAllocator<24>,BSTTuple<int,BShkbAnimationGraph::PushediStateInfo> >   bstarrayalg.h:197
namespace f4m_14162a600 {
namespace BShkbAnimationGraph {
struct PushediStateInfo {
    uint64_t state;
    uint32_t priority;
    uint32_t pad10;
};
}

struct BSTTupleIntPushediStateInfo {
    int First;
    uint8_t pad04[4];
    BShkbAnimationGraph::PushediStateInfo Second;
};

namespace {
struct iStateComparison {
};
}

struct StateInfoArray {
    uint32_t capacityAndFlags;   // 0x00
    uint32_t pad04;              // 0x04
    uint8_t data[8];             // 0x08
    uint32_t pad10[4];           // 0x10
    uint32_t size;               // 0x20
    uint32_t pad24;              // 0x24
};

// src: PC_PDB_2019 0x14162a600
unsigned int Find(StateInfoArray const& arArray, BSTTupleIntPushediStateInfo const& arValue, unsigned int aiStartIndex, iStateComparison const& arFunctor)
{
    unsigned int result = 0xffffffffu;
    for (unsigned int index = aiStartIndex; index < arArray.size && result == 0xffffffffu; ++index) {
        BSTTupleIntPushediStateInfo* entries = (arArray.capacityAndFlags & 0x80000000u) ? (BSTTupleIntPushediStateInfo*)((uint8_t*)&arArray + 8) : *(BSTTupleIntPushediStateInfo**)((uint8_t*)&arArray + 8);
        const BSTTupleIntPushediStateInfo& item = entries[index];
        if (item.First == arValue.First && item.Second.priority == arValue.Second.priority && item.Second.state == arValue.Second.state)
            result = index;
    }
    return result;
}
}   // namespace f4m_14162a600

// @f4 0x14162a7d0
// FindFirstGreaterEqualSorted<BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>,`anonymous namespace'::iStateReverseSortingFunctor,BSTSmallArrayHeapAllocator<24>,BSTTuple<int,BShkbAnimationGraph::Push   bstarrayalg.inl:262
namespace f4m_14162a7e0 {
struct PushediStateInfo
{
    uint64_t stateData[2];
};

struct StateTuple
{
    int First;
    PushediStateInfo Second;
};

template <unsigned Bytes>
class BSTSmallArrayHeapAllocator
{
protected:
    const void* GetData() const
    {
        return capacityAndFlags & 0x80000000u ? inlineStorage : data;
    }

private:
    uint32_t capacityAndFlags;
    union
    {
        uint8_t inlineStorage[Bytes];
        void* data;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(this->GetData())[index];
    }
};

struct iStateReverseSortingFunctor
{
    int operator()(const StateTuple& left, const StateTuple& right) const
    {
        if (left.First < right.First)
            return 1;
        if (right.First >= left.First)
            return 0;
        return -1;
    }
};

unsigned int FindFirstGreaterEqualSorted_f(
    const BSTArray<StateTuple, BSTSmallArrayHeapAllocator<24> >& array,
    const StateTuple& value, const iStateReverseSortingFunctor& compare)
{
    unsigned int found = 0xffffffffu;
    if (array.size == 0) {
        found = 0;
    } else {
        int low = 0;
        int high = static_cast<int>(array.size) - 1;
        while (low <= high && found == 0xffffffffu) {
            const int middle = low + ((high - low) >> 1);
            const int result = compare(value, array[middle]);
            if (result < 0)
                high = middle - 1;
            else if (result > 0)
                low = middle + 1;
            else
                found = static_cast<unsigned int>(middle);
        }
        if (found == 0xffffffffu)
            found = static_cast<unsigned int>(low);
    }
    return found;
}
}   // namespace f4m_14162a7e0

// @f4 0x14162a860
// FindFirstGreaterEqualSorted<BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>,`anonymous namespace'::iStateReverseSortingFunctor,BSTSmallArrayHeapAllocator<24>,BSTTuple<int,BShkbAnimationGraph::Push   bstarrayalg.inl:210
namespace f4m_14162a870 {
// src: PC_PDB_2019 0x14162a870
// Binary search (FindFirstGreaterEqualSorted) over a reverse-sorted small array of iState entries.

struct PushediStateInfo
{
    uint64_t field00;
    uint64_t field08;
};

struct StateTuple
{
    int First;
    int pad04;
    PushediStateInfo Second;
};

struct SmallStateArray
{
    uint32_t uiCapacityAndFlags;
    uint32_t pad04;
    union
    {
        StateTuple* pHeap;
        uint8_t kLocal[24];
    };
    uint32_t uiSize;

    const StateTuple* GetData() const
    {
        return (uiCapacityAndFlags & 0x80000000u)
            ? reinterpret_cast<const StateTuple*>(kLocal)
            : pHeap;
    }

    const StateTuple& operator[](uint32_t i) const
    {
        return GetData()[i];
    }
};

struct iStateReverseSortingFunctor
{
    int operator()(const StateTuple& a, const StateTuple& b) const
    {
        if (a.First < b.First)
            return 1;
        if (b.First >= a.First)
            return 0;
        return -1;
    }
};

unsigned int FindFirstGreaterEqualSorted_2(const SmallStateArray& arArray, const StateTuple& arValue, const iStateReverseSortingFunctor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iFound = -1;
    int iLow = 0;
    if (arArray.uiSize == 0) {
        iFound = iLow;
    } else {
        int iHigh = static_cast<int>(arArray.uiSize) - 1;
        while (iLow <= iHigh && iFound == -1) {
            const int iMid = iLow + ((iHigh - iLow) >> 1);
            const int iCmp = arFunctor(arValue, arArray[iMid]);
            if (iCmp < 0)
                iHigh = iMid - 1;
            else if (iCmp > 0)
                iLow = iMid + 1;
            else {
                iFound = iMid;
                arbFoundExact = true;
            }
        }
        if (iFound == -1)
            iFound = iLow;
    }
    return iFound;
}
}   // namespace f4m_14162a870

// @f4 0x14162a930
// BSTArray<BShkNonTransformController *,BSTArrayHeapAllocator>::ForEach<NonTransControllerSyncFunctor>   bstarray.h:676
namespace f4m_14162a940 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

class hkbGeneratorOutput;

// A controller that runs outside the bone transforms.  src: PC_PDB_2019 (class name).  Reasoned virtual functions.
class BShkNonTransformController {
public:
    virtual ~BShkNonTransformController();
    virtual void Reset();
    virtual void SyncOutput(hkbGeneratorOutput& arOutput);
};

// src: PC_PDB_2019 (class and field names)
class NonTransControllerSyncFunctor {
public:
    BSContainer::ForEachResult operator()(BShkNonTransformController* apController)
    {
        if (apController) {
            apController->SyncOutput(rOutput);
        }
        return BSContainer::Continue;
    }

    hkbGeneratorOutput& rOutput;
};

// src: PC_PDB_2019 0x14162a940
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator>::ForEach(NonTransControllerSyncFunctor&);
}   // namespace f4m_14162a940

// @f4 0x14162a990
// BSTArray<BShkNonTransformController *,BSTArrayHeapAllocator>::ForEach<NonTransControllerTargetFinder>   bstarray.h:676
namespace f4m_14162a9a0 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

class NiAVObject;

// src: Havok SDK (class and member names).  Only the float slot names are used here.
class hkaSkeleton {
public:
    hkUint8 m_unk00[0x58];
    hkArray<const char*> m_floatSlots;   // hkStringPtr: one tagged char pointer each
};

// A controller that runs outside the bone transforms.  src: PC_PDB_2019 (class and member names).  Reasoned fields.
class BShkNonTransformController {
public:
    // What a controller is built from: the float slot name it drives and the scene root.
    class ConstructionInfo {
    public:
        struct Target {
            uint8_t unk00[0x4c];
        };

        const char* const* pSlotName;
        NiAVObject* pRoot;
        uint8_t unk10[0x54 - 0x10];
        Target kTarget;

    protected:
        friend class NonTransControllerTargetFinder;
        void ParseName();
    };

    virtual ~BShkNonTransformController();
    virtual void Reset();
    virtual void SyncOutput(void* apOutput);
    virtual void FindTarget(ConstructionInfo::Target& arTarget, NiAVObject* apRoot);

    int iFloatSlot;
};

// src: PC_PDB_2019 (class and field names)
class NonTransControllerTargetFinder {
public:
    BSContainer::ForEachResult operator()(BShkNonTransformController* apController)
    {
        if (apController && static_cast<unsigned int>(apController->iFloatSlot) < uiFloatSlots) {
            BShkNonTransformController::ConstructionInfo kInfo;
            kInfo.pSlotName = &pSkeleton->m_floatSlots[apController->iFloatSlot];
            kInfo.ParseName();
            kInfo.pRoot = pRoot;
            apController->FindTarget(kInfo.kTarget, kInfo.pRoot);
        }
        return BSContainer::Continue;
    }

    hkRefPtr<const hkaSkeleton> pSkeleton;
    NiAVObject* pRoot;
    unsigned int uiFloatSlots;
};

// src: PC_PDB_2019 0x14162a9a0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator>::ForEach(NonTransControllerTargetFinder&);
}   // namespace f4m_14162a9a0

// @f4 0x14162ab90
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStr   bstscattertable.h:1520
namespace f4m_14162aba0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A hash table: variable names to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class VariableTable {
public:
    struct Entry {
        BSFixedString key;
        int32_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<`anonymous_namespace'::SaveVariablesFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_2(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// Saves each variable.  src: modding community (Buffout 4 PDB, name)
struct SaveVariablesFunctor {
    // SaveVariablesFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult SaveVariablesFunctor_op_call(BSFixedString& key, int32_t value);

    BSContainer::ForEachResult operator()(BSFixedString& key, int32_t& value) { return SaveVariablesFunctor_op_call(key, value); }
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void VariableTable::BSTScatterTableBase_ForEachImpl_2<SaveVariablesFunctor>(SaveVariablesFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_14162aba0

// @f4 0x14162ae90
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedLookAtModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:342
namespace f4m_14162aea0 {
struct TextPart;
void BSTArray_CopyTo(const TextPart* source, TextPart* destination) throw();

// A part of a value that is copied by the engine's own code.
struct TextPart {
    TextPart& operator=(const TextPart& other) throw()
    {
        BSTArray_CopyTo(&other, this);
        return *this;
    }

    uint64_t storage[4];
};

// What the table stores for a key.
struct TableValue {
    uint8_t flag0;
    uint8_t flag1;
    uint8_t flag2;
    uint32_t number;
    uint8_t flag3;
    TextPart first;
    TextPart second;
};

// A slot of the table: the key, the value and the chain link (null while the slot is free).
struct TableEntry {
    uint64_t key;
    TableValue value;
    TableEntry* next;
};

// The bookkeeping of a scatter table.  src: modding community (BSTScatterTable field names)
struct ScatterTableState {
    TableEntry* Find(TableEntry* entries, uint32_t hash, const uint64_t& key) const throw()
    {
        TableEntry* found = 0;
        if (entries) {
            TableEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    bool BSTScatterTableKernel_GetAt(TableEntry* entries, uint32_t hash, const uint64_t& key, TableValue* value) const throw();

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    TableEntry* sentinel;
};

// Looks the key up and copies its value out; false when the key is not in the table.
bool ScatterTableState::BSTScatterTableKernel_GetAt(TableEntry* entries, uint32_t hash, const uint64_t& key, TableValue* value) const throw()
{
    TableEntry* found = Find(entries, hash, key);
    bool present = found != 0;
    if (present) {
        *value = found->value;
    }
    return present;
}
}   // namespace f4m_14162aea0

// @f4 0x14162b320
// BShkbAnimationGraph::GetQuadVariableImplHelper<hkQuaternionf>   bshkbanimationgraph.cpp:3170
namespace f4m_14162b330 {
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed) throw();

struct Entry_14162b330
{
    uint64_t key;                     // 0x00
    int value;                        // 0x08
    uint32_t pad0c;
    Entry_14162b330* next;            // 0x10
};

struct Table_14162b330
{
    char pad00[0x4];
    uint32_t capacity;                // 0x04
    char pad08[0x8];
    Entry_14162b330* sentinel;        // 0x10
    uint64_t pad18;
    Entry_14162b330* entries;         // 0x20
};

inline Entry_14162b330* Find_14162b330(Table_14162b330* table, Entry_14162b330* entries, uint32_t hash, const uint64_t* key)
{
    Entry_14162b330* result = 0;
    if (entries)
    {
        Entry_14162b330* entry = &entries[hash & (table->capacity - 1)];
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

struct IndexData_14162b330
{
    char pad00[0x10];
    int* indices;                     // 0x10
    int count;                        // 0x18
    int pad1c;
    __m128* values;                   // 0x20
};

struct Data_14162b330
{
    char pad00[0x80];
    Table_14162b330 table;            // 0x80
};

IndexData_14162b330* BShkbUtils_GetCurrentVariableSetFromGraph(void* source) throw();

struct Owner_14162b330
{
    char pad000[0x370];
    Data_14162b330* data;             // 0x370
    void* source;                     // 0x378

    bool BShkbAnimationGraph_GetQuadVariableImplHelper_2(const uint64_t* key, __m128* out);
};

bool Owner_14162b330::BShkbAnimationGraph_GetQuadVariableImplHelper_2(const uint64_t* key, __m128* out)
{
    IndexData_14162b330* indexData = BShkbUtils_GetCurrentVariableSetFromGraph(source);
    if (indexData)
    {
        Table_14162b330* table = &data->table;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, *key, 0);
        Entry_14162b330* found = Find_14162b330(table, table->entries, hash, key);
        int index = 0;
        bool ok = found != 0;
        if (ok)
            index = found->value;
        if (ok && index >= 0 && index < indexData->count)
        {
            *out = indexData->values[indexData->indices[index]];
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14162b330

// @f4 0x14162b410
// BShkbAnimationGraph::GetQuadVariableImplHelper<hkVector4f>   bshkbanimationgraph.cpp:3170
namespace f4m_14162b420 {
class BSFixedString
{
public:
    const char* data;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned __int64, unsigned int); }

class hkbBehaviorGraph;
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<int> words;
    hkArray<hkVector4f> quads;
};
namespace BShkbUtils { hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph*); }

namespace BShkbHkxDB {
struct VariableEntry
{
    const char* name;
    int index;
    VariableEntry* next;
};
class ProjectDBData
{
public:
    unsigned char state[0x84];
    unsigned int capacity;
    unsigned char tableState[8];
    VariableEntry* sentinel;
    unsigned char allocator[8];
    VariableEntry* entries;


};
}

class BShkbAnimationGraph
{
public:
    template<class T> bool GetQuadVariableImplHelper(const BSFixedString& arVarName, T& arVal) const;
private:
    unsigned char state[0x370];
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;
};

// src: PC_PDB_2019 0x14162b420
template<> bool BShkbAnimationGraph::GetQuadVariableImplHelper<hkVector4f>(const BSFixedString& arVarName, hkVector4f& arVal) const
{
    hkbVariableValueSet* set = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph.val());
    if (!set) return false;
    typedef BShkbHkxDB::VariableEntry Entry;
    BShkbHkxDB::ProjectDBData* db = pProjectDBData;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uintptr_t>(arVarName.data), 0);
    Entry* found = 0;
    if (db->entries)
    {
        Entry* it = db->entries + (hash & (db->capacity - 1));
        if (it && it->next)
        {
            do
            {
                if (it->name == arVarName.data) { found = it; break; }
                it = it->next;
            } while (it && it != db->sentinel);
        }
    }
    bool ok = found != 0;
    int index;
    if (ok) index = found->index;
    if (!ok) return false;
    if (index < 0 || index >= set->words.getSize()) return false;
    arVal = set->quads[set->words[index]];
    return true;
}
}   // namespace f4m_14162b420

// @f4 0x14162b510
// BShkbAnimationGraph::GetWordVariableImplHelper<int>   bshkbanimationgraph.cpp:3153
namespace f4m_14162b520 {
class BSFixedString
{
public:
    const char* data;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned __int64, unsigned int); }

class hkbBehaviorGraph;
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<int> words;
};
namespace BShkbUtils { hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph*); }

namespace BShkbHkxDB {
struct VariableEntry
{
    const char* name;
    int index;
    VariableEntry* next;
};
class ProjectDBData
{
public:
    unsigned char state[0x84];
    unsigned int capacity;
    unsigned char tableState[8];
    VariableEntry* sentinel;
    unsigned char allocator[8];
    VariableEntry* entries;


};
}

class BShkbAnimationGraph
{
public:
    template<class T> bool GetWordVariableImplHelper(const BSFixedString& arVarName, T& arVal) const;
private:
    unsigned char state[0x370];
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;
};

// src: PC_PDB_2019 0x14162b520
template<> bool BShkbAnimationGraph::GetWordVariableImplHelper<int>(const BSFixedString& arVarName, int& arVal) const
{
    hkbVariableValueSet* set = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph.val());
    if (!set) return false;
    typedef BShkbHkxDB::VariableEntry Entry;
    BShkbHkxDB::ProjectDBData* db = pProjectDBData;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uintptr_t>(arVarName.data), 0);
    Entry* found = 0;
    if (db->entries)
    {
        Entry* it = db->entries + (hash & (db->capacity - 1));
        if (it && it->next)
        {
            do
            {
                if (it->name == arVarName.data) { found = it; break; }
                it = it->next;
            } while (it && it != db->sentinel);
        }
    }
    bool ok = found != 0;
    int index;
    if (ok) index = found->index;
    if (!ok) return false;
    if (index < 0 || index >= set->words.getSize()) return false;
    arVal = set->words[index];
    return true;
}
}   // namespace f4m_14162b520

// @f4 0x14162b5f0
// BShkbAnimationGraph::GetWordVariableImplHelper<float>   bshkbanimationgraph.cpp:3153
namespace f4m_14162b600 {
class BSFixedString
{
public:
    const char* data;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned __int64, unsigned int); }

class hkbBehaviorGraph;
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<int> words;
};
namespace BShkbUtils { hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph*); }

namespace BShkbHkxDB {
struct VariableEntry
{
    const char* name;
    int index;
    VariableEntry* next;
};
class ProjectDBData
{
public:
    unsigned char state[0x84];
    unsigned int capacity;
    unsigned char tableState[8];
    VariableEntry* sentinel;
    unsigned char allocator[8];
    VariableEntry* entries;


};
}

class BShkbAnimationGraph
{
public:
    template<class T> bool GetWordVariableImplHelper(const BSFixedString& arVarName, T& arVal) const;
private:
    unsigned char state[0x370];
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;
};

// src: PC_PDB_2019 0x14162b600
template<> bool BShkbAnimationGraph::GetWordVariableImplHelper<float>(const BSFixedString& arVarName, float& arVal) const
{
    hkbVariableValueSet* set = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph.val());
    if (!set) return false;
    typedef BShkbHkxDB::VariableEntry Entry;
    BShkbHkxDB::ProjectDBData* db = pProjectDBData;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uintptr_t>(arVarName.data), 0);
    Entry* found = 0;
    if (db->entries)
    {
        Entry* it = db->entries + (hash & (db->capacity - 1));
        if (it && it->next)
        {
            do
            {
                if (it->name == arVarName.data) { found = it; break; }
                it = it->next;
            } while (it && it != db->sentinel);
        }
    }
    bool ok = found != 0;
    int index;
    if (ok) index = found->index;
    if (!ok) return false;
    if (index < 0 || index >= set->words.getSize()) return false;
    float real;
    memcpy(&real, &set->words[index], sizeof(real));
    arVal = real;
    return true;
}
}   // namespace f4m_14162b600

// @f4 0x14162b6d0
// BShkbAnimationGraph::GetWordVariableImplHelper<bool>   bshkbanimationgraph.cpp:3153
namespace f4m_14162b6e0 {
class BSFixedString
{
public:
    const char* data;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned __int64, unsigned int); }

class hkbBehaviorGraph;
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<int> words;
};
namespace BShkbUtils { hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph*); }

namespace BShkbHkxDB {
struct VariableEntry
{
    const char* name;
    int index;
    VariableEntry* next;
};
class ProjectDBData
{
public:
    unsigned char state[0x84];
    unsigned int capacity;
    unsigned char tableState[8];
    VariableEntry* sentinel;
    unsigned char allocator[8];
    VariableEntry* entries;


};
}

class BShkbAnimationGraph
{
public:
    template<class T> bool GetWordVariableImplHelper(const BSFixedString& arVarName, T& arVal) const;
private:
    unsigned char state[0x370];
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;
};

// src: PC_PDB_2019 0x14162b6e0
template<> bool BShkbAnimationGraph::GetWordVariableImplHelper<bool>(const BSFixedString& arVarName, bool& arVal) const
{
    hkbVariableValueSet* set = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph.val());
    if (!set) return false;
    typedef BShkbHkxDB::VariableEntry Entry;
    BShkbHkxDB::ProjectDBData* db = pProjectDBData;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uintptr_t>(arVarName.data), 0);
    Entry* found = 0;
    if (db->entries)
    {
        Entry* it = db->entries + (hash & (db->capacity - 1));
        if (it && it->next)
        {
            do
            {
                if (it->name == arVarName.data) { found = it; break; }
                it = it->next;
            } while (it && it != db->sentinel);
        }
    }
    bool ok = found != 0;
    int index;
    if (ok) index = found->index;
    if (!ok) return false;
    if (index < 0 || index >= set->words.getSize()) return false;
    arVal = set->words[index] != 0;
    return true;
}
}   // namespace f4m_14162b6e0

// @f4 0x14162b990
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::ClipGeneratorSaveData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<   bstscattertable.h:962
namespace f4m_14162b9a0 {
// src: symbol map (destructor symbol)
struct BSFixedString
{
    ~BSFixedString();
    const char* data;   // 0x00
};

// One chained hash-map slot with two string handles.  src: reasoned name
struct MapEntry_14162b9a0
{
    BSFixedString key;              // 0x00
    BSFixedString value;            // 0x08
    uint64_t unk10;
    MapEntry_14162b9a0* next;       // 0x18
};

// src: reasoned name
struct HashMap_14162b9a0
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry_14162b9a0* buckets;    // 0x20
};

typedef void (*EntryCallback_14162b9a0)(MapEntry_14162b9a0* entry, BSFixedString* value);

void ScrapHeap_Deallocate(void* allocator, void* memory);

void BSTScatterTableBase_KillTable_4(HashMap_14162b9a0* map, EntryCallback_14162b9a0 callback, bool freeBuckets)
{
    MapEntry_14162b9a0* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                    entry->value.~BSFixedString();
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            ScrapHeap_Deallocate(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_14162b9a0

// @f4 0x14162bc90
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScra   bstscattertable.h:962
namespace f4m_14162bca0 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void ScrapHeap_Deallocate(void* a, void* b);

struct Cls_14162bca0 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    void* unk18;
    void* unk20;
};

extern "C" void BSTScatterTableBase_KillTable_7(Cls_14162bca0* self, void (*callback)(void*, void*), uint8_t flag)
{
    void* rsi = self->unk20;
    if (rsi != nullptr) {
        uint32_t ebp = self->count;
        if (ebp != 0) {
            uint8_t* rbx = static_cast<uint8_t*>(rsi) + 8;
            do {
                --ebp;
                if (*reinterpret_cast<void**>(rbx + 0x10) != nullptr) {
                    callback(rsi, rbx);
                    *reinterpret_cast<void**>(rbx + 0x10) = nullptr;
                    BSFixedString_dtor(rbx);
                    BSFixedString_dtor(rsi);
                }
                rsi = static_cast<uint8_t*>(rsi) + 0x20;
                rbx += 0x20;
            } while (ebp != 0);
        }
        if (flag != 0) {
            ScrapHeap_Deallocate(self->unk18, self->unk20);
            self->count = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t eax = self->count;
    self->unk08 = eax;
    self->unk0c = eax;
}
}   // namespace f4m_14162bca0

// @f4 0x14162bdf0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedStateMachineData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<   bstscattertable.h:962
namespace f4m_14162be00 {
void BSFixedString_dtor(void** string);

// One chained hash-map slot with a string key and a script value.  src: reasoned name
struct MapEntry_14162be00
{
    void* key;                      // 0x00
    void* value;                    // 0x08
    uint64_t unk10;                 // 0x10
    uint64_t unk18;                 // 0x18
    uint64_t unk20;                 // 0x20
    MapEntry_14162be00* next;       // 0x28
};

// src: reasoned name
struct HashMap_14162be00
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry_14162be00* buckets;    // 0x20
};

typedef void (*EntryCallback_14162be00)(MapEntry_14162be00* entry, void** value);

void ScrapHeap_Deallocate(void* allocator, void* memory);

void BSTScatterTableBase_KillTable_9(HashMap_14162be00* map, EntryCallback_14162be00 callback, bool freeBuckets)
{
    MapEntry_14162be00* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                    BSFixedString_dtor(&entry->value);
                    BSFixedString_dtor(&entry->key);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            ScrapHeap_Deallocate(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_14162be00

// @f4 0x14162c3a0
// `anonymous namespace'::ReadNodeData<bool>   bshkbanimationgraph.cpp:2553
namespace f4m_14162c3b0 {
extern void BSFixedString_ctor_2(BSFixedString*);
extern void BSFixedString_ctor_3(BSFixedString*, const BSFixedString&);
extern void BSFixedString_dtor(BSFixedString*);
namespace BSCRC32 { void GenerateCRC(unsigned&, unsigned __int64, unsigned); }
extern void BSTScatterTableBase_Rehash(void *);

template<class Key, class Value>
class BSTScrapHashMap {
public:
  void *vptr;
  struct Entry {
    Key key;
    Value value;
    Entry *next;
    void Construct(const Key &newKey, const Value &newValue, Entry *following) {
      BSFixedString_ctor_3(&key, newKey);
      value = newValue;
      next = following;
    }
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline void insert(const Key &key, const Value &value) {
    unsigned secondHash;
    BSCRC32::GenerateCRC(secondHash, reinterpret_cast<uintptr_t>(key.pData), 0);
    const unsigned hash = secondHash;
    for (;;) {
      Entry *cells = entries;
      if (cells) {
        Entry *entry = cells + (size_t(hash) & (capacity - 1));
        if (!entry->next) {
          entry->Construct(key, value, sentinel);
          --freeCount;
          break;
        }
        if (updateExisting(entry, key, value))
          break;
        Entry *slot = getFree(cells);
        if (slot) {
          unsigned homeHash;
          BSCRC32::GenerateCRC(homeHash, reinterpret_cast<uintptr_t>(entry->key.pData), 0);
          Entry *home = cells + (size_t(homeHash) & (capacity - 1));
          if (entry == home) {
            slot->Construct(key, value, entry->next);
            entry->next = slot;
          } else {
            while (home->next != entry)
              home = home->next;
            memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
            home->next = slot;
            entry->Construct(key, value, sentinel);
          }
          break;
        }
      }
      BSTScatterTableBase_Rehash(&metadata);
    }
  }
  Entry *getFree(Entry *cells) {
    Entry *slot = 0;
    unsigned remaining = freeCount;
    if (remaining) {
      do {
        freeIndex = (freeIndex - 1) & (capacity - 1);
        Entry *entry = cells + freeIndex;
        if (!entry->next)
          slot = entry;
      } while (!slot);
      freeCount = remaining - 1;
    }
    return slot;
  }
  bool updateExisting(Entry *entry, const Key &key, const Value &value) {
    do {
      if (entry->key.pData == key.pData) {
        entry->value = value;
        return true;
      }
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
  __forceinline bool find(const Key &key, Value &out) const {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uintptr_t>(key.pData), 0);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key.pData == key.pData) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool exists = found != 0;
    if (exists)
      out = found->value;
    return exists;
  }
};

class IAnimationStreamRead {
public:
  virtual ~IAnimationStreamRead();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void Read(bool &);
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void ReadString(BSFixedString &);
};



namespace {
// src: PC_PDB_2019 0x14162c3b0
template<class T>
void ReadNodeData(IAnimationStreamRead &arReadFrom, BSTScrapHashMap<BSFixedString, T> &arDataMap,
                  unsigned auiNumItems) {
  BSFixedString readDataName;
  BSFixedString_ctor_2(&readDataName);
  for (unsigned i = 0; i < auiNumItems; ++i) {
    T readData;
    arReadFrom.ReadString(readDataName);
    arReadFrom.Read(readData);
    T oldValue;
    arDataMap.find(readDataName, oldValue);
    arDataMap.insert(readDataName, readData);
  }
  BSFixedString_dtor(&readDataName);
}
template void ReadNodeData<bool>(IAnimationStreamRead&, BSTScrapHashMap<BSFixedString, bool>&, unsigned);
}
}   // namespace f4m_14162c3b0

// @f4 0x14162c5f0
// RemoveFirstEqual<BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>,`anonymous namespace'::iStateComparison,BSTSmallArrayHeapAllocator<24>,BSTTuple<int,BShkbAnimationGraph::PushediStateInfo> >   bstarrayalg.h:409
namespace f4m_14162c600 {
struct Item {
    uint32_t id;
    uint32_t pad;
    uint64_t key;
    uint32_t variant;
    uint32_t pad2;
};

struct ItemList {
    uint32_t flags;
    uint32_t pad;
    union {
        Item* heap;
        Item inlineItems[1];
    };
    uint32_t count;
};

void BSTArray_Remove(ItemList* list, uint32_t index, uint32_t count);

bool RemoveFirstEqual_f(ItemList* list, const Item* wanted)
{
    uint32_t found = 0xFFFFFFFF;
    for (uint32_t i = 0; i < list->count && found == 0xFFFFFFFF; ++i) {
        Item* items = (list->flags & 0x80000000) ? list->inlineItems : list->heap;
        if (items[i].id == wanted->id && items[i].variant == wanted->variant && items[i].key == wanted->key)
            found = i;
    }
    if (found != 0xFFFFFFFF)
        BSTArray_Remove(list, found, 1);
    return found != 0xFFFFFFFF;
}
}   // namespace f4m_14162c600

// @f4 0x14162d240
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedLookAtModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:438
namespace f4m_14162d250 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

class BSFixedString {
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    void* pData;
};
struct BoneArray {
    void* data[4];
    void BSTArray_CopyTo(BoneArray& arDest) const;
};
struct ValueT {
    bool bPrevLookAtTarget;
    bool bTargetOutsideLimits;
    bool bUseCustomRefPose;
    float fRefPoseGain;
    bool bSnapToTarget;
    BoneArray bonesA;
    BoneArray eyeBonesA;
    __forceinline ValueT& operator=(const ValueT& arOther) {
        bPrevLookAtTarget = arOther.bPrevLookAtTarget;
        bTargetOutsideLimits = arOther.bTargetOutsideLimits;
        bUseCustomRefPose = arOther.bUseCustomRefPose;
        fRefPoseGain = arOther.fRefPoseGain;
        bSnapToTarget = arOther.bSnapToTarget;
        arOther.bonesA.BSTArray_CopyTo(bonesA);
        arOther.eyeBonesA.BSTArray_CopyTo(eyeBonesA);
        return *this;
    }
};
struct HandleEntry {
    BSFixedString key;
    ValueT value;
    HandleEntry* next;
    void BSTScatterTableEntry_ctor(HandleEntry* apNext, const BSFixedString& aKey, const ValueT& aValue);
};
struct NoOpFunctor {};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* BSTScatterTableKernel_GetNewEntry_6(HandleEntry* apEntries);
    bool BSTScatterTableKernel_SetAt_5(HandleEntry* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const ValueT& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x14162d250
bool HandleKernel::BSTScatterTableKernel_SetAt_5(HandleEntry* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const ValueT& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            pEntry->BSTScatterTableEntry_ctor(pSentinel, aKey, aValue);
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->key == aKey) {
                    pIter->value = aValue;
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = BSTScatterTableKernel_GetNewEntry_6(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&pEntry->key), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        pFree->BSTScatterTableEntry_ctor(pEntry->next, aKey, aValue);
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        pEntry->BSTScatterTableEntry_ctor(pSentinel, aKey, aValue);
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_14162d250

// @f4 0x14162d700
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedStateMachineData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:438
namespace f4m_14162d710 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& arOther);
    BSFixedString& operator=(const BSFixedString& arOther);
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    void* pData;
};
struct ValueT {
    BSFixedString ActiveStateName;
    unsigned __int64 ActiveSubgraphIdentifier;
    int iActiveStateID;
    unsigned short us[4];
    __forceinline ValueT& operator=(const ValueT& arOther) {
        ActiveStateName = arOther.ActiveStateName;
        ActiveSubgraphIdentifier = arOther.ActiveSubgraphIdentifier;
        iActiveStateID = arOther.iActiveStateID;
        us[0] = arOther.us[0];
        us[1] = arOther.us[1];
        us[2] = arOther.us[2];
        us[3] = arOther.us[3];
        return *this;
    }
};
struct HandleEntry {
    BSFixedString key;
    ValueT value;
    HandleEntry* next;
    void BSTScatterTableEntry_ctor_2(HandleEntry* apNext, const BSFixedString& aKey, const ValueT& aValue);
};
struct NoOpFunctor {};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* BSTScatterTableKernel_GetNewEntry_8(HandleEntry* apEntries);
    bool BSTScatterTableKernel_SetAt_7(HandleEntry* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const ValueT& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x14162d710
bool HandleKernel::BSTScatterTableKernel_SetAt_7(HandleEntry* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const ValueT& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            pEntry->BSTScatterTableEntry_ctor_2(pSentinel, aKey, aValue);
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->key == aKey) {
                    pIter->value = aValue;
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = BSTScatterTableKernel_GetNewEntry_8(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&pEntry->key), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        pFree->BSTScatterTableEntry_ctor_2(pEntry->next, aKey, aValue);
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        pEntry->BSTScatterTableEntry_ctor_2(pSentinel, aKey, aValue);
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_14162d710

// @f4 0x14162daa0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedTweenerModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:438
namespace f4m_14162dab0 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; copy constructor 0x141b41d70)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;
};

namespace BShkbUtils
{
// src: PC_PDB_2019 (BShkbUtils::SavedHavokQsTransform: translation, rotation, scale as 12 floats)
struct SavedHavokQsTransform
{
    float afData[12];
};

// src: PC_PDB_2019 (BShkbUtils::SavedTweenerModifierData, 0x68 bytes)
struct SavedTweenerModifierData
{
    SavedHavokQsTransform CurrentTransform;   // 0x00
    SavedHavokQsTransform StartTransform;     // 0x30
    float fDuration;                          // 0x60
    float fTime;                              // 0x64
};
}

// src: PC_PDB_2019 (BSTScatterTableDefaultKVStorage<Key, Value>: the entry's key and value; its constructor 0x1416318e0
// for this table is kept out of line)
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const Key& akKey, const Value& akValue) throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does

    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : Storage<Key, Value>(akKey, akValue), pNext(apNext) {}

    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedTweenerModifierData, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedTweenerModifierData, BSTScatterTableDefaultKVStorage> >, 8>
    TweenerMapTraits_t;
typedef BSTScatterTableKernel<TweenerMapTraits_t> TweenerMapKernel_t;

// src: PC_PDB_2019 0x14162dab0
template bool TweenerMapKernel_t::SetAt<TweenerMapKernel_t::NoOpPreviousValueFunctor>(
    TweenerMapKernel_t::Entry* apTable, unsigned int auiHashValue, const TweenerMapKernel_t::Key& aKey, const TweenerMapKernel_t::Value& aValue,
    TweenerMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace f4m_14162dab0

// @f4 0x14162e600
// BShkbAnimationGraph::SetQuadVariableImplHelper<hkQuaternionf>   bshkbanimationgraph.cpp:3076
namespace f4m_14162e610 {
// CRC-32 of a 64-bit value.
void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);

// Scatter-table entry: key, value index, next in chain.
struct IndexEntry {
    uint64_t key;
    int32_t index;
    uint32_t unk0C;
    IndexEntry* next;
};

// Scatter table mapping keys to value indices.
struct IndexScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    IndexEntry* sentinel;
    void* allocator;
    IndexEntry* entries;

    bool Find(const uint64_t& key, IndexEntry*& result) {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        IndexEntry* found = 0;
        if (entries) {
            IndexEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool ok = found != 0;
        if (ok)
            result = found;
        return ok;
    }
};

// Owner of the scatter table at +0x80.
struct IndexMapOwner {
    IndexScatterTable& GetTable() { return *reinterpret_cast<IndexScatterTable*>(reinterpret_cast<uint8_t*>(this) + 0x80); }
};

// Vector storage: slot indices at +0x10, 16-byte vectors at +0x20.
struct VectorStorage {
    void* unk00;
    void* unk08;
    int32_t* slots;
    void* unk18;
    __m128* vectors;
};

VectorStorage* BShkbUtils_GetCurrentVariableSetFromGraph(void* source);

struct VectorBinding {
    IndexMapOwner*& GetOwner() { return *reinterpret_cast<IndexMapOwner**>(reinterpret_cast<uint8_t*>(this) + 0x370); }
    void*& GetSource() { return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(this) + 0x378); }

    bool BShkbAnimationGraph_SetQuadVariableImplHelper_2(const uint64_t* key, const __m128* value);
};

// Writes value into the vector slot registered for key; false when the key or storage is missing.
bool VectorBinding::BShkbAnimationGraph_SetQuadVariableImplHelper_2(const uint64_t* key, const __m128* value) {
    VectorStorage* storage = BShkbUtils_GetCurrentVariableSetFromGraph(GetSource());
    if (!storage)
        return false;
    IndexScatterTable& table = GetOwner()->GetTable();
    IndexEntry* entry;
    if (table.Find(*key, entry)) {
        storage->vectors[storage->slots[entry->index]] = *value;
        return true;
    }
    return false;
}
}   // namespace f4m_14162e610

// @f4 0x14162e6e0
// BShkbAnimationGraph::SetQuadVariableImplHelper<hkVector4f>   bshkbanimationgraph.cpp:3076
namespace f4m_14162e6f0 {
// src: PC_PDB_2019 0x14162e6f0
// BShkbAnimationGraph::SetQuadVariableImplHelper<hkVector4f>: look a behavior-graph
// variable up by name and, when the graph's current variable set knows it, store a
// four-float value into the set's quad array.

// Private stand-ins until include/ has these types (Q5).
// A four-float vector: one SSE register.  src: PC_PDB_2019
class hkVector4f
{
public:
    __m128 m_quad;   // 0x00
};

class hkbBehaviorGraph;

// A Havok array: the elements, then their count and capacity.  src: reasoned name
template <class T>
class hkArray
{
public:
    T& operator[](int aiIndex) { return m_pData[aiIndex]; }

    T* m_pData;       // 0x00
    int m_iSize;      // 0x08
    int m_iCapacity;  // 0x0c
};

// The values a behavior graph's variables hold: the 32-bit ones, then the
// four-float ones.  src: PC_PDB_2019
class hkbVariableValueSet
{
public:
    void* m_pVfTable;                   // 0x00
    unsigned int m_uiRefCount;          // 0x08
    unsigned int m_uiUnused0c;          // 0x0c
    hkArray<int> m_wordValues;          // 0x10
    hkArray<hkVector4f> m_quadValues;   // 0x20
};

// The CRC the engine's hash tables key their entries by.  src: PC_PDB_2019
namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 ullKey, unsigned int uiSeed);
}

namespace BShkbHkxDB
{
    // One slot of the project's variable table: the interned variable name, the
    // variable's index, and the next slot of the same hash chain.  src: reasoned name
    struct VariableEntry
    {
        BSFixedString sName;     // 0x00
        int iVariable;           // 0x08
        VariableEntry* pNext;    // 0x10  null while the slot is free
    };

    // The variable table: a slot array, one chain per slot.  src: reasoned name
    struct VariableTable
    {
        unsigned int uiUnused00;         // 0x00
        unsigned int uiCapacity;         // 0x04  slot count, a power of two
        unsigned int uiFree;             // 0x08
        unsigned int uiLastFree;         // 0x0c
        VariableEntry* pChainEnd;        // 0x10  what the last slot of a chain points at
        unsigned __int64 uiUnused18;     // 0x18
        VariableEntry* pSlots;           // 0x20
    };

    // The project's variable database.  src: PC_PDB_2019
    class ProjectDBData
    {
    public:
        char m_unknown000[0x80];      // 0x000  the project's other tables
        VariableTable kVariableTable; // 0x080
    };
}

// The animation graph, as far as this helper reads it.  src: PC_PDB_2019
class BShkbAnimationGraph
{
private:
    template <class T>
    bool SetQuadVariableImplHelper(BSFixedString const& arVarName, T const& arVal);

    char m_unknown000[0x370];                       // 0x000  driver, refcount and event sources
    BShkbHkxDB::ProjectDBData* pProjectDBData;      // 0x370
    hkbBehaviorGraph* sphkbBehaviorGraph;           // 0x378
};

namespace BShkbUtils
{
    hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph* apGraph);
}

template <class T>
bool BShkbAnimationGraph::SetQuadVariableImplHelper(BSFixedString const& arVarName, T const& arVal)
{
    hkbVariableValueSet* pValues = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph);
    if (!pValues)
        return false;

    // The project database holds the table the graph's variable names live in.
    BShkbHkxDB::ProjectDBData* pDB = pProjectDBData;

    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arVarName.pData, 0);

    BShkbHkxDB::VariableEntry* pFound = 0;
    if (pDB->kVariableTable.pSlots)
    {
        BShkbHkxDB::VariableEntry* pEntry =
            &pDB->kVariableTable.pSlots[(size_t)uiHash & (pDB->kVariableTable.uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            const void* pName = arVarName.pData;
            do
            {
                if (pEntry->sName.pData == pName)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry && pEntry != pDB->kVariableTable.pChainEnd);
        }
    }

    bool bFound = pFound != 0;
    if (bFound)
    {
        int iVariable = pFound->iVariable;
        int iQuad = pValues->m_wordValues[iVariable];
        pValues->m_quadValues[iQuad].m_quad = arVal.m_quad;
        return true;
    }
    return bFound;
}

template bool BShkbAnimationGraph::SetQuadVariableImplHelper<hkVector4f>(
    BSFixedString const& arVarName, hkVector4f const& arVal);
}   // namespace f4m_14162e6f0

// @f4 0x14162e7d0
// BShkbAnimationGraph::SetWordVariableImplHelper<int>   bshkbanimationgraph.cpp:3059
namespace f4m_14162e7e0 {
class BSFixedString
{
public:
    const char* data;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned __int64, unsigned int); }

class hkbBehaviorGraph;
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<int> words;
};
namespace BShkbUtils { hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph*); }

namespace BShkbHkxDB {
struct VariableEntry
{
    const char* name;
    int index;
    VariableEntry* next;
};
class ProjectDBData
{
public:
    unsigned char state[0x84];
    unsigned int capacity;
    unsigned char tableState[8];
    VariableEntry* sentinel;
    unsigned char allocator[8];
    VariableEntry* entries;


};
}

class BShkbAnimationGraph
{
public:
    template<class T> bool SetWordVariableImplHelper(const BSFixedString& arVarName, T aVal);
private:
    unsigned char state[0x370];
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;
};

// src: PC_PDB_2019 0x14162e7e0
template<> bool BShkbAnimationGraph::SetWordVariableImplHelper<int>(const BSFixedString& arVarName, int aVal)
{
    hkbVariableValueSet* set = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph.val());
    if (!set) return false;
    typedef BShkbHkxDB::VariableEntry Entry;
    BShkbHkxDB::ProjectDBData* db = pProjectDBData;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uintptr_t>(arVarName.data), 0);
    Entry* found = 0;
    if (db->entries)
    {
        Entry* it = db->entries + (hash & (db->capacity - 1));
        if (it && it->next)
        {
            do
            {
                if (it->name == arVarName.data) { found = it; break; }
                it = it->next;
            } while (it && it != db->sentinel);
        }
    }
    bool ok = found != 0;
    int index;
    if (ok) index = found->index;
    if (!ok) return false;
    if (index < 0 || index >= set->words.getSize()) return false;
    set->words[index] = aVal;
    return true;
}
}   // namespace f4m_14162e7e0

// @f4 0x14162e8b0
// BShkbAnimationGraph::SetWordVariableImplHelper<float>   bshkbanimationgraph.cpp:3059
namespace f4m_14162e8c0 {
namespace BSCRC32 {
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 aiData, unsigned int aiStart);
}

class hkbBehaviorGraph;

class hkbVariableValueSet {
public:
    uint8_t unk00[0x10];
    int32_t* m_wordVariableValues;     // 10
    int m_wordVariableValuesSize;      // 18

    void SetWordValue(int index, float value) { m_wordVariableValues[index] = *reinterpret_cast<const int32_t*>(&value); }
};

namespace BShkbUtils {
    hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph* apGraph);
}

// Name to variable index scatter table.
struct VariableIndexTable {
    struct Entry {
        uint64_t key;
        int value;
        Entry* next;
    };

    uint32_t unk00;
    uint32_t capacity;     // 04
    uint32_t free;         // 08
    uint32_t lastFree;     // 0C
    Entry* sentinel;       // 10
    void* allocator;       // 18
    Entry* entries;        // 20

    bool Find(unsigned int crc, const uint64_t& key, Entry*& out) const
    {
        Entry* found = 0;
        if (entries) {
            Entry* entry = &entries[crc & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool ok = found != 0;
        if (ok)
            out = found;
        return ok;
    }
};

struct ProjectDBData {
    uint8_t unk00[0x80];
    VariableIndexTable VariableIndexMap;  // 80
};

class BShkbAnimationGraph {
private:
    template <class T>
    bool SetWordVariableImplHelper(const BSFixedString& arVarName, T aVal);

public:
    uint8_t unk000[0x370];
    ProjectDBData* pProjectDBData;           // 370
    hkbBehaviorGraph* sphkbBehaviorGraph;    // 378
};

// Writes a word variable of the current behavior graph by name.
// src: PC_PDB_2019 0x14162e8c0
template <>
bool BShkbAnimationGraph::SetWordVariableImplHelper<float>(const BSFixedString& arVarName, float aVal)
{
    hkbVariableValueSet* pSet = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph);
    if (pSet) {
        const uint64_t& key = reinterpret_cast<const uint64_t&>(arVarName.pData);
        VariableIndexTable& table = pProjectDBData->VariableIndexMap;
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        VariableIndexTable::Entry* pEntry;
        if (table.Find(crc, key, pEntry)) {
            int index = pEntry->value;
            if (index >= 0 && index < pSet->m_wordVariableValuesSize) {
                pSet->SetWordValue(index, aVal);
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_14162e8c0

// @f4 0x14162e9a0
// BShkbAnimationGraph::SetWordVariableImplHelper<bool>   bshkbanimationgraph.cpp:3059
namespace f4m_14162e9b0 {
// One entry of a scatter table keyed by a fixed string's data pointer.  src: modding community (BSTScatterTable)
struct NameIndexEntry {
    const char* key;
    int32_t index;
    NameIndexEntry* next;
};

void BSCRC32_GenerateCRC(uint32_t* hash, const char* key, uint32_t seed);

// A position in the table; null is the end.
struct NameIndexIterator {
    NameIndexIterator(NameIndexEntry* entry) : entry(entry) {}
    bool operator!=(const NameIndexIterator& other) const { return entry != other.entry; }

    NameIndexEntry* entry;
};

// A scatter table from names to indices.
struct NameIndexTable {
    NameIndexIterator end() { return NameIndexIterator(nullptr); }

    NameIndexIterator find(const char* const& key) {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        NameIndexEntry* found = nullptr;
        NameIndexEntry* entry = entries ? &entries[hash & (capacity - 1)] : nullptr;
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return NameIndexIterator(found);
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    NameIndexEntry* sentinel;
    uint64_t allocatorUnk20;
    NameIndexEntry* entries;
};

// An owner of the name table.
struct NameIndexOwner {
    uint8_t unk00[0x78];
    NameIndexTable names;
};

// The values the indices refer to.
struct IndexedValues {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t* values;
    int32_t count;
};

// Reads the index of key; returns whether the table has it.
inline bool GetNameIndex(NameIndexTable& names, const char* const& key, int32_t& index) {
    NameIndexIterator it = names.find(key);
    bool found = it != names.end();
    if (found) {
        index = it.entry->index;
    }
    return found;
}

struct IndexedValueSetter {
    bool BShkbAnimationGraph_SetWordVariableImplHelper_2(const char* const& name, bool value);

    uint8_t unk000[0x370];
    NameIndexOwner* owner;
    void* source;
};

IndexedValues* BShkbUtils_GetCurrentVariableSetFromGraph(void* source);

// Looks up name and sets the value at its index; returns whether it was set.
bool IndexedValueSetter::BShkbAnimationGraph_SetWordVariableImplHelper_2(const char* const& name, bool value) {
    IndexedValues* values = BShkbUtils_GetCurrentVariableSetFromGraph(source);
    if (values) {
        int32_t index;
        if (GetNameIndex(owner->names, name, index) && index >= 0 && index < values->count) {
            values->values[index] = value;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14162e9b0

// @f4 0x14162ea80
// SortedInsert<BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>,`anonymous namespace'::iStateReverseSortingFunctor,BSTSmallArrayHeapAllocator<24> >   bstarrayalg.inl:336
namespace f4m_14162ea90 {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FindFirstGreaterEqualSorted_f(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void BSTArray_Insert(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t SortedInsert_f(SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare)
{
    const int32_t index = FindFirstGreaterEqualSorted_f(entries, entry, compare);
    if (index != -1)
        BSTArray_Insert(entries, index, entry);
    return index;
}
}   // namespace f4m_14162ea90

// @f4 0x14162eae0
// BSVisit::TraverseScenegraphAVObjects<BShkbUtils::RemoveControllersFunctor>   bsnodevisitation.h:394
namespace f4m_14162eaf0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int BShkbUtils_RemoveControllersFunctor_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = BShkbUtils_RemoveControllersFunctor_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14162eaf0

// @f4 0x14162ebb0
// BSVisit::TraverseScenegraphNPCollision<<lambda_48478ede97af8105924a2ddd4e3618d6> >   bsnodevisitation.h:241
namespace f4m_14162ebc0 {
struct Node_14162ebc0;

struct Visitor_14162ebc0 {
    void* unk00;                      
};

class CollisionObject_14162ebc0 {
public:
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
    virtual void* unkc8();

    uint8_t field08[0x10];              
    uint16_t flags;                   
    uint16_t unk1a;                   
    uint32_t unk1c;                   
    void* boundObject;                
};

class Object_14162ebc0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_14162ebc0* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();

    uint8_t field08[0xf8];              
    CollisionObject_14162ebc0* collision; 
};

struct Node_14162ebc0 {
    uint8_t unk00[0x128];             
    Object_14162ebc0** children;      
    uint16_t capacity;                
    uint16_t count;                   
};

// src: PC_PDB_2019 0x14162ebc0
int BSVisit_TraverseScenegraphNPCollision(Object_14162ebc0* object, Visitor_14162ebc0* visitor)
{
    uint32_t index = 0;
    int result = 0;

    if (object) {
        CollisionObject_14162ebc0* collision = object->collision;
        if (collision) {
            if (collision->unkc8() != 0 && collision->boundObject == visitor->unk00)
                collision->flags |= 0x400;
        }

        Node_14162ebc0* node = object->unk20();
        if (node) {
            uint32_t count = node->count;
            for (; index < count; ++index) {
                if (result == 1)
                    break;
                Object_14162ebc0* child = node->children[index];
                result = BSVisit_TraverseScenegraphNPCollision(child, visitor);
            }
        }
    }

    return result;
}
}   // namespace f4m_14162ebc0

// @f4 0x14162ec80
// BSVisit::TraverseScenegraphNPCollision<<lambda_e1b71fb1cdf27b100deba815625fcc16> >   bsnodevisitation.h:241
namespace f4m_14162ec90 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_e1b71fb1_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_2(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_e1b71fb1_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_2(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14162ec90

// @f4 0x14162ed60
// BSVisit::TraverseScenegraphNPCollision<<lambda_e7b98a6f5712c33a1adfcb89d797c69e> >   bsnodevisitation.h:241
namespace f4m_14162ed70 {
// src: PC_PDB_2019 0x14162ed70
// BSVisit::TraverseScenegraphNPCollision<lambda> (BSAnimation/BShkbAnimationGraph.cpp): depth-first walk over a scene
// graph, handing each object's Havok NP collision object to the visitor, until the visitor asks to stop. The lambda's
// own name cannot be spelled in source, so this instance is written as a plain function under its placeholder name.

class NiNode;
class bhkPhysicsSystem;

// src: PC_PDB_2019 (NiCollisionObject); slot 25 tells whether the object is in a physics world
class NiAVObject;

class NiCollisionObject
{
public:
    virtual ~NiCollisionObject();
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
    virtual void* GetWorld();

    volatile long m_uiRefCount;      // 08
    NiAVObject* m_pkSceneObject;     // 10
};

// src: PC_PDB_2019 (bhkNPCollisionObject, reduced: physics system and the body index inside it)
class bhkNPCollisionObject : public NiCollisionObject
{
public:
    char pad18[0x20 - 0x18];
    bhkPhysicsSystem* spSystem;      // 20 BSTSmartPointer<bhkPhysicsSystem>
    uint32_t uiSystemBodyIdx;        // 28
};

// src: RTTI / vtable layout; fields from PC_PDB_2019 (NiAVObject; slot 4 IsNode returns this in NiNode)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    char pad08[0x100 - 0x08];                     // NiObjectNET data, transforms, bounds: not used here
    bhkNPCollisionObject* m_spCollisionObject;    // 100 NiPointer<NiCollisionObject>
};

class NiNode : public NiAVObject
{
public:
    char pad108[0x128 - sizeof(NiAVObject)];   // NiAVObject tail and NiNode data before the children, not used here
    NiAVObject** m_children;                   // 128 NiTObjectArray<NiPointer<NiAVObject>>
    uint16_t m_childrenCapacity;               // 130
    uint16_t m_childrenSize;                   // 132
};

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1,
        kSkipChildren = 2
    };

    // The BShkbAnimationGraph.cpp lambda: finds the body index of the collision object that belongs to the given
    // physics system and scene object, and stops once one is known.
    struct FindSystemBodyFunctor
    {
        __forceinline BSVisitControl operator()(bhkNPCollisionObject* collision) const
        {
            if (!collision->GetWorld())
                return kContinue;
            if (collision->spSystem == pSystem && collision->m_pkSceneObject == pSceneObject)
                ruiBodyIdx = collision->uiSystemBodyIdx;
            return ruiBodyIdx != (uint32_t)-1 ? kStop : kContinue;
        }

        bhkPhysicsSystem* pSystem;
        NiAVObject* pSceneObject;
        uint32_t& ruiBodyIdx;
    };

    BSVisitControl BSVisit_TraverseScenegraphNPCollision_3(NiAVObject* apAVObject, const FindSystemBodyFunctor& visitor)
    {
        uint32_t i = 0;
        BSVisitControl result = kContinue;
        if (apAVObject) {
            bhkNPCollisionObject* collision = apAVObject->m_spCollisionObject;
            if (collision)
                result = visitor(collision);
            if (result == kSkipChildren) {
                result = kContinue;
            } else {
                NiNode* node = apAVObject->IsNode();
                if (node) {
                    uint32_t count = node->m_childrenSize;
                    for (; i < count; ++i) {
                        if (result == kStop)
                            break;
                        NiAVObject* child = node->m_children[i];
                        result = BSVisit_TraverseScenegraphNPCollision_3(child, visitor);
                    }
                }
            }
        }
        return result;
    }
}
}   // namespace f4m_14162ed70

// @f4 0x14162f460
// hkAllocateStack<`anonymous namespace'::CachedBodyInitData>   hkmemoryrouter.h:372
namespace f4m_14162f470 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[12]; };

Elem* hkAllocateStack_2(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace f4m_14162f470

// @f4 0x14162f5e0
// hkDeallocateStack<`anonymous namespace'::CachedBodyInitData>   hkmemoryrouter.h:385
namespace f4m_14162f5f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct LifoAllocator_14162f5f0
{
    void* vtable;
    uint64_t unk08;
    int slabSize;
    uint32_t unk14;
    char* cur;
    char* end;
    char* firstNonLifoEnd;
};

void hkLifoAllocator_slowBlockFree(LifoAllocator_14162f5f0* allocator, void* p, int numBytes);

void hkDeallocateStack_f(void* p, int count)
{
    int numBytes = (count * 96 + 127) & ~127;
    LifoAllocator_14162f5f0* allocator = static_cast<LifoAllocator_14162f5f0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int alignedSize = (numBytes + 15) & ~15;
    if (numBytes <= allocator->slabSize && static_cast<char*>(p) + alignedSize == allocator->cur &&
        allocator->firstNonLifoEnd != p)
    {
        allocator->cur = static_cast<char*>(p);
    }
    else
    {
        hkLifoAllocator_slowBlockFree(allocator, p, alignedSize);
    }
}
}   // namespace f4m_14162f5f0

// @f4 0x14162f780
// AutoRegisterFactory<`anonymous namespace'::BShkbAnimationGraphLoadScrapper,BSTFactoryManager<BSFixedString,BSAnimationGraphLoadScrapper,2,BSTSingletonImplicit> >::AutoRegisterFactory<`anonymous namesp   bstfactory.h:205
namespace f4m_14162f790 {
// The factory vtable this constructor installs; src: RTTI vtable symbol
// ??_7?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@6B@
extern void *DAT_142dbf2b0;

// The object being registered.
struct RegisterObject {
    void **vtable;   // +0x00
};

// The registration manager the object registers itself with.
struct RegisterManager {
    uint64_t unk000;
    uint64_t unk008;
};

RegisterManager *BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl_15(void *manager, void *creator, RegisterObject **registered);

void *AutoRegisterFactory_ctor(RegisterObject *self, void *creator)
{
    self->vtable = &DAT_142dbf2b0;

    RegisterObject *registered = self;
    BSTScatterTableBase_SetAtImpl_15(&BSTSingletonImplicit_QInstance()->unk008, creator, &registered);

    return self;
}
}   // namespace f4m_14162f790

// @f4 0x141632b50
// hkLocalBuffer<`anonymous namespace'::CachedBodyInitData>::hkLocalBuffer<`anonymous namespace'::CachedBodyInitData>   hklocalbuffer.h:69
namespace f4m_141632b60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct Alloc632b60
{
	void*  unk00;    // 00
	void*  unk08;    // 08
	int    m_limit;  // 10: largest allocation served from the current slab
	int    unk14;    // 14
	void*  m_top;    // 18: next free address in the current slab
	void*  m_floor;  // 20: end of the current slab
	void*  unk28;    // 28
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(Alloc632b60* a_allocator, int a_size);

struct Buffer632b60
{
	void* m_storage;  // 00
	int   m_capacity; // 08
};

// Reserves capacity 24-byte entries from the thread's lifo allocator.
Buffer632b60* hkLocalBuffer_ctor(Buffer632b60* a_this, int capacity, char const* what)
{
	Alloc632b60* alloc = static_cast<Alloc632b60*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
	int size = ((capacity * 3) << 5) + 0x7f;
	size &= ~0x7f;
	void* storage = alloc->m_top;
	void* new_top = static_cast<char*>(storage) + size;
	if (size > alloc->m_limit || new_top > alloc->m_floor) {
		storage = hkLifoAllocator_allocateFromNewSlab(alloc, size);
	} else {
		alloc->m_top = new_top;
	}
	a_this->m_storage = storage;
	a_this->m_capacity = capacity;
	return a_this;
}
}   // namespace f4m_141632b60

// @f4 0x141633150
// BShkNonTransformController::ConstructionInfo::ConstructionInfo   bshknontransformcontroller.h:74
namespace f4m_141633160 {
// src: reasoned
struct Wrapper_141633160
{
    Wrapper_141633160(void* target);

    void* target; // 0x00
};

void BShkNonTransformController_ConstructionInfo_ParseName(Wrapper_141633160* wrapper); // registers the wrapper

// Constructor.
Wrapper_141633160::Wrapper_141633160(void* t) : target(t)
{
    BShkNonTransformController_ConstructionInfo_ParseName(this);
}
}   // namespace f4m_141633160

// @f4 0x1416335a0
// `anonymous namespace'::GraphPhysicsStepListener::GraphPhysicsStepListener   bshkbanimationgraph.cpp:293
namespace f4m_1416335b0 {
extern "C" const void* DAT_142dbf138[];
extern "C" void BSTArrayHeapAllocator_ctor(void* allocator);
extern "C" void BSTArrayBase_ctor(void* base);

struct GraphArray { BSTArrayHeapAllocator allocator; BSTArrayBase elements; };
union GraphLock {
    BSSpinLock lock;
    struct { unsigned owningThread; volatile unsigned lockCount; };
    volatile unsigned __int64 pair;
};
struct GraphPhysicsStepListener {
    const void* vftable;
    void* pDeferredReleaseColObjs;
    unsigned uiCurrIndex;
    void* graphsToUpdate[30];
    GraphArray graphOverflow;
    GraphLock addGraphLock;
    GraphArray deferredMoves;
};

// GraphPhysicsStepListener constructor.  src: PDB 1.10.155
GraphPhysicsStepListener* GraphPhysicsStepListener_ctor(GraphPhysicsStepListener* self)
{
    self->vftable = DAT_142dbf138;
    self->pDeferredReleaseColObjs = nullptr;
    self->uiCurrIndex = 0;

    for (unsigned i = 0; i < 30; ++i) {
        self->graphsToUpdate[i] = nullptr;
    }

    GraphArray* overflow = &self->graphOverflow;
    BSTArrayHeapAllocator_ctor(overflow);
    BSTArrayBase_ctor(&overflow->elements);
    self->addGraphLock.lock.owningThread = 0;
    self->addGraphLock.lockCount = 0;
    (void)self->addGraphLock.pair;
    BSTArrayHeapAllocator_ctor(&self->deferredMoves);
    BSTArrayBase_ctor(&self->deferredMoves.elements);
    return self;
}
}   // namespace f4m_1416335b0

// @f4 0x1416339c0
// NonTransControllerSyncFunctor::NonTransControllerSyncFunctor   bshkbanimationgraph.cpp:3337
namespace f4m_1416339d0 {
void* NonTransControllerSyncFunctor_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1416339d0

// @f4 0x1416339d0
// NonTransControllerTargetFinder::NonTransControllerTargetFinder   bshkbanimationgraph.cpp:3399
namespace f4m_1416339e0 {
class Shared_1416339e0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    union
    {
        volatile long state;    // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };
    char pad0c[0x60 - 0xc];
    uint32_t id;                // 0x60
};

static inline void AddRef_1416339e0(Shared_1416339e0* p)
{
    if (p && p->extra)
    {
        long old, desired;
        do
        {
            old = p->state;
            desired = old ^ (((old + 1) ^ old) & 0xffff);
        } while (_InterlockedCompareExchange(&p->state, desired, old) != old);
    }
}
static inline void Release_1416339e0(Shared_1416339e0* q)
{
    if (q && q->extra)
    {
        long old, desired;
        do
        {
            old = q->state;
            desired = old ^ (((old - 1) ^ old) & 0xffff);
        } while (_InterlockedCompareExchange(&q->state, desired, old) != old);
        if ((desired & 0xffff) == 0)
            q->Destroy();
    }
}
struct Ref_1416339e0
{
    Shared_1416339e0* ptr;
};
struct Ptr_1416339e0
{
    Shared_1416339e0* ptr;
    Ptr_1416339e0& operator=(const Ref_1416339e0& src) { AddRef_1416339e0(src.ptr); ptr = src.ptr; return *this; }
};
struct Handle_1416339e0
{
    Ptr_1416339e0 object;       // 0x00
    void* extra;                // 0x08
    uint32_t id;                // 0x10

    Handle_1416339e0* NonTransControllerTargetFinder_ctor(Ref_1416339e0* source, void* extra);
};

Handle_1416339e0* Handle_1416339e0::NonTransControllerTargetFinder_ctor(Ref_1416339e0* source, void* extraArg)
{
    object = *source;
    extra = extraArg;
    id = object.ptr ? object.ptr->id : 0;
    Release_1416339e0(source->ptr);
    source->ptr = 0;
    return this;
}
}   // namespace f4m_1416339e0

// @f4 0x141633ae0
// hkaSkeleton::Partition::Partition   hkaskeleton.h:74
namespace f4m_141633af0 {
extern "C" void hkStringPtr_ctor(void* self, void* other);

struct FUN_141633af0_Struct {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0a;
};

extern "C" FUN_141633af0_Struct* hkaSkeleton_Partition_ctor(FUN_141633af0_Struct* self, FUN_141633af0_Struct* other)
{
    hkStringPtr_ctor(self, other);
    self->unk08 = other->unk08;
    self->unk0a = other->unk0a;
    return self;
}
}   // namespace f4m_141633af0

// @f4 0x141633b70
// BShkbAnimationGraph::PushedSpeedContourInfo::PushedSpeedContourInfo   bshkbanimationgraph.h:205
namespace f4m_141633b80 {
struct Member8
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8 k8;
	unsigned char u10;
};
void SubgraphIdentifier_ctor(Object* apThis);
void BSFixedString_ctor_2(void* apThis);

Object* BShkbAnimationGraph_PushedSpeedContourInfo_ctor_2(Object* apThis)
{
	SubgraphIdentifier_ctor(apThis);
	BSFixedString_ctor_2(&apThis->k8);
	apThis->u10 = 1;
	return apThis;
}
}   // namespace f4m_141633b80

// @f4 0x141633d20
// BShkbUtils::SavedLookAtModifierBoneData::SavedLookAtModifierBoneData   bshkbsaveloadutils.h:142
namespace f4m_141633d30 {
// src: PC_PDB_2019 0x141633d30
// BShkbUtils::SavedLookAtModifierBoneData::SavedLookAtModifierBoneData()

extern __m128 DAT_143828650;   // Havok quad constant (0,0,0,1): identity quaternion
extern __m128 DAT_143828480;   // Havok quad constant (1,1,1,1)

struct hkVector4
{
	__m128 m_quad;

	void set(float x, float y, float z, float w) { m_quad = _mm_setr_ps(x, y, z, w); }
	void setZero() { m_quad = _mm_setzero_ps(); }
};

struct hkQuaternion
{
	hkVector4 m_vec;

	void setIdentity() { m_vec.m_quad = DAT_143828650; }
};

struct hkQsTransform
{
	hkVector4 m_translation;
	hkQuaternion m_rotation;
	hkVector4 m_scale;

	void setIdentity()
	{
		m_translation.setZero();
		m_rotation.setIdentity();
		m_scale.m_quad = DAT_143828480;
	}
};

namespace BShkbUtils
{
	struct SavedHavokVectorData
	{
		float data[4];

		void Set(const hkVector4& v) { memcpy_s(data, sizeof(data), &v, sizeof(v)); }
	};

	struct SavedHavokQuaternionData
	{
		float data[4];

		void Set(const hkQuaternion& q) { memcpy_s(data, sizeof(data), &q, sizeof(q)); }
	};

	struct SavedHavokQsTransformData
	{
		float data[12];

		void Set(const hkQsTransform& t) { memcpy_s(data, sizeof(data), &t, sizeof(t)); }
	};

	struct SavedLookAtModifierBoneData
	{
		SavedLookAtModifierBoneData();

		SavedHavokVectorData CurrentFwdAxisLS;          // 00
		SavedHavokQuaternionData CurrentRotMS;          // 10
		float fCurrentGain;                             // 20
		float fDefaultOffsetFwd;                        // 24
		float fDefaultOffsetVert;                       // 28
		SavedHavokQsTransformData CustomRefTransformMS; // 2C
		SavedHavokQsTransformData CustomRefTransformLS; // 5C
		float fCustomOffsetFwd;                         // 8C
		float fCustomOffsetVert;                        // 90
		SavedHavokQsTransformData CurrentRefTransformMS; // 94
		SavedHavokQsTransformData CurrentRefTransformLS; // C4
		float fCurrentOffsetFwd;                        // F4
		float fCurrentOffsetVert;                       // F8
	};
}

BShkbUtils::SavedLookAtModifierBoneData::SavedLookAtModifierBoneData()
	: fCurrentGain(0.0f)
	, fDefaultOffsetFwd(0.0f)
	, fDefaultOffsetVert(0.0f)
	, fCustomOffsetFwd(0.0f)
	, fCustomOffsetVert(0.0f)
	, fCurrentOffsetFwd(0.0f)
	, fCurrentOffsetVert(0.0f)
{
	hkVector4 fwd;
	fwd.set(0.0f, 1.0f, 0.0f, 0.0f);
	CurrentFwdAxisLS.Set(fwd);

	hkQuaternion quat;
	quat.setIdentity();
	CurrentRotMS.Set(quat);

	hkQsTransform identity;
	identity.setIdentity();
	CustomRefTransformMS.Set(identity);
	identity.setIdentity();
	CustomRefTransformLS.Set(identity);
	identity.setIdentity();
	CurrentRefTransformMS.Set(identity);
	identity.setIdentity();
	CurrentRefTransformLS.Set(identity);
}
}   // namespace f4m_141633d30

// @f4 0x141634140
// hkaBone::hkaBone   hkabone.h:24
namespace f4m_141634150 {
extern "C" void hkStringPtr_ctor_2(void* self);
extern "C" void hkStringPtr_op_assign(void* dst, void* src);

struct Cls_141634150 {
    uint64_t unk00;
    uint8_t unk08;
};

extern "C" Cls_141634150* hkaBone_ctor(Cls_141634150* self, Cls_141634150* other)
{
    hkStringPtr_ctor_2(self);
    if (self != other) {
        hkStringPtr_op_assign(self, other);
        self->unk08 = other->unk08;
    }
    return self;
}
}   // namespace f4m_141634150

// @f4 0x141634b00
// BSScrapArray<BShkbUtils::SavedLayerData>::~BSScrapArray<BShkbUtils::SavedLayerData>
namespace f4m_141634b10 {
struct Entry
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void BSFixedString_dtor(Entry* entry);
void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSScrapArray_dtor(Object* object)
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
                BSFixedString_dtor(entry);
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace f4m_141634b10

// @f4 0x1416378e0
// BSTSmallArray<BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>,1>::~BSTSmallArray<BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>,1>
namespace f4m_1416378f0 {
// BSTSmallArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1416378f0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1416378f0 {
    void BSTSmallArray_dtor();

    SmallArrayAllocator_1416378f0 allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray_1416378f0::BSTSmallArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_1416378f0

// @f4 0x141637930
// BSTSmallArray<hkRefPtr<hkbEventPayload>,1>::~BSTSmallArray<hkRefPtr<hkbEventPayload>,1>
namespace f4m_141637940 {
struct Obj_141637940
{
    char pad[0x10];
    char sub[1];            // 0x10

    void BSTSmallArray_dtor_2();
};

void BSTArray_Clear(Obj_141637940* self, bool flag);
void BSTArrayBase_dtor(void* sub);

void Obj_141637940::BSTSmallArray_dtor_2()
{
    BSTArray_Clear(this, true);
    BSTArrayBase_dtor(sub);
}
}   // namespace f4m_141637940

// @f4 0x141638050
// hkLocalBuffer<`anonymous namespace'::CachedBodyInitData>::~hkLocalBuffer<`anonymous namespace'::CachedBodyInitData>   hklocalbuffer.h:76
namespace f4m_141638060 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

// The thread's scrap heap: a stack of blocks; the newest block can be handed back by moving the top down.
struct ScrapHeap638060
{
	void*  unk00;    // 00
	void*  unk08;    // 08
	int    m_limit;  // 10: largest block served from the stack
	int    unk14;    // 14
	char*  m_top;    // 18: end of the newest block
	void*  unk20;    // 20
	void*  m_floor;  // 28
};

// The TLS slot that holds the thread's scrap heap.
extern unsigned long hkMemoryRouter_s_memoryRouter;

// The scrap heap's general free (block and its 16-byte aligned size).
void hkLifoAllocator_slowBlockFree(ScrapHeap638060* a_heap, void* a_block, int a_size);

// A block of 96-byte elements taken from the scrap heap: data at +0, element count at +8.
struct ScrapBlock638060
{
	void*  m_data;   // 00
	int    m_count;  // 08

	void hkLocalBuffer_dtor();
};

// Gives the block back: when it is the newest block on the thread's scrap stack, the top just moves back down to it;
// otherwise the heap's general free takes it.
void ScrapBlock638060::hkLocalBuffer_dtor()
{
	void* block = m_data;
	int size = (m_count * 96 + 0x7f) & ~0x7f;
	ScrapHeap638060* heap = static_cast<ScrapHeap638060*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
	int aligned = (size + 0xf) & ~0xf;
	if (size <= heap->m_limit && static_cast<char*>(block) + aligned == heap->m_top && heap->m_floor != block) {
		heap->m_top = static_cast<char*>(block);
		return;
	}
	hkLifoAllocator_slowBlockFree(heap, block, aligned);
}
}   // namespace f4m_141638060

// @f4 0x1416383c0
// `anonymous namespace'::BShkbAutoScrapTracks::~BShkbAutoScrapTracks   bshkbanimationgraph.cpp:239
namespace f4m_1416383d0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void ScrapHeap_Deallocate(void* self, void* ptr);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_1416383d0 {
    void* ptr;
    uint8_t flag8;
};

extern "C" void BShkbAutoScrapTracks_dtor(Cls_1416383d0* self)
{
    if (self->flag8 == 0) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* mgr = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
        ScrapHeap_Deallocate(mgr, self->ptr);
        self->ptr = nullptr;
        return;
    }
    self->ptr = nullptr;
}
}   // namespace f4m_1416383d0

// @f4 0x1416385d0
// BShkbUtils::GraphTraverser::~GraphTraverser
namespace f4m_1416385e0 {
extern "C" {
    void BSTBTreePolicy_dtor(void* param);
    void BSTObjectArena_dtor(void* param);
}

void BShkbUtils_GraphTraverser_dtor(void* self) {
    BSTBTreePolicy_dtor((uint8_t*)self + 0x40);
    BSTObjectArena_dtor(self);
}
}   // namespace f4m_1416385e0

// @f4 0x141638650
// NonTransControllerTargetFinder::~NonTransControllerTargetFinder
namespace f4m_141638660 {
class hkClass;

class hkReferencedObject141638660 {
public:
    virtual ~hkReferencedObject141638660();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields141638660 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields141638660 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_141638660(hkReferencedObject141638660*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject141638660* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_141638660

// @f4 0x1416386b0
// hkbGeneratorOutput::OutputSetup::~OutputSetup
namespace f4m_1416386c0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator_1416386c0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

class Allocator;
extern Allocator hkContainerHeapAllocator_s_alloc;

// An object whose buffer of values starts after three words.
struct ValueBufferOwner_1416386c0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* data;
    uint32_t unk20;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkbGeneratorOutput_OutputSetup_dtor(ValueBufferOwner_1416386c0* buffer)
{
    int32_t count = buffer->count;
    buffer->unk20 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator_1416386c0* allocator = reinterpret_cast<Allocator_1416386c0*>(&hkContainerHeapAllocator_s_alloc);
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1416386c0

// @f4 0x141638ba0
// hkbGeneratorOutput::~hkbGeneratorOutput   hkbgeneratoroutput.inl:157
namespace f4m_141638bb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ThreadContext_141638bb0 {
    char unk00[0x58];
    void* allocator;  // 58
};

void hkMemoryRouter_easyFree(void* allocator, void* memory);

struct Buffer_141638bb0 {
    void* memory;  // 00
    bool owned;    // 08
};

// src: Windows import (TlsGetValue); returns an owned buffer to this thread allocator (hkMemoryRouter_easyFree). Name unknown.
void hkbGeneratorOutput_dtor(const Buffer_141638bb0* buffer)
{
    if (buffer->owned) {
        void* memory = buffer->memory;
        ThreadContext_141638bb0* context = static_cast<ThreadContext_141638bb0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        hkMemoryRouter_easyFree(context->allocator, memory);
    }
}
}   // namespace f4m_141638bb0

// @f4 0x141638e80
// BShkbAnimationGraph::operator delete   bshkbanimationgraph.h:114
namespace f4m_141638e90 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BShkbAnimationGraph_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141638e90

// @f4 0x141639c80
// LoadedBehavior::operator=
namespace f4m_141639c90 {
void BSTSmartPointer_op_assign(void* apThis);

void* LoadedBehavior_op_assign(void* apThis)
{
	BSTSmartPointer_op_assign(apThis);
	return apThis;
}
}   // namespace f4m_141639c90

// @f4 0x141639e70
// BShkbUtils::SavedLookAtModifierData::operator=   bshkbsaveloadutils.h:185
namespace f4m_141639e80 {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x20];
};

struct Member30_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	char pad03[0x1];
	unsigned int u4;
	unsigned char u8;
	char pad09[0x7];
	Member10_Arg1 k10;
	Member30_Arg1 k30;
};

struct Member10_Object
{
	char data[0x20];
};

struct Member30_Object
{
	char data[0x8];
};

struct Object
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	char pad03[0x1];
	unsigned int u4;
	unsigned char u8;
	char pad09[0x7];
	Member10_Object k10;
	Member30_Object k30;
};

void BSTArray_CopyTo(void*, void*);

Object* BShkbUtils_SavedLookAtModifierData_op_assign(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = (unsigned char)apArg1->u0;
	apThis->u1 = (unsigned char)apArg1->u1;
	apThis->u2 = (unsigned char)apArg1->u2;
	apThis->u4 = apArg1->u4;
	apThis->u8 = (unsigned char)apArg1->u8;
	BSTArray_CopyTo(&apArg1->k10, &apThis->k10);
	BSTArray_CopyTo(&apArg1->k30, &apThis->k30);
	return apThis;
}
}   // namespace f4m_141639e80

// @f4 0x141639f70
// hkaBone::operator=   hkabone.h:29
namespace f4m_141639f80 {
uint64_t hkStringPtr_op_assign();

uint64_t hkaBone_op_assign(uint64_t arg1, uint64_t arg2)
{
    if (arg1 == arg2) {
        return arg1;
    }
    hkStringPtr_op_assign();
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg2 + 0x8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value2));
    return arg1;
}
}   // namespace f4m_141639f80

// @f4 0x14163a440
// hkFixedArray<`anonymous namespace'::CachedBodyInitData>::operator[]   hklocalbuffer.h:89
namespace f4m_14163a450 {
// src: reasoned; a 96-byte element
struct Element_14163a450 {
    char data[0x60];
};

struct Array_14163a450 {
    Element_14163a450* elements;  // 00
};

// src: reasoned; address of element i. Name unknown.
Element_14163a450* hkFixedArray_op_at(const Array_14163a450* array, int i)
{
    return &array->elements[i];
}
}   // namespace f4m_14163a450

// @f4 0x14163a450
// hkPadSpu<`anonymous namespace'::CachedBodyInitData *>::operator `anonymous namespace'::CachedBodyInitData *   hkbasetypes.h:883
namespace f4m_14163a460 {
__int64 hkPadSpu_op_convert(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a460

// @f4 0x14163a470
// hkRefPtr<hkaSkeleton const >::operator hkaSkeleton const *   hkrefptr.inl:157
namespace f4m_14163a480 {
__int64 hkRefPtr_op_convert(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a480

// @f4 0x14163a480
// hkRefPtr<hkaSkeletonMapper const >::operator hkaSkeletonMapper const *   hkrefptr.inl:157
namespace f4m_14163a490 {
__int64 hkRefPtr_op_convert_2(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a490

// @f4 0x14163a490
// hkRefPtr<hkbAnimationBindingSet>::operator hkbAnimationBindingSet *   hkrefptr.inl:157
namespace f4m_14163a4a0 {
__int64 hkRefPtr_op_convert_3(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a4a0

// @f4 0x14163a4c0
// hkRefPtr<hkbHandIkDriverInfo>::operator hkbHandIkDriverInfo *   hkrefptr.inl:157
namespace f4m_14163a4d0 {
__int64 hkRefPtr_op_convert_6(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a4d0

// @f4 0x14163a4f0
// hkRefPtr<hkbnpPhysicsInterface>::operator hkbnpPhysicsInterface *   hkrefptr.inl:157
namespace f4m_14163a500 {
__int64 hkRefPtr_op_convert_9(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a500

// @f4 0x14163a500
// hkRefPtr<hknpPhysicsSystem>::operator hknpPhysicsSystem *   hkrefptr.inl:157
namespace f4m_14163a510 {
__int64 hkRefPtr_op_convert_10(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a510

// @f4 0x14163a510
// hkRefPtr<hkaSkeletonMapper const >::operator->   hkrefptr.inl:133
namespace f4m_14163a520 {
__int64 hkRefPtr_op_arrow(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a520

// @f4 0x14163a520
// hkRefPtr<hkbBehaviorGraph>::operator->   hkrefptr.inl:133
namespace f4m_14163a530 {
__int64 hkRefPtr_op_arrow_2(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a530

// @f4 0x14163a530
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::ClipGeneratorSaveData>,BSTObjectArenaScrapAlloc,32>::Iterator::operator->   bstobjectarena.h:511
namespace f4m_14163a540 {
__int64 BSTObjectArena_Iterator_op_arrow(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a540

// @f4 0x14163a540
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedLookAtModifierData>,BSTObjectArenaScrapAlloc,32>::Iterator::operator->   bstobjectarena.h:511
namespace f4m_14163a550 {
__int64 BSTObjectArena_Iterator_op_arrow_2(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a550

// @f4 0x14163a550
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedPoseMatchingGenData>,BSTObjectArenaScrapAlloc,32>::Iterator::operator->   bstobjectarena.h:511
namespace f4m_14163a560 {
__int64 BSTObjectArena_Iterator_op_arrow_3(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a560

// @f4 0x14163a560
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedStateMachineData>,BSTObjectArenaScrapAlloc,32>::Iterator::operator->   bstobjectarena.h:511
namespace f4m_14163a570 {
__int64 BSTObjectArena_Iterator_op_arrow_4(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a570

// @f4 0x14163a570
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedSyncClipGenData>,BSTObjectArenaScrapAlloc,32>::Iterator::operator->   bstobjectarena.h:511
namespace f4m_14163a580 {
__int64 BSTObjectArena_Iterator_op_arrow_5(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a580

// @f4 0x14163a580
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedTweenerModifierData>,BSTObjectArenaScrapAlloc,32>::Iterator::operator->   bstobjectarena.h:511
namespace f4m_14163a590 {
__int64 BSTObjectArena_Iterator_op_arrow_6(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a590

// @f4 0x14163a590
// BSTObjectArena<BSTTuple<BSFixedString,BSFixedString>,BSTObjectArenaScrapAlloc,32>::Iterator::operator->   bstobjectarena.h:511
namespace f4m_14163a5a0 {
__int64 BSTObjectArena_Iterator_op_arrow_7(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a5a0

// @f4 0x14163a5a0
// BSTObjectArena<BSTTuple<BSFixedString,bool>,BSTObjectArenaScrapAlloc,32>::Iterator::operator->   bstobjectarena.h:511
namespace f4m_14163a5b0 {
__int64 BSTObjectArena_Iterator_op_arrow_8(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a5b0

// @f4 0x14163a5b0
// BSTObjectArena<BShkbUtils::SavedActiveTransitionInfo,BSTObjectArenaScrapAlloc,32>::Iterator::operator->   bstobjectarena.h:511
namespace f4m_14163a5c0 {
__int64 BSTObjectArena_Iterator_op_arrow_9(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a5c0

// @f4 0x14163a5c0
// BSTObjectArena<BShkbUtils::SavedIntervalTransitionInfo,BSTObjectArenaScrapAlloc,32>::Iterator::operator->   bstobjectarena.h:511
namespace f4m_14163a5d0 {
__int64 BSTObjectArena_Iterator_op_arrow_10(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a5d0

// @f4 0x14163a600
// BSTArrayIterator<BShkNonTransformController *>::operator*   bstarray.inl:1707
namespace f4m_14163a610 {
__int64 BSTArrayIterator_op_times_3(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a610

// @f4 0x14163a610
// BSTArrayIterator<BShkbAnimationGraph::PushedSpeedContourInfo>::operator*   bstarray.inl:1707
namespace f4m_14163a620 {
__int64 BSTArrayIterator_op_times_4(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a620

// @f4 0x14163a620
// BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>::operator*   bstsmartpointer.h:253
namespace f4m_14163a630 {
__int64 BSTSmartPointer_op_times(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a630

// @f4 0x14163a630
// BSTObjectArena<BSTTuple<BSFixedString,short>,BSTObjectArenaScrapAlloc,32>::Iterator::operator*   bstobjectarena.h:517
namespace f4m_14163a640 {
__int64 BSTObjectArena_Iterator_op_times(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a640

// @f4 0x14163a640
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedDirectAtModifierData>,BSTObjectArenaScrapAlloc,32>::Iterator::operator*   bstobjectarena.h:517
namespace f4m_14163a650 {
__int64 BSTObjectArena_Iterator_op_times_2(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a650

// @f4 0x14163a650
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedLayerGeneratorData>,BSTObjectArenaScrapAlloc,32>::Iterator::operator*   bstobjectarena.h:517
namespace f4m_14163a660 {
__int64 BSTObjectArena_Iterator_op_times_3(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a660

// @f4 0x14163a660
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData>,BSTObjectArenaScrapAlloc,32>::Iterator::operator*   bstobjectarena.h:517
namespace f4m_14163a670 {
__int64 BSTObjectArena_Iterator_op_times_4(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a670

// @f4 0x14163a670
// BSTObjectArena<LoadedBehavior,BSTObjectArenaScrapAlloc,32>::Iterator::operator*   bstobjectarena.h:517
namespace f4m_14163a680 {
__int64 BSTObjectArena_Iterator_op_times_5(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a680

// @f4 0x14163a680
// BSTObjectArena<BShkbUtils::SavedLayerData,BSTObjectArenaScrapAlloc,32>::Iterator::operator*   bstobjectarena.h:517
namespace f4m_14163a690 {
__int64 BSTObjectArena_Iterator_op_times_6(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a690

// @f4 0x14163a6c0
// BSTArrayIterator<BShkNonTransformController *>::operator++   bstarray.inl:1729
namespace f4m_14163a6d0 {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_op_increment_3(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_14163a6d0

// @f4 0x14163a6d0
// BSTArrayIterator<BShkbAnimationGraph::PushedSpeedContourInfo>::operator++   bstarray.inl:1729
namespace f4m_14163a6e0 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* BSTArrayIterator_op_increment_4(Obj* self) { self->m_value += 0x18; return self; }
}   // namespace f4m_14163a6e0

// @f4 0x14163a700
// BSTObjectArena<BSTTuple<BSFixedString,short>,BSTObjectArenaScrapAlloc,32>::Iterator::operator++   bstobjectarena.h:491
namespace f4m_14163a710 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy10ToBoundary200_14163a710(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x10;
    const uintptr_t end = chunk + 0x200;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_14163a710

// @f4 0x14163a730
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::ClipGeneratorSaveData>,BSTObjectArenaScrapAlloc,32>::Iterator::operator++   bstobjectarena.h:491
namespace f4m_14163a740 {
// BSTObjectArena_Iterator_op_increment: advances a chunked-list iterator by one 24-byte entry, moving to the next
// chunk (32 entries each, link at the end) when the current one is used up.

struct EntryChunk
{
    char entries[0x300];
    EntryChunk* next;
};

struct ChunkIterator
{
    ChunkIterator* BSTObjectArena_Iterator_op_increment();

    char* current;
    EntryChunk* chunk;
};

ChunkIterator* ChunkIterator::BSTObjectArena_Iterator_op_increment()
{
    current += 0x18;
    EntryChunk** link = &chunk->next;
    if (current >= reinterpret_cast<char*>(link)) {
        chunk = *link;
        if (chunk) {
            current = chunk->entries;
        }
    }
    return this;
}
}   // namespace f4m_14163a740

// @f4 0x14163a760
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedDirectAtModifierData>,BSTObjectArenaScrapAlloc,32>::Iterator::operator++   bstobjectarena.h:491
namespace f4m_14163a770 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy90ToBoundary1200(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x90;
    const uintptr_t end = chunk + 0x1200;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_14163a770

// @f4 0x14163a790
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedLayerGeneratorData>,BSTObjectArenaScrapAlloc,32>::Iterator::operator++   bstobjectarena.h:491
namespace f4m_14163a7a0 {
struct FUN_14163a7a0_Struct
{
    void* unk00;
    void* unk08;
};

extern "C" FUN_14163a7a0_Struct* BSTObjectArena_Iterator_op_increment_2(FUN_14163a7a0_Struct* self)
{
    void* current_ptr = self->unk00;
    void* next_ptr_source = self->unk08;

    
    
    
    self->unk00 = (void*)((uintptr_t)self->unk00 + 0x10);

    
    uintptr_t search_addr = (uintptr_t)next_ptr_source + 0x200;

    
    
    if ((uintptr_t)self->unk00 < search_addr)
    {
        return self;
    }

    
    void* loaded_val = *reinterpret_cast<void**>(search_addr);

    
    self->unk08 = loaded_val;

    
    
    if (loaded_val == nullptr)
    {
        return self;
    }

    
    self->unk00 = loaded_val;

    
    
    return self;
}
}   // namespace f4m_14163a7a0

// @f4 0x14163a7c0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedLookAtModifierData>,BSTObjectArenaScrapAlloc,32>::Iterator::operator++   bstobjectarena.h:491
namespace f4m_14163a7d0 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy58ToBoundaryB00(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x58;
    const uintptr_t end = chunk + 0xb00;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_14163a7d0

// @f4 0x14163a7f0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData>,BSTObjectArenaScrapAlloc,32>::Iterator::operator++   bstobjectarena.h:491
namespace f4m_14163a800 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy18ToBoundary300(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x18;
    const uintptr_t end = chunk + 0x300;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_14163a800

// @f4 0x14163a820
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedPoseMatchingGenData>,BSTObjectArenaScrapAlloc,32>::Iterator::operator++   bstobjectarena.h:491
namespace f4m_14163a830 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy20ToBoundary400(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x20;
    const uintptr_t end = chunk + 0x400;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_14163a830

// @f4 0x14163a850
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedStateMachineData>,BSTObjectArenaScrapAlloc,32>::Iterator::operator++   bstobjectarena.h:491
namespace f4m_14163a860 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy28ToBoundary500(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x28;
    const uintptr_t end = chunk + 0x500;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_14163a860

// @f4 0x14163a880
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedSyncClipGenData>,BSTObjectArenaScrapAlloc,32>::Iterator::operator++   bstobjectarena.h:491
namespace f4m_14163a890 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorByA0ToBoundary1400(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0xa0;
    const uintptr_t end = chunk + 0x1400;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_14163a890

// @f4 0x14163a8b0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedTweenerModifierData>,BSTObjectArenaScrapAlloc,32>::Iterator::operator++   bstobjectarena.h:491
namespace f4m_14163a8c0 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy70ToBoundaryE00(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x70;
    const uintptr_t end = chunk + 0xe00;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_14163a8c0

// @f4 0x14163a8e0
// BSTObjectArena<BSTTuple<BSFixedString,BSFixedString>,BSTObjectArenaScrapAlloc,32>::Iterator::operator++   bstobjectarena.h:491
namespace f4m_14163a8f0 {
struct FUN_14163a7a0_Struct
{
    void* unk00;
    void* unk08;
};

extern "C" FUN_14163a7a0_Struct* BSTObjectArena_Iterator_op_increment_3(FUN_14163a7a0_Struct* self)
{
    void* current_ptr = self->unk00;
    void* next_ptr_source = self->unk08;

    
    
    
    self->unk00 = (void*)((uintptr_t)self->unk00 + 0x10);

    
    uintptr_t search_addr = (uintptr_t)next_ptr_source + 0x200;

    
    
    if ((uintptr_t)self->unk00 < search_addr)
    {
        return self;
    }

    
    void* loaded_val = *reinterpret_cast<void**>(search_addr);

    
    self->unk08 = loaded_val;

    
    
    if (loaded_val == nullptr)
    {
        return self;
    }

    
    self->unk00 = loaded_val;

    
    
    return self;
}
}   // namespace f4m_14163a8f0

// @f4 0x14163a910
// BSTObjectArena<BSTTuple<BSFixedString,bool>,BSTObjectArenaScrapAlloc,32>::Iterator::operator++   bstobjectarena.h:491
namespace f4m_14163a920 {
struct FUN_14163a7a0_Struct
{
    void* unk00;
    void* unk08;
};

extern "C" FUN_14163a7a0_Struct* BSTObjectArena_Iterator_op_increment_4(FUN_14163a7a0_Struct* self)
{
    void* current_ptr = self->unk00;
    void* next_ptr_source = self->unk08;

    
    
    
    self->unk00 = (void*)((uintptr_t)self->unk00 + 0x10);

    
    uintptr_t search_addr = (uintptr_t)next_ptr_source + 0x200;

    
    
    if ((uintptr_t)self->unk00 < search_addr)
    {
        return self;
    }

    
    void* loaded_val = *reinterpret_cast<void**>(search_addr);

    
    self->unk08 = loaded_val;

    
    
    if (loaded_val == nullptr)
    {
        return self;
    }

    
    self->unk00 = loaded_val;

    
    
    return self;
}
}   // namespace f4m_14163a920

// @f4 0x14163a940
// BSTObjectArena<LoadedBehavior,BSTObjectArenaScrapAlloc,32>::Iterator::operator++   bstobjectarena.h:491
namespace f4m_14163a950 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy8ToBoundary100(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x8;
    const uintptr_t end = chunk + 0x100;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_14163a950

// @f4 0x14163a970
// BSTObjectArena<BShkbUtils::SavedActiveTransitionInfo,BSTObjectArenaScrapAlloc,32>::Iterator::operator++   bstobjectarena.h:491
namespace f4m_14163a980 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy48ToBoundary900(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x48;
    const uintptr_t end = chunk + 0x900;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_14163a980

// @f4 0x14163a9a0
// BSTObjectArena<BShkbUtils::SavedIntervalTransitionInfo,BSTObjectArenaScrapAlloc,32>::Iterator::operator++   bstobjectarena.h:491
namespace f4m_14163a9b0 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy18ToBoundary300_14163a9b0(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x18;
    const uintptr_t end = chunk + 0x300;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_14163a9b0

// @f4 0x14163a9d0
// BSTObjectArena<BShkbUtils::SavedLayerData,BSTObjectArenaScrapAlloc,32>::Iterator::operator++   bstobjectarena.h:491
namespace f4m_14163a9e0 {
struct FUN_14163a7a0_Struct
{
    void* unk00;
    void* unk08;
};

extern "C" FUN_14163a7a0_Struct* BSTObjectArena_Iterator_op_increment_5(FUN_14163a7a0_Struct* self)
{
    void* current_ptr = self->unk00;
    void* next_ptr_source = self->unk08;

    
    
    
    self->unk00 = (void*)((uintptr_t)self->unk00 + 0x10);

    
    uintptr_t search_addr = (uintptr_t)next_ptr_source + 0x200;

    
    
    if ((uintptr_t)self->unk00 < search_addr)
    {
        return self;
    }

    
    void* loaded_val = *reinterpret_cast<void**>(search_addr);

    
    self->unk08 = loaded_val;

    
    
    if (loaded_val == nullptr)
    {
        return self;
    }

    
    self->unk00 = loaded_val;

    
    
    return self;
}
}   // namespace f4m_14163a9e0

// @f4 0x14163aa40
// NonTransControllerSyncFunctor::operator()   bshkbanimationgraph.cpp:3342
namespace f4m_14163aa50 {
class Visitor_14163aa50 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02(void* value);
};

// src: reasoned; passes the held value to slot 2 of the visitor when there is one; returns 1. Name unknown.
int NonTransControllerSyncFunctor_op_call(void* const* value, Visitor_14163aa50* visitor)
{
    if (visitor) {
        visitor->Slot02(*value);
    }
    return 1;
}
}   // namespace f4m_14163aa50

// @f4 0x14163aa70
// NonTransControllerTargetFinder::operator()   bshkbanimationgraph.cpp:3407
namespace f4m_14163aa80 {
namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
};

class hkaSkeleton
{
public:
    char pad00[0x58];
    hkStringPtr* m_floatSlots;          // 0x58 (hkArray<hkStringPtr> data)
};

template <class T>
class hkRefPtr
{
public:
    T* operator->() const { return m_pntr; }
    T* m_pntr;
};

class NiAVObject;

class BShkNonTransformController
{
public:
    class ConstructionInfo
    {
    public:
        explicit ConstructionInfo(const hkStringPtr& arName) : pName(&arName)
        {
            ParseName();
        }

        const hkStringPtr* pName;       // 0x00
        NiAVObject* pRoot;              // 0x08
        char pad10[0x44];
        char Params[0x4c];              // 0x54

    protected:
        void ParseName();
    };

    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Init(char* apParams, NiAVObject* apRoot);

    unsigned int uiSource;              // 0x08
    void* spTarget;                     // 0x10
};

class NonTransControllerTargetFinder
{
public:
    BSContainer::ForEachResult operator()(BShkNonTransformController* apController);

    hkRefPtr<const hkaSkeleton> pSkeleton;  // 0x00
    NiAVObject* pRoot;                      // 0x08
    unsigned int uiFloatSlots;              // 0x10
};

// src: PC_PDB_2019 0x14163aa80
BSContainer::ForEachResult NonTransControllerTargetFinder::operator()(BShkNonTransformController* apController)
{
    if (apController && (unsigned int)(int)apController->uiSource < uiFloatSlots)
    {
        BShkNonTransformController::ConstructionInfo cinfo(pSkeleton->m_floatSlots[(int)apController->uiSource]);
        cinfo.pRoot = pRoot;
        apController->Init(cinfo.Params, cinfo.pRoot);
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace f4m_14163aa80

// @f4 0x14163aae0
// BShkbAnimationGraphInternal::PublishChannelsFunctor::operator()   bshkbanimationgraph.cpp:1713
namespace f4m_14163aaf0 {
uint64_t BSTObjectArena_Reserve(uint64_t);
uint64_t BSFixedString_ctor_3(uint64_t, uint64_t);

uint32_t BShkbAnimationGraphInternal_PublishChannelsFunctor_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult1 = BSTObjectArena_Reserve(value1);
    if (callResult1 == 0) {
        return 1;
    }
    BSFixedString_ctor_3(callResult1, arg2);
    return 1;
}
}   // namespace f4m_14163aaf0

// @f4 0x14163acd0
// AutoRegisterFactory<`anonymous namespace'::BShkbAnimationGraphLoadScrapper,BSTFactoryManager<BSFixedString,BSAnimationGraphLoadScrapper,2,BSTSingletonImplicit> >::`scalar deleting destructor'
namespace f4m_14163ace0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSAnimationGraphLoadScrapper, vtable slot 0 is its scalar deleting destructor)
class BSAnimationGraphLoadScrapper
{
public:
	virtual ~BSAnimationGraphLoadScrapper() {}

	void* AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags);
};

void* BSAnimationGraphLoadScrapper::AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags)
{
	this->BSAnimationGraphLoadScrapper::~BSAnimationGraphLoadScrapper();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14163ace0

// @f4 0x14163b740
// BSAnimationGraphLoadScrapper::`scalar deleting destructor'
namespace f4m_14163b750 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSAnimationGraphLoadScrapper, vtable slot 0 is its scalar deleting destructor)
class BSAnimationGraphLoadScrapper
{
public:
	virtual ~BSAnimationGraphLoadScrapper() {}

	void* BSAnimationGraphLoadScrapper_scalar_deleting_destructor(unsigned int flags);
};

void* BSAnimationGraphLoadScrapper::BSAnimationGraphLoadScrapper_scalar_deleting_destructor(unsigned int flags)
{
	this->BSAnimationGraphLoadScrapper::~BSAnimationGraphLoadScrapper();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14163b750

// @f4 0x14163b800
// BSIRagdollDriver::`scalar deleting destructor'
namespace f4m_14163b810 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSIRagdollDriver, vtable slot 0 is its scalar deleting destructor)
class BSIRagdollDriver
{
public:
	virtual ~BSIRagdollDriver() {}

	void* BSIRagdollDriver_scalar_deleting_destructor(unsigned int flags);
};

void* BSIRagdollDriver::BSIRagdollDriver_scalar_deleting_destructor(unsigned int flags)
{
	this->BSIRagdollDriver::~BSIRagdollDriver();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14163b810

// @f4 0x14163b850
// BShkbAnimationGraph::`scalar deleting destructor'
namespace f4m_14163b860 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BShkbAnimationGraph_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* BShkbAnimationGraph_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BShkbAnimationGraph_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_14163b860

// @f4 0x14163b8b0
// `anonymous namespace'::BShkbAnimationGraphLoadScrapper::`scalar deleting destructor'
namespace f4m_14163b8c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSAnimationGraphLoadScrapper, vtable slot 0 is its scalar deleting destructor)
class BSAnimationGraphLoadScrapper
{
public:
	virtual ~BSAnimationGraphLoadScrapper() {}

	void* BShkbAnimationGraphLoadScrapper_scalar_deleting_destructor(unsigned int flags);
};

void* BSAnimationGraphLoadScrapper::BShkbAnimationGraphLoadScrapper_scalar_deleting_destructor(unsigned int flags)
{
	this->BSAnimationGraphLoadScrapper::~BSAnimationGraphLoadScrapper();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14163b8c0

// @f4 0x14163b950
// `anonymous namespace'::GraphPhysicsStepListener::`scalar deleting destructor'
namespace f4m_14163b960 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void GraphPhysicsStepListener_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GraphPhysicsStepListener_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GraphPhysicsStepListener_dtor(apArg1, apArg2);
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
}   // namespace f4m_14163b960

// @f4 0x14163bc40
// `anonymous namespace'::SynchronizedClipNameVisitor::`scalar deleting destructor'
namespace f4m_14163bc50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSAnimGraphVisit_BShkbVisitor_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* SynchronizedClipNameVisitor_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSAnimGraphVisit_BShkbVisitor_dtor(apArg1, apArg2);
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
}   // namespace f4m_14163bc50

// @f4 0x14163bcf0
// `anonymous namespace'::hkBSFinishGraphPhysicsUpdateTask::`scalar deleting destructor'
namespace f4m_14163bd00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14163bd00(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14163bd00

// @f4 0x14163bf10
// hkbGeneratorOutput::`scalar deleting destructor'
namespace f4m_14163bf20 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct TlsBlock_14163bf20
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct Object_14163bf20
{
    void* unk00;
    uint8_t unk08;
};

void hkMemoryRouter_easyFree(void* context, void* value);

Object_14163bf20* hkbGeneratorOutput_scalar_deleting_destructor(Object_14163bf20* object, int flags)
{
    if (object->unk08)
    {
        void* value = object->unk00;
        TlsBlock_14163bf20* tls = (TlsBlock_14163bf20*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkMemoryRouter_easyFree(tls->unk58, value);
    }

    if (flags & 1)
    {
        TlsBlock_14163bf20* tls = (TlsBlock_14163bf20*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void** vtable = *(void***)tls->unk58;
        ((void (*)(void*, Object_14163bf20*, int))vtable[2])(tls->unk58, object, 0x10);
    }

    return object;
}
}   // namespace f4m_14163bf20

// @f4 0x14163c940
// `anonymous namespace'::GraphPhysicsStepListener::AfterWholePhysicsUpdate_FinishImpl   bshkbanimationgraph.cpp:348
namespace f4m_14163c950 {
// src: PC_PDB_2019 0x14163c950

extern uint32_t hkMonitorStream_m_instance;
extern void* (*imp_TlsGetValue)(uint32_t tlsIndex);
extern uint8_t DAT_142dbf218;
extern uint8_t DAT_142c630d0;

struct CharacterState_14163c950
{
    uint8_t unk00[0x1e];
    uint8_t animated;
};

struct AnimationGraph_14163c950
{
    virtual void Release(int flags) = 0;

    long refCount;
    uint8_t unk0c[0x1fc];
    CharacterState_14163c950* character;
};

struct Transform_14163c950
{
    uint8_t unk00[0x30];
};

void BShkbAnimationGraph_MoveCharacter(AnimationGraph_14163c950* graph, const Transform_14163c950& transform);

struct ProfileEntry_14163c950
{
    void* marker;
    uint32_t timestamp;
    uint32_t unk0c;
};

struct ThreadLog_14163c950
{
    uint64_t unk00;
    ProfileEntry_14163c950* current;
    uint64_t unk10;
    ProfileEntry_14163c950* end;
};

static inline void PushProfileEntry_14163c950(ThreadLog_14163c950* log, void* marker)
{
    ProfileEntry_14163c950* entry = log->current;
    if (entry < log->end)
    {
        entry->marker = marker;
        uint32_t* ts = &entry->timestamp;
        *ts = static_cast<uint32_t>(__rdtsc());
        log->current = entry + 1;
    }
}

static inline void ReleaseGraph_14163c950(AnimationGraph_14163c950* graph)
{
    if (_InterlockedDecrement(&graph->refCount) == 0)
        graph->Release(1);
}

struct AnimationState_14163c950
{
    uint8_t unk00[0x10];
    uint32_t activeCount;
    AnimationGraph_14163c950* activeGraphs[1];
    uint8_t unk20[0xe8];
    BSTArrayHeapAllocator pendingGraphs;
    uint32_t pendingCount;
    uint8_t unk11c[0xc];
    Transform_14163c950* transforms;
    uint8_t unk130[8];
    uint32_t transformCount;
};

void GraphPhysicsStepListener_AfterWholePhysicsUpdate_FinishImpl(AnimationState_14163c950* state)
{
    ThreadLog_14163c950* log = static_cast<ThreadLog_14163c950*>(imp_TlsGetValue(hkMonitorStream_m_instance));
    PushProfileEntry_14163c950(log, &DAT_142dbf218);

    uint32_t pendingCount = state->pendingCount;

    for (uint32_t index = 0; index < state->activeCount; ++index)
    {
        AnimationGraph_14163c950* graph = state->activeGraphs[index];
        BShkbAnimationGraph_MoveCharacter(graph, state->transforms[index]);
        graph->character->animated = 0;
        AnimationGraph_14163c950* stored = state->activeGraphs[index];
        if (stored != 0)
        {
            state->activeGraphs[index] = 0;
            ReleaseGraph_14163c950(stored);
        }
    }

    for (uint32_t index = 0; index < pendingCount; ++index)
    {
        AnimationGraph_14163c950* graph = static_cast<AnimationGraph_14163c950**>(state->pendingGraphs.data)[index];
        BShkbAnimationGraph_MoveCharacter(graph, state->transforms[state->activeCount + index]);
        graph->character->animated = 0;
    }

    (&state->activeCount)[0] = 0;

    if (state->pendingGraphs.data != 0)
    {
        AnimationGraph_14163c950** slots = static_cast<AnimationGraph_14163c950**>(state->pendingGraphs.data);
        uint32_t count = state->pendingCount;
        if (count != 0)
        {
            for (size_t remaining = count; remaining != 0; --remaining)
            {
                AnimationGraph_14163c950* graph = *slots;
                if (graph != 0)
                    ReleaseGraph_14163c950(graph);
                ++slots;
            }
        }
        state->pendingGraphs.Deallocate();
        state->pendingCount = 0;
    }

    if (state->transforms != 0)
        state->transformCount = 0;

    PushProfileEntry_14163c950(log, &DAT_142c630d0);
}
}   // namespace f4m_14163c950

// @f4 0x14163cb00
// `anonymous namespace'::GraphPhysicsStepListener::AfterWholePhysicsUpdate_GenerateGraphImpl   bshkbanimationgraph.cpp:321
namespace f4m_14163cb10 {
extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
  struct TimerCommand {
    const char *name;
    unsigned ticks;
  };
  char *m_start;
  TimerCommand *m_end;
  char *m_capacity;
  TimerCommand *m_capacityMinus16;
  void timer(const char *name) throw() {
    if (m_end < m_capacityMinus16) {
      TimerCommand *entry = m_end;
      entry->name = name;
      entry->ticks = static_cast<unsigned>(__rdtsc());
      m_end = entry + 1;
    }
  }
  static hkMonitorStream &getInstance() throw() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }
};

extern const char DAT_142dbf1d0[];
extern const hkVector4f DAT_143828650, DAT_143828480;
class BShkbAnimationGraph {
public:
  struct DeferredMove {
    hkVector4f translation, rotation, scale;
  };
};
template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  unsigned AddN(const T &, unsigned);
  T *begin() { return static_cast<T *>(data); }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};
namespace {
class hkBSFinishGraphPhysicsUpdateTask : public hkReferencedObject {
  BShkbAnimationGraph *m_graph;
  BShkbAnimationGraph::DeferredMove *m_move;

public:
  hkBSFinishGraphPhysicsUpdateTask(BShkbAnimationGraph *graph,
                                   BShkbAnimationGraph::DeferredMove *move)
      : m_graph(graph), m_move(move) {}
  virtual void process();
};
} // namespace
struct hkTaskGraph {
  struct Task {
    hkRefPtr<hkReferencedObject> m_task;
    int m_multiplicity;
  };
  hkArray<Task> m_tasks;
};
class GraphPhysicsStepListener {
  void *m_world;
  unsigned m_numGraphs;
  BShkbAnimationGraph *m_graphs[30];
  BSTArray<BShkbAnimationGraph *, BSTArrayHeapAllocator> m_otherGraphs;
  void *m_graphState;
  BSTArray<BShkbAnimationGraph::DeferredMove, BSTArrayHeapAllocator>
      m_deferredMoves;

public:
  virtual void AfterWholePhysicsUpdate_GenerateGraphImpl(int, hkTaskGraph *);
};
// src: PC_PDB_2019 0x14163cb10
void GraphPhysicsStepListener::AfterWholePhysicsUpdate_GenerateGraphImpl(
    int aiNumThreads, hkTaskGraph *apTaskGraphOut) {
  hkMonitorStream &stream = hkMonitorStream::getInstance();
  stream.timer(DAT_142dbf1d0);
  unsigned count = m_otherGraphs.size;
  BShkbAnimationGraph::DeferredMove identityMove;
  identityMove.translation.setZero();
  identityMove.rotation = DAT_143828650;
  identityMove.scale = DAT_143828480;
  m_deferredMoves.AddN(identityMove, m_numGraphs + count);
  for (unsigned i = 0; i < m_numGraphs; ++i) {
    hkReferencedObject *task = new hkBSFinishGraphPhysicsUpdateTask(
        m_graphs[i], m_deferredMoves.begin() + i);
    hkTaskGraph::Task &info = apTaskGraphOut->m_tasks.expandOne();
    info.m_task.setAndDontIncrementRefCount(task);
    info.m_multiplicity = 1;
  }
  for (unsigned i = 0; i < count; ++i) {
    hkReferencedObject *task = new hkBSFinishGraphPhysicsUpdateTask(
        m_otherGraphs[i], &m_deferredMoves[m_numGraphs + i]);
    hkTaskGraph::Task &info = apTaskGraphOut->m_tasks.expandOne();
    info.m_task.setAndDontIncrementRefCount(task);
    info.m_multiplicity = 1;
  }
  stream.timer(DAT_142c630d0);
}
}   // namespace f4m_14163cb10

// @f4 0x14163d010
// `anonymous namespace'::GraphPhysicsStepListener::BeforeWholePhysicsUpdate_GenerateGraphImpl   bshkbanimationgraph.cpp:300
namespace f4m_14163d020 {
extern "C" {
__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
void BShkbAnimationGraph_BeforeWholePhysicsUpdate(void*, void*);
extern unsigned long hkMonitorStream_m_instance;
}

struct MonitorEntry {
    const char* name;
    uint32_t time;
    uint32_t pad;
};

struct MonitorStream {
    void* pad0;
    MonitorEntry* cur;
    void* pad10;
    MonitorEntry* end;
};

struct PhysicsStepListener {
    uint8_t pad0[0x10];
    uint32_t inlineCount;
    uint32_t pad14;
    void* inlineArr[30];
    void** extraArr;
    uint32_t extraCap;
    uint32_t pad114;
    uint32_t extraCount;
};

extern "C" void GraphPhysicsStepListener_BeforeWholePhysicsUpdate_GenerateGraphImpl(PhysicsStepListener* self, int aiNumThreads, void* apTaskGraphOut) {
    (void)aiNumThreads; (void)apTaskGraphOut;
    MonitorStream* stream = (MonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
    if (stream->cur < stream->end) {
        MonitorEntry* e = stream->cur;
        e->name = "TtGraphPhysicsStepListener-BeforeWholePhysicsUpdate";
        e->time = (uint32_t)__rdtsc();
        stream->cur = e + 1;
    }

    if (self->inlineCount != 0) {
        char buf[0x8000];
        void* aligned = (void*)(((uintptr_t)buf + 15) & ~(uintptr_t)15);
        for (uint32_t i = 0; i < self->inlineCount; ++i) {
            BShkbAnimationGraph_BeforeWholePhysicsUpdate(self->inlineArr[i], aligned);
        }
        uint32_t extra = self->extraCount;
        for (uint32_t i = 0; i < extra; ++i) {
            BShkbAnimationGraph_BeforeWholePhysicsUpdate(self->extraArr[i], aligned);
        }
    }

    if (stream->cur < stream->end) {
        MonitorEntry* e = stream->cur;
        e->name = "Et";
        e->time = (uint32_t)__rdtsc();
        stream->cur = e + 1;
    }
}
}   // namespace f4m_14163d020

// @f4 0x14163f490
// BSTObjectArena<hkbNode *,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_14163f4a0 {
struct FreeListPage
{
    void* slots[32];
    FreeListPage* next;
};

struct PagedFreeList
{
    void* allocator;
    FreeListPage* head;
    FreeListPage** tailLink;
    FreeListPage* lastPage;
    FreeListPage* recycledPages;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(PagedFreeList* list, FreeListPage* page);

void BSTObjectArena_ClearFront_2(PagedFreeList* list, bool releasePage)
{
    ++list->readCursor;
    FreeListPage*& head = list->head;
    FreeListPage* page = head;
    FreeListPage** nextLink = &page->next;
    if (reinterpret_cast<uintptr_t>(list->readCursor) >= reinterpret_cast<uintptr_t>(nextLink)) {
        FreeListPage* next = *nextLink;
        if (page == list->lastPage) {
            list->tailLink = &head;
            list->writeCursor = 0;
            list->readCursor = 0;
            list->lastPage = 0;
        } else {
            list->readCursor = next->slots;
        }

        if (releasePage) {
            BSTObjectArenaScrapAlloc_Deallocate(list, page);
        } else {
            *nextLink = list->recycledPages;
            list->recycledPages = head;
        }
        head = next;
    }
    --list->count;
}
}   // namespace f4m_14163f4a0

// @f4 0x14163fd00
// BSTArray<BShkbUtils::SavedLookAtModifierBoneData,BSScrapArrayAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_14163fd10 {
extern const hkVector4 DAT_142c4c7e0;

namespace BShkbUtils {

// A Havok vector kept as raw bytes, so a saved struct needs no 16-byte alignment.
struct SavedHavokVectorData {
    void Set(const hkVector4& vector) { memcpy_s(VectorData, sizeof(VectorData), &vector, sizeof(vector)); }

    char VectorData[16];
};

// A Havok quaternion kept as raw bytes.
struct SavedHavokQuaternionData {
    void Set(const hkQuaternion& quaternion) { memcpy_s(QuaternionData, sizeof(QuaternionData), &quaternion, sizeof(quaternion)); }

    char QuaternionData[16];
};

// A Havok transform kept as raw bytes.
struct SavedHavokQsTransformData {
    void Set(const hkQsTransform& transform) { memcpy_s(TransformData, sizeof(TransformData), &transform, sizeof(transform)); }

    char TransformData[48];
};

// One bone of a saved look-at modifier.
struct SavedLookAtModifierBoneData {
    SavedLookAtModifierBoneData()
    {
        hkVector4 fwdAxis = DAT_142c4c7e0;
        fCurrentGain = 0.0f;
        fDefaultOffsetFwd = 0.0f;
        fDefaultOffsetVert = 0.0f;
        fCustomOffsetFwd = 0.0f;
        fCustomOffsetVert = 0.0f;
        fCurrentOffsetFwd = 0.0f;
        fCurrentOffsetVert = 0.0f;
        CurrentFwdAxisLS.Set(fwdAxis);
        hkQuaternion rotation;
        rotation.setIdentity();
        CurrentRotMS.Set(rotation);
        hkQsTransform customMS;
        customMS.setIdentity();
        CustomRefTransformMS.Set(customMS);
        hkQsTransform customLS;
        customLS.setIdentity();
        CustomRefTransformLS.Set(customLS);
        hkQsTransform currentMS;
        currentMS.setIdentity();
        CurrentRefTransformMS.Set(currentMS);
        hkQsTransform currentLS;
        currentLS.setIdentity();
        CurrentRefTransformLS.Set(currentLS);
    }

    SavedHavokVectorData CurrentFwdAxisLS;           // 0x00
    SavedHavokQuaternionData CurrentRotMS;           // 0x10
    float fCurrentGain;                              // 0x20
    float fDefaultOffsetFwd;                         // 0x24
    float fDefaultOffsetVert;                        // 0x28
    SavedHavokQsTransformData CustomRefTransformMS;  // 0x2c
    SavedHavokQsTransformData CustomRefTransformLS;  // 0x5c
    float fCustomOffsetFwd;                          // 0x8c
    float fCustomOffsetVert;                         // 0x90
    SavedHavokQsTransformData CurrentRefTransformMS; // 0x94
    SavedHavokQsTransformData CurrentRefTransformLS; // 0xc4
    float fCurrentOffsetFwd;                         // 0xf4
    float fCurrentOffsetVert;                        // 0xf8
};

}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount);
};

// src: PC_PDB_2019 0x14163fd10
template <>
void BSTArray<BShkbUtils::SavedLookAtModifierBoneData, BSScrapArrayAllocator>::ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BShkbUtils::SavedLookAtModifierBoneData* item = static_cast<BShkbUtils::SavedLookAtModifierBoneData*>(QBuffer()) + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i, ++item)
        new (item) BShkbUtils::SavedLookAtModifierBoneData;
}
}   // namespace f4m_14163fd10

// @f4 0x141640cb0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BShkbUtils::SavedLookAtModifierData,BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedLookAtModifierData> > >::GetAt   bsthashmap.h:211
namespace f4m_141640cc0 {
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
bool BSTHashMapBase_GetAt_3(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_141640cc0

// @f4 0x141641400
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedLookAtModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:1133
namespace f4m_141641410 {
// BSTScatterTableBase_GetAtImpl_4: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141641410
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_4(void* const& a_key, void* a_value);
};

void Table_141641410::BSTScatterTableBase_GetAtImpl_4(void* const& a_key, void* a_value)
{
	Table_141641410* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_141641410

// @f4 0x1416419a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedLookAtModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:236
namespace f4m_1416419b0 {
namespace BSStringPool { class Entry; }

class ScrapHeap;
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};

namespace BShkbUtils {
struct SavedLookAtModifierBoneData;
struct SavedLookAtModifierData {
    bool flags[3];
    float weight;
    bool targetInsideLimits;
    BSTArray<SavedLookAtModifierBoneData, BSScrapArrayAllocator> bones;
    BSTArray<SavedLookAtModifierBoneData, BSScrapArrayAllocator> eyeBones;
};
}

template <class Key, class Value> struct BSTScatterTableDefaultKVStorage {
    Key key;
    Value value;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> class BSTScatterTableScrapAllocator;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value> {
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, template <class, class> class Storage, class Hash, class Allocator,
          unsigned InitialSize>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Hash HashPolicy;
};

template <class Traits> class BSTScatterTableKernel : private Traits, private Traits::HashPolicy {
    typedef typename Traits::EntryType Entry;

public:
    Entry* GetNewEntry(Entry* apTable);

private:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

typedef BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedLookAtModifierData,
                             BSTScatterTableDefaultKVStorage> LookAtEntry;
typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedLookAtModifierData,
                              BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<LookAtEntry>, 8> LookAtTraits;

// src: PC_PDB_2019 0x1416419b0
template <> LookAtEntry* BSTScatterTableKernel<LookAtTraits>::GetNewEntry(LookAtEntry* apTable)
{
    Entry* result = nullptr;
    if (uiFree) {
        const unsigned mask = uiSize - 1;
        do {
            Entry* entry = apTable + (uiLastFree = (uiLastFree - 1) & mask);
            if (!entry->pNext)
                result = entry;
        } while (!result);
        --uiFree;
    }
    return result;
}
}   // namespace f4m_1416419b0

// @f4 0x141641ab0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedStateMachineData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:236
namespace f4m_141641ac0 {
namespace BSStringPool { class Entry; }

namespace BShkbUtils {
struct SavedStateMachineData {
    BSFixedString stateName;
    uint64_t transitionState;
    uint32_t stateTime;
    uint16_t stateIDs[4];
};
}

template <class Key, class Value> struct BSTScatterTableDefaultKVStorage {
    Key key;
    Value value;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> class BSTScatterTableScrapAllocator;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value> {
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, template <class, class> class Storage, class Hash, class Allocator,
          unsigned InitialSize>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Hash HashPolicy;
};

template <class Traits> class BSTScatterTableKernel : private Traits, private Traits::HashPolicy {
    typedef typename Traits::EntryType Entry;

public:
    Entry* GetNewEntry(Entry* apTable);

private:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

typedef BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedStateMachineData,
                             BSTScatterTableDefaultKVStorage> SavedStateEntry;
typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedStateMachineData,
                              BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<SavedStateEntry>, 8> SavedStateTraits;

// src: PC_PDB_2019 0x141641ac0
template <> SavedStateEntry* BSTScatterTableKernel<SavedStateTraits>::GetNewEntry(SavedStateEntry* apTable)
{
    Entry* result = nullptr;
    if (uiFree) {
        const unsigned mask = uiSize - 1;
        do {
            Entry* entry = apTable + (uiLastFree = (uiLastFree - 1) & mask);
            if (!entry->pNext)
                result = entry;
        } while (!result);
        --uiFree;
    }
    return result;
}
}   // namespace f4m_141641ac0

// @f4 0x141645390
// `anonymous namespace'::BShkbAnimationGraphLoadScrapper::ScrapLoadDataImpl   bshkbanimationgraph.cpp:3451
namespace f4m_1416453a0 {
struct Localm3d8;

struct Localm3d8
{
	char pad00[0x3d0];
};

void BShkbAnimationGraph_ctor(void*, unsigned int, unsigned int);
void BShkbAnimationGraph_LoadImpl(void*, unsigned __int64);
void BShkbAnimationGraph_dtor(void*);

void BShkbAnimationGraphLoadScrapper_ScrapLoadDataImpl(void*, unsigned __int64 auiArg1)
{
	Localm3d8 kLocalm3d8;
	BShkbAnimationGraph_ctor(&kLocalm3d8, 0, 0);
	BShkbAnimationGraph_LoadImpl(&kLocalm3d8, auiArg1);
	BShkbAnimationGraph_dtor(&kLocalm3d8);
}
}   // namespace f4m_1416453a0

// @f4 0x141647300
// BSTArray<LoadedBehavior,BSTSmallArrayHeapAllocator<8> >::SetSize   bstarray.inl:380
namespace f4m_141647310 {
extern "C" {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool BSScrapArrayAllocator_Allocate(void* alloc, uint32_t count, uint32_t itemSize);
bool BSScrapArrayAllocator_Reallocate(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool BSTSmallArrayHeapAllocatorCore_Allocate(void* alloc, uint32_t count, uint32_t itemSize, uint32_t localSize);
bool BSTSmallArrayHeapAllocatorCore_Reallocate(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* alloc);
void BSTArrayBase_dtor(void* base);
void op_delete_array(void* ptr);
}

extern "C" void BSTArray_ConstructDefaultItems(void* arr, uint32_t startIndex, uint32_t count);
extern "C" void BSTArray_DestructItems_5(void* arr, uint32_t startIndex, uint32_t count);

class SmallAlloc_141647310 {
public:
    void* GetData() {
        return local ? static_cast<void*>(localBuf) : heapData;
    }
    uint32_t GetCapacity() const {
        return capacity;
    }
    bool Allocate(uint32_t count, uint32_t itemSize) {
        return BSTSmallArrayHeapAllocatorCore_Allocate(this, count, itemSize, 8u);
    }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) {
        return BSTSmallArrayHeapAllocatorCore_Reallocate(this, minCount, frontCount, shiftCount, backCount, itemSize, 8u);
    }

    uint32_t capacity : 31;
    uint32_t local : 1;
    uint32_t unk04;
    union {
        void* heapData;
        uint8_t localBuf[8];
    };
};


struct hkRefObj_141647310 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void removeReferenceLockUnchecked();
    union {
        struct {
            uint16_t memSizeAndFlags;
            uint16_t refCount;
        };
        long memSizeAndRefCount;
    };
    void removeReference() {
        if (refCount != 0) {
            long cur, next;
            do {
                cur = memSizeAndRefCount;
                next = (cur & ~0xffff) | ((cur - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, next, cur) != cur);
            if ((next & 0xffff) == 0) {
                removeReferenceLockUnchecked();
            }
        }
    }
};

struct Elem_141647310 {
    hkRefObj_141647310* ptr;
    ~Elem_141647310() {
        if (ptr) {
            ptr->removeReference();
        }
    }
};

class BSTArraySetSize_141647310 : public SmallAlloc_141647310, public BSTArrayBase {
public:

    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x141647310
bool BSTArraySetSize_141647310::SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (GetData()) {
            uint32_t count = size;
            Elem_141647310* p = static_cast<Elem_141647310*>(GetData());
            for (uint32_t i = 0; i < count; ++i) {
                p->~Elem_141647310();
                ++p;
            }
            size = 0;
        }
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > GetCapacity()) {
        if (GetCapacity() == 0) {
            ok = Allocate(newSize, sizeof(Elem_141647310));
        } else {
            ok = Reallocate(newSize, size, 0, 0, sizeof(Elem_141647310));
        }
        if (ok) {
            BSTArray_ConstructDefaultItems(this, size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_DestructItems_5(this, newSize, size - newSize);
    } else {
        BSTArray_ConstructDefaultItems(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_141647310

// @f4 0x1416476f0
// BSTScatterTableDefaultKVStorage<BSFixedString,BShkbUtils::SavedLookAtModifierData>::SetValue   bstscattertable.h:1617
namespace f4m_141647700 {
struct SettingsRecord;

struct SettingsRecordArray
{
    void* allocator;
    SettingsRecord* records;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

void BSTArray_CopyTo(const SettingsRecordArray* source, SettingsRecordArray* destination);

struct Settings
{
    uint8_t enabled;
    uint8_t mode;
    uint8_t quality;
    uint32_t options;
    uint8_t filter;
    SettingsRecordArray primaryRecords;
    SettingsRecordArray secondaryRecords;
};

struct SettingsObject
{
    virtual ~SettingsObject();
    Settings settings;
    void BSTScatterTableDefaultKVStorage_SetValue_2(const Settings& source);
};

void SettingsObject::BSTScatterTableDefaultKVStorage_SetValue_2(const Settings& source)
{
    settings.enabled = source.enabled;
    settings.mode = source.mode;
    settings.quality = source.quality;
    settings.options = source.options;
    settings.filter = source.filter;
    BSTArray_CopyTo(&source.primaryRecords, &settings.primaryRecords);
    return BSTArray_CopyTo(&source.secondaryRecords, &settings.secondaryRecords);
}
}   // namespace f4m_141647700

// @f4 0x141647a40
// BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedLookAtModifierData,BSTScatterTableDefaultKVStorage>::SetValue   bstscattertable.h:79
namespace f4m_141647a50 {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x20];
};

struct Member30_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	char pad03[0x1];
	unsigned int u4;
	unsigned char u8;
	char pad09[0x7];
	Member10_Arg1 k10;
	Member30_Arg1 k30;
};

struct Member18_Object
{
	char data[0x20];
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned char u8;
	unsigned char u9;
	unsigned char ua;
	char pad0b[0x1];
	unsigned int uc;
	unsigned char u10;
	char pad11[0x7];
	Member18_Object k18;
	Member38_Object k38;
};

void BSTArray_CopyTo(void*, void*);

void BSTScatterTableEntry_SetValue_2(Object* apThis, Arg1* apArg1)
{
	apThis->u8 = (unsigned char)apArg1->u0;
	apThis->u9 = (unsigned char)apArg1->u1;
	apThis->ua = (unsigned char)apArg1->u2;
	apThis->uc = apArg1->u4;
	apThis->u10 = (unsigned char)apArg1->u8;
	BSTArray_CopyTo(&apArg1->k10, &apThis->k18);
	BSTArray_CopyTo(&apArg1->k30, &apThis->k38);
}
}   // namespace f4m_141647a50

// @f4 0x141647cd0
// `anonymous namespace'::SynchronizedClipNameVisitor::Visit   bshkbanimationgraph.cpp:443
namespace f4m_141647ce0 {
class hkbNode;
namespace BShkbUtils {
class GraphTraverser;
}
uint64_t SynchronizedClipNameVisitor_Visit(int64_t a1,uint8_t *a2);
namespace BShkbUtils {
class GraphTraverser {
public:
    hkbNode * Next();
};
}

bool BSTScatterTableBase_SetAtImpl_29(uint8_t *, uint8_t *, uint8_t *);
void BSTBTreePolicy_dtor(uint8_t *);
void BSTObjectArena_dtor(uint8_t *);
uint8_t BShkbUtils_GraphTraverser_ctor(uint8_t *, int, uint8_t *);

uint64_t BSFixedString_ctor(uint8_t *, char *);
void BSFixedString_dtor(uint8_t *);

uint64_t SynchronizedClipNameVisitor_Visit(int64_t a1,uint8_t *a2)
{
    uint32_t v1;
    int64_t *v2;
    int64_t *v3;
    int64_t v4;
    uint8_t *v5;
    uint8_t *v6;
    char *v7;
    int64_t v8;
    uint64_t v9;
    uint8_t home_8[8];
    uint8_t s78[0x70];

    if ((((*(uint32_t *)(a1 + 0x10) & 1) == 0) || (*(int64_t *)(a1 + 8) == 0)) || (v8 = *(int64_t *)(*(int64_t *)(a1 + 8) + 0x80), v8 == 0)) {
        BShkbUtils_GraphTraverser_ctor(s78,*(uint32_t *)(a1 + 0x10),a2);
        v6 = ((uint8_t *)(((BShkbUtils::GraphTraverser *)(s78))->Next()));
        while (v6 != (uint8_t *)0x0) {
            if ((v6[0x43] == (uint8_t)0x13) && ((char *)(*(uint64_t *)(v6 + 0x38) & 0xfffffffffffffffe) != (char *)0x0)) {
                v5 = (uint8_t *) BSFixedString_ctor(home_8, (char *)(*(uint64_t *)(v6 + 0x38) & 0xfffffffffffffffe));
                BSTScatterTableBase_SetAtImpl_29((uint8_t *)(*(int64_t *)(a1 + 0x18) + 8),v5,v5);
                BSFixedString_dtor(home_8);
            }
            v6 = ((uint8_t *)(((BShkbUtils::GraphTraverser *)(s78))->Next()));
        }
        BSTBTreePolicy_dtor(s78 + 0x40);
        BSTObjectArena_dtor ((uint8_t *)s78);
    }
    else {
        v2 = *(int64_t **)(v8 + 0xe0);
        v1 = *(uint32_t *)(v2 + 1);
        if (v1 != 0) {
            v9 = (uint64_t)v1;
            v8 = 0;
            do {
                v3 = *(int64_t **)(v8 + *v2);
                if (((v3 != (int64_t *)0x0) && (v4 = *v3, v4 != 0)) && ((*(char *)(v4 + 0x43) == '\x13' && (v7 = (char *)(*(uint64_t *)(v4 + 0x38) & 0xfffffffffffffffe), v7 != (char *)0x0)))) {
                    v5 = (uint8_t *)BSFixedString_ctor(home_8,v7);
                    BSTScatterTableBase_SetAtImpl_29((uint8_t *)(*(int64_t *)(a1 + 0x18) + 8),v5,v5);
                    BSFixedString_dtor(home_8);
                }
                v8 = v8 + 8;
                v9 = v9 - 1;
            } while (v9 != 0);
        }
    }
    return 1;
}
}   // namespace f4m_141647ce0

// @f4 0x1416494f0
// hkArrayBase<hkaBone>::copy   hkarray.inl:99
namespace f4m_141649500 {
struct Payload_141649500
{
    char data[8];
};

void hkStringPtr_op_assign(Payload_141649500* dst, const Payload_141649500* src);

struct Element_141649500
{
    Payload_141649500 payload;      // 0x00
    uint8_t flag;                   // 0x08
    char pad09[7];

    Element_141649500& operator=(const Element_141649500& other)
    {
        if (this != &other)
        {
            hkStringPtr_op_assign(&payload, &other.payload);
            flag = other.flag;
        }
        return *this;
    }
};

void hkArrayBase_copy_5(Element_141649500* dst, const Element_141649500* src, int count)
{
    for (int i = 0; i < count; ++i)
        dst[i] = src[i];
}
}   // namespace f4m_141649500

// @f4 0x14164a250
// `anonymous namespace'::hkBSFinishGraphPhysicsUpdateTask::getName   bshkbanimationgraph.cpp:279
namespace f4m_14164a260 {
void hkStringBuf_op_assign(void*, const char*);

void hkBSFinishGraphPhysicsUpdateTask_getName(void* apArg1, void* apArg2)
{
    hkStringBuf_op_assign(apArg2, "Graph Finish Physics Step");
}
}   // namespace f4m_14164a260

// @f4 0x14164a280
// hkbRagdollInterface::getNumBones   hkbragdollinterface.inl:10
namespace f4m_14164a290 {
struct Object;
struct Object2;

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
    virtual Object2* vf10();
};

struct Object2
{
    uint8_t pad0[0x30];
    unsigned short m30; // +0x30
};


int hkbRagdollInterface_getNumBones(Object* apArg1)
{
    return apArg1->vf10()->m30;
}
}   // namespace f4m_14164a290

// @f4 0x14164a4f0
// `anonymous namespace'::hkBSFinishGraphPhysicsUpdateTask::process   bshkbanimationgraph.cpp:270
namespace f4m_14164a500 {
extern uint32_t hkMonitorStream_m_instance;
extern char DAT_142c630d0[];

void BShkbAnimationGraph_AfterWholePhysicsUpdate(void* first, void* buffer, void* second);

struct ProfileEvent_14164a500
{
    const char* name;               
    uint32_t time;                  
    uint32_t unk0c;                 
};

struct ProfileData_14164a500
{
    uint64_t unk00;                          
    ProfileEvent_14164a500* current;         
    uint64_t unk10;                          
    ProfileEvent_14164a500* end;             
};

static inline void PushEvent_14164a500(ProfileData_14164a500* data, const char* name)
{
    ProfileEvent_14164a500* event = data->current;
    if (event < data->end)
    {
        event->name = name;
        event->time = (uint32_t)__rdtsc();
        data->current = event + 1;
    }
}

struct Context_14164a500
{
    uint64_t unk00;   
    uint64_t unk08;   
    void* unk10;      
    void* unk18;      
};

void hkBSFinishGraphPhysicsUpdateTask_process(Context_14164a500* context)
{
    uint8_t scratch[0x8000];
    uint8_t* aligned = (uint8_t*)(((uintptr_t)scratch + 15) & ~(uintptr_t)15);

    ProfileData_14164a500* data = (ProfileData_14164a500*)TlsGetValue(hkMonitorStream_m_instance);
    PushEvent_14164a500(data, "TthkBSFinishGraphPhysicsStepTask");

    BShkbAnimationGraph_AfterWholePhysicsUpdate(context->unk10, aligned, context->unk18);

    data = (ProfileData_14164a500*)TlsGetValue(hkMonitorStream_m_instance);
    PushEvent_14164a500(data, DAT_142c630d0);
}
}   // namespace f4m_14164a500

// @f4 0x14164a5b0
// hkbBehaviorGraph::publicUpdateActiveNodes   hkbbehaviorgraph.h:613
namespace f4m_14164a5c0 {
uint64_t hkbBehaviorGraph_updateActiveNodes(uint64_t, uint64_t, uint32_t);
uint64_t hkbBehaviorGraph_updateSyncOnActiveNodes(uint64_t, uint64_t);

void hkbBehaviorGraph_publicUpdateActiveNodes(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1ac);
    if (value1 == 0) {
        return;
    }
    hkbBehaviorGraph_updateActiveNodes(arg1, arg2, 0);
    hkbBehaviorGraph_updateSyncOnActiveNodes(arg1, arg2);
    return;
}
}   // namespace f4m_14164a5c0

// @f4 0x14164ac90
// hkbCharacter::setProjectData   hkbcharacter.inl:106
namespace f4m_14164aca0 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_14164aca0 {
    // Takes the new reference, drops the old one.
    __forceinline hkRefPtr_14164aca0& operator=(hkReferencedObject* pointer)
    {
        if (pointer)
            pointer->addReference();
        if (object)
            object->removeReference();
        object = pointer;
        return *this;
    }
    hkReferencedObject* object;
};

// An object holding an hkRefPtr<T> at +0x88.  src: reasoned
struct HavokReferenceOwner_14164aca0 {
    void SetReference(hkReferencedObject* pointer);

    uint8_t unk000[0x88];
    hkRefPtr_14164aca0 object;
};

// src: reasoned name (replaces the held object)
void HavokReferenceOwner_14164aca0::SetReference(hkReferencedObject* pointer)
{
    object = pointer;
}
}   // namespace f4m_14164aca0

// @f4 0x142ae00b0
// `dynamic initializer for 'BShkbAnimationGraph::GraphTypeName''   bshkbanimationgraph.cpp:598
namespace f4m_142ae00c0 {
class BSFixedString;
extern BSFixedString BShkbAnimationGraph_GraphTypeName;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_GraphTypeName();
int atexit_f(void (*cleanup)());

// src: reasoned from the "BShkbAnimationGraph" string literal.
void InitializeBShkbAnimationGraphFixedString()
{
    BSFixedString_ctor(&BShkbAnimationGraph_GraphTypeName, "BShkbAnimationGraph");
    atexit_f(destroy_GraphTypeName);
}
}   // namespace f4m_142ae00c0

// @f4 0x142ae0100
// `anonymous namespace'::`dynamic initializer for 'NoMoreVariablesNameSC''   bshkbanimationgraph.cpp:112
namespace f4m_142ae0110 {
class BSFixedString;

extern BSFixedString NoMoreVariablesNameSC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_NoMoreVariablesNameSC();
extern int atexit_f(void (*cleanup)());

void init_NoMoreVariablesNameSC()
{
    BSFixedString_ctor(&NoMoreVariablesNameSC_f, "$-NoMoreVariables-$");
    atexit_f(destroy_NoMoreVariablesNameSC);
}
}   // namespace f4m_142ae0110

// @f4 0x142ae0130
// `anonymous namespace'::`dynamic initializer for 'StateIDVariableNameSC''   bshkbanimationgraph.cpp:111
namespace f4m_142ae0140 {
class BSFixedString;
extern BSFixedString StateIDVariableNameSC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_StateIDVariableNameSC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "iState" string literal.
void InitializeIStateFixedString()
{
    BSFixedString_ctor(&StateIDVariableNameSC_f, "iState");
    atexit_f(destroy_StateIDVariableNameSC);
}
}   // namespace f4m_142ae0140

// @f4 0x142ae05d0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ae05e0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ae05e0

// @f4 0x142ae0660
// `anonymous namespace'::`dynamic initializer for 'fminDynamicMotionLinVelSqrSC''   bshkbanimationgraph.cpp:3836
namespace f4m_142ae0670 {
extern __m128 minDynamicMotionLinVelSC_f;
extern float fminDynamicMotionLinVelSqrSC_f;

// Stores the squared length of the xyz part of the vector at 0x145b02e60.
void init_fminDynamicMotionLinVelSqrSC()
{
    __m128 v = minDynamicMotionLinVelSC_f;
    v = _mm_mul_ps(v, v);
    __m128 sum = _mm_add_ps(_mm_shuffle_ps(v, v, 0x55), _mm_shuffle_ps(v, v, 0));
    sum = _mm_add_ps(sum, _mm_shuffle_ps(v, v, 0xAA));
    _mm_store_ss(&fminDynamicMotionLinVelSqrSC_f, sum);
}
}   // namespace f4m_142ae0670

// @f4 0x142ae0690
// `anonymous namespace'::`dynamic initializer for 'minDynamicMotionLinVelSC''   bshkbanimationgraph.cpp:3835
namespace f4m_142ae06a0 {
extern __m128 DAT_142d411f0;
extern __m128 minDynamicMotionLinVelSC_f;

// src: REASONED; Copies the static scalar value.
void init_minDynamicMotionLinVelSC() {
    minDynamicMotionLinVelSC_f = DAT_142d411f0;
}
}   // namespace f4m_142ae06a0

// @f4 0x142ae06a0
// `anonymous namespace'::`dynamic initializer for 'registerBShkbAnimationGraphLoadScrapper''   bshkbanimationgraph.cpp:3458
namespace f4m_142ae06b0 {
extern unsigned char destroy_registerBShkbAnimationGraphLoadScrapper[];
extern unsigned char registerBShkbAnimationGraphLoadScrapper_f[];
extern unsigned char BShkbAnimationGraph_GraphTypeName[];
__int64 BSTSingletonImplicit_QInstance();
unsigned char BSTScatterTableKernel_SetAt_3(__int64, __int64, int, __int64, __int64, __int64);
void BSTScatterTableBase_Rehash_5(__int64);
void BSCRC32_GenerateCRC(__int64, __int64, int);
void atexit_f(__int64);

void init_registerBShkbAnimationGraphLoadScrapper(void)
{
    {
        __int64 v1003;
        __int64 v_lh2;
        __int64 v1008;
        __int64 v1017;
        __int64 v1018;
        unsigned int v1019;
        __int64 v1020;
        unsigned int v1034;
        int v_lh1;
        __int64 v1035;
        __int64 v1036;
        __int64 v1037;
        unsigned int v1038;
        __int64 v1039;
        __int64 v1040;
        unsigned char v1045;
        __int64 v1054;
        __int64 v1068;
        __int64 v1069;
        __int64 v1070;
        __int64 v1071;
        unsigned int v1072;
        __int64 v1073;
        unsigned char v1078;
        char v_lh0;
        v1003 = (__int64)((__int64)registerBShkbAnimationGraphLoadScrapper_f);
        v_lh2 = (__int64)(v1003);
        v1008 = (__int64)BSTSingletonImplicit_QInstance();
        v1017 = (__int64)((__int64)(*(__int64*)BShkbAnimationGraph_GraphTypeName));
        v1018 = (__int64)((__int64)&v_lh1);
        v1019 = (unsigned int)((unsigned int)0);
        v1020 = (__int64)(v1008 + (__int64)8);
        BSCRC32_GenerateCRC((__int64)(v1018), (__int64)(v1017), (int)((int)(v1019)));
        v1034 = (unsigned int)(v_lh1);
        v1035 = (__int64)(*(__int64*)((char*)(v1020) + 216));
        v1036 = (__int64)((__int64)&v_lh0);
        v1037 = (__int64)((__int64)BShkbAnimationGraph_GraphTypeName);
        v1038 = (unsigned int)(v1034);
        v1039 = (__int64)((__int64)&v_lh2);
        v1040 = (__int64)(v1020);
        v1045 = (unsigned char)BSTScatterTableKernel_SetAt_3((__int64)(v1040), (__int64)(v1035), (int)((int)(v1038)), (__int64)(v1037), (__int64)(v1039), (__int64)(v1036));
        if (v1045 == (unsigned char)0) {
            do {
                v1054 = (__int64)(v1020);
                BSTScatterTableBase_Rehash_5((__int64)(v1054));
                v1068 = (__int64)(*(__int64*)((char*)(v1020) + 216));
                v1069 = (__int64)((__int64)&v_lh0);
                v1070 = (__int64)((__int64)&v_lh2);
                v1071 = (__int64)((__int64)BShkbAnimationGraph_GraphTypeName);
                v1072 = (unsigned int)(v1034);
                v1073 = (__int64)(v1020);
                v1078 = (unsigned char)BSTScatterTableKernel_SetAt_3((__int64)(v1073), (__int64)(v1068), (int)((int)(v1072)), (__int64)(v1071), (__int64)(v1070), (__int64)(v1069));
            } while (v1078 == (unsigned char)0);
        }
    }
    __int64 v1087 = (__int64)((__int64)destroy_registerBShkbAnimationGraphLoadScrapper);
    return atexit_f((__int64)(v1087));
}
}   // namespace f4m_142ae06b0

// @f4 0x142ae0760
// `anonymous namespace'::`dynamic initializer for 's_stepListener''   bshkbanimationgraph.cpp:395
namespace f4m_142ae0770 {
struct GlobalObject;
extern GlobalObject DAT_145b02d10;
void GraphPhysicsStepListener_ctor(GlobalObject* object);
void destroy_s_stepListener();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_s_stepListener()
{
    GraphPhysicsStepListener_ctor(&DAT_145b02d10);
    return atexit_f(destroy_s_stepListener);
}
}   // namespace f4m_142ae0770

// @f4 0x142ae0780
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ae0790 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145b02e74;
extern float DAT_145b02e78;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145b02e74 = fBS2HkScaleSC_f;
	DAT_145b02e78 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ae0790

// @f4 0x142bfc0e0
// `dynamic atexit destructor for 'BShkbAnimationGraph::GraphTypeName''
namespace f4m_142bfc0f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BShkbAnimationGraph_GraphTypeName;
void BSFixedString_dtor(void *object);

void destroy_GraphTypeName() { BSFixedString_dtor(&BShkbAnimationGraph_GraphTypeName); }
}   // namespace f4m_142bfc0f0

// @f4 0x142bfc100
// `anonymous namespace'::`dynamic atexit destructor for 'NoMoreVariablesNameSC''
namespace f4m_142bfc110 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NoMoreVariablesNameSC_f;
void BSFixedString_dtor(void *object);

void destroy_NoMoreVariablesNameSC() { BSFixedString_dtor(&NoMoreVariablesNameSC_f); }
}   // namespace f4m_142bfc110

// @f4 0x142bfc110
// `BSAnimationGraphEventUtils::QStateEnterPayload'::`2'::`dynamic atexit destructor for 'StateEnterPayloadNameSC''
namespace f4m_142bfc120 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StateEnterPayloadNameSC_f;
void BSFixedString_dtor(void *object);

void QStateEnterPayload_2_destroy_StateEnterPayloadNameSC() { BSFixedString_dtor(&StateEnterPayloadNameSC_f); }
}   // namespace f4m_142bfc120

// @f4 0x142bfc120
// `BSAnimationGraphEventUtils::QStateExitPayload'::`2'::`dynamic atexit destructor for 'StateExitPayloadNameSC''
namespace f4m_142bfc130 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StateExitPayloadNameSC_f;
void BSFixedString_dtor(void *object);

void QStateExitPayload_2_destroy_StateExitPayloadNameSC() { BSFixedString_dtor(&StateExitPayloadNameSC_f); }
}   // namespace f4m_142bfc130

// @f4 0x142bfc130
// `anonymous namespace'::`dynamic atexit destructor for 'StateIDVariableNameSC''
namespace f4m_142bfc140 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StateIDVariableNameSC_f;
void BSFixedString_dtor(void *object);

void destroy_StateIDVariableNameSC() { BSFixedString_dtor(&StateIDVariableNameSC_f); }
}   // namespace f4m_142bfc140

// @f4 0x142bfc440
// `anonymous namespace'::`dynamic atexit destructor for 'registerBShkbAnimationGraphLoadScrapper''
namespace f4m_142bfc450 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142dbede0;
extern void* registerBShkbAnimationGraphLoadScrapper_f;

void destroy_registerBShkbAnimationGraphLoadScrapper_2()
{
    registerBShkbAnimationGraphLoadScrapper_f = &DAT_142dbede0;
}
}   // namespace f4m_142bfc450

// @f4 0x142bfc450
// `anonymous namespace'::`dynamic atexit destructor for 's_stepListener''
namespace f4m_142bfc460 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b02d10;
void GraphPhysicsStepListener_dtor(void *object);

void destroy_s_stepListener() { GraphPhysicsStepListener_dtor(&DAT_145b02d10); }
}   // namespace f4m_142bfc460
