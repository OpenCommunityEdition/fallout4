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

// @f4 0x1416297b0
// <lambda_9d03d896d456868b8407a4e583b8d804>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1416297c0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_9d03d896_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1416297c0

// @f4 0x141629840
// <lambda_2af8fd66b2474442871de799ef03bf91>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141629850 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2af8fd66_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141629850

// @f4 0x141629890
// <lambda_2af8fd66b2474442871de799ef03bf91>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1416298a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2af8fd66(ManagedObject* const& object)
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
}   // namespace f4m_1416298a0

// @f4 0x141629990
// AddUnique<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>   bstarrayalg.h:351
namespace f4m_1416299a0 {
struct AnimGraphPtr {
    void* ptr;
};

struct AnimGraphArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    uint32_t Find(const AnimGraphPtr& item) const
    {
        uint32_t index = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFFu; ++i) {
            AnimGraphPtr* entries = static_cast<AnimGraphPtr*>(allocator.data);
            if (entries[i].ptr == item.ptr) {
                index = i;
            }
        }
        return index;
    }
};

extern uint32_t BSTArray_Add_2(AnimGraphArray* self, const AnimGraphPtr& item);

uint32_t AddUnique_f(AnimGraphArray* self, const AnimGraphPtr& item)
{
    uint32_t index = self->Find(item);
    if (index == 0xFFFFFFFFu) {
        index = BSTArray_Add_2(self, item);
    }
    return index;
}
}   // namespace f4m_1416299a0

// @f4 0x141629e30
// BSTArray<BShkbUtils::SavedLayerData,BSScrapArrayAllocator>::ConstructItems<BShkbUtils::SavedLayerData const &>   bstarray.inl:1352
namespace f4m_141629e40 {
struct StringSlot_141629e40
{
    void* unk00;                      
    uint32_t unk08;                   
    uint8_t unk0c;                    
};

struct StringOwner_141629e40
{
    void* unk00;                      
    StringSlot_141629e40* slots;      
};

void BSFixedString_ctor_3(StringSlot_141629e40* destination, const StringSlot_141629e40* source);

void BSTArray_ConstructItems_2(StringOwner_141629e40* owner, uint32_t index, uint32_t count, const StringSlot_141629e40* source)
{
    StringSlot_141629e40* slot = &owner->slots[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slot != 0)
        {
            BSFixedString_ctor_3(slot, source);
            slot->unk08 = source->unk08;
            slot->unk0c = source->unk0c;
        }
        ++slot;
    }
}
}   // namespace f4m_141629e40

// @f4 0x141629e90
// BSTArray<BShkbUtils::SavedLookAtModifierBoneData,BSScrapArrayAllocator>::ConstructItems<BShkbUtils::SavedLookAtModifierBoneData const &>   bstarray.inl:1352
namespace f4m_141629ea0 {
namespace BShkbUtils {

struct SavedHavokVectorData {
    float x;
    float y;
    float z;
    float w;
};

struct SavedHavokQuaternionData {
    float x;
    float y;
    float z;
    float w;
};

struct SavedHavokQsTransformData {
    SavedHavokVectorData Translation;
    SavedHavokQuaternionData Rotation;
    SavedHavokVectorData Scale;
};

// The saved state of one bone of a look-at modifier.
struct SavedLookAtModifierBoneData {
    SavedHavokVectorData CurrentFwdAxisLS;
    SavedHavokQuaternionData CurrentRotMS;
    float fCurrentGain;
    float fDefaultOffsetFwd;
    float fDefaultOffsetVert;
    SavedHavokQsTransformData CustomRefTransformMS;
    SavedHavokQsTransformData CustomRefTransformLS;
    float fCustomOffsetFwd;
    float fCustomOffsetVert;
    SavedHavokQsTransformData CurrentRefTransformMS;
    SavedHavokQsTransformData CurrentRefTransformLS;
    float fCurrentOffsetFwd;
    float fCurrentOffsetVert;
};

} // namespace BShkbUtils

// An array buffer taken from the thread's scrap heap.
class BSScrapArrayAllocator {
public:
    void* pScrapHeap;
    void* pBuffer;
    unsigned int uiBufferSize;
};

template <class T, class Allocator>
class BSTArray : public Allocator {
public:
    template <class Arg>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, Arg aP0);

    unsigned int uiSize;
};

// Copy-constructs aiCount items from aP0 starting at aiStartIndex.  src: PC_PDB_2019 0x141629ea0
template <>
template <>
void BSTArray<BShkbUtils::SavedLookAtModifierBoneData, BSScrapArrayAllocator>::ConstructItems<const BShkbUtils::SavedLookAtModifierBoneData&>(
    unsigned int aiStartIndex, unsigned int aiCount, const BShkbUtils::SavedLookAtModifierBoneData& aP0)
{
    BShkbUtils::SavedLookAtModifierBoneData* pItem = static_cast<BShkbUtils::SavedLookAtModifierBoneData*>(pBuffer) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++pItem)
        ::new (pItem) BShkbUtils::SavedLookAtModifierBoneData(aP0);
}
}   // namespace f4m_141629ea0

// @f4 0x14162a090
// BSTArray<BShkbUtils::SavedLookAtModifierBoneData,BSScrapArrayAllocator>::CopyTo<BShkbUtils::SavedLookAtModifierBoneData,BSScrapArrayAllocator>   bstarray.inl:166
namespace f4m_14162a0a0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14162a0a0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown14162a0a0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

namespace BShkbUtils {
    // A saved hkVector4.  src: PC_PDB_2019 BShkbUtils::SavedLookAtModifierBoneData (field type)
    struct SavedHavokVectorData {
        float x;
        float y;
        float z;
        float w;
    };

    // A saved hkQuaternion.  src: PC_PDB_2019 BShkbUtils::SavedLookAtModifierBoneData (field type)
    struct SavedHavokQuaternionData {
        float x;
        float y;
        float z;
        float w;
    };

    // A saved hkQsTransform: translation, rotation and scale.  src: PC_PDB_2019 (field type)
    struct SavedHavokQsTransformData {
        SavedHavokVectorData Translation;
        SavedHavokQuaternionData Rotation;
        SavedHavokVectorData Scale;
    };

    // The saved state of one look-at bone.  src: PC_PDB_2019 BShkbUtils::SavedLookAtModifierBoneData
    struct SavedLookAtModifierBoneData {
        SavedHavokVectorData CurrentFwdAxisLS;
        SavedHavokQuaternionData CurrentRotMS;
        float fCurrentGain;
        float fDefaultOffsetFwd;
        float fDefaultOffsetVert;
        SavedHavokQsTransformData CustomRefTransformMS;
        SavedHavokQsTransformData CustomRefTransformLS;
        float fCustomOffsetFwd;
        float fCustomOffsetVert;
        SavedHavokQsTransformData CurrentRefTransformMS;
        SavedHavokQsTransformData CurrentRefTransformLS;
        float fCurrentOffsetFwd;
        float fCurrentOffsetVert;
    };
}

// A position in the array.
template <class T>
class Unknown14162a0a0Iterator {
public:
    explicit Unknown14162a0a0Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown14162a0a0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown14162a0a0Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray<BShkbUtils::SavedLookAtModifierBoneData, BSScrapArrayAllocator>.  src: PC_PDB_2019 0x14162a0a0
class Unknown14162a0a0 : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    typedef BShkbUtils::SavedLookAtModifierBoneData Item;

    Item* Data() const { return static_cast<Item*>(pBuffer); }

    Unknown14162a0a0Iterator<const Item> begin() const
    {
        const Item* first = nullptr;
        if (size) {
            first = Data();
        }
        return Unknown14162a0a0Iterator<const Item>(first);
    }
    Unknown14162a0a0Iterator<const Item> end() const
    {
        const Item* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = Data() + size;
        }
        return Unknown14162a0a0Iterator<const Item>(last);
    }

    void Add(const Item& item)
    {
        Unknown14162a0a0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(Item));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            BSTArray_ConstructItems_3(index, 1, item);
        }
    }

    // BSTArray::SetSize.  src: f4decomp_symbols.json
    bool BSTArray_SetSize(uint32_t count);

    // CopyTo: copies every item into arDestArray, growing it when it is shorter.  src: PC_PDB_2019 0x14162a0a0
    bool BSTArray_CopyTo(Unknown14162a0a0& arDestArray) const;

private:
    // Copy-constructs count items from item at index.  src: f4decomp_symbols.json (BSTArray::ConstructItems)
    void BSTArray_ConstructItems_3(uint32_t index, uint32_t count, const Item& item);
};

bool Unknown14162a0a0::BSTArray_CopyTo(Unknown14162a0a0& arDestArray) const
{
    if (arDestArray.size >= size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            arDestArray.Data()[i++] = item;
        }
        arDestArray.BSTArray_SetSize(size);
        return true;
    }
    if (arDestArray.uiAllocSize < size) {
        Unknown14162a0a0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &arDestArray;
        if (!BSTArrayBase_SetAllocSize(&arDestArray, functor, arDestArray.uiAllocSize, size, sizeof(Item))) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = arDestArray.size;
    for (auto& item : *this) {
        if (i < count) {
            arDestArray.Data()[i++] = item;
        } else {
            arDestArray.Add(item);
        }
    }
    return true;
}
}   // namespace f4m_14162a0a0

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

// @f4 0x14162a730
// Find<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,ArrayEqualFunctor<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BShkbAnimationGraph,B   bstarrayalg.h:197
namespace f4m_14162a740 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14162a740

// @f4 0x14162a780
// Find<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator,BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount> >   bstarrayalg.h:220
namespace f4m_14162a790 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14162a790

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

// @f4 0x14162ad00
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::ClipGeneratorSaveData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:342
namespace f4m_14162ad10 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class BSFixedString {
public:
    BSFixedString& operator=(const BSFixedString& other);
    bool operator==(const BSFixedString& other) const { return data == other.data; }

private:
    const void* data;
};

class BGSMaterialSwap {
public:
    struct Entry {
        BSFixedString material;
        float colorRemappingIndex;
    };
};

struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage, class Hash, class Allocator,
          unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Hash HashPolicy;
};

template <class Traits> class BSTScatterTableKernel : private Traits, private Traits::HashPolicy {
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;

public:
    template <class Value>
    bool GetAt_14162ad10(const Entry* apTable, unsigned int auiHashValue, const Key& aKey, Value& aValue) const;

private:
    const Entry* FindEntry(const Entry* apTable, unsigned int auiHashValue, const Key& aKey) const
    {
        const Entry* result = nullptr;
        if (apTable) {
            const Entry* entry = apTable + (auiHashValue & (uiSize - 1));
            if (entry && entry->pNext) {
                do {
                    if (entry->key == aKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
};

typedef BSTScatterTableEntry<BSFixedString, BGSMaterialSwap::Entry, BSTScatterTableDefaultKVStorage>
    ScatterEntry;
typedef BSTScatterTableTraits<BSFixedString, BGSMaterialSwap::Entry, BSTScatterTableDefaultKVStorage,
                             BSTScatterTableDefaultHashPolicy<BSFixedString>,
                             BSTScatterTableHeapAllocator<ScatterEntry>, 8> ScatterTraits;

// src: PC_PDB_2019 0x14162ad10
template <>
template <>
bool BSTScatterTableKernel<ScatterTraits>::GetAt_14162ad10(const ScatterEntry* apTable, unsigned int auiHashValue,
                                                const BSFixedString& aKey, BGSMaterialSwap::Entry& aValue) const
{
    const ScatterEntry* entry = FindEntry(apTable, auiHashValue, aKey);
    const bool found = entry != nullptr;
    if (found)
        aValue = entry->value;
    return found;
}
}   // namespace f4m_14162ad10

// @f4 0x14162ad90
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedDirectAtModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllo   bstscattertable.h:342
namespace f4m_14162ada0 {
// src: PC_PDB_2019 0x14162ada0
// BSTScatterTableKernel<BSFixedString -> BShkbUtils::SavedDirectAtModifierData>::GetAt<SavedDirectAtModifierData>
// (BSAnimation/BShkbAnimationGraph.cpp): finds the key's entry and copies its value out; true when found.

namespace BSStringPool
{
    struct Entry;
}

// src: PC_PDB_2019 (BSFixedString, reduced: pooled strings compare by entry)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& rhs) const { return pData == rhs.pData; }

    BSStringPool::Entry* pData;
};

namespace BShkbUtils
{
    // src: PC_PDB_2019 (BShkbUtils::SavedHavokVectorData)
    struct SavedHavokVectorData
    {
        float x;
        float y;
        float z;
        float w;
    };

    // src: PC_PDB_2019 (BShkbUtils::SavedHavokQsTransformData, 0x30 bytes: translation, rotation, scale)
    struct SavedHavokQsTransformData
    {
        SavedHavokVectorData Translation;
        SavedHavokVectorData Rotation;
        SavedHavokVectorData Scale;
    };

    // src: PC_PDB_2019 (BShkbUtils::SavedDirectAtModifierData)
    struct SavedDirectAtModifierData
    {
        bool bFirstModify;                                  // 00
        float fHeadingOffset;                               // 04
        float fPitchOffset;                                 // 08
        bool bUseSourceBonePoseCapture;                     // 0c
        float fSourceBonePoseGain;                          // 10
        SavedHavokQsTransformData SourceBonePoseCapture;    // 14
        SavedHavokQsTransformData SourceBonePose;           // 44
        SavedHavokVectorData SourceBoneDirWS;               // 74
        bool SnapToTarget;                                  // 84
    };
}

// src: PC_PDB_2019 (BSTScatterTable building blocks)
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef HashPolicy hash_policy;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& aKey) const
    {
        const entry_type* pResult = 0;
        if (apTable)
        {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pResult;
    }

    template <class V>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& aKey, V& aValue) const
    {
        const entry_type* pEntry = GetAt(apTable, auiHashValue, aKey);
        bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->value;
        return bFound;
    }

    unsigned int uiSize;           // 04
    unsigned int uiFree;           // 08
    unsigned int uiLastFree;       // 0c
    entry_type* pTerminator;       // 10
};

typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedDirectAtModifierData, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedDirectAtModifierData,
                                                                                 BSTScatterTableDefaultKVStorage> >,
                              8>
    SavedDirectAtModifierTableTraits;

template bool BSTScatterTableKernel<SavedDirectAtModifierTableTraits>::GetAt<BShkbUtils::SavedDirectAtModifierData>(
    const SavedDirectAtModifierTableTraits::entry_type* apTable, unsigned int auiHashValue, const BSFixedString& aKey,
    BShkbUtils::SavedDirectAtModifierData& aValue) const;
}   // namespace f4m_14162ada0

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

// @f4 0x14162af50
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedPoseMatchingGenData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:342
namespace f4m_14162af60 {
struct HashEntry5 {
    void* key;          
    uint32_t unk08;     
    uint32_t unk0c;     
    uint32_t unk10;     
    uint32_t unk14;     
    uint32_t unk18;     
    HashEntry5* next;   
};

struct HashTable5 {
    uint32_t unk00;        
    uint32_t bucketCount;  
    uint32_t unk08;        
    uint32_t unk0c;        
    HashEntry5* end;       
};

struct Payload5 {
    uint32_t a;   
    uint32_t b;   
    uint32_t c;   
    uint32_t d;   
    uint32_t e;   
};

bool BSTScatterTableKernel_GetAt_2(HashTable5* table, HashEntry5* buckets, uint32_t hash, void** key, Payload5* out)
{
    HashEntry5* found = 0;
    if (buckets != 0) {
        HashEntry5* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok) {
        out->a = found->unk08;
        out->b = found->unk0c;
        out->c = found->unk10;
        out->d = found->unk14;
        out->e = found->unk18;
    }
    return ok;
}
}   // namespace f4m_14162af60

// @f4 0x14162afe0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedStateMachineData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:342
namespace f4m_14162aff0 {
struct Entry_14162aff0
{
    uint64_t key;                     // 0x00
    char name[8];                     // 0x08
    uint64_t data;                    // 0x10
    uint32_t dword18;                 // 0x18
    uint16_t w1c;                     // 0x1c
    uint16_t w1e;                     // 0x1e
    uint16_t w20;                     // 0x20
    uint16_t w22;                     // 0x22
    char pad24[4];
    Entry_14162aff0* next;            // 0x28
};

struct Table_14162aff0
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    char pad08[0x8];
    Entry_14162aff0* sentinel;        // 0x10
};

struct Out_14162aff0
{
    char name[8];                     // 0x00
    uint64_t data;                    // 0x08
    uint32_t dword10;                 // 0x10
    uint16_t w14;                     // 0x14
    uint16_t w16;                     // 0x16
    uint16_t w18;                     // 0x18
    uint16_t w1a;                     // 0x1a
};

void* BSFixedString_op_assign(void* dst, void* src) throw();

static Entry_14162aff0* Find_14162aff0(Table_14162aff0* table, Entry_14162aff0* entries, uint32_t hash, const uint64_t* key)
{
    Entry_14162aff0* result = 0;
    if (entries)
    {
        Entry_14162aff0* entry = &entries[hash & (table->capacity - 1)];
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

bool BSTScatterTableKernel_GetAt_3(Table_14162aff0* table, Entry_14162aff0* entries, uint32_t hash, const uint64_t* key, Out_14162aff0* out)
{
    Entry_14162aff0* found = Find_14162aff0(table, entries, hash, key);
    bool ok = found != 0;
    if (ok)
    {
        BSFixedString_op_assign(out, found->name);
        out->data = found->data;
        out->dword10 = found->dword18;
        out->w14 = found->w1c;
        out->w16 = found->w1e;
        out->w18 = found->w20;
        out->w1a = found->w22;
    }
    return ok;
}
}   // namespace f4m_14162aff0

// @f4 0x14162b0a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedSyncClipGenData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator   bstscattertable.h:342
namespace f4m_14162b0b0 {
// src: PC_PDB_2019 0x14162b0b0
typedef unsigned int UInt32;
typedef unsigned long long UInt64;

struct BSStringPool { struct Entry; };

class BSFixedString
{
public:
	BSStringPool::Entry* pData;

	bool operator==(const BSFixedString& arRHS) const { return pData == arRHS.pData; }
};

namespace BShkbUtils
{
	struct SavedHavokQsTransformData
	{
		float fRotation[4];
		float fTranslation[4];
		float fScale[4];
	};

	struct SavedSyncClipGenData
	{
		SavedHavokQsTransformData StartWS;
		SavedHavokQsTransformData StartMS;
		SavedHavokQsTransformData EndWS;
		float fCurrentLerp;
		bool bLeadChar;
		bool bAtMark;
	};
}

struct BSTScatterTableDefaultKVStorage {};
template <class TKey> struct BSTScatterTableDefaultHashPolicy {};
template <class TEntry> struct BSTScatterTableScrapAllocator {};

template <class TKey, class TValue, class TStorage>
struct BSTScatterTableEntry
{
	TKey key;
	TValue value;
	BSTScatterTableEntry<TKey, TValue, TStorage>* pNext;
};

template <class TKey, class TValue, class TStorage, class THashPolicy, class TAllocator, int N>
struct BSTScatterTableTraits {};

typedef BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedSyncClipGenData, BSTScatterTableDefaultKVStorage> SyncClipEntry;

template <class TTraits>
class BSTScatterTableKernel
{
public:
	template <class TValue>
	bool GetAt(const BSTScatterTableEntry<BSFixedString, TValue, BSTScatterTableDefaultKVStorage>* apTable,
		UInt32 auiHashValue, const BSFixedString& aKey, TValue& aValue) const;

	UInt32 uiUnk0;
	UInt32 uiSize;
	UInt32 uiFree;
	UInt32 uiLastFree;
	SyncClipEntry* pTerminator;
};

extern "C" void* memcpy(void*, const void*, UInt64);

template <class TTraits>
template <class TValue>
bool BSTScatterTableKernel<TTraits>::GetAt(
	const BSTScatterTableEntry<BSFixedString, TValue, BSTScatterTableDefaultKVStorage>* apTable,
	UInt32 auiHashValue, const BSFixedString& aKey, TValue& aValue) const
{
	const BSTScatterTableEntry<BSFixedString, TValue, BSTScatterTableDefaultKVStorage>* pEntry = 0;

	if (apTable)
	{
		const BSTScatterTableEntry<BSFixedString, TValue, BSTScatterTableDefaultKVStorage>* pFound =
			&apTable[auiHashValue & (uiSize - 1)];

		if (pFound != 0 && pFound->pNext != 0)
		{
			do
			{
				if (pFound->key == aKey)
				{
					pEntry = pFound;
					break;
				}

				pFound = pFound->pNext;
			}
			while (pFound != 0 && pFound != pTerminator);
		}
	}

	bool bFound = pEntry != 0;

	if (bFound)
		memcpy(&aValue, &pEntry->value, sizeof(TValue));

	return bFound;
}

typedef BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedSyncClipGenData,
	BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
	BSTScatterTableScrapAllocator<SyncClipEntry>, 8> > SyncClipKernel;

template bool SyncClipKernel::GetAt<BShkbUtils::SavedSyncClipGenData>(
	const SyncClipEntry*, UInt32, const BSFixedString&, BShkbUtils::SavedSyncClipGenData&) const;
}   // namespace f4m_14162b0b0

// @f4 0x14162b1a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedTweenerModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:342
namespace f4m_14162b1b0 {
struct HashEntry_14162b1b0 {
    uint64_t key;                      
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
    HashEntry_14162b1b0* next;         
};

struct HashTable_14162b1b0 {
    uint32_t unk00;                    
    uint32_t bucketCount;              
    uint32_t unk08;
    uint32_t unk0c;
    HashEntry_14162b1b0* end;          
};

struct Value_14162b1b0 {
    uint32_t data[24];                 
};

bool BSTScatterTableKernel_GetAt_4(HashTable_14162b1b0* table, HashEntry_14162b1b0* buckets, uint32_t hash, uint64_t* key, Value_14162b1b0* out)
{
    HashEntry_14162b1b0* found = 0;
    if (buckets != 0) {
        HashEntry_14162b1b0* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            uint64_t wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok) {
        out->data[0] = found->unk08;
        out->data[1] = found->unk0c;
        out->data[2] = found->unk10;
        out->data[3] = found->unk14;
        out->data[4] = found->unk18;
        out->data[5] = found->unk1c;
        out->data[6] = found->unk20;
        out->data[7] = found->unk24;
        out->data[8] = found->unk28;
        out->data[9] = found->unk2c;
        out->data[10] = found->unk30;
        out->data[11] = found->unk34;
        out->data[12] = found->unk38;
        out->data[13] = found->unk3c;
        out->data[14] = found->unk40;
        out->data[15] = found->unk44;
        out->data[16] = found->unk48;
        out->data[17] = found->unk4c;
        out->data[18] = found->unk50;
        out->data[19] = found->unk54;
        out->data[20] = found->unk58;
        out->data[21] = found->unk5c;
        out->data[22] = found->unk60;
        out->data[23] = found->unk64;
        out->data[24] = found->unk68;
        out->data[25] = found->unk6c;
    }
    return ok;
}
}   // namespace f4m_14162b1b0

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

// @f4 0x14162ba50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedDirectAtModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:962
namespace f4m_14162ba60 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void ScrapHeap_Deallocate(void* a, void* b);

struct Cls_14162ba60 {
    uint8_t unk00[4];
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[8];
    void* data;
    void* end;
};

struct Node_14162ba60 {
    uint8_t unk00[8];
    uint8_t unk08[0x88];
    void* unk90;
};

extern "C" void BSTScatterTableBase_KillTable_5(Cls_14162ba60* self, void (*callback)(void*, void*), uint8_t flag)
{
    Node_14162ba60* node = static_cast<Node_14162ba60*>(self->end);
    if (node != nullptr) {
        uint32_t count = self->count;
        if (count != 0) {
            do {
                --count;
                if (node->unk90 != nullptr) {
                    callback(node, node->unk08);
                    node->unk90 = nullptr;
                    BSFixedString_dtor(node);
                }
                node = reinterpret_cast<Node_14162ba60*>(reinterpret_cast<uint8_t*>(node) + 0x98);
            } while (count != 0);
        }
        if (flag != 0) {
            ScrapHeap_Deallocate(self->data, self->end);
            self->count = 0;
            self->end = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t n = self->count;
    self->unk08 = n;
    self->unk0c = n;
}
}   // namespace f4m_14162ba60

// @f4 0x14162bb00
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedLayerGeneratorData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:962
namespace f4m_14162bb10 {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSFixedString_dtor(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void BSTScatterTableBase_KillTable_6(Table* table, Callback callback, bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    callback(entry, &entry->value);
                    entry->object = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            ScrapHeap_Deallocate(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_14162bb10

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

// @f4 0x14162bd50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedPoseMatchingGenData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:962
namespace f4m_14162bd60 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void ScrapHeap_Deallocate(void* a, void* b);

struct Cls_14162bd60 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x8];
    void* unk18;
    void* unk20;
};

struct Node_14162bd60 {
    uint8_t unk00[0x8];
    uint8_t unk08[0x18];
    void* unk20;
};

extern "C" uint32_t BSTScatterTableBase_KillTable_8(Cls_14162bd60* self, void (*callback)(void*, void*), uint8_t flag)
{
    Node_14162bd60* node = static_cast<Node_14162bd60*>(self->unk20);
    if (node != nullptr) {
        uint32_t n = self->count;
        if (n != 0) {
            do {
                --n;
                if (node->unk20 != nullptr) {
                    callback(node, reinterpret_cast<uint8_t*>(node) + 8);
                    node->unk20 = nullptr;
                    BSFixedString_dtor(node);
                }
                node = reinterpret_cast<Node_14162bd60*>(reinterpret_cast<uint8_t*>(node) + 0x28);
            } while (n != 0);
        }
        if (flag != 0) {
            ScrapHeap_Deallocate(self->unk18, self->unk20);
            self->count = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t result = self->count;
    self->unk08 = result;
    self->unk0c = result;
    return result;
}
}   // namespace f4m_14162bd60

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

// @f4 0x14162beb0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedSyncClipGenData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<B   bstscattertable.h:962
namespace f4m_14162bec0 {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

void ScrapHeap_Deallocate(void* heap, void* block) throw();

struct Element_14162bec0
{
    BSFixedString name;         // 0x00
    void* shared;               // 0x08
    char pad10[0x90];
    void* owner;                // 0xa0
};

typedef void (*Callback_14162bec0)(Element_14162bec0* element, void** shared);

struct Owner_14162bec0
{
    char pad00[4];
    uint32_t count;             // 0x04
    uint32_t used;              // 0x08
    uint32_t used2;             // 0x0c
    char pad10[8];
    void* heap;                 // 0x18
    Element_14162bec0* elements; // 0x20

    void BSTScatterTableBase_KillTable_10(Callback_14162bec0 callback, bool freeMemory);
};

void Owner_14162bec0::BSTScatterTableBase_KillTable_10(Callback_14162bec0 callback, bool freeMemory)
{
    Element_14162bec0* e = elements;
    if (e)
    {
        uint32_t n = count;
        if (n)
        {
            do
            {
                --n;
                if (e->owner)
                {
                    callback(e, &e->shared);
                    e->owner = 0;
                    e->name.~BSFixedString();
                }
                ++e;
            } while (n);
        }
        if (freeMemory)
        {
            ScrapHeap_Deallocate(heap, elements);
            count = 0;
            elements = 0;
        }
    }
    else
    {
        count = 0;
    }
    used = count;
    used2 = count;
}
}   // namespace f4m_14162bec0

// @f4 0x14162bf60
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedTweenerModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:962
namespace f4m_14162bf70 {
struct BSFixedString {
    void* m_pData;
    ~BSFixedString();
};

struct SavedTweenerModifierData {
    unsigned char _pad[0x68];
};

struct ScatterEntry {
    BSFixedString            key;     // +0x00
    SavedTweenerModifierData value;   // +0x08
    unsigned long long       hash;    // +0x70
};                                    // 0x78

struct ScrapHeap {
    void Deallocate(void* p);
};

struct ScatterTable {
    unsigned char _pad0[4];   // +0x00
    unsigned int  count;      // +0x04
    unsigned int  num;        // +0x08
    unsigned int  occupied;   // +0x0c
    unsigned char _pad1[8];   // +0x10
    ScrapHeap*    heap;       // +0x18
    ScatterEntry* pTable;     // +0x20

    void KillTable(void (&aFunctor)(BSFixedString const&, SavedTweenerModifierData const&), bool abFreeMemory);
};

// src: PC_PDB_2019 0x14162bf70
void ScatterTable::KillTable(void (&aFunctor)(BSFixedString const&, SavedTweenerModifierData const&), bool abFreeMemory)
{
    ScatterEntry* p = this->pTable;
    if (p)
    {
        unsigned int n = this->count;
        while (n--)
        {
            if (p->hash)
            {
                aFunctor(p->key, p->value);
                p->hash = 0;
                p->key.~BSFixedString();
            }
            ++p;
        }
        if (abFreeMemory)
        {
            this->heap->Deallocate(this->pTable);
            this->count = 0;
            this->pTable = 0;
        }
    }
    else
    {
        this->count = 0;
    }
    unsigned int c = this->count;
    this->num = c;
    this->occupied = c;
}
}   // namespace f4m_14162bf70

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

// @f4 0x14162cd60
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::ClipGeneratorSaveData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:438
namespace f4m_14162cd70 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" {
void* __fastcall BSFixedString_ctor_3(void* dst, const void* src);
void* __fastcall BSFixedString_op_assign(void* dst, const void* src);
void* __fastcall BSTScatterTableKernel_GetNewEntry_4(void* table, void* entries);
void __fastcall BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
void __fastcall BSTScatterTableKernel_ConstructEntry_3(void* dst, void* next, const void* key, const void* val);
}

struct FixedStr_1402d7950 {
    const char* data;
    __forceinline FixedStr_1402d7950(const FixedStr_1402d7950& o) { BSFixedString_ctor_3(this, &o); }
    __forceinline FixedStr_1402d7950& operator=(const FixedStr_1402d7950& o) { BSFixedString_op_assign(this, &o); return *this; }
};

struct ValEntry_1402d7950 {
    FixedStr_1402d7950 name;
    uint32_t f08;
    __forceinline ValEntry_1402d7950(const ValEntry_1402d7950& o) : name(o.name), f08(o.f08) {}
    __forceinline ValEntry_1402d7950& operator=(const ValEntry_1402d7950& o) {
        name = o.name;
        f08 = o.f08;
        return *this;
    }
};

struct ScatterEntry_1402d7950 {
    FixedStr_1402d7950 key;
    ValEntry_1402d7950 val;
    ScatterEntry_1402d7950* next;
    __forceinline ScatterEntry_1402d7950(const FixedStr_1402d7950& k, const ValEntry_1402d7950& v, ScatterEntry_1402d7950* n)
        : key(k), val(v), next(n) {}
};

struct ScatterTable_1402d7950 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry_1402d7950* sentinel;

    // Inserts or updates a fixed-string key/value entry in the scatter table.
    // src: PC_PDB_2019 0x14162cd70
    bool SetAt_14162cd70(ScatterEntry_1402d7950* entries, uint32_t hash, const FixedStr_1402d7950& key, const ValEntry_1402d7950& val);
};

bool ScatterTable_1402d7950::SetAt_14162cd70(ScatterEntry_1402d7950* entries, uint32_t hash, const FixedStr_1402d7950& key, const ValEntry_1402d7950& val) {
    bool result = false;
    if (entries) {
        ScatterEntry_1402d7950* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry_1402d7950(key, val, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1402d7950* cur = slot;
            const char* k = key.data;
            bool found = false;
            do {
                if (cur->key.data == k) {
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                cur->val = val;
                result = true;
            } else {
                ScatterEntry_1402d7950* spare = reinterpret_cast<ScatterEntry_1402d7950*>(BSTScatterTableKernel_GetNewEntry_4(this, entries));
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC(&homeHash, reinterpret_cast<uint64_t>(slot->key.data), 0);
                    ScatterEntry_1402d7950* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        BSTScatterTableKernel_ConstructEntry_3(spare, slot->next, &key, &val);
                        slot->next = spare;
                    } else {
                        ScatterEntry_1402d7950* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry_1402d7950), slot, sizeof(ScatterEntry_1402d7950));
                        prev->next = spare;
                        BSTScatterTableKernel_ConstructEntry_3(slot, sentinel, &key, &val);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14162cd70

// @f4 0x14162ced0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedDirectAtModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllo   bstscattertable.h:438
namespace f4m_14162cee0 {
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
// src: PC_PDB_2019 (BShkbUtils::SavedDirectAtModifierData, 0x88 bytes of saved modifier state, copied as a plain struct)
struct SavedDirectAtModifierData
{
    float afData[34];
};
}

// src: PC_PDB_2019 (BSTScatterTableDefaultKVStorage<Key, Value>: the entry's key and value; its constructor 0x1416315c0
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

typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedDirectAtModifierData, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedDirectAtModifierData, BSTScatterTableDefaultKVStorage> >, 8>
    DirectAtMapTraits_t;
typedef BSTScatterTableKernel<DirectAtMapTraits_t> DirectAtMapKernel_t;

// src: PC_PDB_2019 0x14162cee0
template bool DirectAtMapKernel_t::SetAt<DirectAtMapKernel_t::NoOpPreviousValueFunctor>(
    DirectAtMapKernel_t::Entry* apTable, unsigned int auiHashValue, const DirectAtMapKernel_t::Key& aKey, const DirectAtMapKernel_t::Value& aValue,
    DirectAtMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace f4m_14162cee0

// @f4 0x14162d0d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedLayerGeneratorData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:438
namespace f4m_14162d0e0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry2d0e0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry2d0e0* m_next;     // 10

	ScatterEntry2d0e0(const BSFixedString& a_key, void* const& a_value, ScatterEntry2d0e0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_4(ScatterEntry2d0e0* a_entry, ScatterEntry2d0e0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable2d0e0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry2d0e0* m_eolPtr;   // 10

	ScatterEntry2d0e0* BSTScatterTableKernel_GetNewEntry_5(ScatterEntry2d0e0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry2d0e0* Find(ScatterEntry2d0e0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry2d0e0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_4(ScatterEntry2d0e0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
// src: PC_PDB_2019 0x14162d0e0
bool ScatterTable2d0e0::BSTScatterTableKernel_SetAt_4(ScatterEntry2d0e0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry2d0e0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry2d0e0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry2d0e0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry2d0e0* freeEntry = BSTScatterTableKernel_GetNewEntry_5(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry2d0e0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_4(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry2d0e0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry2d0e0), entry, sizeof(ScatterEntry2d0e0));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_4(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_14162d0e0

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

// @f4 0x14162d3e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableSc   bstscattertable.h:438
namespace f4m_14162d3f0 {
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
    BSFixedString CurrentGeneratorName;
    short CurrentGeneratorIndex;
    unsigned short ActiveTransitionInfoArrayIndex;
    unsigned short NumActiveTransitions;
    __forceinline ValueT& operator=(const ValueT& arOther) {
        CurrentGeneratorName = arOther.CurrentGeneratorName;
        CurrentGeneratorIndex = arOther.CurrentGeneratorIndex;
        ActiveTransitionInfoArrayIndex = arOther.ActiveTransitionInfoArrayIndex;
        NumActiveTransitions = arOther.NumActiveTransitions;
        return *this;
    }
};
struct HandleEntry {
    BSFixedString key;
    ValueT value;
    HandleEntry* next;
};
void BSTScatterTableKernel_ConstructEntry_5(HandleEntry* apEntry, HandleEntry* apNext, const BSFixedString& aKey, const ValueT& aValue);
struct NoOpFunctor {};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* BSTScatterTableKernel_GetNewEntry_7(HandleEntry* apEntries);
    bool BSTScatterTableKernel_SetAt_6(HandleEntry* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const ValueT& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x14162d3f0
bool HandleKernel::BSTScatterTableKernel_SetAt_6(HandleEntry* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const ValueT& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* __restrict pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            BSTScatterTableKernel_ConstructEntry_5(pEntry, pSentinel, aKey, aValue);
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
                HandleEntry* pFree = BSTScatterTableKernel_GetNewEntry_7(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&pEntry->key), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        BSTScatterTableKernel_ConstructEntry_5(pFree, pEntry->next, aKey, aValue);
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        BSTScatterTableKernel_ConstructEntry_5(pEntry, pSentinel, aKey, aValue);
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_14162d3f0

// @f4 0x14162d560
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedPoseMatchingGenData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:438
namespace f4m_14162d570 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; copy constructor 0x141b41d70)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString) throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;
};

namespace BShkbUtils
{
// src: PC_PDB_2019 (BShkbUtils::SavedPoseMatchingGenData: 20 bytes of saved generator state, copied as a plain struct)
struct SavedPoseMatchingGenData
{
    float fData0;
    float fData1;
    float fData2;
    float fData3;
    float fData4;
};
}

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : key(akKey), value(akValue), pNext(apNext) {}

    Key key;
    Value value;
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

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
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

typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedPoseMatchingGenData, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedPoseMatchingGenData, BSTScatterTableDefaultKVStorage> >, 8>
    PoseMatchingMapTraits_t;
typedef BSTScatterTableKernel<PoseMatchingMapTraits_t> PoseMatchingMapKernel_t;

// src: PC_PDB_2019 0x14162d570
template bool PoseMatchingMapKernel_t::SetAt<PoseMatchingMapKernel_t::NoOpPreviousValueFunctor>(
    PoseMatchingMapKernel_t::Entry* apTable, unsigned int auiHashValue, const PoseMatchingMapKernel_t::Key& aKey, const PoseMatchingMapKernel_t::Value& aValue,
    PoseMatchingMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace f4m_14162d570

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

// @f4 0x14162d8a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedSyncClipGenData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator   bstscattertable.h:438
namespace f4m_14162d8b0 {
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
// src: PC_PDB_2019 (BShkbUtils::SavedSyncClipGenData, 0x98 bytes of saved generator state, copied as a plain struct)
struct SavedSyncClipGenData
{
    float afData[38];
};
}

// src: PC_PDB_2019 (BSTScatterTableDefaultKVStorage<Key, Value>: the entry's key and value; its constructor 0x141631820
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

typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedSyncClipGenData, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedSyncClipGenData, BSTScatterTableDefaultKVStorage> >, 8>
    SyncClipMapTraits_t;
typedef BSTScatterTableKernel<SyncClipMapTraits_t> SyncClipMapKernel_t;

// src: PC_PDB_2019 0x14162d8b0
template bool SyncClipMapKernel_t::SetAt<SyncClipMapKernel_t::NoOpPreviousValueFunctor>(
    SyncClipMapKernel_t::Entry* apTable, unsigned int auiHashValue, const SyncClipMapKernel_t::Key& aKey, const SyncClipMapKernel_t::Value& aValue,
    SyncClipMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace f4m_14162d8b0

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

// @f4 0x14162e060
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::ClipGeneratorSaveData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<   bstscattertable.h:1058
namespace f4m_14162e070 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_6(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_10(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_5(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_10(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_6(table);
    }
}
}   // namespace f4m_14162e070

// @f4 0x14162e0f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedDirectAtModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:1058
namespace f4m_14162e100 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_7(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_11(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_6(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_11(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_7(table);
    }
}
}   // namespace f4m_14162e100

// @f4 0x14162e180
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedLayerGeneratorData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:1058
namespace f4m_14162e190 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_8(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_4(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_7(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_4(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_8(table);
    }
}
}   // namespace f4m_14162e190

// @f4 0x14162e210
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedLookAtModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:1058
namespace f4m_14162e220 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_9(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_5(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_8(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_5(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_9(table);
    }
}
}   // namespace f4m_14162e220

// @f4 0x14162e2a0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScra   bstscattertable.h:1058
namespace f4m_14162e2b0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_10(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_6(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_9(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_6(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_10(table);
    }
}
}   // namespace f4m_14162e2b0

// @f4 0x14162e330
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedPoseMatchingGenData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:1058
namespace f4m_14162e340 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_11(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_12(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_10(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_12(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_11(table);
    }
}
}   // namespace f4m_14162e340

// @f4 0x14162e3c0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedStateMachineData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<   bstscattertable.h:1058
namespace f4m_14162e3d0 {
struct MapEntry;
struct MapValue;

// Hash map keyed by a 64-bit key (BSTHashMap-style); only the entry table pointer is named.
struct KeyMap
{
    uint8_t headerData[0x20];
    MapEntry* entries;  // 0x20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, int seed);
bool BSTScatterTableKernel_SetAt_7(KeyMap* map, MapEntry* entries, uint32_t hash, const uint64_t* key, MapValue* value, MapEntry** inserted);
void BSTScatterTableBase_Rehash_12(KeyMap* map);

// CRC32 of a 64-bit key.
inline uint32_t HashKey(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

// Inserts value under key, growing the table until the insert finds room; the new entry goes to inserted.
void BSTScatterTableBase_SetAtImpl_11(KeyMap* map, const uint64_t* key, MapValue* value, MapEntry** inserted)
{
    uint32_t hash = HashKey(*key);
    while (!BSTScatterTableKernel_SetAt_7(map, map->entries, hash, key, value, inserted))
        BSTScatterTableBase_Rehash_12(map);
}
}   // namespace f4m_14162e3d0

// @f4 0x14162e450
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedSyncClipGenData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<B   bstscattertable.h:1058
namespace f4m_14162e460 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_13(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_13(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_12(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_13(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_13(table);
    }
}
}   // namespace f4m_14162e460

// @f4 0x14162e4e0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedTweenerModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:1058
namespace f4m_14162e4f0 {
struct HashEntry;
struct EntryValue;
struct InsertPolicy;

struct ScatterTable
{
    uint32_t growth;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* sentinel;
    void* allocator;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_14(ScatterTable* table, HashEntry* entries, uint32_t hash, const uint64_t& key,
                   const EntryValue& value, const InsertPolicy& policy);
void BSTScatterTableBase_Rehash_14(ScatterTable* table);

void BSTScatterTableBase_SetAtImpl_13(ScatterTable* table, const uint64_t& key, const EntryValue& value, const InsertPolicy& policy)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC(&computedHash, key, 0);
    const uint32_t hash = computedHash;

    while (!BSTScatterTableKernel_SetAt_14(table, table->entries, hash, key, value, policy))
        BSTScatterTableBase_Rehash_14(table);
}
}   // namespace f4m_14162e4f0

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

// @f4 0x14162ef20
// hkMemoryAllocator::_bufAlloc<hkQsTransformf>   hkmemoryallocator.h:187
namespace f4m_14162ef30 {
struct Allocator {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void* Allocate(int& bytes);
};
struct Elem { char data[0x30]; };
Elem* hkMemoryAllocator_bufAlloc_2(Allocator* a, int& count) {
    int bytes = count * (int)sizeof(Elem);
    Elem* p = (Elem*)a->Allocate(bytes);
    count = bytes / (int)sizeof(Elem);
    return p;
}
}   // namespace f4m_14162ef30

// @f4 0x14162efb0
// hkArrayUtil::constructWithArray<hkaSkeleton::LocalFrameOnBone>   hkarrayutil.inl:52
namespace f4m_14162efc0 {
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
struct hkRefPtr_14162efc0 {
    // Takes a reference.
    hkRefPtr_14162efc0(const hkRefPtr_14162efc0& other)
    {
        if (other.object)
            other.object->addReference();
        object = other.object;
    }
    hkReferencedObject* object;
};

// A reference-counted object with a 16-bit value.  src: reasoned
struct hkRefPtrWithValue_14162efc0 {
    // Takes a reference, copies the value.
    hkRefPtrWithValue_14162efc0(const hkRefPtrWithValue_14162efc0& other) : object(other.object), value(other.value) {}
    hkRefPtr_14162efc0 object;
    uint16_t value;
};

// src: reasoned name (copy-constructs count elements in place, as hkArrayUtil does)
void CopyConstructHavokReferences_14162efc0(hkRefPtrWithValue_14162efc0* destination, int count, const hkRefPtrWithValue_14162efc0* source)
{
    for (int i = 0; i < count; i++)
        new (&destination[i]) hkRefPtrWithValue_14162efc0(source[i]);
}
}   // namespace f4m_14162efc0

// @f4 0x14162f150
// hkArrayUtil::destruct<hkaSkeleton::LocalFrameOnBone>   hkarrayutil.inl:66
namespace f4m_14162f160 {
// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};


// src: RTTI (class key)
class hkaSkeleton {
public:
    // class key unknown (no RTTI)
    struct LocalFrameOnBone {
    public:
        hkRefPtr<hkReferencedObject> m_object;  // src: reasoned (the one member with a destructor)
        uint8_t pad08[0x8];  // src: reasoned (the loop step)
    };
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};

// Destroys count items, the last first.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayUtil::destruct<hkaSkeleton::LocalFrameOnBone>(hkaSkeleton::LocalFrameOnBone* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
{
    for (int i = count - 1; i >= 0; i--) {
        elements[i].~LocalFrameOnBone();
    }
}
}   // namespace f4m_14162f160

// @f4 0x14162f1d0
// hkArrayUtil::destruct<hkaSkeleton::Partition>   hkarrayutil.inl:66
namespace f4m_14162f1e0 {
// src: PC_PDB_2019 0x14162f1e0
class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkaSkeleton
{
	class Partition
	{
	public:
		hkStringPtr m_name;
		unsigned __int64 m_rest;
	};

}

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~Partition();
}

template void hkArrayUtil::destruct<hkaSkeleton::Partition>(hkaSkeleton::Partition* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_14162f1e0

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

// @f4 0x14162f4b0
// hkAllocateStack<hkbGeneratorOutputUtils::TrackInfo>   hkmemoryrouter.h:372
namespace f4m_14162f4c0 {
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

struct Elem { uint16_t d[3]; };

Elem* hkAllocateStack_3(int numElems) {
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
}   // namespace f4m_14162f4c0

// @f4 0x14162f500
// hkDeallocate<hkVector4f>   hkmemoryrouter.h:296
namespace f4m_14162f510 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryRouter_easyFree(void* heap, void* p);

struct hkMemoryRouter {
    uint64_t unk00[11];
    void* m_heap;
};

void hkDeallocate_f(void* p) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryRouter_easyFree(r->m_heap, p);
}
}   // namespace f4m_14162f510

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

// @f4 0x14162f650
// hkDeallocateStack<hkbGeneratorOutputUtils::TrackInfo>   hkmemoryrouter.h:385
namespace f4m_14162f660 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

class hkLifoAllocator
{
public:
    inline void blockFree(void* p, int rounded)
    {
        int size = (rounded + 15) & 0xfffffff0;
        if (rounded > m_slabSize || (char*)p + size != (char*)m_cur || m_firstNonLifoEnd == p)
            slowBlockFree(p, size);
        else
            m_cur = p;
    }
protected:
    void slowBlockFree(void* p, int numBytes);
    char _pad[0x10];
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

namespace hkbGeneratorOutputUtils
{
struct TrackInfo
{
    short m_capacity;
    short m_elementSizeBytes;
    signed char m_flags;
    signed char m_type;
};
}

template<typename T>
void hkDeallocateStack(T* ptr, int n);

// src: PC_PDB_2019 0x14162f660
template<>
void hkDeallocateStack<hkbGeneratorOutputUtils::TrackInfo>(hkbGeneratorOutputUtils::TrackInfo* ptr, int n)
{
    int rounded = (n * (int)sizeof(hkbGeneratorOutputUtils::TrackInfo) + 127) & 0xffffff80;
    static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->blockFree(ptr, rounded);
}
}   // namespace f4m_14162f660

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

// @f4 0x14162f7d0
// BSScrapArray<BShkbUtils::SavedActiveTransitionInfo>::BSScrapArray<BShkbUtils::SavedActiveTransitionInfo>   bsscraparray.inl:48
namespace f4m_14162f7e0 {
// Stand-in for the member at 0x18; its constructor is BSTArrayBase_ctor (one of the BSTArray constructors listed in BSTArray.h).
class Member_FUN_141b10d00
{
public:
    Member_FUN_141b10d00();

    void* data[3];
};

class Container_14162f7e0
{
public:
    Container_14162f7e0(uint32_t first, uint32_t second);

    void* pointer00;               // 0x00
    uint64_t value08;              // 0x08
    uint32_t value10;              // 0x10
    Member_FUN_141b10d00 member;   // 0x18
};

void BSTArray_InitialSetup(Container_14162f7e0* container, uint32_t first, uint32_t second);

// Clears the header fields, constructs the member, then initialises through BSTArray_InitialSetup.
Container_14162f7e0::Container_14162f7e0(uint32_t first, uint32_t second) : pointer00(0), value08(0), value10(0)
{
    BSTArray_InitialSetup(this, first, second);
}
}   // namespace f4m_14162f7e0

// @f4 0x14162f820
// BSScrapArray<BShkbUtils::SavedIntervalTransitionInfo>::BSScrapArray<BShkbUtils::SavedIntervalTransitionInfo>   bsscraparray.inl:48
namespace f4m_14162f830 {
struct Sub { uint64_t unk; };
extern "C" void BSTArrayBase_ctor(Sub* s);
extern "C" void BSTArray_InitialSetup_2(void* self, uint32_t a, uint32_t b);
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    Sub sub18;
    Obj(uint32_t a, uint32_t b) : unk00(0), unk08(0), unk10(0) {
        BSTArrayBase_ctor(&sub18);
        BSTArray_InitialSetup_2(this, a, b);
    }
};
Obj* BSScrapArray_ctor(Obj* self, uint32_t a, uint32_t b) {
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    BSTArrayBase_ctor(&self->sub18);
    BSTArray_InitialSetup_2(self, a, b);
    return self;
}
}   // namespace f4m_14162f830

// @f4 0x14162f870
// BSScrapArray<BShkbUtils::SavedLayerData>::BSScrapArray<BShkbUtils::SavedLayerData>   bsscraparray.inl:35
namespace f4m_14162f880 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BShkbUtils::SavedLayerData>: a BSTArray<BShkbUtils::SavedLayerData, BSScrapArrayAllocator>.
class BShkbUtils_SavedLayerDataScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BShkbUtils_SavedLayerDataScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BShkbUtils_SavedLayerDataScrapArray* BShkbUtils_SavedLayerDataScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BShkbUtils::SavedLayerData) */);
    return this;
}
}   // namespace f4m_14162f880

// @f4 0x14162f8e0
// BSScrapArray<BShkbUtils::SavedLookAtModifierBoneData>::BSScrapArray<BShkbUtils::SavedLookAtModifierBoneData>   bsscraparray.inl:72
namespace f4m_14162f8f0 {
void BSTArray_ctor(void* apThis);

void* BSScrapArray_ctor_2(void* apThis)
{
	BSTArray_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14162f8f0

// @f4 0x14162f900
// BSScrapArray<BShkbUtils::SavedLookAtModifierBoneData>::BSScrapArray<BShkbUtils::SavedLookAtModifierBoneData>   bsscraparray.inl:23
namespace f4m_14162f910 {
struct InitializedOwner14162f910 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner14162f910* BSScrapArray_ctor_3(InitializedOwner14162f910* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_14162f910

// @f4 0x14162f930
// BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14162f940 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14162f940

// @f4 0x14162f950
// BSTArray<BSTEventSink<BSAnimationGraphEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSAnimationGraphEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14162f960 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_3(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14162f960

// @f4 0x14162f970
// BSTArray<BSTEventSink<BSMovementDataChangedEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSMovementDataChangedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14162f980 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_4: construct the array allocator and base, then return it.
void* BSTArray_ctor_4(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14162f980

// @f4 0x14162f990
// BSTArray<BSTEventSink<BSSubGraphActivationUpdate> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSSubGraphActivationUpdate> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14162f9a0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_5: construct the array allocator and base, then return it.
void* BSTArray_ctor_5(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14162f9a0

// @f4 0x14162f9b0
// BSTArray<BSTEventSink<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14162f9c0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_6: construct the array allocator and base, then return it.
void* BSTArray_ctor_6(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14162f9c0

// @f4 0x14162f9f0
// BSTArray<BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>,BSTSmallArrayHeapAllocator<24> >::BSTArray<BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>,BSTSmallArrayHeapAllocator<24> >   bstarray.inl:43
namespace f4m_14162fa00 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_8(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_14162fa00

// @f4 0x14162fa40
// BSTArray<BShkbAnimationGraph::DeferredMove,BSTArrayHeapAllocator>::BSTArray<BShkbAnimationGraph::DeferredMove,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14162fa50 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_10: construct the array allocator and base, then return it.
void* BSTArray_ctor_10(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14162fa50

// @f4 0x14162fa60
// BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo,BSTSmallArrayHeapAllocator<24> >::BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo,BSTSmallArrayHeapAllocator<24> >   bstarray.inl:43
namespace f4m_14162fa70 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_11(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_14162fa70

// @f4 0x14162fa90
// BSTArray<BShkbUtils::SavedActiveTransitionInfo,BSScrapArrayAllocator>::BSTArray<BShkbUtils::SavedActiveTransitionInfo,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_14162faa0 {
struct Sub { uint64_t unk; };
extern "C" void BSTArrayBase_ctor(Sub* s);
extern "C" void BSTArray_InitialSetup(void* self, uint32_t a, uint32_t b);
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    Sub sub18;
    Obj(uint32_t a, uint32_t b) : unk00(0), unk08(0), unk10(0) {
        BSTArrayBase_ctor(&sub18);
        BSTArray_InitialSetup(this, a, b);
    }
};
Obj* BSTArray_ctor_12(Obj* self, uint32_t a, uint32_t b) {
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    BSTArrayBase_ctor(&self->sub18);
    BSTArray_InitialSetup(self, a, b);
    return self;
}
}   // namespace f4m_14162faa0

// @f4 0x14162fae0
// BSTArray<BShkbUtils::SavedIntervalTransitionInfo,BSScrapArrayAllocator>::BSTArray<BShkbUtils::SavedIntervalTransitionInfo,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_14162faf0 {
struct Sub { uint64_t unk; };
extern "C" void BSTArrayBase_ctor(Sub* s);
extern "C" void BSTArray_InitialSetup_2(void* self, uint32_t a, uint32_t b);
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    Sub sub18;
    Obj(uint32_t a, uint32_t b) : unk00(0), unk08(0), unk10(0) {
        BSTArrayBase_ctor(&sub18);
        BSTArray_InitialSetup_2(this, a, b);
    }
};
Obj* BSTArray_ctor_13(Obj* self, uint32_t a, uint32_t b) {
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    BSTArrayBase_ctor(&self->sub18);
    BSTArray_InitialSetup_2(self, a, b);
    return self;
}
}   // namespace f4m_14162faf0

// @f4 0x14162fb30
// BSTArray<BShkbUtils::SavedLayerData,BSScrapArrayAllocator>::BSTArray<BShkbUtils::SavedLayerData,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_14162fb40 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BShkbUtils::SavedLayerData, BSScrapArrayAllocator>
class BShkbUtils_SavedLayerDataScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BShkbUtils_SavedLayerDataScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BShkbUtils_SavedLayerDataScrapBSTArray* BShkbUtils_SavedLayerDataScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BShkbUtils::SavedLayerData) */);
    return this;
}
}   // namespace f4m_14162fb40

// @f4 0x14162fc90
// BSTArray<BShkbUtils::SavedLookAtModifierBoneData,BSScrapArrayAllocator>::BSTArray<BShkbUtils::SavedLookAtModifierBoneData,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_14162fca0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_ctor_14(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14162fca0

// @f4 0x14162fcc0
// BSTArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAlloca   bstarray.inl:43
namespace f4m_14162fcd0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_15: construct the array allocator and base, then return it.
void* BSTArray_ctor_15(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14162fcd0

// @f4 0x14162fe40
// BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::ClipGeneratorSaveData>::BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::ClipGeneratorSaveData>   bstscraphashmap.h:63
namespace f4m_14162fe50 {
void BSTScatterTableBase_ctor_4(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_4(void* apThis)
{
	BSTScatterTableBase_ctor_4(apThis);
	return apThis;
}
}   // namespace f4m_14162fe50

// @f4 0x14162fe60
// BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedDirectAtModifierData>::BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedDirectAtModifierData>   bstscraphashmap.h:63
namespace f4m_14162fe70 {
void BSTScatterTableBase_ctor_5(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_5(void* apThis)
{
	BSTScatterTableBase_ctor_5(apThis);
	return apThis;
}
}   // namespace f4m_14162fe70

// @f4 0x14162fe80
// BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedLayerGeneratorData>::BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedLayerGeneratorData>   bstscraphashmap.h:61
namespace f4m_14162fe90 {
extern const char DAT_14382b67c[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor_6(Entry* entry)
{
    entry->field_10 = DAT_14382b67c;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_14162fe90

// @f4 0x14162fee0
// BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedLookAtModifierData>::BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedLookAtModifierData>   bstscraphashmap.h:63
namespace f4m_14162fef0 {
void BSTScatterTableBase_ctor_6(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_7(void* apThis)
{
	BSTScatterTableBase_ctor_6(apThis);
	return apThis;
}
}   // namespace f4m_14162fef0

// @f4 0x14162ff00
// BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData>::BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData>   bstscraphashmap.h:63
namespace f4m_14162ff10 {
void BSTScatterTableBase_ctor_7(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_8(void* apThis)
{
	BSTScatterTableBase_ctor_7(apThis);
	return apThis;
}
}   // namespace f4m_14162ff10

// @f4 0x14162ff20
// BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedPoseMatchingGenData>::BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedPoseMatchingGenData>   bstscraphashmap.h:63
namespace f4m_14162ff30 {
void BSTScatterTableBase_ctor_8(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_9(void* apThis)
{
	BSTScatterTableBase_ctor_8(apThis);
	return apThis;
}
}   // namespace f4m_14162ff30

// @f4 0x14162ff40
// BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedStateMachineData>::BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedStateMachineData>   bstscraphashmap.h:63
namespace f4m_14162ff50 {
void BSTScatterTableBase_ctor_9(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_10(void* apThis)
{
	BSTScatterTableBase_ctor_9(apThis);
	return apThis;
}
}   // namespace f4m_14162ff50

// @f4 0x14162ff60
// BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedSyncClipGenData>::BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedSyncClipGenData>   bstscraphashmap.h:63
namespace f4m_14162ff70 {
void BSTScatterTableBase_ctor_10(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_11(void* apThis)
{
	BSTScatterTableBase_ctor_10(apThis);
	return apThis;
}
}   // namespace f4m_14162ff70

// @f4 0x14162ff80
// BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedTweenerModifierData>::BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedTweenerModifierData>   bstscraphashmap.h:63
namespace f4m_14162ff90 {
void BSTScatterTableBase_ctor_11(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_12(void* apThis)
{
	BSTScatterTableBase_ctor_11(apThis);
	return apThis;
}
}   // namespace f4m_14162ff90

// @f4 0x141630020
// BSTEventSource<BSActiveGraphIfInactiveEvent>::BSTEventSource<BSActiveGraphIfInactiveEvent>   bstevent.h:126
namespace f4m_141630030 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};
struct ArraySize
{
    uint32_t count;
};

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
ArraySize* BSTArrayBase_ctor(ArraySize* size);

struct GuardedArrayStorage
{
    ArrayStorage storage;
    ArraySize size;

    __forceinline GuardedArrayStorage()
    {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&size);
    }
};

union ArrayLock
{
    struct
    {
        volatile uint32_t owner;
        volatile uint32_t depth;
    } parts;
    uint64_t combined;

    uint64_t Read() const volatile { return combined; }

    ArrayLock()
    {
        parts.owner = 0;
        parts.depth = 0;
        (void)Read();
    }
};

struct GuardedArrays
{
    ArrayLock lock;
    GuardedArrayStorage pending;
    GuardedArrayStorage active;
    GuardedArrayStorage completed;
    bool updating;

    __forceinline GuardedArrays() : updating(false) {}
    GuardedArrays* BSTEventSource_ctor();
};

GuardedArrays* GuardedArrays::BSTEventSource_ctor()
{
    this->GuardedArrays::GuardedArrays();
    return this;
}
}   // namespace f4m_141630030

// @f4 0x141630090
// BSTEventSource<BSAnimationGraphEvent>::BSTEventSource<BSAnimationGraphEvent>   bstevent.h:126
namespace f4m_1416300a0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists1416300A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1416300A0();
};

// Starts unlocked with empty lists.
LockedLists1416300A0::LockedLists1416300A0() : flag(false)
{
}
}   // namespace f4m_1416300a0

// @f4 0x141630100
// BSTEventSource<BSMovementDataChangedEvent>::BSTEventSource<BSMovementDataChangedEvent>   bstevent.h:126
namespace f4m_141630110 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141630110 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141630110();
};

// Starts unlocked with empty lists.
LockedLists141630110::LockedLists141630110() : flag(false)
{
}
}   // namespace f4m_141630110

// @f4 0x141630170
// BSTEventSource<BSSubGraphActivationUpdate>::BSTEventSource<BSSubGraphActivationUpdate>   bstevent.h:126
namespace f4m_141630180 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141630180 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141630180();
};

// Starts unlocked with empty lists.
LockedLists141630180::LockedLists141630180() : flag(false)
{
}
}   // namespace f4m_141630180

// @f4 0x1416301e0
// BSTEventSource<BSTransformDeltaEvent>::BSTEventSource<BSTransformDeltaEvent>   bstevent.h:126
namespace f4m_1416301f0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists1416301F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1416301F0();
};

// Starts unlocked with empty lists.
LockedLists1416301F0::LockedLists1416301F0() : flag(false)
{
}
}   // namespace f4m_1416301f0

// @f4 0x1416302b0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BShkbUtils::ClipGeneratorSaveData,BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::ClipGeneratorSaveData> > >::BSTHashMapBase<BSTHashMapTraits<BSFixe   bsthashmap.h:153
namespace f4m_1416302c0 {
void BSTScatterTableBase_ctor_4(void*);

void* BSTHashMapBase_ctor_4(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_4(ptr);
    return apArg1;
}
}   // namespace f4m_1416302c0

// @f4 0x1416302d0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BShkbUtils::SavedDirectAtModifierData,BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedDirectAtModifierData> > >::BSTHashMapBase<BSTHashMapTrait   bsthashmap.h:153
namespace f4m_1416302e0 {
// BSTHashMapBase_ctor_5: sets up the member at +0x08 and returns the owner.

struct OwnedMember
{
    void BSTScatterTableBase_ctor_5();
};

struct MemberOwner
{
    MemberOwner* BSTHashMapBase_ctor_5();

    void* unk00;
    OwnedMember member;
};

MemberOwner* MemberOwner::BSTHashMapBase_ctor_5()
{
    member.BSTScatterTableBase_ctor_5();
    return this;
}
}   // namespace f4m_1416302e0

// @f4 0x1416302f0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BShkbUtils::SavedLayerGeneratorData,BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedLayerGeneratorData> > >::BSTHashMapBase<BSTHashMapTraits<BS   bsthashmap.h:151
namespace f4m_141630300 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_14382b67c;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_6(InitObject* self)
{
    self->vtable = &DAT_14382b67c;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_141630300

// @f4 0x141630350
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BShkbUtils::SavedLookAtModifierData,BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedLookAtModifierData> > >::BSTHashMapBase<BSTHashMapTraits<BS   bsthashmap.h:153
namespace f4m_141630360 {
void BSTScatterTableBase_ctor_6(void*);

void* BSTHashMapBase_ctor_7(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_6(ptr);
    return apArg1;
}
}   // namespace f4m_141630360

// @f4 0x141630370
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData,BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData> > >::BSTHashMapBase<B   bsthashmap.h:153
namespace f4m_141630380 {
void BSTScatterTableBase_ctor_7(void*);

void* BSTHashMapBase_ctor_8(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_7(ptr);
    return apArg1;
}
}   // namespace f4m_141630380

// @f4 0x141630390
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BShkbUtils::SavedPoseMatchingGenData,BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedPoseMatchingGenData> > >::BSTHashMapBase<BSTHashMapTraits<   bsthashmap.h:153
namespace f4m_1416303a0 {
void BSTScatterTableBase_ctor_8(void*);

void* BSTHashMapBase_ctor_9(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_8(ptr);
    return apArg1;
}
}   // namespace f4m_1416303a0

// @f4 0x1416303b0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BShkbUtils::SavedStateMachineData,BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedStateMachineData> > >::BSTHashMapBase<BSTHashMapTraits<BSFixe   bsthashmap.h:153
namespace f4m_1416303c0 {
void BSTScatterTableBase_ctor_9(void*);

void* BSTHashMapBase_ctor_10(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_9(ptr);
    return apArg1;
}
}   // namespace f4m_1416303c0

// @f4 0x1416303d0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BShkbUtils::SavedSyncClipGenData,BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedSyncClipGenData> > >::BSTHashMapBase<BSTHashMapTraits<BSFixedS   bsthashmap.h:153
namespace f4m_1416303e0 {
void BSTScatterTableBase_ctor_10(void*);

void* BSTHashMapBase_ctor_11(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_10(ptr);
    return apArg1;
}
}   // namespace f4m_1416303e0

// @f4 0x1416303f0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BShkbUtils::SavedTweenerModifierData,BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedTweenerModifierData> > >::BSTHashMapBase<BSTHashMapTraits<   bsthashmap.h:153
namespace f4m_141630400 {
void BSTScatterTableBase_ctor_11(void*);

void* BSTHashMapBase_ctor_12(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_11(ptr);
    return apArg1;
}
}   // namespace f4m_141630400

// @f4 0x1416304d0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::ClipGeneratorSaveData>,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::ClipGeneratorSaveData>,BSTObjectArenaScrapAlloc   bstobjectarena.h:145
namespace f4m_1416304e0 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_2(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1416304e0

// @f4 0x141630510
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedDirectAtModifierData>,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedDirectAtModifierData>,BSTObjectArenaSc   bstobjectarena.h:145
namespace f4m_141630520 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_3(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_141630520

// @f4 0x141630550
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedLayerGeneratorData>,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedLayerGeneratorData>,BSTObjectArenaScrapA   bstobjectarena.h:145
namespace f4m_141630560 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_4(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_141630560

// @f4 0x141630590
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedLookAtModifierData>,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedLookAtModifierData>,BSTObjectArenaScrapA   bstobjectarena.h:145
namespace f4m_1416305a0 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_5(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1416305a0

// @f4 0x1416305d0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData>,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData>,BS   bstobjectarena.h:145
namespace f4m_1416305e0 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_6(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1416305e0

// @f4 0x141630610
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedPoseMatchingGenData>,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedPoseMatchingGenData>,BSTObjectArenaScra   bstobjectarena.h:145
namespace f4m_141630620 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_7(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_141630620

// @f4 0x141630650
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedStateMachineData>,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedStateMachineData>,BSTObjectArenaScrapAlloc   bstobjectarena.h:145
namespace f4m_141630660 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_8(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_141630660

// @f4 0x141630690
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedSyncClipGenData>,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedSyncClipGenData>,BSTObjectArenaScrapAlloc,3   bstobjectarena.h:145
namespace f4m_1416306a0 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_9(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1416306a0

// @f4 0x1416306d0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedTweenerModifierData>,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedTweenerModifierData>,BSTObjectArenaScra   bstobjectarena.h:145
namespace f4m_1416306e0 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_10(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1416306e0

// @f4 0x1416307d0
// BSTObjectArena<BShkbUtils::SavedActiveTransitionInfo,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BShkbUtils::SavedActiveTransitionInfo,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_1416307e0 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_14(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1416307e0

// @f4 0x141630810
// BSTObjectArena<BShkbUtils::SavedIntervalTransitionInfo,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BShkbUtils::SavedIntervalTransitionInfo,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_141630820 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_15(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_141630820

// @f4 0x141630850
// BSTObjectArena<BShkbUtils::SavedLayerData,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BShkbUtils::SavedLayerData,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_141630860 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_16(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_141630860

// @f4 0x141630b60
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::ClipGeneratorSaveData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<   bstscattertable.h:1012
namespace f4m_141630b70 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_14382b65c;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_141630b70 {
    uint64_t payload[3];
    ScrapEntry_141630b70* next;
};

struct ScrapStorage_141630b70 {
    ScrapHeap* heap;
    ScrapEntry_141630b70* entries;

    ScrapStorage_141630b70() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_141630b70 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_141630b70 storage;

    void ClearEntries() {
        ScrapEntry_141630b70* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x20)
    ScrapTable_141630b70(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_141630b70(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_141630b70::ScrapTable_141630b70(uint32_t initialSize)
    : capacity(CalcPow2Cap_141630b70(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_14382b65c),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_141630b70*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_141630b70), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_141630b70

// @f4 0x141630c50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedDirectAtModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:1012
namespace f4m_141630c60 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_14382b670;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_141630c60 {
    uint64_t payload[18];
    ScrapEntry_141630c60* next;
};

struct ScrapStorage_141630c60 {
    ScrapHeap* heap;
    ScrapEntry_141630c60* entries;

    ScrapStorage_141630c60() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_141630c60 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_141630c60 storage;

    void ClearEntries() {
        ScrapEntry_141630c60* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x98)
    ScrapTable_141630c60(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_141630c60(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_141630c60::ScrapTable_141630c60(uint32_t initialSize)
    : capacity(CalcPow2Cap_141630c60(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_14382b670),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_141630c60*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_141630c60), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_141630c60

// @f4 0x141630d50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedLayerGeneratorData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:1004
namespace f4m_141630d60 {
extern const char DAT_14382b67c[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_13(Entry* entry)
{
    entry->field_10 = DAT_14382b67c;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_141630d60

// @f4 0x141630db0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedLookAtModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:1012
namespace f4m_141630dc0 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_14382b668;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_141630dc0 {
    uint64_t payload[11];
    ScrapEntry_141630dc0* next;
};

struct ScrapStorage_141630dc0 {
    ScrapHeap* heap;
    ScrapEntry_141630dc0* entries;

    ScrapStorage_141630dc0() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_141630dc0 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_141630dc0 storage;

    void ClearEntries() {
        ScrapEntry_141630dc0* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x60)
    ScrapTable_141630dc0(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_141630dc0(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_141630dc0::ScrapTable_141630dc0(uint32_t initialSize)
    : capacity(CalcPow2Cap_141630dc0(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_14382b668),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_141630dc0*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_141630dc0), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_141630dc0

// @f4 0x141630ea0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScra   bstscattertable.h:1012
namespace f4m_141630eb0 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_14382b684;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_141630eb0 {
    uint64_t payload[3];
    ScrapEntry_141630eb0* next;
};

struct ScrapStorage_141630eb0 {
    ScrapHeap* heap;
    ScrapEntry_141630eb0* entries;

    ScrapStorage_141630eb0() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_141630eb0 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_141630eb0 storage;

    void ClearEntries() {
        ScrapEntry_141630eb0* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x20)
    ScrapTable_141630eb0(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_141630eb0(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_141630eb0::ScrapTable_141630eb0(uint32_t initialSize)
    : capacity(CalcPow2Cap_141630eb0(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_14382b684),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_141630eb0*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_141630eb0), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_141630eb0

// @f4 0x141630f90
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedPoseMatchingGenData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:1012
namespace f4m_141630fa0 {
// Scatter table of saved pose-matching records in the animation graph.
// Real name: BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedPoseMatchingGenData,...> >::BSTScatterTableBase  // src: PDB 1.10.155

struct ScrapHeap;  // src: PDB 1.10.155

// BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedPoseMatchingGenData,BSTScatterTableDefaultKVStorage>  // src: PDB 1.10.155
struct ScatterEntry
{
    void* storage[4];       // key/value storage, 0x20 bytes
    ScatterEntry* pNext;    // 0x20
};

// Layout: gap@0, uiSize@4, uiFree@8, uiLastFree@C, pTerminator@10,
// pThreadScrapHeap@18, pTable@20  // src: PDB 1.10.155
struct ScatterTable
{
    char gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry* pTerminator;
    ScrapHeap* pThreadScrapHeap;
    ScatterEntry* pTable;
};

extern unsigned char DAT_14382b678[];
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

void MemoryManager_UpdateInitState(unsigned char* pManager, unsigned int* pInitState);
ScrapHeap* MemoryManager_GetThreadScrapHeap(unsigned char* pManager);
void* ScrapHeap_Allocate(ScrapHeap* pHeap, unsigned __int64 uiBytes, unsigned int uiAlignment);

ScatterTable* BSTScatterTableBase_ctor_8(ScatterTable* pTableBase, unsigned int auiSize)
{
    unsigned int uiBucketCount;
    ScatterTable* thisPtr = pTableBase;
    if (auiSize)
    {
        uiBucketCount = 1;
        for (int i = 31; uiBucketCount < auiSize; uiBucketCount *= 2)
        {
            if (i-- == 0)
                break;
        }
    }
    else
        uiBucketCount = 0;

    thisPtr->uiSize = uiBucketCount;
    thisPtr->uiFree = uiBucketCount;
    thisPtr->pTerminator = (ScatterEntry*)DAT_14382b678;
    thisPtr->uiLastFree = uiBucketCount;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* pHeap = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    thisPtr->pThreadScrapHeap = pHeap;

    ScatterEntry* pTable;
    if (auiSize != 0)
        pTable = (ScatterEntry*)ScrapHeap_Allocate(pHeap, (unsigned __int64)thisPtr->uiSize * 40, 0x10u);
    else
        pTable = nullptr;
    thisPtr->pTable = pTable;

    if (auiSize != 0 && pTable != nullptr)
    {
        unsigned int uiCount = thisPtr->uiSize;
        if (uiCount != 0)
        {
            ScatterEntry** ppNext = &pTable->pNext;
            do
            {
                *ppNext = nullptr;
                
                uiCount -= 1;
                ppNext += 5;
            } while (uiCount);
        }
    }
    return thisPtr;
}
}   // namespace f4m_141630fa0

// @f4 0x141631080
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedStateMachineData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<   bstscattertable.h:1012
namespace f4m_141631090 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_14382b658;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_141631090 {
    uint64_t payload[5];
    ScrapEntry_141631090* next;
};

struct ScrapStorage_141631090 {
    ScrapHeap* heap;
    ScrapEntry_141631090* entries;

    ScrapStorage_141631090() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_141631090 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_141631090 storage;

    void ClearEntries() {
        ScrapEntry_141631090* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x30)
    ScrapTable_141631090(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_141631090(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_141631090::ScrapTable_141631090(uint32_t initialSize)
    : capacity(CalcPow2Cap_141631090(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_14382b658),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_141631090*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_141631090), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_141631090

// @f4 0x141631170
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedSyncClipGenData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<B   bstscattertable.h:1012
namespace f4m_141631180 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_14382b674;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_141631180 {
    uint64_t payload[20];
    ScrapEntry_141631180* next;
};

struct ScrapStorage_141631180 {
    ScrapHeap* heap;
    ScrapEntry_141631180* entries;

    ScrapStorage_141631180() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_141631180 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_141631180 storage;

    void ClearEntries() {
        ScrapEntry_141631180* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0xa8)
    ScrapTable_141631180(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_141631180(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_141631180::ScrapTable_141631180(uint32_t initialSize)
    : capacity(CalcPow2Cap_141631180(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_14382b674),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_141631180*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_141631180), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_141631180

// @f4 0x141631270
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedTweenerModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:1012
namespace f4m_141631280 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_14382b66c;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_141631280 {
    uint64_t payload[14];
    ScrapEntry_141631280* next;
};

struct ScrapStorage_141631280 {
    ScrapHeap* heap;
    ScrapEntry_141631280* entries;

    ScrapStorage_141631280() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_141631280 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_141631280 storage;

    void ClearEntries() {
        ScrapEntry_141631280* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x78)
    ScrapTable_141631280(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_141631280(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_141631280::ScrapTable_141631280(uint32_t initialSize)
    : capacity(CalcPow2Cap_141631280(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_14382b66c),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_141631280*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_141631280), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_141631280

// @f4 0x141631570
// BSTScatterTableDefaultKVStorage<BSFixedString,BShkbUtils::ClipGeneratorSaveData>::BSTScatterTableDefaultKVStorage<BSFixedString,BShkbUtils::ClipGeneratorSaveData>   bstscattertable.h:1611
namespace f4m_141631580 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);
    void* pData;
};

namespace BShkbUtils {

struct ClipGeneratorSaveData
{
    BSFixedString sAnimationFileName;
    float fClipLocalTime;
};
}

template <typename TKey, typename TValue>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const TKey& aKey, const TValue& aValue);
    TKey Key;
    TValue Value;
};

// src: PC_PDB_2019 0x141631580
BSTScatterTableDefaultKVStorage<BSFixedString, BShkbUtils::ClipGeneratorSaveData>::BSTScatterTableDefaultKVStorage(const BSFixedString& aKey, const BShkbUtils::ClipGeneratorSaveData& aValue)
    : Key(aKey), Value(aValue)
{
}
}   // namespace f4m_141631580

// @f4 0x1416315b0
// BSTScatterTableDefaultKVStorage<BSFixedString,BShkbUtils::SavedDirectAtModifierData>::BSTScatterTableDefaultKVStorage<BSFixedString,BShkbUtils::SavedDirectAtModifierData>   bstscattertable.h:1611
namespace f4m_1416315c0 {
struct BSFixedString_1416315c0
{
    const char* data;
};

struct Data_1416315c0
{
    char bytes[0x88];
};

struct Entry_1416315c0
{
    BSFixedString_1416315c0 name;
    Data_1416315c0 data;
};

// BSFixedString copy constructor
void BSFixedString_ctor_3(BSFixedString_1416315c0* self, const BSFixedString_1416315c0* other) throw();

Entry_1416315c0* BSTScatterTableDefaultKVStorage_ctor_2(Entry_1416315c0* self, const BSFixedString_1416315c0* n, const Data_1416315c0* d) throw()
{
    BSFixedString_ctor_3(&self->name, n);
    memcpy(&self->data, d, sizeof(self->data));
    return self;
}
}   // namespace f4m_1416315c0

// @f4 0x141631670
// BSTScatterTableDefaultKVStorage<BSFixedString,BShkbUtils::SavedLayerGeneratorData>::BSTScatterTableDefaultKVStorage<BSFixedString,BShkbUtils::SavedLayerGeneratorData>   bstscattertable.h:1611
namespace f4m_141631680 {
void BSFixedString_ctor_3(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_3(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_3(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_141631680

// @f4 0x1416316a0
// BSTScatterTableDefaultKVStorage<BSFixedString,BShkbUtils::SavedLookAtModifierData>::BSTScatterTableDefaultKVStorage<BSFixedString,BShkbUtils::SavedLookAtModifierData>   bstscattertable.h:1611
namespace f4m_1416316b0 {
// BSTScatterTableDefaultKVStorage_ctor_4: initialises an entry from a name and a settings block: sets the name, copies
// the flag bytes and value, then copies the two sub-blocks.

struct EntryName
{
    void* data;
};

void BSFixedString_ctor_3(EntryName* a_name, const char* a_text);

struct SettingsSubBlock
{
    void BSTArray_ctor(const SettingsSubBlock* a_source);

    unsigned char data[0x20];
};

struct EntrySettings
{
    unsigned char flagA;
    unsigned char flagB;
    unsigned char flagC;
    unsigned char pad03;
    unsigned int value;
    unsigned char flagD;
    unsigned char pad09[0x7];
    SettingsSubBlock first;
    SettingsSubBlock second;
};

struct NamedSettingsEntry
{
    NamedSettingsEntry* BSTScatterTableDefaultKVStorage_ctor_4(const char* a_name, const EntrySettings* a_settings);

    EntryName name;
    unsigned char flagA;
    unsigned char flagB;
    unsigned char flagC;
    unsigned char pad0b;
    unsigned int value;
    unsigned char flagD;
    unsigned char pad11[0x7];
    SettingsSubBlock first;
    SettingsSubBlock second;
};

NamedSettingsEntry* NamedSettingsEntry::BSTScatterTableDefaultKVStorage_ctor_4(const char* a_name, const EntrySettings* a_settings)
{
    BSFixedString_ctor_3(&name, a_name);
    flagA = a_settings->flagA;
    flagB = a_settings->flagB;
    flagC = a_settings->flagC;
    value = a_settings->value;
    flagD = a_settings->flagD;
    first.BSTArray_ctor(&a_settings->first);
    second.BSTArray_ctor(&a_settings->second);
    return this;
}
}   // namespace f4m_1416316b0

// @f4 0x141631700
// BSTScatterTableDefaultKVStorage<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData>::BSTScatterTableDefaultKVStorage<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData>   bstscattertable.h:1611
namespace f4m_141631710 {
class BSStringPool
{
public:
    class Entry;
};

class BSFixedString
{
public:
    BSFixedString(BSFixedString const& rOther);

    BSStringPool::Entry* pData;                             // +0x00
};

namespace BShkbUtils
{
struct SavedManualSelectorGeneratorData
{
    BSFixedString CurrentGeneratorName;                     // +0x00
    short CurrentGeneratorIndex;                            // +0x08
    unsigned short ActiveTransitionInfoArrayIndex;          // +0x0A
    unsigned short NumActiveTransitions;                    // +0x0C
};
}

template <class TKey, class TValue>
class BSTScatterTableDefaultKVStorage
{
public:
    BSTScatterTableDefaultKVStorage(TKey const& rKey, TValue const& rValue);

    TKey Key;                                               // +0x00
    TValue Value;                                           // +0x08
};

// src: PC_PDB_2019 0x141631710
BSTScatterTableDefaultKVStorage<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData>::
BSTScatterTableDefaultKVStorage(BSFixedString const& rKey, BShkbUtils::SavedManualSelectorGeneratorData const& rValue)
    : Key(rKey)
    , Value(rValue)
{
}
}   // namespace f4m_141631710

// @f4 0x141631760
// BSTScatterTableDefaultKVStorage<BSFixedString,BShkbUtils::SavedPoseMatchingGenData>::BSTScatterTableDefaultKVStorage<BSFixedString,BShkbUtils::SavedPoseMatchingGenData>   bstscattertable.h:1611
namespace f4m_141631770 {
extern "C" void BSFixedString_ctor_3(void* self, const void* other);

struct BSFixedString_141631770 {
    void* data;
};

struct Struct_141631770 {
    BSFixedString_141631770 name;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

extern "C" Struct_141631770* BSTScatterTableDefaultKVStorage_ctor_5(Struct_141631770* self, const BSFixedString_141631770* name, const uint32_t* src)
{
    BSFixedString_ctor_3(&self->name, name);
    self->unk08 = src[0];
    self->unk0c = src[1];
    self->unk10 = src[2];
    self->unk14 = src[3];
    self->unk18 = src[4];
    return self;
}
}   // namespace f4m_141631770

// @f4 0x1416317a0
// BSTScatterTableDefaultKVStorage<BSFixedString,BShkbUtils::SavedStateMachineData>::BSTScatterTableDefaultKVStorage<BSFixedString,BShkbUtils::SavedStateMachineData>   bstscattertable.h:1611
namespace f4m_1416317b0 {
// The engine's pooled string.  src: RTTI
class BSFixedString {
public:
    BSFixedString(const BSFixedString& arOther);
    const char* data;
};

namespace BShkbUtils {
struct SavedStateMachineData {
    BSFixedString Name;
    void* pData;
    uint32_t uiValue;
    uint16_t usA;
    uint16_t usB;
    uint16_t usC;
    uint16_t usD;
};
}

template <class A, class B>
struct BSTScatterTableDefaultKVStorage {
    A Key;
    B Value;
    BSTScatterTableDefaultKVStorage(const A& arKey, const B& arValue);
};

// src: PC_PDB_2019 0x1416317b0
template <class A, class B>
BSTScatterTableDefaultKVStorage<A, B>::BSTScatterTableDefaultKVStorage(const A& arKey, const B& arValue) : Key(arKey), Value(arValue) {}

template BSTScatterTableDefaultKVStorage<BSFixedString, BShkbUtils::SavedStateMachineData>::BSTScatterTableDefaultKVStorage(const BSFixedString&, const BShkbUtils::SavedStateMachineData&);
}   // namespace f4m_1416317b0

// @f4 0x141631810
// BSTScatterTableDefaultKVStorage<BSFixedString,BShkbUtils::SavedSyncClipGenData>::BSTScatterTableDefaultKVStorage<BSFixedString,BShkbUtils::SavedSyncClipGenData>   bstscattertable.h:1611
namespace f4m_141631820 {
namespace BSStringPool
{
    struct Entry;
}

class BSFixedString
{
public:
    BSFixedString(const BSFixedString&);

private:
    BSStringPool::Entry* pData;
};

namespace BShkbUtils
{
    struct SavedHavokQsTransformData
    {
        // Inferred component names for the saved translation, quaternion and scale.
        float translation[4];
        float rotation[4];
        float scale[4];
    };

    struct SavedSyncClipGenData
    {
        SavedHavokQsTransformData StartWS;
        SavedHavokQsTransformData StartMS;
        SavedHavokQsTransformData EndWS;
        float fCurrentLerp;
        bool bLeadChar;
        bool bAtMark;
    };
}

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const K& aKey, const V& aValue);

    K Key;
    V Value;
};

// src: PC_PDB_2019 0x141631820
template <>
BSTScatterTableDefaultKVStorage<BSFixedString, BShkbUtils::SavedSyncClipGenData>::
BSTScatterTableDefaultKVStorage(const BSFixedString& aKey,
    const BShkbUtils::SavedSyncClipGenData& aValue)
    : Key(aKey), Value(aValue)
{
}
}   // namespace f4m_141631820

// @f4 0x1416318d0
// BSTScatterTableDefaultKVStorage<BSFixedString,BShkbUtils::SavedTweenerModifierData>::BSTScatterTableDefaultKVStorage<BSFixedString,BShkbUtils::SavedTweenerModifierData>   bstscattertable.h:1611
namespace f4m_1416318e0 {
struct Source_1416318e0 {
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
};
struct Object_1416318e0 {
    unsigned __int64 unk00;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    void BSFixedString_ctor_3(void*);
    Object_1416318e0* BSTScatterTableDefaultKVStorage_ctor_6(void*, Source_1416318e0*);
};
Object_1416318e0* Object_1416318e0::BSTScatterTableDefaultKVStorage_ctor_6(void* base, Source_1416318e0* source) {
    BSFixedString_ctor_3(base);
    unk08 = source->unk00;
    unk0c = source->unk04;
    unk10 = source->unk08;
    unk14 = source->unk0c;
    unk18 = source->unk10;
    unk1c = source->unk14;
    unk20 = source->unk18;
    unk24 = source->unk1c;
    unk28 = source->unk20;
    unk2c = source->unk24;
    unk30 = source->unk28;
    unk34 = source->unk2c;
    unk38 = source->unk30;
    unk3c = source->unk34;
    unk40 = source->unk38;
    unk44 = source->unk3c;
    unk48 = source->unk40;
    unk4c = source->unk44;
    unk50 = source->unk48;
    unk54 = source->unk4c;
    unk58 = source->unk50;
    unk5c = source->unk54;
    unk60 = source->unk58;
    unk64 = source->unk5c;
    unk68 = source->unk60;
    unk6c = source->unk64;
    return this;
}
}   // namespace f4m_1416318e0

// @f4 0x141631aa0
// BSTScatterTableEntry<BSFixedString,BShkbUtils::ClipGeneratorSaveData,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BShkbUtils::ClipGeneratorSaveData,BSTScatterTableDefaultKVStor   bstscattertable.h:70
namespace f4m_141631ab0 {
// src: PC_PDB_2019 0x141631ab0
// BSTScatterTableEntry<BSFixedString, BShkbUtils::ClipGeneratorSaveData, BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry
// Original source file: BSAnimation/BShkbAnimationGraph.cpp

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aCopy);

	void* pData;
};

namespace BShkbUtils
{
	struct ClipGeneratorSaveData
	{
		BSFixedString sAnimationFileName;
		float         fClipLocalTime;
	};
}

// The non-template storage the scatter-table entry takes as its storage policy.
struct BSTScatterTableDefaultKVStorage
{
	BSFixedString                key;
	BShkbUtils::ClipGeneratorSaveData value;
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key   key;
	Value value;

	BSTScatterTableEntry* pNext;

	BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& aKey, const Value& aValue);
};

template <class Key, class Value, class Storage>
BSTScatterTableEntry<Key, Value, Storage>::BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& aKey, const Value& aValue)
	: key(aKey), value(aValue), pNext(apNext)
{
}

typedef BSTScatterTableEntry<BSFixedString, BShkbUtils::ClipGeneratorSaveData, BSTScatterTableDefaultKVStorage> ClipGeneratorEntry;

template BSTScatterTableEntry<BSFixedString, BShkbUtils::ClipGeneratorSaveData, BSTScatterTableDefaultKVStorage>::
	BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, BShkbUtils::ClipGeneratorSaveData, BSTScatterTableDefaultKVStorage>*,
	                     const BSFixedString&, const BShkbUtils::ClipGeneratorSaveData&);
}   // namespace f4m_141631ab0

// @f4 0x141631b00
// BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedDirectAtModifierData,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedDirectAtModifierData,BSTScatterTableDefau   bstscattertable.h:70
namespace f4m_141631b10 {
struct Object;

struct Object
{
	char pad00[0x90];
	unsigned __int64 u90;
};

void BSTScatterTableDefaultKVStorage_ctor_2(Object*, unsigned __int64, unsigned __int64);

Object* BSTScatterTableEntry_ctor_5(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	BSTScatterTableDefaultKVStorage_ctor_2(apThis, auiArg2, auiArg3);
	apThis->u90 = auiArg1;
	return apThis;
}
}   // namespace f4m_141631b10

// @f4 0x141631b40
// BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedLayerGeneratorData,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedLayerGeneratorData,BSTScatterTableDefaultKV   bstscattertable.h:70
namespace f4m_141631b50 {
extern "C" {
void BSFixedString_ctor_3(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_6(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_6(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_3(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_141631b50

// @f4 0x141631b80
// BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedLookAtModifierData,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedLookAtModifierData,BSTScatterTableDefaultKV   bstscattertable.h:70
namespace f4m_141631b90 {
uint64_t BSFixedString_ctor_3(uint64_t, uint64_t);
uint64_t BSTArray_ctor(uint64_t, uint64_t);

uint64_t BSTScatterTableEntry_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    BSFixedString_ctor_3(arg1, arg3);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg4);
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value2));
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg4 + 0x1);
    *reinterpret_cast<uint8_t*>(arg1 + 0x9) = static_cast<uint8_t>(static_cast<uint32_t>(value4));
    const uint8_t value6 = *reinterpret_cast<const uint8_t*>(arg4 + 0x2);
    *reinterpret_cast<uint8_t*>(arg1 + 0xa) = static_cast<uint8_t>(static_cast<uint32_t>(value6));
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg4 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = value8;
    const uint8_t value10 = *reinterpret_cast<const uint8_t*>(arg4 + 0x8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x10) = static_cast<uint8_t>(static_cast<uint32_t>(value10));
    BSTArray_ctor(arg1 + 0x18, arg4 + 0x10);
    BSTArray_ctor(arg1 + 0x38, arg4 + 0x30);
    *reinterpret_cast<uint64_t*>(arg1 + 0x58) = arg2;
    return arg1;
}
}   // namespace f4m_141631b90

// @f4 0x141631c00
// BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData,BSTSca   bstscattertable.h:70
namespace f4m_141631c10 {
// src: PC_PDB_2019 0x141631c10
// BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData,
//                      BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry
// Original source file: BSAnimation/BShkbAnimationGraph.cpp
// The instantiation is a COMDAT, so it is emitted through an explicit instantiation of the
// template with the shared arguments; the members are built by the mem-initializer list, which
// is what makes the two BSFixedString copy-constructor calls appear.

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aCopy);

	void* pData;
};

namespace BShkbUtils
{
	struct SavedManualSelectorGeneratorData
	{
		BSFixedString CurrentGeneratorName;

		short          CurrentGeneratorIndex;
		unsigned short ActiveTransitionInfoArrayIndex;
		unsigned short NumActiveTransitions;
	};
}

struct BSTScatterTableDefaultKVStorage
{
	BSFixedString key;
	BShkbUtils::SavedManualSelectorGeneratorData value;
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key   key;
	Value value;

	BSTScatterTableEntry* pNext;

	BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& aKey, const Value& aValue);
};

template <class Key, class Value, class Storage>
BSTScatterTableEntry<Key, Value, Storage>::BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& aKey, const Value& aValue)
	: key(aKey), value(aValue), pNext(apNext)
{
}

template BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, BSTScatterTableDefaultKVStorage>::
	BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, BSTScatterTableDefaultKVStorage>*,
	                     const BSFixedString&, const BShkbUtils::SavedManualSelectorGeneratorData&);
}   // namespace f4m_141631c10

// @f4 0x141631c70
// BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedPoseMatchingGenData,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedPoseMatchingGenData,BSTScatterTableDefault   bstscattertable.h:70
namespace f4m_141631c80 {
uint64_t BSFixedString_ctor_3(uint64_t, uint64_t);

uint64_t BSTScatterTableEntry_ctor_7(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    BSFixedString_ctor_3(arg1, arg3);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value2;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg4 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg4 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value6;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg4 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0x14) = value8;
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(arg4 + 0x10);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value10;
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = arg2;
    return arg1;
}
}   // namespace f4m_141631c80

// @f4 0x141631cd0
// BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedStateMachineData,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedStateMachineData,BSTScatterTableDefaultKVStor   bstscattertable.h:70
namespace f4m_141631ce0 {
// src: PC_PDB_2019 0x141631ce0
// BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedStateMachineData,
//                      BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry
// Original source file: BSAnimation/BShkbAnimationGraph.cpp

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aCopy);

	void* pData;
};

namespace BShkbUtils
{
	struct SubgraphIdentifier
	{
		unsigned int uiStateGraphID;
		unsigned int uiStateID;
	};

	struct SavedStateMachineData
	{
		BSFixedString      ActiveStateName;
		SubgraphIdentifier ActiveSubgraphIdentifier;

		int iActiveStateID;

		unsigned short usActiveTransitionInfoArrayIndex;
		unsigned short usNumActiveTransitions;
		unsigned short usIntervalTransitionInfoArrayIndex;
		unsigned short usNumIntervalTransitions;
	};
}

struct BSTScatterTableDefaultKVStorage
{
	BSFixedString key;
	BShkbUtils::SavedStateMachineData value;
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key   key;
	Value value;

	BSTScatterTableEntry* pNext;

	BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& aKey, const Value& aValue);
};

template <class Key, class Value, class Storage>
BSTScatterTableEntry<Key, Value, Storage>::BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& aKey, const Value& aValue)
	: key(aKey), value(aValue), pNext(apNext)
{
}

template BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedStateMachineData, BSTScatterTableDefaultKVStorage>::
	BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedStateMachineData, BSTScatterTableDefaultKVStorage>*,
	                     const BSFixedString&, const BShkbUtils::SavedStateMachineData&);
}   // namespace f4m_141631ce0

// @f4 0x141631d50
// BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedSyncClipGenData,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedSyncClipGenData,BSTScatterTableDefaultKVStorag   bstscattertable.h:70
namespace f4m_141631d60 {
struct Object;

struct Object
{
	char pad00[0xa0];
	unsigned __int64 ua0;
};

void BSTScatterTableDefaultKVStorage_ctor_8(Object*, unsigned __int64, unsigned __int64);

Object* BSTScatterTableEntry_ctor_8(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	BSTScatterTableDefaultKVStorage_ctor_8(apThis, auiArg2, auiArg3);
	apThis->ua0 = auiArg1;
	return apThis;
}
}   // namespace f4m_141631d60

// @f4 0x141631d90
// BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedTweenerModifierData,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedTweenerModifierData,BSTScatterTableDefault   bstscattertable.h:70
namespace f4m_141631da0 {
struct Object;

struct Object
{
	char pad00[0x70];
	unsigned __int64 u70;
};

void BSTScatterTableDefaultKVStorage_ctor_6(Object*, unsigned __int64, unsigned __int64);

Object* BSTScatterTableEntry_ctor_9(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	BSTScatterTableDefaultKVStorage_ctor_6(apThis, auiArg2, auiArg3);
	apThis->u70 = auiArg1;
	return apThis;
}
}   // namespace f4m_141631da0

// @f4 0x1416322c0
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,BShkbUtils::ClipGeneratorSaveData,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,   bstscraphashmap.h:32
namespace f4m_1416322d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_4(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_1416322d0

// @f4 0x141632300
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedDirectAtModifierData,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedStr   bstscraphashmap.h:32
namespace f4m_141632310 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_5(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_141632310

// @f4 0x141632340
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedLayerGeneratorData,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedStrin   bstscraphashmap.h:32
namespace f4m_141632350 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_6(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_141632350

// @f4 0x141632380
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedLookAtModifierData,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedStrin   bstscraphashmap.h:32
namespace f4m_141632390 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_7(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_141632390

// @f4 0x1416323c0
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSF   bstscraphashmap.h:32
namespace f4m_1416323d0 {
// Constructor: makes sure the pooled heap is initialised and keeps the pointer its accessor returns.

struct HeapPool1416323d0
{
	void MemoryManager_UpdateInitState(int32_t* a_initState);
	void* MemoryManager_GetThreadScrapHeap();
};

extern HeapPool1416323d0 DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct HeapHandle1416323d0
{
	HeapHandle1416323d0();

	void* heap;  // 00
};

// src: reasoned name (constructor storing the heap pointer)
HeapHandle1416323d0::HeapHandle1416323d0()
{
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
	heap = DAT_1438cc980.MemoryManager_GetThreadScrapHeap();
}
}   // namespace f4m_1416323d0

// @f4 0x141632400
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedPoseMatchingGenData,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedStri   bstscraphashmap.h:32
namespace f4m_141632410 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_8(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_141632410

// @f4 0x141632440
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedStateMachineData,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,   bstscraphashmap.h:32
namespace f4m_141632450 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_9(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_141632450

// @f4 0x141632480
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedSyncClipGenData,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,B   bstscraphashmap.h:32
namespace f4m_141632490 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_10(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_141632490

// @f4 0x1416324c0
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedTweenerModifierData,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedStri   bstscraphashmap.h:32
namespace f4m_1416324d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_11(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_1416324d0

// @f4 0x1416325a0
// BSTScrapHashMap<BSFixedString,BShkbUtils::ClipGeneratorSaveData>::BSTScrapHashMap<BSFixedString,BShkbUtils::ClipGeneratorSaveData>   bstscraphashmap.h:83
namespace f4m_1416325b0 {
void BSTScatterTableBase_ctor_4(void*);

void* BSTScrapHashMap_ctor_4(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_4(ptr);
    return apArg1;
}
}   // namespace f4m_1416325b0

// @f4 0x1416325c0
// BSTScrapHashMap<BSFixedString,BShkbUtils::SavedDirectAtModifierData>::BSTScrapHashMap<BSFixedString,BShkbUtils::SavedDirectAtModifierData>   bstscraphashmap.h:83
namespace f4m_1416325d0 {
void BSTScatterTableBase_ctor_5(void*);

void* BSTScrapHashMap_ctor_5(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_5(ptr);
    return apArg1;
}
}   // namespace f4m_1416325d0

// @f4 0x1416325e0
// BSTScrapHashMap<BSFixedString,BShkbUtils::SavedLayerGeneratorData>::BSTScrapHashMap<BSFixedString,BShkbUtils::SavedLayerGeneratorData>   bstscraphashmap.h:81
namespace f4m_1416325f0 {
// The two handles the object takes from the database.
struct DatabaseHandles_1416325f0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1416325f0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1416325f0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_14382b67c;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_1416325f0* BSTScrapHashMap_ctor_6(InitObject_1416325f0* self)
{
    self->vtable = &DAT_14382b67c;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1416325f0 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1416325f0

// @f4 0x141632640
// BSTScrapHashMap<BSFixedString,BShkbUtils::SavedLookAtModifierData>::BSTScrapHashMap<BSFixedString,BShkbUtils::SavedLookAtModifierData>   bstscraphashmap.h:83
namespace f4m_141632650 {
void BSTScatterTableBase_ctor_6(void*);

void* BSTScrapHashMap_ctor_7(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_6(ptr);
    return apArg1;
}
}   // namespace f4m_141632650

// @f4 0x141632660
// BSTScrapHashMap<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData>::BSTScrapHashMap<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData>   bstscraphashmap.h:83
namespace f4m_141632670 {
void BSTScatterTableBase_ctor_7(void*);

void* BSTScrapHashMap_ctor_8(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_7(ptr);
    return apArg1;
}
}   // namespace f4m_141632670

// @f4 0x141632680
// BSTScrapHashMap<BSFixedString,BShkbUtils::SavedPoseMatchingGenData>::BSTScrapHashMap<BSFixedString,BShkbUtils::SavedPoseMatchingGenData>   bstscraphashmap.h:83
namespace f4m_141632690 {
void BSTScatterTableBase_ctor_8(void*);

void* BSTScrapHashMap_ctor_9(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_8(ptr);
    return apArg1;
}
}   // namespace f4m_141632690

// @f4 0x1416326a0
// BSTScrapHashMap<BSFixedString,BShkbUtils::SavedStateMachineData>::BSTScrapHashMap<BSFixedString,BShkbUtils::SavedStateMachineData>   bstscraphashmap.h:83
namespace f4m_1416326b0 {
void BSTScatterTableBase_ctor_9(void*);

void* BSTScrapHashMap_ctor_10(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_9(ptr);
    return apArg1;
}
}   // namespace f4m_1416326b0

// @f4 0x1416326c0
// BSTScrapHashMap<BSFixedString,BShkbUtils::SavedSyncClipGenData>::BSTScrapHashMap<BSFixedString,BShkbUtils::SavedSyncClipGenData>   bstscraphashmap.h:83
namespace f4m_1416326d0 {
void BSTScatterTableBase_ctor_10(void*);

void* BSTScrapHashMap_ctor_11(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_10(ptr);
    return apArg1;
}
}   // namespace f4m_1416326d0

// @f4 0x1416326e0
// BSTScrapHashMap<BSFixedString,BShkbUtils::SavedTweenerModifierData>::BSTScrapHashMap<BSFixedString,BShkbUtils::SavedTweenerModifierData>   bstscraphashmap.h:83
namespace f4m_1416326f0 {
void BSTScatterTableBase_ctor_11(void*);

void* BSTScrapHashMap_ctor_12(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_11(ptr);
    return apArg1;
}
}   // namespace f4m_1416326f0

// @f4 0x141632780
// BSTSmallArray<BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>,1>::BSTSmallArray<BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>,1>   bstsmallarray.inl:129
namespace f4m_141632790 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_141632790

// @f4 0x1416327b0
// BSTSmallArray<BShkbAnimationGraph::PushedSpeedContourInfo,1>::BSTSmallArray<BShkbAnimationGraph::PushedSpeedContourInfo,1>   bstsmallarray.inl:129
namespace f4m_1416327c0 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor_2(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_1416327c0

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

// @f4 0x141632bc0
// hkLocalBuffer<hkbGeneratorOutputUtils::TrackInfo>::hkLocalBuffer<hkbGeneratorOutputUtils::TrackInfo>   hklocalbuffer.h:69
namespace f4m_141632bd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// class key unknown (no RTTI)
class hkbGeneratorOutputUtils {
public:
    // class key unknown (no RTTI)
    struct TrackInfo {
        uint8_t data[0x6];  // src: reasoned (the size the code uses)
    };
};

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<hkbGeneratorOutputUtils::TrackInfo>::hkLocalBuffer(int numElements, const char* what)
{
    m_p = hkAllocateStackInline<hkbGeneratorOutputUtils::TrackInfo>(numElements);
    m_size = numElements;
}
}   // namespace f4m_141632bd0

// @f4 0x141632c90
// hkRefPtr<hkaSkeleton const >::hkRefPtr<hkaSkeleton const >   hkrefptr.inl:19
namespace f4m_141632ca0 {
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
struct hkRefPtr_141632ca0 {
    hkRefPtr_141632ca0(const hkRefPtr_141632ca0& other);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr copy constructor: takes a reference)
hkRefPtr_141632ca0::hkRefPtr_141632ca0(const hkRefPtr_141632ca0& other)
{
    if (other.object)
        other.object->addReference();
    object = other.object;
}
}   // namespace f4m_141632ca0

// @f4 0x141632cd0
// hkRefPtr<hkaSkeleton const >::hkRefPtr<hkaSkeleton const >   hkrefptr.inl:49
namespace f4m_141632ce0 {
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
struct hkRefPtr_141632ce0 {
    hkRefPtr_141632ce0(hkReferencedObject* pointer);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr constructor from a pointer: takes a reference)
hkRefPtr_141632ce0::hkRefPtr_141632ce0(hkReferencedObject* pointer)
{
    if (pointer)
        pointer->addReference();
    object = pointer;
}
}   // namespace f4m_141632ce0

// @f4 0x141632d80
// hkRefPtr<hkbFootIkDriverInfo>::hkRefPtr<hkbFootIkDriverInfo>   hkrefptr.inl:19
namespace f4m_141632d90 {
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
struct hkRefPtr_141632d90 {
    hkRefPtr_141632d90(const hkRefPtr_141632d90& other);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr copy constructor: takes a reference)
hkRefPtr_141632d90::hkRefPtr_141632d90(const hkRefPtr_141632d90& other)
{
    if (other.object)
        other.object->addReference();
    object = other.object;
}
}   // namespace f4m_141632d90

// @f4 0x141632dc0
// hkRefPtr<hkbFootIkDriverInfo>::hkRefPtr<hkbFootIkDriverInfo>   hkrefptr.inl:49
namespace f4m_141632dd0 {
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
struct hkRefPtr_141632dd0 {
    hkRefPtr_141632dd0(hkReferencedObject* pointer);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr constructor from a pointer: takes a reference)
hkRefPtr_141632dd0::hkRefPtr_141632dd0(hkReferencedObject* pointer)
{
    if (pointer)
        pointer->addReference();
    object = pointer;
}
}   // namespace f4m_141632dd0

// @f4 0x1416330e0
// BShkbUtils::ClipGeneratorSaveData::ClipGeneratorSaveData
namespace f4m_1416330f0 {
void BSFixedString_ctor_3(void*, void*);

void* BShkbUtils_ClipGeneratorSaveData_ctor(void* apArg1, void* apArg2)
{
    BSFixedString_ctor_3(apArg1, apArg2);
    int32_t value = *(int32_t*)((uint8_t*)apArg2 + 8);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_1416330f0

// @f4 0x141633110
// BShkbUtils::ClipGeneratorSaveData::ClipGeneratorSaveData   bshkbsaveloadutils.h:79
namespace f4m_141633120 {
extern "C" {
    void BSFixedString_ctor_2(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint32_t unk_field_2;
    uint32_t unk_field_3;
    uint64_t unk_field_4;
};

void* BShkbUtils_ClipGeneratorSaveData_ctor_2(void* self) {
    BSFixedString_ctor_2(self);
    ((TargetObject*)self)->unk_field_2 = 0;
    return self;
}
}   // namespace f4m_141633120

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

// @f4 0x141633220
// BShkbUtils::DataToSave::DataToSave   bshkbsaveloadutils.h:318
namespace f4m_141633230 {
struct ContextSlot;
ContextSlot* BSTObjectArenaScrapAllocBase_ctor(ContextSlot* slot);
struct ContextSlot {
    void* context;
    ContextSlot() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct Bucket {
    ContextSlot slot;
    void* head;
    void** tail;
    uintptr_t first, second, third, fourth;
    uint32_t count;

    Bucket() : head(0), tail(&head), first(0), second(0), third(0), fourth(0), count(0) {}
};

struct BucketSet {
    Bucket bucket0;
    Bucket bucket1;
    Bucket bucket2;
    Bucket bucket3;
    Bucket bucket4;
    Bucket bucket5;
    Bucket bucket6;
    Bucket bucket7;
    Bucket bucket8;
    Bucket bucket9;
    Bucket bucket10;
    Bucket bucket11;
    Bucket bucket12;
    Bucket bucket13;
    Bucket bucket14;
    Bucket bucket15;
    Bucket bucket16;
    Bucket bucket17;
    BucketSet();
};

// src: initializes eighteen 64-byte buckets with a context, an empty list and zero counters.
BucketSet::BucketSet() {}
}   // namespace f4m_141633230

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

// @f4 0x141633970
// hkaSkeleton::LocalFrameOnBone::LocalFrameOnBone
namespace f4m_141633980 {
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
struct hkRefPtr_141633980 {
    // Takes a reference.
    hkRefPtr_141633980(const hkRefPtr_141633980& other)
    {
        if (other.object)
            other.object->addReference();
        object = other.object;
    }
    hkReferencedObject* object;
};

// A reference-counted object with a 16-bit value.  src: reasoned
struct hkRefPtrWithValue_141633980 {
    hkRefPtrWithValue_141633980(const hkRefPtrWithValue_141633980& other);

    hkRefPtr_141633980 object;
    uint16_t value;
};

// src: reasoned (copy constructor: takes a reference, copies the value)
hkRefPtrWithValue_141633980::hkRefPtrWithValue_141633980(const hkRefPtrWithValue_141633980& other) : object(other.object), value(other.value)
{
}
}   // namespace f4m_141633980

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

// @f4 0x141633b30
// BShkbAnimationGraph::PushedSpeedContourInfo::PushedSpeedContourInfo   bshkbanimationgraph.h:206
namespace f4m_141633b40 {
extern "C" void BSFixedString_ctor_3(void* self, void* src);

struct Cls_141633b40 {
    void* unk00;
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" Cls_141633b40* BShkbAnimationGraph_PushedSpeedContourInfo_ctor(Cls_141633b40* self, Cls_141633b40* src)
{
    self->unk00 = src->unk00;
    BSFixedString_ctor_3(&self->unk08, &src->unk08);
    self->unk10 = src->unk10;
    return self;
}
}   // namespace f4m_141633b40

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

// @f4 0x141633bc0
// BShkbUtils::SavedActiveTransitionInfo::SavedActiveTransitionInfo   bshkbsaveloadutils.h:40
namespace f4m_141633bd0 {
struct StateMachineTransitionHeldIdentifier {
    uint64_t value;
};

extern "C" void SubgraphIdentifier_ctor(void* id);
extern "C" void BSFixedString_ctor_2(void* str);

namespace BShkbUtils
{

struct SavedActiveTransitionInfo {
    SavedActiveTransitionInfo();

    StateMachineTransitionHeldIdentifier SubgraphIdentifier;
    BSFixedString FromStateName;
    StateMachineTransitionHeldIdentifier FromStateIdentifier;
    BSFixedString ToStateName;
    StateMachineTransitionHeldIdentifier ToStateIdentifier;
    BSFixedString StateMachineTransitionHeldName;
    BSFixedString EventName;
    int iToStateID;
    float TimeInTransition;
    short sStateMachineTransitionHeldID;
    unsigned short usTransitionIndex;
    short sFromStateIndex;
    bool bGlobalTransition;
    bool bApplySelfTransition;
};

}

// src: PC_PDB_2019 0x141633bd0
BShkbUtils::SavedActiveTransitionInfo::SavedActiveTransitionInfo()
{
    SubgraphIdentifier_ctor(&SubgraphIdentifier);
    BSFixedString_ctor_2(&FromStateName);
    SubgraphIdentifier_ctor(&FromStateIdentifier);
    BSFixedString_ctor_2(&ToStateName);
    SubgraphIdentifier_ctor(&ToStateIdentifier);
    BSFixedString_ctor_2(&StateMachineTransitionHeldName);
    BSFixedString_ctor_2(&EventName);

    iToStateID = -1;
    TimeInTransition = 0.0f;
    sStateMachineTransitionHeldID = -1;
    usTransitionIndex = 0xffff;
    sFromStateIndex = -1;
    bGlobalTransition = false;
    bApplySelfTransition = false;
}
}   // namespace f4m_141633bd0

// @f4 0x141633c90
// BShkbUtils::SavedIntervalTransitionInfo::SavedIntervalTransitionInfo
namespace f4m_141633ca0 {
// BShkbUtils_SavedIntervalTransitionInfo_ctor: runs BSFixedString_ctor_2 on itself and BSFixedString_ctor_2 on its part at +0x08; returns itself.
// src: reasoned (name unknown)
struct Part_141633ca0 {
    uint64_t unk00;  // 00

    void BSFixedString_ctor_2();
};

struct Object_141633ca0 {
    uint64_t unk00;  // 00
    Part_141633ca0 part;  // 08

    void BSFixedString_ctor_2();
    Object_141633ca0* BShkbUtils_SavedIntervalTransitionInfo_ctor();
};

Object_141633ca0* Object_141633ca0::BShkbUtils_SavedIntervalTransitionInfo_ctor()
{
    BSFixedString_ctor_2();
    part.BSFixedString_ctor_2();
    return this;
}
}   // namespace f4m_141633ca0

// @f4 0x141633cb0
// BShkbUtils::SavedLayerData::SavedLayerData
namespace f4m_141633cc0 {
void BSFixedString_ctor_3(void*, void*);

void* BShkbUtils_SavedLayerData_ctor(void* apArg1, void* apArg2)
{
    BSFixedString_ctor_3(apArg1, apArg2);
    int value = *(int*)((uint8_t*)apArg2 + 8);
    *(int*)((uint8_t*)apArg1 + 8) = value;
    uint8_t flag = *(uint8_t*)((uint8_t*)apArg2 + 0xc);
    *(uint8_t*)((uint8_t*)apArg1 + 0xc) = flag;
    return apArg1;
}
}   // namespace f4m_141633cc0

// @f4 0x141633ce0
// BShkbUtils::SavedLayerData::SavedLayerData   bshkbsaveloadutils.h:273
namespace f4m_141633cf0 {
extern "C" {
    void BSFixedString_ctor_2(void* param);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint32_t unk_field_1;
    uint8_t unk_field_2;
};

TargetObject* BShkbUtils_SavedLayerData_ctor_2(TargetObject* self) {
    BSFixedString_ctor_2(self);
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;
    return self;
}
}   // namespace f4m_141633cf0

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

// @f4 0x141633e80
// BShkbUtils::SavedLookAtModifierData::SavedLookAtModifierData
namespace f4m_141633e90 {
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

void BSTArray_ctor(void*, void*);

Object* BShkbUtils_SavedLookAtModifierData_ctor(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = (unsigned char)apArg1->u0;
	apThis->u1 = (unsigned char)apArg1->u1;
	apThis->u2 = (unsigned char)apArg1->u2;
	apThis->u4 = apArg1->u4;
	apThis->u8 = (unsigned char)apArg1->u8;
	BSTArray_ctor(&apThis->k10, &apArg1->k10);
	BSTArray_ctor(&apThis->k30, &apArg1->k30);
	return apThis;
}
}   // namespace f4m_141633e90

// @f4 0x141633ee0
// BShkbUtils::SavedLookAtModifierData::SavedLookAtModifierData   bshkbsaveloadutils.h:171
namespace f4m_141633ef0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.  src: modding community (Buffout 4 PDB)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// An array whose block comes from a scrap heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSScrapArray {
    BSScrapArray() { BSTArrayBase_ctor(&base); }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

namespace BShkbUtils {
// The look-at settings saved from a behavior graph.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class SavedLookAtModifierData {
public:
    SavedLookAtModifierData();

    bool enabled;
    bool lookUp;
    bool lookDown;
    uint32_t bone;
    bool saved;
    BSScrapArray targets;
    BSScrapArray weights;
};

// src: modding community (Buffout 4 PDB)
SavedLookAtModifierData::SavedLookAtModifierData() : enabled(false), lookUp(false), lookDown(false), bone(0), saved(false)
{
}
}
}   // namespace f4m_141633ef0

// @f4 0x141633f40
// BShkbUtils::SavedManualSelectorGeneratorData::SavedManualSelectorGeneratorData
namespace f4m_141633f50 {
struct Record_141633f50
{
    char pad00[8];
    uint16_t a;                 // 0x08
    uint16_t b;                 // 0x0A
    uint16_t c;                 // 0x0C
};

void* BSFixedString_ctor_3(void* self, const void* src);

Record_141633f50* BShkbUtils_SavedManualSelectorGeneratorData_ctor(Record_141633f50* self, const Record_141633f50* src)
{
    BSFixedString_ctor_3(self, src);
    self->a = src->a;
    self->b = src->b;
    self->c = src->c;
    return self;
}
}   // namespace f4m_141633f50

// @f4 0x141633f80
// BShkbUtils::SavedManualSelectorGeneratorData::SavedManualSelectorGeneratorData   bshkbsaveloadutils.h:300
namespace f4m_141633f90 {
struct Object
{
    uint8_t unknown000[8];
    int16_t unknown008;
    int16_t unknown00a;
    int16_t unknown00c;
};

void BSFixedString_ctor_2();

Object* BShkbUtils_SavedManualSelectorGeneratorData_ctor_2(Object* object)
{
    BSFixedString_ctor_2();
    object->unknown008 = -1;
    object->unknown00a = 0;
    object->unknown00c = 0;
    return object;
}
}   // namespace f4m_141633f90

// @f4 0x141633fd0
// BShkbUtils::SavedStateMachineData::SavedStateMachineData
namespace f4m_141633fe0 {
extern "C" void BSFixedString_ctor_3(void* self, void* other);

struct Cls_141633fe0 {
    uint8_t unk00[8];
    uint64_t field08;
    uint32_t field10;
    uint16_t field14;
    uint16_t field16;
    uint16_t field18;
    uint16_t field1a;
};

extern "C" Cls_141633fe0* BShkbUtils_SavedStateMachineData_ctor(Cls_141633fe0* self, Cls_141633fe0* other)
{
    BSFixedString_ctor_3(self, other);
    self->field08 = other->field08;
    self->field10 = other->field10;
    self->field14 = other->field14;
    self->field16 = other->field16;
    self->field18 = other->field18;
    self->field1a = other->field1a;
    return self;
}
}   // namespace f4m_141633fe0

// @f4 0x141634030
// BShkbUtils::SavedStateMachineData::SavedStateMachineData   bshkbsaveloadutils.h:67
namespace f4m_141634040 {
struct NameField {
    const char* data;
};

struct NodeField {
    uint64_t unk00;
};

void BSFixedString_ctor_2(NameField* name);
void SubgraphIdentifier_ctor(NodeField* node);

struct NamedNodeRef {
    NameField name;
    NodeField node;
    int32_t index;
    uint32_t count;
    uint32_t flags;
};

// Initialises the reference: empty name, empty node, index -1 and cleared counters.
NamedNodeRef* BShkbUtils_SavedStateMachineData_ctor_2(NamedNodeRef* ref) {
    BSFixedString_ctor_2(&ref->name);
    SubgraphIdentifier_ctor(&ref->node);
    ref->index = -1;
    ref->count = 0;
    ref->flags = 0;
    return ref;
}
}   // namespace f4m_141634040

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

// @f4 0x141634a70
// hkbStringEventPayload::hkbStringEventPayload   hkbeventpayload.h:100
namespace f4m_141634a80 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	Member10 k10;
};
extern void* DAT_142dbecd8[];
void hkStringPtr_ctor_2(void* apThis);

Object* hkbStringEventPayload_ctor(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = DAT_142dbecd8;
	hkStringPtr_ctor_2(&apThis->k10);
	return apThis;
}
}   // namespace f4m_141634a80

// @f4 0x141634aa0
// hkbSymbolLinker::hkbSymbolLinker   hkbsymbollinker.inl:10
namespace f4m_141634ab0 {
// src: reasoned; a one-byte tag value passed by value (value-initialized, so false)
struct Tag_141632e20 {
    bool value;
};

void hkCachedHashMap_ctor(void* object, Tag_141632e20 tag);

struct Object_141634ab0 {
    void* data;          // 00
    unsigned int size;   // 08
    unsigned int flags;  // 0c
    char member[8];      // 10
};

// src: reasoned; empties the object (flags 0x80000000) and initializes its +0x10 member; returns the object. Name unknown.
Object_141634ab0* hkbSymbolLinker_ctor(Object_141634ab0* object)
{
    object->flags = 0x80000000;
    object->data = 0;
    object->size = 0;
    hkCachedHashMap_ctor(object->member, Tag_141632e20());
    return object;
}
}   // namespace f4m_141634ab0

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

// @f4 0x141634b60
// BSScrapArray<BShkbUtils::SavedLookAtModifierBoneData>::~BSScrapArray<BShkbUtils::SavedLookAtModifierBoneData>
namespace f4m_141634b70 {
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

    void BSScrapArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_141634b70

// @f4 0x141634b90
// BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141634ba0 {
struct BSTEventSinkBSActiveGraphIfInactiveEvent;  // BSTEventSink<BSActiveGraphIfInactiveEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSActiveGraphIfInactiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSActiveGraphIfInactiveEventPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141634ba0

// @f4 0x141634bd0
// BSTArray<BSTEventSink<BSAnimationGraphEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSAnimationGraphEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141634be0 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSAnimationGraphEventPtrArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141634be0

// @f4 0x141634c10
// BSTArray<BSTEventSink<BSMovementDataChangedEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSMovementDataChangedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141634c20 {
struct BSTEventSinkBSMovementDataChangedEvent;  // BSTEventSink<BSMovementDataChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSMovementDataChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMovementDataChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSMovementDataChangedEventPtrArray::BSTArray_dtor_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141634c20

// @f4 0x141634c50
// BSTArray<BSTEventSink<BSSubGraphActivationUpdate> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSSubGraphActivationUpdate> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141634c60 {
struct BSTEventSinkBSSubGraphActivationUpdate;  // BSTEventSink<BSSubGraphActivationUpdate>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSSubGraphActivationUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSubGraphActivationUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_6();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSSubGraphActivationUpdatePtrArray::BSTArray_dtor_6()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141634c60

// @f4 0x141634c90
// BSTArray<BSTEventSink<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141634ca0 {
struct BSTEventSinkBSTransformDeltaEvent;  // BSTEventSink<BSTransformDeltaEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTransformDeltaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTransformDeltaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_7();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTransformDeltaEventPtrArray::BSTArray_dtor_7()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141634ca0

// @f4 0x141634d10
// BSTArray<BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>,BSTSmallArrayHeapAllocator<24> >::~BSTArray<BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>,BSTSmallArrayHeapAllocator<24> >   bstarray.inl:155
namespace f4m_141634d20 {
struct Tail20
{
	unsigned int m_value;
};

void BSTArrayBase_dtor(Tail20* a_tail);

// A buffer whose data is stored inline when the high bit of its header is set, otherwise behind a pointer.
struct InlineBuffer
{
	unsigned int m_header;
	unsigned int m_pad04;
	void* m_data;
	unsigned long long m_word10;
	unsigned long long m_word18;
	Tail20 m_tail;

	void* GetData()
	{
		return (m_header & 0x80000000) ? (void*)&m_data : m_data;
	}

	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void BSTArray_dtor_9();
};

void InlineBuffer::BSTArray_dtor_9()
{
	if (GetData())
	{
		BSTSmallArrayHeapAllocatorCore_Deallocate();
		m_tail.m_value = 0;
	}
	BSTArrayBase_dtor(&m_tail);
}
}   // namespace f4m_141634d20

// @f4 0x141634d90
// BSTArray<BShkbAnimationGraph::DeferredMove,BSTArrayHeapAllocator>::~BSTArray<BShkbAnimationGraph::DeferredMove,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141634da0 {
struct BShkbAnimationGraph_DeferredMove;  // BShkbAnimationGraph::DeferredMove
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BShkbAnimationGraph::DeferredMove, BSTArrayHeapAllocator>
struct BShkbAnimationGraph_DeferredMoveArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_11();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BShkbAnimationGraph_DeferredMoveArray::BSTArray_dtor_11()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141634da0

// @f4 0x141634dd0
// BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo,BSTSmallArrayHeapAllocator<24> >::~BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo,BSTSmallArrayHeapAllocator<24> >   bstarray.inl:155
namespace f4m_141634de0 {
// src: PC_PDB_2019 0x141634de0
// BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24> >::~BSTArray()
// (BSAnimation/BShkbAnimationGraph.cpp): destroys the elements, frees the storage and the BSTArrayBase part.

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

class BShkbAnimationGraph
{
public:
    // src: PC_PDB_2019 (BShkbAnimationGraph::PushedSpeedContourInfo, 24 bytes)
    struct PushedSpeedContourInfo
    {
        void* pContour;               // 00
        BSFixedString kName;          // 08
        float fSpeed;                 // 10
    };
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
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template class BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24> >;
}   // namespace f4m_141634de0

// @f4 0x141634f50
// BSTArray<BShkbUtils::SavedLayerData,BSScrapArrayAllocator>::~BSTArray<BShkbUtils::SavedLayerData,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_141634f60 {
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

void BSTArray_dtor_12(Object* object)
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
}   // namespace f4m_141634f60

// @f4 0x141634fb0
// BSTArray<BShkbUtils::SavedLookAtModifierBoneData,BSScrapArrayAllocator>::~BSTArray<BShkbUtils::SavedLookAtModifierBoneData,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_141634fc0 {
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

    void BSTArray_dtor_13();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_13()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_141634fc0

// @f4 0x141634fe0
// BSTArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAlloc   bstarray.inl:155
namespace f4m_141634ff0 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// An object kept alive by an intrusive reference count.
struct RefCountedItem_141634ff0 {
    virtual ~RefCountedItem_141634ff0();

    long refCount;  // 08
};

// A BSTArray of reference-counted pointers.
struct RefCountedItemArray_141634ff0 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArray_dtor_14(RefCountedItemArray_141634ff0* array)
{
    RefCountedItem_141634ff0** items = static_cast<RefCountedItem_141634ff0**>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                RefCountedItem_141634ff0* item = *items;
                if (item && _InterlockedDecrement(&item->refCount) == 0) {
                    delete item;
                }
                ++items;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace f4m_141634ff0

// @f4 0x141635320
// BSTEventSource<BSActiveGraphIfInactiveEvent>::~BSTEventSource<BSActiveGraphIfInactiveEvent>
namespace f4m_141635330 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
    uint32_t growth;
};

void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(ArrayStorage* storage);

struct Array
{
    ArrayStorage storage;
    uint32_t count;

    void Destroy()
    {
        if (storage.entries)
        {
            BSTArrayHeapAllocator_Deallocate(&storage);
            count = 0;
        }
        BSTArrayBase_dtor(&count);
        return BSTArrayHeapAllocator_dtor(&storage);
    }
};

struct ArrayCollection
{
    const void* dispatch;
    Array primary;
    Array secondary;
    Array scratch;

    void BSTEventSource_dtor();
};

void ArrayCollection::BSTEventSource_dtor()
{
    scratch.Destroy();
    secondary.Destroy();
    return primary.Destroy();
}
}   // namespace f4m_141635330

// @f4 0x1416353c0
// BSTEventSource<BSAnimationGraphEvent>::~BSTEventSource<BSAnimationGraphEvent>
namespace f4m_1416353d0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_2(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_1416353d0

// @f4 0x141635460
// BSTEventSource<BSMovementDataChangedEvent>::~BSTEventSource<BSMovementDataChangedEvent>
namespace f4m_141635470 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_3(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_141635470

// @f4 0x141635500
// BSTEventSource<BSSubGraphActivationUpdate>::~BSTEventSource<BSSubGraphActivationUpdate>
namespace f4m_141635510 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_4(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_141635510

// @f4 0x1416355a0
// BSTEventSource<BSTransformDeltaEvent>::~BSTEventSource<BSTransformDeltaEvent>
namespace f4m_1416355b0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_5(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_1416355b0

// @f4 0x141635970
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::ClipGeneratorSaveData>,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::ClipGeneratorSaveData>,BSTObjectArenaScrapAllo   bstobjectarena.h:149
namespace f4m_141635980 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct FixedStr_141635980 { void* s; ~FixedStr_141635980() { BSFixedString_dtor(this); } };
struct Item_141635980 { FixedStr_141635980 a; FixedStr_141635980 b; uint8_t pad1[8]; };
struct Page_141635980 { Item_141635980 items[32]; Page_141635980* next; };
struct ChunkQueue_141635980 {
    uint64_t unk00; Page_141635980* head; Page_141635980** tailNext; Page_141635980* tail;
    Page_141635980* freeList; Item_141635980* headPtr; Item_141635980* curItem; uint32_t count;
    void PopFrontPage(Page_141635980* cur, Page_141635980* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur); head = next;
    }
    ~ChunkQueue_141635980();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_141635980::~ChunkQueue_141635980() {
    while (count != 0) { curItem->~Item_141635980(); Page_141635980* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page_141635980* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_141635980

// @f4 0x141635aa0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedDirectAtModifierData>,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedDirectAtModifierData>,BSTObjectArenaS   bstobjectarena.h:149
namespace f4m_141635ab0 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item_141635ab0 {
    uint64_t unk00[18];
    ~Item_141635ab0() {
        BSFixedString_dtor(this);
    }
};

struct Page_141635ab0 {
    Item_141635ab0 items[32];
    Page_141635ab0* next;
};

struct ChunkQueue_141635ab0 {
    uint64_t unk00;
    Page_141635ab0* head;
    Page_141635ab0** tailNext;
    Page_141635ab0* tail;
    Page_141635ab0* freeList;
    Item_141635ab0* headPtr;
    Item_141635ab0* curItem;
    uint32_t count;

    void PopFrontPage(Page_141635ab0* cur, Page_141635ab0* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue_141635ab0();
};

// Destroys remaining BSFixedString items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_141635ab0::~ChunkQueue_141635ab0() {
    while (count != 0) {
        curItem->~Item_141635ab0();
        Page_141635ab0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_141635ab0* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_141635ab0

// @f4 0x141635bc0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedLayerGeneratorData>,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedLayerGeneratorData>,BSTObjectArenaScrap   bstobjectarena.h:149
namespace f4m_141635bd0 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* data;
};

struct Item_141635bd0 {
    BSFixedString name;
    uint64_t unk08;
};

struct Page_141635bd0 {
    Item_141635bd0 items[32];
    Page_141635bd0* next;
};

struct ChunkQueue_141635bd0 {
    uint64_t unk00;
    Page_141635bd0* head;
    Page_141635bd0** tailNext;
    Page_141635bd0* tail;
    Page_141635bd0* freeList;
    Item_141635bd0* headPtr;
    Item_141635bd0* curItem;
    uint32_t count;

    void PopFrontPage(Page_141635bd0* cur, Page_141635bd0* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue_141635bd0();
};

// Destroys remaining BSFixedString items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_141635bd0::~ChunkQueue_141635bd0() {
    while (count != 0) {
        curItem->name.~BSFixedString();
        Page_141635bd0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_141635bd0* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_141635bd0

// @f4 0x141635e50
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData>,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData>,B   bstobjectarena.h:149
namespace f4m_141635e60 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct FixedStr_141635e60 { void* s; ~FixedStr_141635e60() { BSFixedString_dtor(this); } };
struct Item_141635e60 { FixedStr_141635e60 a; FixedStr_141635e60 b; uint8_t pad1[8]; };
struct Page_141635e60 { Item_141635e60 items[32]; Page_141635e60* next; };
struct ChunkQueue_141635e60 {
    uint64_t unk00; Page_141635e60* head; Page_141635e60** tailNext; Page_141635e60* tail;
    Page_141635e60* freeList; Item_141635e60* headPtr; Item_141635e60* curItem; uint32_t count;
    void PopFrontPage(Page_141635e60* cur, Page_141635e60* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur); head = next;
    }
    ~ChunkQueue_141635e60();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_141635e60::~ChunkQueue_141635e60() {
    while (count != 0) { curItem->~Item_141635e60(); Page_141635e60* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page_141635e60* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_141635e60

// @f4 0x141635f80
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedPoseMatchingGenData>,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedPoseMatchingGenData>,BSTObjectArenaScr   bstobjectarena.h:149
namespace f4m_141635f90 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item_141635f90 {
    uint64_t unk00[4];
    ~Item_141635f90() {
        BSFixedString_dtor(this);
    }
};

struct Page_141635f90 {
    Item_141635f90 items[32];
    Page_141635f90* next;
};

struct ChunkQueue_141635f90 {
    uint64_t unk00;
    Page_141635f90* head;
    Page_141635f90** tailNext;
    Page_141635f90* tail;
    Page_141635f90* freeList;
    Item_141635f90* headPtr;
    Item_141635f90* curItem;
    uint32_t count;

    void PopFrontPage(Page_141635f90* cur, Page_141635f90* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue_141635f90();
};

// Destroys remaining BSFixedString items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_141635f90::~ChunkQueue_141635f90() {
    while (count != 0) {
        curItem->~Item_141635f90();
        Page_141635f90* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_141635f90* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_141635f90

// @f4 0x1416360a0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedStateMachineData>,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedStateMachineData>,BSTObjectArenaScrapAllo   bstobjectarena.h:149
namespace f4m_1416360b0 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item_1416360b0 {
    uint64_t a;
    uint64_t b;
    uint8_t pad10[0x18];

    ~Item_1416360b0() {
        BSFixedString_dtor(&b);
        BSFixedString_dtor(&a);
    }
};

struct Page_1416360b0 {
    Item_1416360b0 items[32];
    Page_1416360b0* next;
};

struct ChunkQueue_1416360b0 {
    uint64_t unk00;
    Page_1416360b0* head;
    Page_1416360b0** tailNext;
    Page_1416360b0* tail;
    Page_1416360b0* freeList;
    Item_1416360b0* headPtr;
    Item_1416360b0* curItem;
    uint32_t count;

    void PopFrontPage(Page_1416360b0* cur, Page_1416360b0* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue_1416360b0();
};

// Releases queued string pair entries and frees all active and free-list pages.
// src: reasoned name
ChunkQueue_1416360b0::~ChunkQueue_1416360b0() {
    while (count != 0) {
        curItem->~Item_1416360b0();
        Page_1416360b0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_1416360b0* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_1416360b0

// @f4 0x1416361d0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedSyncClipGenData>,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedSyncClipGenData>,BSTObjectArenaScrapAlloc,   bstobjectarena.h:149
namespace f4m_1416361e0 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item_1416361e0 {
    void* str;
    uint8_t data[0x98];
    ~Item_1416361e0() {
        BSFixedString_dtor(this);
    }
};

struct Page_1416361e0 {
    Item_1416361e0 items[32];
    Page_1416361e0* next;
};

struct ChunkQueue_1416361e0 {
    uint64_t unk00;
    Page_1416361e0* head;
    Page_1416361e0** tailNext;
    Page_1416361e0* tail;
    Page_1416361e0* freeList;
    Item_1416361e0* headPtr;
    Item_1416361e0* curItem;
    uint32_t count;

    void PopFrontPage(Page_1416361e0* cur, Page_1416361e0* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue_1416361e0();
};

// Destroys remaining 160-byte items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_1416361e0::~ChunkQueue_1416361e0() {
    while (count != 0) {
        curItem->~Item_1416361e0();
        Page_1416361e0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_1416361e0* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_1416361e0

// @f4 0x1416362f0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedTweenerModifierData>,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedTweenerModifierData>,BSTObjectArenaScr   bstobjectarena.h:149
namespace f4m_141636300 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item_141636300 {
    void* str;
    uint8_t data[0x68];
    ~Item_141636300() {
        BSFixedString_dtor(this);
    }
};

struct Page_141636300 {
    Item_141636300 items[32];
    Page_141636300* next;
};

struct ChunkQueue_141636300 {
    uint64_t unk00;
    Page_141636300* head;
    Page_141636300** tailNext;
    Page_141636300* tail;
    Page_141636300* freeList;
    Item_141636300* headPtr;
    Item_141636300* curItem;
    uint32_t count;

    void PopFrontPage(Page_141636300* cur, Page_141636300* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue_141636300();
};

// Destroys remaining 112-byte items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_141636300::~ChunkQueue_141636300() {
    while (count != 0) {
        curItem->~Item_141636300();
        Page_141636300* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_141636300* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_141636300

// @f4 0x141636910
// BSTObjectArena<BShkbUtils::SavedIntervalTransitionInfo,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BShkbUtils::SavedIntervalTransitionInfo,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_141636920 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item_141636920 {
    uint64_t a;
    uint64_t b;
    uint64_t pad10;

    ~Item_141636920() {
        BSFixedString_dtor(&b);
        BSFixedString_dtor(&a);
    }
};

struct Page_141636920 {
    Item_141636920 items[32];
    Page_141636920* next;
};

struct ChunkQueue_141636920 {
    uint64_t unk00;
    Page_141636920* head;
    Page_141636920** tailNext;
    Page_141636920* tail;
    Page_141636920* freeList;
    Item_141636920* headPtr;
    Item_141636920* curItem;
    uint32_t count;

    void PopFrontPage(Page_141636920* cur, Page_141636920* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue_141636920();
};

// Destroys queued string pairs and releases all active and free-list pages.
// src: reasoned name
ChunkQueue_141636920::~ChunkQueue_141636920() {
    while (count != 0) {
        curItem->~Item_141636920();
        Page_141636920* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_141636920* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_141636920

// @f4 0x141636a40
// BSTObjectArena<BShkbUtils::SavedLayerData,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BShkbUtils::SavedLayerData,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_141636a50 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item_141636a50 {
    void* str;
    uint64_t val;
    ~Item_141636a50() {
        BSFixedString_dtor(this);
    }
};

struct Page_141636a50 {
    Item_141636a50 items[32];
    Page_141636a50* next;
};

struct ChunkQueue_141636a50 {
    uint64_t unk00;
    Page_141636a50* head;
    Page_141636a50** tailNext;
    Page_141636a50* tail;
    Page_141636a50* freeList;
    Item_141636a50* headPtr;
    Item_141636a50* curItem;
    uint32_t count;

    void PopFrontPage(Page_141636a50* cur, Page_141636a50* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue_141636a50();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_141636a50::~ChunkQueue_141636a50() {
    while (count != 0) {
        curItem->~Item_141636a50();
        Page_141636a50* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_141636a50* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_141636a50

// @f4 0x141636d40
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::ClipGeneratorSaveData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<   bstscattertable.h:1024
namespace f4m_141636d50 {
struct ValueHandle_1426e77e0;

// One chained hash-map slot.  src: reasoned name
struct MapEntry_141636d50
{
    uint64_t key;                   // 0x00
    uint64_t value;                 // 0x08
    uint64_t unk10;                 // 0x10
    MapEntry_141636d50* next;       // 0x18
};

// src: reasoned name
struct HashMap_141636d50
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry_141636d50* buckets;    // 0x20
};

void BSFixedString_dtor(ValueHandle_1426e77e0* value);
void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSFixedString_dtor(MapEntry_141636d50* entry);
void BSTScatterTableKernel_NoOpFunctor_4(MapEntry_141636d50* entry, uint64_t* value);

void BSTScatterTableBase_dtor_4(HashMap_141636d50* map)
{
    MapEntry_141636d50* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_4(entry, &entry->value);
                    entry->next = 0;
                    BSFixedString_dtor((ValueHandle_1426e77e0*)&entry->value);
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace f4m_141636d50

// @f4 0x141636e00
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedDirectAtModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:1024
namespace f4m_141636e10 {
struct ValueHandle_1426e77e0;

struct MapEntry_141636e10
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10[16];              
    MapEntry_141636e10* next;        
};

struct HashMap_141636e10
{
    uint32_t unk00;                  
    uint32_t count;                  
    uint32_t unk08;                  
    uint32_t unk0c;                  
    uint32_t unk10;                  
    uint32_t unk14;                  
    void* allocator;                 
    MapEntry_141636e10* buckets;     
};

void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSTScatterTableKernel_NoOpFunctor_5(MapEntry_141636e10* entry, uint64_t* value);
void BSFixedString_dtor(ValueHandle_1426e77e0*);

void BSTScatterTableBase_dtor_5(HashMap_141636e10* map)
{
    MapEntry_141636e10* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_5(entry, &entry->unk08);
                    entry->next = 0;
                    BSFixedString_dtor((ValueHandle_1426e77e0*)entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace f4m_141636e10

// @f4 0x141636eb0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedLayerGeneratorData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:1024
namespace f4m_141636ec0 {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_6(Entry* entry, uint64_t* value);
void ScrapHeap_Deallocate(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void BSTScatterTableBase_dtor_6(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_6(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace f4m_141636ec0

// @f4 0x141636f60
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScra   bstscattertable.h:1024
namespace f4m_141636f70 {
struct ValueHandle_1426e77e0;

// One chained hash-map slot.  src: reasoned name
struct MapEntry_141636f70
{
    uint64_t key;                   // 0x00
    uint64_t value;                 // 0x08
    uint64_t unk10;                 // 0x10
    MapEntry_141636f70* next;       // 0x18
};

// src: reasoned name
struct HashMap_141636f70
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry_141636f70* buckets;    // 0x20
};

void BSFixedString_dtor(ValueHandle_1426e77e0* value);
void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSFixedString_dtor(MapEntry_141636f70* entry);
void BSTScatterTableKernel_NoOpFunctor_7(MapEntry_141636f70* entry, uint64_t* value);

void BSTScatterTableBase_dtor_7(HashMap_141636f70* map)
{
    MapEntry_141636f70* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_7(entry, &entry->value);
                    entry->next = 0;
                    BSFixedString_dtor((ValueHandle_1426e77e0*)&entry->value);
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace f4m_141636f70

// @f4 0x141637020
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedPoseMatchingGenData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:1024
namespace f4m_141637030 {
struct ValueHandle_1426e77e0;

struct HashEntry_141637030
{
    void* key;
    void* value;
    void* unk10;
    void* unk18;
    HashEntry_141637030* next;
};

struct HashTable_141637030
{
    uint32_t unk00;
    uint32_t count;
    uint32_t limit;
    uint32_t unk0C;
    void* unk10;
    void* allocator;
    HashEntry_141637030* buckets;
};

void BSTScatterTableKernel_NoOpFunctor_8(HashEntry_141637030* entry, void** value);
void BSFixedString_dtor(ValueHandle_1426e77e0*);
void ScrapHeap_Deallocate(void* allocator, void* buckets);

void BSTScatterTableBase_dtor_8(HashTable_141637030* table)
{
    HashEntry_141637030* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->next != 0)
                {
                    BSTScatterTableKernel_NoOpFunctor_8(entry, &entry->value);
                    entry->next = 0;
                    BSFixedString_dtor((ValueHandle_1426e77e0*)entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(table->allocator, table->buckets);
        table->count = 0;
        table->limit = 0;
        table->buckets = 0;
        table->unk0C = 0;
    }
    else
    {
        table->count = 0;
        table->limit = 0;
        table->unk0C = 0;
    }
}
}   // namespace f4m_141637030

// @f4 0x1416370c0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedStateMachineData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<   bstscattertable.h:1024
namespace f4m_1416370d0 {
// Destroys BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedStateMachineData,
// BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedStateMachineData,
// BSTScatterTableDefaultKVStorage> >, 8> > via its destructor. // src: PC_PDB_2019 0x1416370d0

struct BSFixedString {
	const char* pData;
	~BSFixedString();
};

struct SavedStateMachineData {
	BSFixedString first;
	unsigned char pad[0x18];
	BSFixedString ActiveStateName;
};

struct ScatterEntry {
	BSFixedString Key;
	SavedStateMachineData Value;
};

struct ScatterTable {
	unsigned char pad0[4];
	unsigned int uiSize;
	unsigned int uiFree;
	unsigned int uiLastFree;
	unsigned char pad1[8];
	void* pThreadScrapHeap;
	ScatterEntry* pTable;
};

void BSTScatterTableKernel_NoOpFunctor_9(const BSFixedString& key, const SavedStateMachineData& value);
void ScrapHeap_Deallocate(void* heap, void* memory);

void BSTScatterTableBase_dtor_9(ScatterTable* self)
{
	ScatterEntry* pTable = self->pTable;
	if (pTable != nullptr)
	{
		unsigned int uiSize = self->uiSize;
		if (uiSize != 0)
		{
			SavedStateMachineData* pValue = &pTable->Value;
			do
			{
				--uiSize;
				if (pValue->ActiveStateName.pData != nullptr)
				{
					BSTScatterTableKernel_NoOpFunctor_9(pTable->Key, *pValue);
					pValue->ActiveStateName.pData = nullptr;
					pValue->first.~BSFixedString();
					pTable->Key.~BSFixedString();
				}
				++pTable;
				pValue = reinterpret_cast<SavedStateMachineData*>(reinterpret_cast<char*>(pValue) + sizeof(ScatterEntry));
			} while (uiSize != 0);
		}
		ScrapHeap_Deallocate(self->pThreadScrapHeap, self->pTable);
		self->uiSize = 0;
		self->uiFree = 0;
		self->pTable = nullptr;
		self->uiLastFree = 0;
	}
	else
	{
		self->uiSize = 0;
		self->uiFree = 0;
		self->uiLastFree = 0;
	}
}
}   // namespace f4m_1416370d0

// @f4 0x141637180
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedSyncClipGenData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<B   bstscattertable.h:1024
namespace f4m_141637190 {
namespace BSStringPool {
struct Entry;
}

class BSFixedString {
public:
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

namespace BShkbUtils {
struct SavedSyncClipGenData {
    uint8_t data[0x98];
};
}

struct ScrapHeap {
    void Deallocate(void* apMem);
};

struct BSTScatterTableDefaultKVStorage {};

template <class T>
struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
class BSTScatterTableScrapAllocator {
public:
    ScrapHeap* pScrapHeap;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int uiMinSize>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
    typedef Allocator allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    typename Traits::entry_type* pSentinel;
};

void BSTScatterTableKernel_NoOpFunctor_10(BSFixedString* apKey, BShkbUtils::SavedSyncClipGenData* apValue);

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type {
protected:
    ~BSTScatterTableBase();

public:
    typename Traits::entry_type* pTable;
};

typedef BSTScatterTableTraits<
    BSFixedString,
    BShkbUtils::SavedSyncClipGenData,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedSyncClipGenData, BSTScatterTableDefaultKVStorage> >,
    8> SavedSyncClipGenDataTraits;

// src: PC_PDB_2019 0x141637190
template <>
BSTScatterTableBase<SavedSyncClipGenDataTraits>::~BSTScatterTableBase() {
    BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedSyncClipGenData, BSTScatterTableDefaultKVStorage>* pEntries = this->pTable;
    if (pEntries) {
        uint32_t uiCount = this->uiSize;
        while (uiCount) {
            --uiCount;
            if (pEntries->pNext) {
                BSTScatterTableKernel_NoOpFunctor_10(&pEntries->key, &pEntries->value);
                pEntries->pNext = 0;
                pEntries->key.~BSFixedString();
            }
            ++pEntries;
        }
        this->pScrapHeap->Deallocate(this->pTable);
        this->uiSize = 0;
        this->uiFreeCount = 0;
        this->pTable = 0;
        this->uiFreeOffset = 0;
        return;
    }
    this->uiSize = 0;
    this->uiFreeCount = 0;
    this->uiFreeOffset = 0;
}
}   // namespace f4m_141637190

// @f4 0x141637230
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedTweenerModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:1024
namespace f4m_141637240 {
// BSTScatterTableBase destructor for the SavedTweenerModifierData map. // src: PDB 1.10.155

struct TweenerEntry;

struct ScrapHeap;

struct TweenerEntry
{
    void* Key;            // BSFixedString // src: PDB 1.10.155
    char Value[0x68];     // SavedTweenerModifierData
    TweenerEntry* pNext;  // offset 0x70
};

struct TweenerTable
{
    char gap0;                      // offset 0 // src: PDB 1.10.155
    unsigned int uiSize;            // 4
    unsigned int uiFree;            // 8
    unsigned int uiLastFree;        // 0xc
    void* pTerminator;              // 0x10
    ScrapHeap* pThreadScrapHeap;    // 0x18
    TweenerEntry* pTable;           // 0x20
};

void BSTScatterTableKernel_NoOpFunctor_11(void* aKey, void* aValue); // NoOpFunctor
void ScrapHeap_Deallocate(ScrapHeap* aHeap, void* aTable); // ScrapHeap::Deallocate
void BSFixedString_dtor(void* aString); // BSFixedString destructor

void BSTScatterTableBase_dtor_10(TweenerTable* thisTable)
{
    TweenerEntry* pTable = thisTable->pTable;
    if (pTable != nullptr)
    {
        for (unsigned int i = thisTable->uiSize; i != 0; ++pTable)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                BSTScatterTableKernel_NoOpFunctor_11(&pTable->Key, &pTable->Value);
                pTable->pNext = nullptr;
                BSFixedString_dtor(&pTable->Key);
            }
        }
        ScrapHeap_Deallocate(thisTable->pThreadScrapHeap, thisTable->pTable);
        thisTable->uiSize = 0;
        thisTable->uiFree = 0;
        thisTable->pTable = nullptr;
        thisTable->uiLastFree = 0;
    }
    else
    {
        thisTable->uiSize = 0;
        thisTable->uiFree = 0;
        thisTable->uiLastFree = 0;
    }
}
}   // namespace f4m_141637240

// @f4 0x1416373a0
// BSTScatterTableDefaultKVStorage<BSFixedString,BShkbUtils::ClipGeneratorSaveData>::~BSTScatterTableDefaultKVStorage<BSFixedString,BShkbUtils::ClipGeneratorSaveData>
namespace f4m_1416373b0 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableDefaultKVStorage_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace f4m_1416373b0

// @f4 0x1416373e0
// BSTScatterTableDefaultKVStorage<BSFixedString,BShkbUtils::SavedLookAtModifierData>::~BSTScatterTableDefaultKVStorage<BSFixedString,BShkbUtils::SavedLookAtModifierData>
namespace f4m_1416373f0 {
struct ValueHandle_1426e77e0;

struct ArrayBlock_1416373f0 {
    void* unk00;                    
    void* data;                     
    uint32_t capacity;              
    uint32_t unk14;                 
    uint32_t size;                  
    uint32_t unk1c;                 
};

struct Owner_1416373f0 {
    void* unk00;                    
    void* unk08;                    
    void* unk10;                    
    ArrayBlock_1416373f0 first;     
    ArrayBlock_1416373f0 second;    
};

void BSScrapArrayAllocator_Deallocate(ArrayBlock_1416373f0* block);
void BSTArrayBase_dtor(uint32_t* count);
void BSFixedString_dtor(ValueHandle_1426e77e0*);

static inline void ClearArray_1416373f0(ArrayBlock_1416373f0* block)
{
    if (block->data)
    {
        BSScrapArrayAllocator_Deallocate(block);
        block->size = 0;
    }
}

void BSTScatterTableDefaultKVStorage_dtor_2(Owner_1416373f0* owner)
{
    ArrayBlock_1416373f0* block = &owner->second;
    ClearArray_1416373f0(block);
    BSTArrayBase_dtor(&block->size);
    block = &owner->first;
    ClearArray_1416373f0(block);
    BSTArrayBase_dtor(&block->size);
    BSFixedString_dtor((ValueHandle_1426e77e0*)owner);
}
}   // namespace f4m_1416373f0

// @f4 0x141637440
// BSTScatterTableDefaultKVStorage<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData>::~BSTScatterTableDefaultKVStorage<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData>
namespace f4m_141637450 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableDefaultKVStorage_dtor_3(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace f4m_141637450

// @f4 0x141637470
// BSTScatterTableDefaultKVStorage<BSFixedString,BShkbUtils::SavedStateMachineData>::~BSTScatterTableDefaultKVStorage<BSFixedString,BShkbUtils::SavedStateMachineData>
namespace f4m_141637480 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableDefaultKVStorage_dtor_4(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace f4m_141637480

// @f4 0x1416374f0
// BSTScatterTableEntry<BSFixedString,BShkbUtils::ClipGeneratorSaveData,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFixedString,BShkbUtils::ClipGeneratorSaveData,BSTScatterTableDefaultKVSto   bstscattertable.h:73
namespace f4m_141637500 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
    uint8_t pad10[0x8];
    uintptr_t field18;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableEntry_dtor(Object* obj)
{
    obj->field18 = 0;
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace f4m_141637500

// @f4 0x1416375b0
// BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData,BSTSc   bstscattertable.h:73
namespace f4m_1416375c0 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
    uint8_t pad10[0x8];
    uintptr_t field18;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableEntry_dtor_2(Object* obj)
{
    obj->field18 = 0;
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace f4m_1416375c0

// @f4 0x1416375f0
// BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedStateMachineData,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedStateMachineData,BSTScatterTableDefaultKVSto   bstscattertable.h:73
namespace f4m_141637600 {
void BSFixedString_dtor(void* object);

struct Object_141637600 {
    void* unk00;      // 00
    char member[0x20]; // 08
    void* pointer;    // 28
};

// src: reasoned; clears the +0x28 pointer, then BSFixedString_dtor on the +8 member and on the object. Name unknown.
void BSTScatterTableEntry_dtor_3(Object_141637600* object)
{
    object->pointer = 0;
    BSFixedString_dtor(object->member);
    BSFixedString_dtor(object);
}
}   // namespace f4m_141637600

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

// @f4 0x141637960
// BSTTuple<BSFixedString,BShkbUtils::ClipGeneratorSaveData>::~BSTTuple<BSFixedString,BShkbUtils::ClipGeneratorSaveData>
namespace f4m_141637970 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void BSTTuple_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace f4m_141637970

// @f4 0x1416379a0
// BSTTuple<BSFixedString,BShkbUtils::SavedLookAtModifierData>::~BSTTuple<BSFixedString,BShkbUtils::SavedLookAtModifierData>
namespace f4m_1416379b0 {
struct BSFixedString;
void BSFixedString_dtor(BSFixedString* string) throw();

// A pooled, shared string.  src: modding community
struct BSFixedString {
    ~BSFixedString() throw() { BSFixedString_dtor(this); }

    void* data;
};

class BSScrapArrayAllocator;
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// The storage of an array kept in a scrap heap.  src: RTTI (name), reasoned layout
class BSScrapArrayAllocator {
public:
    void* heap;
    void* data;
    uint32_t capacity;
};

// A plain element of the arrays.
struct Element {
    uint64_t unk00;
};

// A scrap-heap array of plain elements, laid out as the engine's dynamic array.
struct ScrapElementArray : BSScrapArrayAllocator, BSTArrayBase {
    ~ScrapElementArray() throw()
    {
        if (data) {
            Element* elements = static_cast<Element*>(data);
            for (uint32_t i = 0; i < size; ++i) {
                elements[i].~Element();
            }
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

struct NamedArrays {
    void BSTTuple_dtor_2();

    BSFixedString name;
    uint64_t unk08;
    uint64_t unk10;
    ScrapElementArray first;
    ScrapElementArray second;
};

// Destroys the record: its two arrays, then its name.
void NamedArrays::BSTTuple_dtor_2()
{
    this->~NamedArrays();
}
}   // namespace f4m_1416379b0

// @f4 0x141637a00
// BSTTuple<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData>::~BSTTuple<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData>
namespace f4m_141637a10 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void BSTTuple_dtor_3(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace f4m_141637a10

// @f4 0x141637a30
// BSTTuple<BSFixedString,BShkbUtils::SavedStateMachineData>::~BSTTuple<BSFixedString,BShkbUtils::SavedStateMachineData>
namespace f4m_141637a40 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void BSTTuple_dtor_4(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace f4m_141637a40

// @f4 0x141637b90
// hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator>::~hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141637ba0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& getAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unknown08();
    virtual void unknown10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (m_memSize != 0)
        {
            unsigned int newValue;
            long oldValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((unsigned short)newValue == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    union
    {
        volatile long m_memSizeAndRefCount;
        struct
        {
            unsigned short m_refCount;
            unsigned short m_memSize;
        };
    };
};

struct Entry
{
    hkReferencedObject* object;
    unsigned long long value;
};

struct EntryArray
{
    Entry* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArray_dtor_4(EntryArray* array)
{
    Entry* data = array->m_data;
    for (long long i = array->m_size - 1; i >= 0; --i)
    {
        hkReferencedObject* object = data[i].object;
        if (object)
        {
            object->removeReference();
        }
        data[i].object = 0;
    }
    array->m_size = 0;
    if (array->m_capacityAndFlags >= 0)
    {
        getAllocator().bufFree(array->m_data, (array->m_capacityAndFlags & 0x3fffffff) * 16);
    }
    array->m_data = 0;
    array->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141637ba0

// @f4 0x141637c60
// hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator>::~hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141637c70 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int32_t size);
    virtual void blockFree(void* block, int32_t size);
    virtual void* bufAlloc(int32_t& size);
    virtual void bufFree(void* buffer, int32_t size);
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

__forceinline hkMemoryAllocator* GetHeapAllocator() {
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

struct Element;
void hkStringPtr_dtor(Element* element);

struct Element {
    __forceinline ~Element() {
        hkStringPtr_dtor(this);
    }

    uint8_t unk00[0x10];
};

struct ElementArray {
    void hkArray_dtor_5();

    Element* data;
    int32_t size;
    int32_t capacityAndFlags;
};

// Destroys every element and frees the storage.
void ElementArray::hkArray_dtor_5() {
    Element* items = data;
    for (int32_t i = size - 1; i >= 0; --i) {
        items[i].~Element();
    }
    size = 0;
    if (capacityAndFlags >= 0) {
        GetHeapAllocator()->bufFree(data, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(Element)));
    }
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141637c70

// @f4 0x141637db0
// hkArray<hkQsTransformf,hkContainerHeapAllocator>::~hkArray<hkQsTransformf,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141637dc0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor_7(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141637dc0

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

// @f4 0x1416380c0
// hkLocalBuffer<hkbGeneratorOutputUtils::TrackInfo>::~hkLocalBuffer<hkbGeneratorOutputUtils::TrackInfo>   hklocalbuffer.h:76
namespace f4m_1416380d0 {
// src: Havok (hkLocalBuffer<T>::~hkLocalBuffer -> hkDeallocateStack): returns the buffer to the thread's LIFO allocator; frees in place when it is the
// last block of the current slab, otherwise hands it to hkLifoAllocator::slowBlockFree (hkLifoAllocator_slowBlockFree).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkLifoAllocator)
class hkLifoAllocator
{
public:
    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            hkLifoAllocator_slowBlockFree(p, numBytes);
    }

    void hkLifoAllocator_slowBlockFree(void* p, int numBytes);   // hkLifoAllocator::slowBlockFree

    void* m_vtable;              // 00
    void* m_impl;                // 08
    int m_slabSize;              // 10
    void* m_cur;                 // 18
    void* m_end;                 // 20
    void* m_firstNonLifoEnd;     // 28
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot; its LIFO stack comes first)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;   // 00
};

template <class T>
void hkDeallocateStack1416380d0(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

struct Element1416380d0
{
    char data[0x6];
};

// src: Havok (hkLocalBuffer<T>, a scratch buffer taken from the thread's LIFO allocator)
template <class T>
class hkLocalBuffer1416380d0
{
public:
    ~hkLocalBuffer1416380d0() { hkDeallocateStack1416380d0(m_p, m_size); }

    T* m_p;       // 00
    int m_size;   // 08
};

template class hkLocalBuffer1416380d0<Element1416380d0>;
}   // namespace f4m_1416380d0

// @f4 0x141638130
// hkPointerMap<hkbCharacter *,hkbGeneratorOutput *,hkContainerHeapAllocator>::~hkPointerMap<hkbCharacter *,hkbGeneratorOutput *,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_141638140 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_141638140

// @f4 0x1416381b0
// hkRefPtr<hkaSkeleton const >::~hkRefPtr<hkaSkeleton const >   hkrefptr.inl:61
namespace f4m_1416381c0 {
class hkClass;

class hkReferencedObject1416381c0 {
public:
    virtual ~hkReferencedObject1416381c0();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1416381c0 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1416381c0 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1416381c0(hkReferencedObject1416381c0*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1416381c0* object = slot;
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
}   // namespace f4m_1416381c0

// @f4 0x141638330
// hkRefPtr<hkbFootIkDriverInfo>::~hkRefPtr<hkbFootIkDriverInfo>   hkrefptr.inl:61
namespace f4m_141638340 {
class hkClass;

class hkReferencedObject141638340 {
public:
    virtual ~hkReferencedObject141638340();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields141638340 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields141638340 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_141638340(hkReferencedObject141638340*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject141638340* object = slot;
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
}   // namespace f4m_141638340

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

// @f4 0x141638440
// BShkbUtils::DataToSave::~DataToSave
namespace f4m_141638450 {
struct Object;

struct Member40_Object
{
	char data[0x40];
};

struct Member80_Object
{
	char data[0x40];
};

struct Memberc0_Object
{
	char data[0x40];
};

struct Member100_Object
{
	char data[0x40];
};

struct Member140_Object
{
	char data[0x40];
};

struct Member180_Object
{
	char data[0x40];
};

struct Member1c0_Object
{
	char data[0x40];
};

struct Member200_Object
{
	char data[0x40];
};

struct Member240_Object
{
	char data[0x40];
};

struct Member280_Object
{
	char data[0x40];
};

struct Member2c0_Object
{
	char data[0x40];
};

struct Member300_Object
{
	char data[0x40];
};

struct Member340_Object
{
	char data[0x40];
};

struct Member380_Object
{
	char data[0x40];
};

struct Member3c0_Object
{
	char data[0x40];
};

struct Member400_Object
{
	char data[0x40];
};

struct Member440_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
	Member80_Object k80;
	Memberc0_Object kc0;
	Member100_Object k100;
	Member140_Object k140;
	Member180_Object k180;
	Member1c0_Object k1c0;
	Member200_Object k200;
	Member240_Object k240;
	Member280_Object k280;
	Member2c0_Object k2c0;
	Member300_Object k300;
	Member340_Object k340;
	Member380_Object k380;
	Member3c0_Object k3c0;
	Member400_Object k400;
	Member440_Object k440;
};

void BSTObjectArena_dtor_2(void*);
void BSTObjectArena_dtor_3(void*);
void BSTObjectArena_dtor_4(void*);
void BSTObjectArena_dtor_5(void*);
void BSTObjectArena_dtor_6(void*);
void BSTObjectArena_dtor_7(void*);
void BSTObjectArena_dtor_8(void*);
void BSTObjectArena_dtor_9(void*);
void BSTObjectArena_dtor_10(void*);
void BSTObjectArena_dtor_11(void*);
void BSTObjectArena_dtor_12(void*);
void BSTObjectArena_dtor_13(void*);
void BSTObjectArena_dtor_14(void*);
void BSTObjectArena_dtor_15(void*);
void BSTObjectArena_dtor_16(Object*);

void BShkbUtils_DataToSave_dtor(Object* apThis)
{
	BSTObjectArena_dtor_2(&apThis->k440);
	BSTObjectArena_dtor_3(&apThis->k400);
	BSTObjectArena_dtor_4(&apThis->k3c0);
	BSTObjectArena_dtor_5(&apThis->k380);
	BSTObjectArena_dtor_6(&apThis->k340);
	BSTObjectArena_dtor_7(&apThis->k300);
	BSTObjectArena_dtor_8(&apThis->k2c0);
	BSTObjectArena_dtor_9(&apThis->k280);
	BSTObjectArena_dtor_10(&apThis->k240);
	BSTObjectArena_dtor_11(&apThis->k200);
	BSTObjectArena_dtor_12(&apThis->k1c0);
	BSTObjectArena_dtor_12(&apThis->k180);
	BSTObjectArena_dtor_13(&apThis->k140);
	BSTObjectArena_dtor_14(&apThis->k100);
	BSTObjectArena_dtor_10(&apThis->kc0);
	BSTObjectArena_dtor_12(&apThis->k80);
	BSTObjectArena_dtor_15(&apThis->k40);
	BSTObjectArena_dtor_16(apThis);
}
}   // namespace f4m_141638450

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

// @f4 0x1416385f0
// hkaSkeleton::LocalFrameOnBone::~LocalFrameOnBone
namespace f4m_141638600 {
class hkClass;

class hkReferencedObject141638600 {
public:
    virtual ~hkReferencedObject141638600();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields141638600 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields141638600 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_141638600(hkReferencedObject141638600*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject141638600* object = slot;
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
}   // namespace f4m_141638600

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

// @f4 0x141638760
// BShkbUtils::SavedActiveTransitionInfo::~SavedActiveTransitionInfo
namespace f4m_141638770 {
void BSFixedString_dtor(void* object);

struct Object_141638770 {
    void* unk00;       // 00
    char a[0x10];      // 08
    char b[0x10];      // 18
    char c[8];         // 28
    char d[8];         // 30
};

// src: reasoned; BSFixedString_dtor on the members at +0x30, +0x28, +0x18 and +8 (a destructor-like teardown). Name unknown.
void BShkbUtils_SavedActiveTransitionInfo_dtor(Object_141638770* object)
{
    BSFixedString_dtor(object->d);
    BSFixedString_dtor(object->c);
    BSFixedString_dtor(object->b);
    BSFixedString_dtor(object->a);
}
}   // namespace f4m_141638770

// @f4 0x1416387a0
// BShkbUtils::SavedIntervalTransitionInfo::~SavedIntervalTransitionInfo
namespace f4m_1416387b0 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void BShkbUtils_SavedIntervalTransitionInfo_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace f4m_1416387b0

// @f4 0x1416387d0
// BShkbUtils::SavedLookAtModifierData::~SavedLookAtModifierData
namespace f4m_1416387e0 {
// Scrap-heap block of a BSScrapArray.
class BSScrapArrayAllocator
{
public:
    void* allocator;
    void* data;         // 0x08
    uint32_t capacity;  // 0x10
};

void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);

// BSScrapArray of any element type.
struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase
{
    ~ScrapArray()
    {
        if (data)
        {
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

// Pair of scrap arrays after a 16-byte header.
struct ScrapArrayPair
{
    uint8_t header[0x10];
    ScrapArray first;   // 0x10
    ScrapArray second;  // 0x30

    void BShkbUtils_SavedLookAtModifierData_dtor();
};

// Destructor: destroys both arrays, last member first.
void ScrapArrayPair::BShkbUtils_SavedLookAtModifierData_dtor()
{
    second.~ScrapArray();
    first.~ScrapArray();
}
}   // namespace f4m_1416387e0

// @f4 0x141638890
// hkaSkeleton::~hkaSkeleton
namespace f4m_1416388a0 {
// src: RTTI
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// src: RTTI and allocator interface
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int bytes);
    virtual void blockFree(void* block, int bytes);
    virtual void* bufAlloc(int& bytes);
    virtual void bufFree(void* block, int bytes) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: RTTI and packed reference count layout
class hkReferencedObject : public hkBaseObject {
public:
    virtual const void* getClassType() const;
    virtual void calcContentStatistics() const;
    virtual void deleteThisReferencedObject() const throw();

    union ReferenceState {
        struct {
            unsigned int count : 16;
            unsigned int memSizeAndFlags : 16;
        } parts;
        long packed;
    } references;

    struct DecrementCount {
        uint32_t operator()(uint32_t packed) const {
            ReferenceState state;
            state.packed = static_cast<long>(packed);
            --state.parts.count;
            return static_cast<uint32_t>(state.packed);
        }
    };

    template <class Operation>
    static uint32_t atomicUpdate(long* address, const Operation& operation) {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = static_cast<uint32_t>(*address);
            newValue = operation(oldValue);
        } while (static_cast<uint32_t>(_InterlockedCompareExchange(
                     address, static_cast<long>(newValue), static_cast<long>(oldValue))) != oldValue);
        return newValue;
    }

    void removeReference() const throw() {
        if (references.parts.memSizeAndFlags != 0) {
            const uint32_t updated = atomicUpdate(const_cast<long*>(&references.packed), DecrementCount());
            if (static_cast<uint16_t>(updated) == 0) {
                deleteThisReferencedObject();
            }
        }
    }
};

// src: string pointer layout and shared cleanup routine
struct HavokString;
void hkStringPtr_dtor(HavokString* string) throw();

struct HavokString {
    ~HavokString() throw() { hkStringPtr_dtor(this); }

    const char* text;
};

// src: member layout and string cleanup
struct HavokNamedEntry {
    HavokString name;
    uintptr_t value;
};

// src: reference cleanup and entry stride
struct HavokReferenceEntry {
    ~HavokReferenceEntry() throw() {
        if (object) {
            object->removeReference();
        }
        object = nullptr;
    }

    hkReferencedObject* object;
    uintptr_t value;
};

// src: element stride and lack of element cleanup
struct HavokDataEntry {
    uint64_t words[6];
};

// src: Havok array layout and capacity flags
template <class T>
struct HavokArray {
    T* data;
    int size;
    int capacityAndFlags;

    __forceinline ~HavokArray() throw() {
        destroyElements(data, size);
        deallocate(hkContainerHeapAllocator_s_alloc);
    }

    static __forceinline void destroyElements(T* data, int size) {
        for (int index = size - 1; index >= 0; --index) {
            data[index].~T();
        }
    }

    __forceinline void deallocate(hkMemoryAllocator& allocator) throw() {
        const int flags = capacityAndFlags;
        size = 0;
        if (flags >= 0) {
            allocator.bufFree(data, (flags & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
        data = nullptr;
        capacityAndFlags = static_cast<int>(0x80000000u);
    }
};

// src: array members released by the destructor
class HavokArrayOwner {
public:
    ~HavokArrayOwner() throw();

    hkBaseObject base;
    uint32_t referenceState;
    HavokString name;
    HavokArray<uint16_t> indices;
    HavokArray<HavokNamedEntry> namedValues;
    HavokArray<HavokDataEntry> dataEntries;
    HavokArray<uint32_t> values;
    HavokArray<HavokString> strings;
    HavokArray<HavokReferenceEntry> references;
    HavokArray<HavokNamedEntry> namedEntries;
};

// src: releases the owner's arrays in reverse member order
HavokArrayOwner::~HavokArrayOwner() throw() {}
}   // namespace f4m_1416388a0

// @f4 0x141638b50
// hkbEventQueue::~hkbEventQueue
namespace f4m_141638b60 {
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long dwTlsIndex);

extern unsigned hkMemoryRouter_s_memoryRouter;

// src: PDB 1.10.155 hkMemoryAllocator
struct Alloc_141638b60
{
    virtual ~Alloc_141638b60();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, unsigned int numBytes);
};

// src: PDB 1.10.155 hkMemoryRouter
struct Router_141638b60
{
    Alloc_141638b60* m_allocators[12];
};

// src: PDB 1.10.155 hkQueue<hkbEvent>
struct hkEvent_141638b60
{
    unsigned char m_storage[24];
};

struct hkbEventQueue_141638b60
{
    hkEvent_141638b60* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

// hkbEventQueue::~hkbEventQueue  // src: PDB 1.10.155
void hkbEventQueue_dtor(hkbEventQueue_141638b60* queue)
{
    int capacity = queue->m_capacity;
    if (capacity != 0)
    {
        hkEvent_141638b60* data = queue->m_data;
        Router_141638b60* router = (Router_141638b60*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        router->m_allocators[11]->blockFree(data, (unsigned int)(24 * capacity));
    }
}
}   // namespace f4m_141638b60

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

// @f4 0x141638be0
// hkbStringEventPayload::~hkbStringEventPayload
namespace f4m_141638bf0 {
extern void* DAT_142c4a7c0[];
void hkStringPtr_dtor(void* apThis);

void hkbStringEventPayload_dtor(void** apThis)
{
	hkStringPtr_dtor(apThis + 2);
	*apThis = DAT_142c4a7c0;
}
}   // namespace f4m_141638bf0

// @f4 0x141638c10
// hkbSymbolLinker::~hkbSymbolLinker
namespace f4m_141638c20 {
class Allocator_141638c20 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

struct Array_141638c20 {
    void** data;        
    uint32_t size;      
    uint32_t capacity;  
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

void hkCachedHashMap_dtor(void* p);
void hkStringPtr_dtor(void** p);

void hkbSymbolLinker_dtor(Array_141638c20* array)
{
    hkCachedHashMap_dtor(reinterpret_cast<uint8_t*>(array) + 0x10);

    void** items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index)
        hkStringPtr_dtor(&items[index]);

    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0) {
        Allocator_141638c20* allocator = reinterpret_cast<Allocator_141638c20*>(hkContainerHeapAllocator_s_alloc);
        allocator->Free(array->data, (capacity & 0x3fffffff) * 8);
    }
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141638c20

// @f4 0x141638cb0
// hkReferencedObject::operator new   hkreferencedobject.h:29
namespace f4m_141638cc0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkReferencedObject_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141638cc0

// @f4 0x141638ce0
// hkaSkeleton::operator new   hkaskeleton.h:36
namespace f4m_141638cf0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkaSkeleton_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141638cf0

// @f4 0x141638d10
// hkaSkeletonMapper::operator new   hkaskeletonmapper.h:27
namespace f4m_141638d20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class ThreadService
{
public:
    virtual ~ThreadService();
    virtual void Dispatch(uint32_t operation);
};

struct ThreadContext
{
    uint8_t threadState[0x58];
    ThreadService* service;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkaSkeletonMapper_op_new(uint64_t operation)
{
    ThreadContext* context = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    context->service->Dispatch(static_cast<uint32_t>(operation));
}
}   // namespace f4m_141638d20

// @f4 0x141638d40
// hkbAnimationBindingSet::operator new   hkbanimationbindingset.h:61
namespace f4m_141638d50 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkbAnimationBindingSet_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141638d50

// @f4 0x141638d70
// hkbCharacterSetup::operator new   hkbcharactersetup.h:33
namespace f4m_141638d80 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkbCharacterSetup_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141638d80

// @f4 0x141638da0
// hkbGeneratorOutput::operator new   hkbgeneratoroutput.h:21
namespace f4m_141638db0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkbGeneratorOutput_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_141638db0

// @f4 0x141638dd0
// hkbRagdollInterface::operator new   hkbragdollinterface.h:27
namespace f4m_141638de0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkbRagdollInterface_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141638de0

// @f4 0x141638e00
// hkbStringEventPayload::operator new   hkbeventpayload.h:97
namespace f4m_141638e10 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkbStringEventPayload_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141638e10

// @f4 0x141638e30
// hknpSafeEaseConstraintsAction::operator new   hknpsafeeaseconstraintsaction.h:30
namespace f4m_141638e40 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpSafeEaseConstraintsAction_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141638e40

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

// @f4 0x141638ec0
// hkaSkeleton::LocalFrameOnBone::operator delete   hkaskeleton.h:42
namespace f4m_141638ed0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkaSkeleton_LocalFrameOnBone_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace f4m_141638ed0

// @f4 0x141638f00
// hkaSkeleton::Partition::operator delete   hkaskeleton.h:59
namespace f4m_141638f10 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkaSkeleton_Partition_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace f4m_141638f10

// @f4 0x141638fc0
// hkaSkeleton::operator delete   hkaskeleton.h:36
namespace f4m_141638fd0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkaSkeleton_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141638fd0

// @f4 0x141639010
// hkbAnimationBindingSet::operator delete   hkbanimationbindingset.h:61
namespace f4m_141639020 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkbAnimationBindingSet_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141639020

// @f4 0x141639060
// hkbEventPayload::operator delete   hkbeventpayload.h:37
namespace f4m_141639070 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkbEventPayload_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141639070

// @f4 0x1416390b0
// hkbGeneratorOutput::operator delete   hkbgeneratoroutput.h:21
namespace f4m_1416390c0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkbGeneratorOutput_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace f4m_1416390c0

// @f4 0x1416390f0
// hkbStringEventPayload::operator delete   hkbeventpayload.h:97
namespace f4m_141639100 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkbStringEventPayload_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141639100

// @f4 0x141639430
// hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_141639440 {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return static_cast<T*>(p);
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};

class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}

class hkStringPtr
{
public:
    hkStringPtr();
    hkStringPtr(const hkStringPtr& strRef);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& string);

    const char* m_stringAndFlag;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    __forceinline void operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }

    T* m_pntr;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }

    static __forceinline void constructWithArray(T* t, int n, const T* tcopy)
    {
        for (int i = 0; i < n; ++i)
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T(tcopy[i]);
    }

protected:
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<false>)
    {
        const int oldSize = m_size;
        const int newSize = a.getSize();
        const int copiedSize = newSize > oldSize ? oldSize : newSize;
        _reserve(alloc, newSize);
        destruct(m_data + newSize, oldSize - newSize);
        copy(m_data, a.m_data, copiedSize);
        constructWithArray(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);
        m_size = newSize;
        return *this;
    }

public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkArray() {}

    __forceinline hkArray(const hkArray& a) : hkArrayBase<T>()
    {
        int n = a.getSize();
        const int size = n;
        T* p = n ? Allocator::get(this).template _bufAlloc<T>(n) : 0;
        this->m_data = p;
        this->m_size = size;
        this->m_capacityAndFlags = n ? n : int(hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
        hkArrayBase<T>::constructWithArray(p, size, a.m_data);
    }

    __forceinline ~hkArray()
    {
        hkArrayBase<T>::destruct(this->m_data, this->m_size);
        this->m_size = 0;
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get(this).bufFree(this->m_data, this->getCapacity() * int(sizeof(T)));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    // Assigns a's elements: reserve, destroy the surplus, assign the overlap, copy-construct the rest.
    // src: PC_PDB_2019 0x141639440
    hkArray& operator=(const hkArray& a)
    {
        const int oldSize = this->m_size;
        const int newSize = a.getSize();
        const int copiedSize = newSize > oldSize ? oldSize : newSize;
        this->_reserve(Allocator::get(this), newSize);
        hkArrayBase<T>::destruct(this->m_data + newSize, oldSize - newSize);
        hkArrayBase<T>::copy(this->m_data, a.m_data, copiedSize);
        hkArrayBase<T>::constructWithArray(this->m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);
        this->m_size = newSize;
        return *this;
    }
};

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    void operator=(const hkQuaternionf& q) { m_vec = q.m_vec; }

    hkVector4f m_vec;
};

template<typename BITS, typename STORAGE>
class hkFlags
{
public:
    STORAGE m_storage;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

class hkBool
{
public:
    char m_bool;
};

class hkHalf
{
public:
    short m_value;
};

class hkUFloat8
{
public:
    hkUint8 m_value;
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};
class hkLocalFrame : public hkReferencedObject
{
};

class hkaSkeleton
{
public:
    struct LocalFrameOnBone
    {
        LocalFrameOnBone& operator=(const LocalFrameOnBone& other);

        hkRefPtr<hkLocalFrame> m_localFrame;
        short m_boneIndex;
    };
};

template hkArray<hkaSkeleton::LocalFrameOnBone, hkContainerHeapAllocator>& hkArray<hkaSkeleton::LocalFrameOnBone, hkContainerHeapAllocator>::operator=(const hkArray<hkaSkeleton::LocalFrameOnBone, hkContainerHeapAllocator>& a);
}   // namespace f4m_141639440

// @f4 0x141639aa0
// hkRefPtr<hkaSkeleton const >::operator=   hkrefptr.inl:109
namespace f4m_141639ab0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_141639ab0

// @f4 0x141639bc0
// hkRefPtr<hkbProjectData>::operator=   hkrefptr.inl:109
namespace f4m_141639bd0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign_3(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_141639bd0

// @f4 0x141639c50
// BShkbUtils::ClipGeneratorSaveData::operator=
namespace f4m_141639c60 {
void BSFixedString_op_assign(void*, void*);

void* BShkbUtils_ClipGeneratorSaveData_op_assign(void* apArg1, void* apArg2)
{
    BSFixedString_op_assign(apArg1, apArg2);
    int32_t value = *(int32_t*)((uint8_t*)apArg2 + 8);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_141639c60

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

// @f4 0x141639ca0
// hkaSkeleton::LocalFrameOnBone::operator=
namespace f4m_141639cb0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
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

void* hkaSkeleton_LocalFrameOnBone_op_assign(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        HkAddReference(apArg2->m0);
    }
    if (apArg1->m0 != 0)
    {
        HkRemoveReference(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_141639cb0

// @f4 0x141639e30
// hkaSkeleton::Partition::operator=
namespace f4m_141639e40 {
extern "C" void hkStringPtr_op_assign(void* self, void* other);

struct FUN_141633af0_Struct {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0a;
};

extern "C" FUN_141633af0_Struct* hkaSkeleton_Partition_op_assign(FUN_141633af0_Struct* self, FUN_141633af0_Struct* other)
{
    hkStringPtr_op_assign(self, other);
    self->unk08 = other->unk08;
    self->unk0a = other->unk0a;
    return self;
}
}   // namespace f4m_141639e40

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

// @f4 0x141639ed0
// BShkbUtils::SavedManualSelectorGeneratorData::operator=
namespace f4m_141639ee0 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned short u8;
	unsigned short ua;
	unsigned short uc;
};

struct Object
{
	char pad00[0x8];
	unsigned short u8;
	unsigned short ua;
	unsigned short uc;
};

void BSFixedString_op_assign();

Object* BShkbUtils_SavedManualSelectorGeneratorData_op_assign(Object* apThis, Arg1* apArg1)
{
	BSFixedString_op_assign();
	apThis->u8 = (unsigned short)apArg1->u8;
	apThis->ua = (unsigned short)apArg1->ua;
	apThis->uc = (unsigned short)apArg1->uc;
	return apThis;
}
}   // namespace f4m_141639ee0

// @f4 0x141639f10
// BShkbUtils::SavedStateMachineData::operator=
namespace f4m_141639f20 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned int u10;
	unsigned short u14;
	unsigned short u16;
	unsigned short u18;
	unsigned short u1a;
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned int u10;
	unsigned short u14;
	unsigned short u16;
	unsigned short u18;
	unsigned short u1a;
};

void BSFixedString_op_assign();

Object* BShkbUtils_SavedStateMachineData_op_assign(Object* apThis, Arg1* apArg1)
{
	BSFixedString_op_assign();
	apThis->u8 = apArg1->u8;
	apThis->u10 = apArg1->u10;
	apThis->u14 = (unsigned short)apArg1->u14;
	apThis->u16 = (unsigned short)apArg1->u16;
	apThis->u18 = (unsigned short)apArg1->u18;
	apThis->u1a = (unsigned short)apArg1->u1a;
	return apThis;
}
}   // namespace f4m_141639f20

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

// @f4 0x14163a300
// BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo,BSTSmallArrayHeapAllocator<24> >::operator[]   bstarray.inl:462
namespace f4m_14163a310 {
// src: reasoned; a 24-byte element
struct Element_14163a310 {
    void* unk[3];
};

// src: reasoned layout: a small array with inline storage (bit 31 of the header says inline)
struct SmallArray_14163a310 {
    unsigned int header;         // 00
    unsigned int unk04;          // 04
    Element_14163a310* heap;     // 08 (or the first inline element)
};

// src: reasoned; address of element i, inline or on the heap. Name unknown.
Element_14163a310* BSTArray_op_at_2(SmallArray_14163a310* array, unsigned int i)
{
    Element_14163a310* data = (array->header & 0x80000000) ? (Element_14163a310*)&array->heap : array->heap;
    return &data[i];
}
}   // namespace f4m_14163a310

// @f4 0x14163a320
// BSTArray<BShkbUtils::SavedActiveTransitionInfo,BSScrapArrayAllocator>::operator[]   bstarray.inl:462
namespace f4m_14163a330 {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint64_t* GetQwordArrayEntryAt8Stride48(const uint64_t* const* fields, uint32_t index) {
    return fields[1] + static_cast<size_t>(index) * 9;
}
}   // namespace f4m_14163a330

// @f4 0x14163a330
// BSTArray<BShkbUtils::SavedIntervalTransitionInfo,BSScrapArrayAllocator>::operator[]   bstarray.inl:462
namespace f4m_14163a340 {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint64_t* GetQwordArrayEntryAt8Stride18_14163a340(const uint64_t* const* fields, uint32_t index) {
    return fields[1] + static_cast<size_t>(index) * 3;
}
}   // namespace f4m_14163a340

// @f4 0x14163a340
// BSTArray<BShkbUtils::SavedLookAtModifierBoneData,BSScrapArrayAllocator>::operator[]   bstarray.inl:462
namespace f4m_14163a350 {
// src: REASONED returns the address of the indexed entry using the observed byte stride.
const uint8_t* GetArrayEntryAt8StrideFC(const uint8_t* const* fields, uint32_t index) {
    return fields[1] + static_cast<size_t>(index) * 0xfc;
}
}   // namespace f4m_14163a350

// @f4 0x14163a350
// BSTArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::operator[]   bstarray.inl:462
namespace f4m_14163a360 {
// BSTArray_op_at_3: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_14163a360 {
    uint64_t* data;  // 00

    uint64_t* BSTArray_op_at_3(uint32_t a_index);
};

uint64_t* Object_14163a360::BSTArray_op_at_3(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_14163a360

// @f4 0x14163a360
// BSTArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::operator[]   bstarray.inl:471
namespace f4m_14163a370 {
// BSTArray_op_at_4: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_14163a370 {
    uint64_t* data;  // 00

    uint64_t* BSTArray_op_at_4(uint32_t a_index);
};

uint64_t* Object_14163a370::BSTArray_op_at_4(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_14163a370

// @f4 0x14163a3b0
// hkArrayBase<hkbFootIkDriverInfo::Leg>::operator[]   hkarray.inl:13
namespace f4m_14163a3c0 {
// src: reasoned; an 80-byte element
struct Element_14163a3c0 {
    char data[0x50];
};

struct Array_14163a3c0 {
    Element_14163a3c0* elements;  // 00
};

// src: reasoned; address of element i. Name unknown.
Element_14163a3c0* hkArrayBase_op_at_3(const Array_14163a3c0* array, int i)
{
    return &array->elements[i];
}
}   // namespace f4m_14163a3c0

// @f4 0x14163a3c0
// hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::operator[]   hkarray.inl:20
namespace f4m_14163a3d0 {
// One 0x40-byte entry of the run below (its contents are not known here).
struct Entry_14163a3d0
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
};

// A run of 0x40-byte entries that starts at the pointer at +0x0, indexed by a signed entry number.
struct EntryRun_14163a3d0
{
	Entry_14163a3d0* m_entries;  // 00

	Entry_14163a3d0* hkArrayBase_op_at_4(int a_index);
};

// Address of entry a_index.
Entry_14163a3d0* EntryRun_14163a3d0::hkArrayBase_op_at_4(int a_index)
{
	return &m_entries[a_index];
}
}   // namespace f4m_14163a3d0

// @f4 0x14163a3e0
// hkArrayBase<hkQsTransformf>::operator[]   hkarray.inl:20
namespace f4m_14163a3f0 {
// src: reasoned; a 48-byte element
struct Element_14163a3f0 {
    char data[0x30];
};

struct Array_14163a3f0 {
    Element_14163a3f0* elements;  // 00
};

// src: reasoned; address of element i. Name unknown.
Element_14163a3f0* hkArrayBase_op_at_6(const Array_14163a3f0* array, int i)
{
    return &array->elements[i];
}
}   // namespace f4m_14163a3f0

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

// @f4 0x14163a460
// hkPadSpu<hkbGeneratorOutputUtils::TrackInfo *>::operator hkbGeneratorOutputUtils::TrackInfo *   hkbasetypes.h:883
namespace f4m_14163a470 {
__int64 hkPadSpu_operator_hkbGeneratorOutputUtils_TrackInfo(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a470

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

// @f4 0x14163a4a0
// hkRefPtr<hkbCharacterStringData>::operator hkbCharacterStringData *   hkrefptr.inl:157
namespace f4m_14163a4b0 {
__int64 hkRefPtr_op_convert_4(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a4b0

// @f4 0x14163a4b0
// hkRefPtr<hkbHandIkDriver>::operator hkbHandIkDriver *   hkrefptr.inl:157
namespace f4m_14163a4c0 {
__int64 hkRefPtr_op_convert_5(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a4c0

// @f4 0x14163a4c0
// hkRefPtr<hkbHandIkDriverInfo>::operator hkbHandIkDriverInfo *   hkrefptr.inl:157
namespace f4m_14163a4d0 {
__int64 hkRefPtr_op_convert_6(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a4d0

// @f4 0x14163a4d0
// hkRefPtr<hkbRagdollDriver>::operator hkbRagdollDriver *   hkrefptr.inl:157
namespace f4m_14163a4e0 {
__int64 hkRefPtr_op_convert_7(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a4e0

// @f4 0x14163a4e0
// hkRefPtr<hkbSymbolIdMap>::operator hkbSymbolIdMap *   hkrefptr.inl:157
namespace f4m_14163a4f0 {
__int64 hkRefPtr_op_convert_8(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a4f0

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

// @f4 0x14163a5d0
// BSTArrayConstIterator<BShkbUtils::SavedLookAtModifierBoneData>::operator*   bstarray.inl:1602
namespace f4m_14163a5e0 {
__int64 BSTArrayConstIterator_op_times(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a5e0

// @f4 0x14163a5e0
// BSTArrayIterator<BSTEventSink<BSMovementDataChangedEvent> *>::operator*   bstarray.inl:1707
namespace f4m_14163a5f0 {
__int64 BSTArrayIterator_op_times(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a5f0

// @f4 0x14163a5f0
// BSTArrayIterator<BSTEventSink<BSTransformDeltaEvent> *>::operator*   bstarray.inl:1707
namespace f4m_14163a600 {
__int64 BSTArrayIterator_op_times_2(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a600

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

// @f4 0x14163a690
// BSTArrayConstIterator<BShkbUtils::SavedLookAtModifierBoneData>::operator++   bstarray.inl:1627
namespace f4m_14163a6a0 {
struct Object_14163a6a0
{
    Object_14163a6a0& BSTArrayConstIterator_op_increment();

    uint64_t value; // 0x00
};

// Advances the value by 0xfc and returns the object.
Object_14163a6a0& Object_14163a6a0::BSTArrayConstIterator_op_increment()
{
    value += 0xfc;
    return *this;
}
}   // namespace f4m_14163a6a0

// @f4 0x14163a6a0
// BSTArrayIterator<BSTEventSink<BSMovementDataChangedEvent> *>::operator++   bstarray.inl:1729
namespace f4m_14163a6b0 {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_op_increment(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_14163a6b0

// @f4 0x14163a6b0
// BSTArrayIterator<BSTEventSink<BSTransformDeltaEvent> *>::operator++   bstarray.inl:1729
namespace f4m_14163a6c0 {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_op_increment_2(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_14163a6c0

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

// @f4 0x14163a6e0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStr   bstscattertable.h:829
namespace f4m_14163a6f0 {
struct Entry
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

struct Iterator
{
    uint8_t* current;
    uint8_t* end;
};

Iterator* BSTScatterTableBase_ConstIterator_op_increment(Iterator* object)
{
    uint8_t* end = object->end;
    do
    {
        object->current += 0x18;
    } while (object->current < end && ((Entry*)object->current)->unknown010 == 0);
    return object;
}
}   // namespace f4m_14163a6f0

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

// @f4 0x14163aa20
// ArrayEqualFunctor<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount> >::operator()   bstarrayalg.h:184
namespace f4m_14163aa30 {
bool ArrayEqualFunctor_op_call_2(void* apThis, void** appLeft, void** appRight)
{
	return *appLeft == *appRight;
}
}   // namespace f4m_14163aa30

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

// @f4 0x14163ae30
// BSTScatterTableEntry<BSFixedString,BShkbUtils::ClipGeneratorSaveData,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14163ae40 {
struct MemoryManager;

extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

void BSFixedString_dtor(void* str);  // BSFixedString::~BSFixedString
void MemoryManager_UpdateInitState(void* mgr, unsigned int* pFence);  // MemoryManager::UpdateInitState
void MemoryManager_Deallocate(void* mgr, void* ptr, int zero);  // MemoryManager::Deallocate

void* BSTScatterTableEntry_scalar_deleting_destructor_4(void* entry, int flags)  // src: PDB 1.10.155
{
    *(void**)((uintptr_t)entry + 0x18) = nullptr;
    BSFixedString_dtor((void*)((uintptr_t)entry + 8));
    BSFixedString_dtor(entry);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, entry, 0);
    }
    return entry;
}
}   // namespace f4m_14163ae40

// @f4 0x14163aea0
// BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedDirectAtModifierData,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14163aeb0 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_14163aeb0 {
    uint8_t unk00[0x90];
    void* ptr90;
};

extern "C" Cls_14163aeb0* BSTScatterTableEntry_scalar_deleting_destructor_5(Cls_14163aeb0* self, uint32_t flags)
{
    self->ptr90 = nullptr;
    BSFixedString_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14163aeb0

// @f4 0x14163af00
// BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedLayerGeneratorData,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14163af10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_6(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_14163af10

// @f4 0x14163af60
// BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedLookAtModifierData,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14163af70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTScatterTableEntry_dtor_4(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_destructor_7(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor_4(apArg1, apArg2);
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
}   // namespace f4m_14163af70

// @f4 0x14163afc0
// BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14163afd0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    void* m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* BSTScatterTableEntry_scalar_deleting_destructor_8(Object* apArg1, int apArg2)
{
    apArg1->m18 = 0;
    BSFixedString_dtor(&apArg1->m8);
    BSFixedString_dtor(apArg1);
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
}   // namespace f4m_14163afd0

// @f4 0x14163b030
// BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedPoseMatchingGenData,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14163b040 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct HandleState
{
    void* handle;
    uint8_t state[0x18];
};

struct HandleOwner : HandleState
{
    void* owner;

    HandleOwner* BSTScatterTableEntry_scalar_deleting_destructor_9(uint32_t deleteFlags);
};

void BSFixedString_dtor(HandleState* state);

HandleOwner* HandleOwner::BSTScatterTableEntry_scalar_deleting_destructor_9(uint32_t deleteFlags)
{
    owner = 0;
    BSFixedString_dtor(this);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14163b040

// @f4 0x14163b090
// BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedStateMachineData,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14163b0a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x1f];
    void* m28; // +0x28
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* BSTScatterTableEntry_scalar_deleting_destructor_10(Object* apArg1, int apArg2)
{
    apArg1->m28 = 0;
    BSFixedString_dtor(&apArg1->m8);
    BSFixedString_dtor(apArg1);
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
}   // namespace f4m_14163b0a0

// @f4 0x14163b100
// BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedSyncClipGenData,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14163b110 {
struct Object;

struct Object
{
    uint8_t pad0[0xa0];
    void* ma0; // +0xa0
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(Object*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_11(Object* apArg1, int apArg2)
{
    apArg1->ma0 = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_14163b110

// @f4 0x14163b160
// BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedTweenerModifierData,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14163b170 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_14163b170 {
    uint8_t unk00[0x70];
    void* ptr70;
};

extern "C" Cls_14163b170* BSTScatterTableEntry_scalar_deleting_destructor_12(Cls_14163b170* self, uint32_t flags)
{
    self->ptr70 = nullptr;
    BSFixedString_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14163b170

// @f4 0x14163b280
// BSTTuple<BSFixedString,BShkbUtils::ClipGeneratorSaveData>::`scalar deleting destructor'
namespace f4m_14163b290 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSFixedString_dtor(void* ptr);
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTTuple_scalar_deleting_destructor_2(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 8);
    BSFixedString_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14163b290

// @f4 0x14163b2f0
// BSTTuple<BSFixedString,BShkbUtils::SavedDirectAtModifierData>::`scalar deleting destructor'
namespace f4m_14163b300 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTTuple_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_14163b300

// @f4 0x14163b350
// BSTTuple<BSFixedString,BShkbUtils::SavedLayerGeneratorData>::`scalar deleting destructor'
namespace f4m_14163b360 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTTuple_scalar_deleting_destructor_4(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_14163b360

// @f4 0x14163b3b0
// BSTTuple<BSFixedString,BShkbUtils::SavedLookAtModifierData>::`scalar deleting destructor'
namespace f4m_14163b3c0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void BSScrapArrayAllocator_Deallocate(void* array);
void BSTArrayBase_dtor(void* base);
void MemoryManager_UpdateInitState(uint64_t* manager, int* state);

struct MemoryManager {
    void Deallocate(void* memory, bool aligned);
};

struct BSFixedString {
    ~BSFixedString();
    void* unk00;                      
};

struct Array_14163b3c0 {
    void* unk00;                      
    BSTArrayHeapAllocator allocator;  
    BSTArrayBase base;                

    void Destroy()
    {
        if (allocator.data) {
            BSScrapArrayAllocator_Deallocate(this);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};

struct Object_14163b3c0 {
    BSFixedString string;             
    uint64_t unk08;                   
    uint64_t unk10;                   
    Array_14163b3c0 array2;           
    Array_14163b3c0 array1;           

    void* BSTTuple_scalar_deleting_destructor_5(uint32_t flags);
};

void* Object_14163b3c0::BSTTuple_scalar_deleting_destructor_5(uint32_t flags)
{
    array1.Destroy();
    array2.Destroy();
    string.~BSFixedString();

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_14163b3c0

// @f4 0x14163b460
// BSTTuple<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData>::`scalar deleting destructor'
namespace f4m_14163b470 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSFixedString_dtor(void* ptr);
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTTuple_scalar_deleting_destructor_6(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 8);
    BSFixedString_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14163b470

// @f4 0x14163b4d0
// BSTTuple<BSFixedString,BShkbUtils::SavedPoseMatchingGenData>::`scalar deleting destructor'
namespace f4m_14163b4e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTTuple_scalar_deleting_destructor_7(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_14163b4e0

// @f4 0x14163b530
// BSTTuple<BSFixedString,BShkbUtils::SavedStateMachineData>::`scalar deleting destructor'
namespace f4m_14163b540 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSFixedString_dtor(void* ptr);
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTTuple_scalar_deleting_destructor_8(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 8);
    BSFixedString_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14163b540

// @f4 0x14163b5a0
// BSTTuple<BSFixedString,BShkbUtils::SavedSyncClipGenData>::`scalar deleting destructor'
namespace f4m_14163b5b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTTuple_scalar_deleting_destructor_9(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_14163b5b0

// @f4 0x14163b600
// BSTTuple<BSFixedString,BShkbUtils::SavedTweenerModifierData>::`scalar deleting destructor'
namespace f4m_14163b610 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTTuple_scalar_deleting_destructor_10(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_14163b610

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

// @f4 0x14163b9b0
// hkaSkeleton::LocalFrameOnBone::`scalar deleting destructor'
namespace f4m_14163b9c0 {
struct Res {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void Destroy();
    union { volatile long refs; struct { unsigned short count; unsigned short flags; } parts; };
};
struct Heap { virtual void v0(); virtual void v1(); virtual void Free(void*, unsigned __int64); };
struct TlsBlock { char pad[0x58]; Heap* heap; };
extern DWORD hkMemoryRouter_s_memoryRouter;
struct Holder {
    Res* res; void* other;
    Holder* hkaSkeleton_LocalFrameOnBone_scalar_deleting_destructor(unsigned int flags);
};
Holder* Holder::hkaSkeleton_LocalFrameOnBone_scalar_deleting_destructor(unsigned int flags) {
    Res* r = res;
    if (r && r->parts.flags != 0) {
        long old, nv;
        do {
            old = r->refs;
            nv = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&r->refs, nv, old) != old);
        if ((unsigned short)nv == 0) r->Destroy();
    }
    res = 0;
    if (flags & 1) {
        ((TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->Free(this, 0x10);
    }
    return this;
}
}   // namespace f4m_14163b9c0

// @f4 0x14163ba40
// hkaSkeleton::Partition::`scalar deleting destructor'
namespace f4m_14163ba50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkStringPtr_dtor(void* p);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* hkaSkeleton_Partition_scalar_deleting_destructor(void* p, uint32_t flags) {
    hkStringPtr_dtor(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        r->m_heap->blockFree(p, 0x10);
    }
    return p;
}
}   // namespace f4m_14163ba50

// @f4 0x14163ba90
// BShkbAnimationGraph::PushedSpeedContourInfo::`scalar deleting destructor'
namespace f4m_14163baa0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BShkbAnimationGraph_PushedSpeedContourInfo_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_14163baa0

// @f4 0x14163baf0
// BShkbUtils::SavedActiveTransitionInfo::`scalar deleting destructor'
namespace f4m_14163bb00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    unsigned char m30; // +0x30
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* BShkbUtils_SavedActiveTransitionInfo_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSFixedString_dtor(&apArg1->m30);
    BSFixedString_dtor(&apArg1->m28);
    BSFixedString_dtor(&apArg1->m18);
    BSFixedString_dtor(&apArg1->m8);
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
}   // namespace f4m_14163bb00

// @f4 0x14163bb70
// BShkbUtils::SavedIntervalTransitionInfo::`scalar deleting destructor'
namespace f4m_14163bb80 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSFixedString_dtor(void* ptr);
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BShkbUtils_SavedIntervalTransitionInfo_scalar_deleting_destructor(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 8);
    BSFixedString_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14163bb80

// @f4 0x14163bbe0
// BShkbUtils::SavedLayerData::`scalar deleting destructor'
namespace f4m_14163bbf0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BShkbUtils_SavedLayerData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_14163bbf0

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

// @f4 0x14163bca0
// bhkIWorldStepListener::`scalar deleting destructor'
namespace f4m_14163bcb0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (bhkIWorldStepListener, vtable slot 0 is its scalar deleting destructor)
class bhkIWorldStepListener
{
public:
	virtual ~bhkIWorldStepListener() {}

	void* bhkIWorldStepListener_scalar_deleting_destructor(unsigned int flags);
};

void* bhkIWorldStepListener::bhkIWorldStepListener_scalar_deleting_destructor(unsigned int flags)
{
	this->bhkIWorldStepListener::~bhkIWorldStepListener();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14163bcb0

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

// @f4 0x14163bdf0
// hkaSkeleton::`scalar deleting destructor'
namespace f4m_14163be00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkaSkeleton_dtor(void* self);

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

hkObj* target_14163be00(hkObj* self, uint32_t flags) {
    hkaSkeleton_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x88 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14163be00

// @f4 0x14163be50
// hkbAnimationBindingSet::`scalar deleting destructor'
namespace f4m_14163be60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbAnimationBindingSet_dtor(void* self);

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

hkObj* target_14163be60(hkObj* self, uint32_t flags) {
    hkbAnimationBindingSet_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14163be60

// @f4 0x14163beb0
// hkbEventPayload::`scalar deleting destructor'
namespace f4m_14163bec0 {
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

hkObj* target_14163bec0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14163bec0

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

// @f4 0x14163bf80
// hkbStringEventPayload::`scalar deleting destructor'
namespace f4m_14163bf90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142c4a7c0[];
void hkStringPtr_dtor(void*, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkbStringEventPayload_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    hkStringPtr_dtor(&apArg1->m10, apArg2);
    apArg1->m0 = DAT_142c4a7c0;
    if ((apArg2 & 1) != 0)
    {
        int value = 0x18;
        if (apArg1->ma != 0xffff)
        {
            value = apArg1->ma;
        }
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->vf2(apArg1, value);
    }
    return apArg1;
}
}   // namespace f4m_14163bf90

// @f4 0x14163c140
// BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo,BSTSmallArrayHeapAllocator<24> >::Add   bstarray.inl:584
namespace f4m_14163c150 {
extern void* DAT_142c6ca70;
extern void* DAT_142c496c8;
extern "C" uint32_t __fastcall BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern "C" void __fastcall BSFixedString_ctor_3(void* a1, void* a2);

struct Functor_14163c150 {
    void* vftable;
    void* allocator;
};

uint32_t __fastcall BSTArray_Add(char* a1, char* a2) {
    Functor_14163c150 functor;
    functor.vftable = &DAT_142c6ca70;
    functor.allocator = a1;
    uint32_t cap = *reinterpret_cast<uint32_t*>(a1) & 0x7FFFFFFF;
    uint32_t idx = BSTArrayBase_AddUninitialized(a1 + 0x20, &functor, cap, 0x18);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        char* base = (*reinterpret_cast<uint32_t*>(a1) & 0x80000000) ? (a1 + 8) : *reinterpret_cast<char**>(a1 + 8);
        char* elem = base + static_cast<size_t>(idx) * 0x18;
        if (elem) {
            *reinterpret_cast<uint64_t*>(elem) = *reinterpret_cast<uint64_t*>(a2);
            BSFixedString_ctor_3(elem + 8, a2 + 8);
            *reinterpret_cast<uint8_t*>(elem + 0x10) = *reinterpret_cast<uint8_t*>(a2 + 0x10);
        }
    }
    return idx;
}
}   // namespace f4m_14163c150

// @f4 0x14163c1e0
// BSTArray<BShkbUtils::SavedLayerData,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_14163c1f0 {
extern void* DAT_142c49db8;
extern void* DAT_142c496c8;

extern "C" uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern "C" void BSFixedString_ctor_3(void* a1, const void* a2);

struct Functor_14163c1f0 {
    void* vftable;
    void* m_o8;
    Functor_14163c1f0(void* a) : vftable(&DAT_142c49db8), m_o8(a) {}
    ~Functor_14163c1f0() { vftable = &DAT_142c496c8; }
};

struct Elem_14163c1f0 {
    uint64_t m_o0;
    uint32_t m_o8;
    uint8_t m_oc;
};

struct Obj_14163c1f0 {
    uint64_t m_o0;
    Elem_14163c1f0* m_o8;
    uint32_t m_o10;

    uint32_t BSTArray_Add_4(const Elem_14163c1f0* src);
};

uint32_t Obj_14163c1f0::BSTArray_Add_4(const Elem_14163c1f0* src) {
    uint32_t idx;
    {
        Functor_14163c1f0 f(this);
        idx = BSTArrayBase_AddUninitialized(reinterpret_cast<char*>(this) + 0x18, &f, m_o10, 0x10);
    }
    if (idx != 0xFFFFFFFF) {
        Elem_14163c1f0* dst = reinterpret_cast<Elem_14163c1f0*>(reinterpret_cast<char*>(m_o8) + (static_cast<uint64_t>(idx) << 4));
        if (dst) {
            BSFixedString_ctor_3(dst, src);
            dst->m_o8 = src->m_o8;
            dst->m_oc = src->m_oc;
        }
    }
    return idx;
}
}   // namespace f4m_14163c1f0

// @f4 0x14163c290
// BSTArray<BShkbUtils::SavedLookAtModifierBoneData,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_14163c2a0 {
class BSScrapArrayAllocator;
uint64_t BSTArray_ConstructItems_3(uint64_t, uint32_t, uint32_t, uint64_t);

uint32_t BSTArray_Add_5(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value281 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocatorFunctor1(reinterpret_cast<BSScrapArrayAllocator*>(arg1));
    const uint32_t callResult571 = reinterpret_cast<BSTArrayBase*>((arg1 + 0x18))->AddUninitialized(allocatorFunctor1, static_cast<uint32_t>(value281), static_cast<uint32_t>(0xfc));
    if (!(callResult571 == 0xffffffffu)) {
        BSTArray_ConstructItems_3(arg1, callResult571, 1, arg2);
    }
    return callResult571;
}
}   // namespace f4m_14163c2a0

// @f4 0x14163c300
// BSTArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14163c310 {
// The ragdoll-driver interface of the havok animation graph; its vtable is the graph's first member.
// src: PDB 1.10.155 (BShkbAnimationGraph_vtbl)
class BSIRagdollDriver
{
public:
    virtual ~BSIRagdollDriver();
};

// The engine's intrusive reference-count base; BShkbAnimationGraph keeps it right after the
// interface vtable, so the count sits at 0x08.  src: PDB 1.10.155
class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

// The runtime havok animation graph.  src: PDB 1.10.155 (BShkbAnimationGraph : BSIRagdollDriver, BSIntrusiveRefCounted, ...)
class BShkbAnimationGraph : public BSIRagdollDriver, public BSIntrusiveRefCounted
{
};

// Reference policy of BSTSmartPointer: acquiring a reference bumps the pointee's count.  src: PDB 1.10.155
template <class T>
class BSTSmartPointerIntrusiveRefCount
{
public:
    static void Acquire(T* a_ptr)
    {
        _InterlockedIncrement(&a_ptr->uiRefCount);
    }
};

// The engine's intrusive smart pointer.  src: PDB 1.10.155
template <class T, template <class> class TAllocator>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& a_rhs)
    {
        pPtr = a_rhs.pPtr;
        if (a_rhs.pPtr != nullptr)
        {
            TAllocator<T>::Acquire(a_rhs.pPtr);
        }
        return *this;
    }

    T* pPtr;
};

// The engine's dynamic array: the allocator (element buffer, capacity) first, then the size.  src: PDB 1.10.155 (BSTArray<T, Allocator> : Allocator, BSTArrayBase)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t BSTArray_Add_2(const T& aValue);
};

// BSTArray<BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>,
// BSTArrayHeapAllocator>::Add: appends one element as uninitialized storage and copy-assigns the
// value into the new slot.  src: PDB 1.10.155
template <class T, class Allocator>
uint32_t BSTArray<T, Allocator>::BSTArray_Add_2(const T& aValue)
{
    unsigned int iAllocSize = this->capacity;
    BSTArrayAllocatorFunctor<Allocator> arFunctor(this);
    uint32_t result = this->AddUninitialized(arFunctor, iAllocSize, sizeof(T));
    if (result != UINT32_MAX)
    {
        T* pResult = (T*)this->data + result;
        if (pResult != nullptr)
        {
            *pResult = aValue;
        }
    }
    return result;
}

template class BSTArray<BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>;
}   // namespace f4m_14163c310

// @f4 0x14163c370
// BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::EntryDB<BShkbHkxDB   bstarray.inl:584
namespace f4m_14163c380 {
struct Owned {
    __forceinline Owned(Owned& other) {
        void* moved = other.object;
        other.object = 0;
        object = moved;
    }
    void* object;
};

struct OwnedArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_6(Owned& value);
};

// Moves value onto the end of the array.
uint32_t OwnedArray::BSTArray_Add_6(Owned& value) {
    uint32_t cap = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, cap, sizeof(Owned));
    if (index != 0xffffffff) {
        new (&static_cast<Owned*>(data)[index]) Owned(value);
    }
    return index;
}
}   // namespace f4m_14163c380

// @f4 0x14163c680
// BSTArray<BShkbAnimationGraph::DeferredMove,BSTArrayHeapAllocator>::AddN   bstarray.inl:714
namespace f4m_14163c690 {
// A 3x4 transform stored as three aligned rows.
struct __declspec(align(16)) Transform {
    __m128 rows[3];
};

typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> TransformAllocator;

// A growable array of transforms with room for the number of live elements.
struct TransformArray : BSTArrayHeapAllocator {
    uint32_t count;
};

bool BSTArrayBase_SetAllocSize(uint32_t* count, TransformAllocator* allocator, uint32_t capacity, uint32_t requested,
                   uint32_t elementSize);

// Appends copies of the transform, returning the index of the first one, or -1 when growing fails.
uint32_t BSTArray_AddN(TransformArray* array, const Transform* source, uint32_t copies)
{
    uint32_t firstIndex = array->count;
    TransformAllocator allocator(array);
    if (!BSTArrayBase_SetAllocSize(&array->count, &allocator, array->capacity, firstIndex + copies, sizeof(Transform)))
        return static_cast<uint32_t>(-1);

    Transform* destination = static_cast<Transform*>(array->data) + array->count;
    if (copies)
    {
        size_t remaining = copies;
        do
        {
            new (destination) Transform(*source);
            ++destination;
            --remaining;
        } while (remaining);
    }
    array->count += copies;
    return firstIndex;
}
}   // namespace f4m_14163c690

// @f4 0x14163c7c0
// BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo,BSTSmallArrayHeapAllocator<24> >::AddUninitialized   bstarray.inl:731
namespace f4m_14163c7d0 {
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
class Array : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_2();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_2()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace f4m_14163c7d0

// @f4 0x14163c800
// BSTArray<BShkbUtils::SavedLayerData,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14163c810 {
struct BShkbUtils_SavedLayerData;  // BShkbUtils::SavedLayerData
class ScrapHeap;

// BSTArray<BShkbUtils::SavedLayerData, BSScrapArrayAllocator>
struct BShkbUtils_SavedLayerDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BShkbUtils_SavedLayerDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BShkbUtils::SavedLayerData) */);
}
}   // namespace f4m_14163c810

// @f4 0x14163c840
// BSTArray<BShkbUtils::SavedLookAtModifierBoneData,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14163c850 {
struct BShkbUtils_SavedLookAtModifierBoneData;  // BShkbUtils::SavedLookAtModifierBoneData
class ScrapHeap;

// BSTArray<BShkbUtils::SavedLookAtModifierBoneData, BSScrapArrayAllocator>
struct BShkbUtils_SavedLookAtModifierBoneDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BShkbUtils_SavedLookAtModifierBoneDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 252  /* sizeof(BShkbUtils::SavedLookAtModifierBoneData) */);
}
}   // namespace f4m_14163c850

// @f4 0x14163c880
// BSTArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14163c890 {
struct BSTSmartPointerBShkbAnimationGraphBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBShkbAnimationGraphBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBShkbAnimationGraphBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_14163c890

// @f4 0x14163c8c0
// BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::EntryDB<BShkbHkxDB   bstarray.inl:731
namespace f4m_14163c8d0 {
struct BSResource_RHandleTypeBSResource_EntryBSAnimationDBDataBSResource_EntryDBTraitsBShkbHkxDB_DBTraitsBSResource_EntryDBBShkbHkxDB_DBTraits_CArgsBSResource_EntryDBBShkbHkxDB_DBTraits;  // BSResource::RHandleType<BSResource::Entry<BSAnimationDBData*,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>,BSResource::EntryDB<BShkbHkxDB::DBTraits>>

// BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData*,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>,BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTArrayHeapAllocator>
struct BSResource_RHandleTypeBSResource_EntryBSAnimationDBDataBSResource_EntryDBTraitsBShkbHkxDB_DBTraitsBSResource_EntryDBBShkbHkxDB_DBTraits_CArgsBSResource_EntryDBBShkbHkxDB_DBTraitsArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSResource_RHandleTypeBSResource_EntryBSAnimationDBDataBSResource_EntryDBTraitsBShkbHkxDB_DBTraitsBSResource_EntryDBBShkbHkxDB_DBTraits_CArgsBSResource_EntryDBBShkbHkxDB_DBTraitsArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSResource::RHandleType<BSResource::Entry<BSAnimationDBData*,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>,BSResource::EntryDB<BShkbHkxDB::DBTraits>>) */);
}
}   // namespace f4m_14163c8d0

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

// @f4 0x14163d1a0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::ClipGeneratorSaveData>,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_14163d1b0 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary300_14163d1b0(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x300) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x300);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_14163d1b0

// @f4 0x14163d210
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedDirectAtModifierData>,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_14163d220 {
struct Page
{
    unsigned char data[0x1200];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x1200 && page->next)
            where = page->next->data;
        return where;
    }

    Position* BSTObjectArena_Begin_2(Position* result) const;

    uint8_t unknown000[0x8];
    void* owner;
    uint8_t unknown010[0x8];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::BSTObjectArena_Begin_2(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace f4m_14163d220

// @f4 0x14163d280
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedLayerGeneratorData>,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_14163d290 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_Begin_3();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_Begin_3() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace f4m_14163d290

// @f4 0x14163d2f0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedLookAtModifierData>,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_14163d300 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundaryB00(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0xb00) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0xb00);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_14163d300

// @f4 0x14163d360
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData>,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_14163d370 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary300_14163d370(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x300) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x300);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_14163d370

// @f4 0x14163d3d0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedPoseMatchingGenData>,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_14163d3e0 {
struct StreamChunk
{
    uint8_t payload[1024];
    uint8_t* nextPayload;
};

struct StreamIterator
{
    uint8_t* position;
    StreamChunk* chunk;

    StreamIterator(uint8_t* position, StreamChunk* chunk) : position(position), chunk(chunk) {}
    StreamIterator(const StreamIterator& other) : position(other.position), chunk(other.chunk) {}
};

struct ChunkStream
{
    size_t length;
    StreamChunk* firstChunk;
    StreamChunk* lastChunk;
    StreamChunk* writeChunk;
    size_t capacity;
    uint8_t* readPosition;
    uint8_t* writePosition;

    StreamIterator BSTObjectArena_Begin_4() const;
};

inline uint8_t* NextReadablePosition(uint8_t* position, StreamChunk* chunk)
{
    if (chunk && position >= chunk->payload + sizeof(chunk->payload))
    {
        uint8_t* next = chunk->nextPayload;
        if (next)
            position = next;
    }
    return position;
}

StreamIterator ChunkStream::BSTObjectArena_Begin_4() const
{
    uint8_t* end = writePosition;
    uint8_t* position = readPosition;
    return end == position
        ? StreamIterator(NextReadablePosition(position, writeChunk), 0)
        : StreamIterator(firstChunk ? end : 0, firstChunk);
}
}   // namespace f4m_14163d3e0

// @f4 0x14163d440
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedStateMachineData>,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_14163d450 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary500(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x500) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x500);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_14163d450

// @f4 0x14163d4b0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedSyncClipGenData>,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_14163d4c0 {
struct _Page_14163d4c0 {
    uint64_t items[0x280];
    _Page_14163d4c0* next;
};

struct _Iter_14163d4c0 {
    uint64_t* cur;
    _Page_14163d4c0* page;
    _Iter_14163d4c0(uint64_t* c, _Page_14163d4c0* p) : cur(c), page(p) {}
};

struct _ChunkQ_14163d4c0 {
    uint64_t alloc;
    _Page_14163d4c0* head;
    _Page_14163d4c0** tailNext;
    _Page_14163d4c0* tail;
    _Page_14163d4c0* freeList;
    uint64_t* tailEnd;
    uint64_t* headPtr;

    uint64_t* EndPtr() const {
        uint64_t* e = tailEnd;
        if (tail && e >= tail->items + 0x280 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _Iter_14163d4c0 Begin_14163d4c0() const;
};

// Returns the start iterator of a chunked pointer queue, stepping across full pages.
// src: reasoned name
_Iter_14163d4c0 _ChunkQ_14163d4c0::Begin_14163d4c0() const {
    return (headPtr == tailEnd)
        ? _Iter_14163d4c0(EndPtr(), NULL)
        : _Iter_14163d4c0(head ? headPtr : NULL, head);
}
}   // namespace f4m_14163d4c0

// @f4 0x14163d520
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedTweenerModifierData>,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_14163d530 {
struct Page_14163d530
{
    uint8_t unk000[0xE00];
    void**  overflow; // 0xE00
};

struct Position_14163d530
{
    Position_14163d530(void** item, void* owner) : item(item), owner(owner) {}

    void** item;  // 0x00
    void*  owner; // 0x08
};

struct Container_14163d530
{
    Position_14163d530 BSTObjectArena_Begin_5();
    void** Start()
    {
        void** item = first;
        if (page && item >= reinterpret_cast<void**>(&page->overflow) && page->overflow)
        {
            item = page->overflow;
        }
        return item;
    }

    uint64_t        unk00;
    void*           owner;  // 0x08
    uint64_t        unk10;
    Page_14163d530* page;   // 0x18
    uint64_t        unk20;
    void**          first;  // 0x28
    void**          last;   // 0x30
};

// Returns the position after the last item; for an empty container that is the start of the storage in use.
Position_14163d530 Container_14163d530::BSTObjectArena_Begin_5()
{
    return last == first ? Position_14163d530(Start(), NULL) : Position_14163d530(owner ? last : NULL, owner);
}
}   // namespace f4m_14163d530

// @f4 0x14163d6e0
// BSTObjectArena<BShkbUtils::SavedActiveTransitionInfo,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_14163d6f0 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary900(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x900) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x900);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_14163d6f0

// @f4 0x14163d750
// BSTObjectArena<BShkbUtils::SavedIntervalTransitionInfo,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_14163d760 {
struct Entry;
struct EntryPage
{
    unsigned char payload[0x300];
    Entry* next;
};

struct EntryIterator
{
    Entry* entry;
    const void* owner;

    EntryIterator(Entry* current, const void* container)
        : entry(current), owner(container)
    {}
};

struct EntryRange
{
    void* pagePool;
    const void* owner;
    EntryPage* firstPage;
    EntryPage* lastPage;
    Entry* firstEntry;
    Entry* boundary;
    Entry* current;
};

inline Entry* NormalizeBoundary(Entry* entry, const EntryPage* page)
{
    if (page && entry >= static_cast<const void*>(&page->next))
    {
        Entry* continuation = page->next;
        if (continuation)
            entry = continuation;
    }
    return entry;
}

struct EntryCursor
{
    EntryRange range;

    EntryIterator BSTObjectArena_Begin_9() const;
};

EntryIterator EntryCursor::BSTObjectArena_Begin_9() const
{
    Entry* current = range.current;
    Entry* boundary = range.boundary;
    return current == boundary
        ? EntryIterator(NormalizeBoundary(boundary, range.lastPage), 0)
        : EntryIterator(range.owner ? current : 0, range.owner);
}
}   // namespace f4m_14163d760

// @f4 0x14163d7c0
// BSTObjectArena<BShkbUtils::SavedLayerData,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_14163d7d0 {
struct ChunkOwner;

// A 0x200-byte chunk followed by the link to the next chunk.
struct Chunk
{
    uint8_t bytes[0x200];
    uint8_t* next;  // 0x200
};

// Position in a chunked buffer: the byte pointer and the owner it walks.
struct ChunkPosition
{
    uint8_t* pointer;
    ChunkOwner* owner;  // 0x08

    ChunkPosition(uint8_t* p, ChunkOwner* o) : pointer(p), owner(o) {}
};

// Reader over a chunked buffer.
struct ChunkReader
{
    void* vtable;
    ChunkOwner* owner;  // 0x08
    uint8_t pad10[8];
    Chunk* chunk;       // 0x18
    uint8_t pad20[8];
    uint8_t* cursor;    // 0x28
    uint8_t* end;       // 0x30

    // The cursor, moved on to the next chunk when it sits at the end of a full one.
    uint8_t* ReadPointer() const
    {
        uint8_t* pointer = cursor;
        if (chunk && pointer >= reinterpret_cast<uint8_t*>(&chunk->next) && chunk->next)
            pointer = chunk->next;
        return pointer;
    }

    ChunkPosition BSTObjectArena_Begin_10() const;
};

// Current read position: at the end of a full chunk it moves on to the next chunk.
ChunkPosition ChunkReader::BSTObjectArena_Begin_10() const
{
    return end == cursor ? ChunkPosition(ReadPointer(), 0) : ChunkPosition(owner ? end : 0, owner);
}
}   // namespace f4m_14163d7d0

// @f4 0x14163d870
// BSTArray<BSTEventSink<BSMovementDataChangedEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14163d880 {
struct BSTEventSinkBSMovementDataChangedEvent;  // BSTEventSink<BSMovementDataChangedEvent>

// BSTArray<BSTEventSink<BSMovementDataChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMovementDataChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSMovementDataChangedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14163d880

// @f4 0x14163d8a0
// BSTArray<BSTEventSink<BSSubGraphActivationUpdate> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14163d8b0 {
struct BSTEventSinkBSSubGraphActivationUpdate;  // BSTEventSink<BSSubGraphActivationUpdate>

// BSTArray<BSTEventSink<BSSubGraphActivationUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSubGraphActivationUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSSubGraphActivationUpdatePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14163d8b0

// @f4 0x14163d8d0
// BSTArray<BSTEventSink<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14163d8e0 {
struct BSTEventSinkBSTransformDeltaEvent;  // BSTEventSink<BSTransformDeltaEvent>

// BSTArray<BSTEventSink<BSTransformDeltaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTransformDeltaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTransformDeltaEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14163d8e0

// @f4 0x14163d930
// BSTArray<BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>,BSTSmallArrayHeapAllocator<24> >::Clear   bstarray.inl:1188
namespace f4m_14163d940 {
// BSTArray_Clear_2: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_14163d940 {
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

struct SmallArray_14163d940 {
    void BSTArray_Clear_2(bool a_freeMemory);

    SmallArrayAllocator_14163d940 allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray_14163d940::BSTArray_Clear_2(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_14163d940

// @f4 0x14163d9a0
// BSTArray<BShkbAnimationGraph::DeferredMove,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14163d9b0 {
struct BShkbAnimationGraph_DeferredMove;  // BShkbAnimationGraph::DeferredMove

// BSTArray<BShkbAnimationGraph::DeferredMove, BSTArrayHeapAllocator>
struct BShkbAnimationGraph_DeferredMoveArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BShkbAnimationGraph_DeferredMoveArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14163d9b0

// @f4 0x14163d9d0
// BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo,BSTSmallArrayHeapAllocator<24> >::Clear   bstarray.inl:1188
namespace f4m_14163d9e0 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();
    const char* data;
};

struct Elem_14163d9e0
{
    uint64_t pad00;
    BSFixedString_FUN_141b41e60 name;
    uint64_t pad10;
};

struct SmallArray_14163d9e0
{
    uint32_t flags;
    uint32_t pad04;
    Elem_14163d9e0* storage;
    char pad10[0x20 - 0x10];
    uint32_t size;

    void BSTSmallArrayHeapAllocatorCore_Deallocate() throw();
    void BSTArray_Clear_3(bool freeMemory) throw();
};

void SmallArray_14163d9e0::BSTArray_Clear_3(bool freeMemory) throw()
{
    uint32_t local = flags >> 31;
    Elem_14163d9e0* first = local ? (Elem_14163d9e0*)&storage : storage;
    if (first)
    {
        uint32_t count = size;
        Elem_14163d9e0* it = local ? (Elem_14163d9e0*)&storage : storage;
        for (uint32_t i = 0; i < count; ++i)
            it[i].name.~BSFixedString_FUN_141b41e60();
        if (freeMemory)
            BSTSmallArrayHeapAllocatorCore_Deallocate();
        size = 0;
    }
}
}   // namespace f4m_14163d9e0

// @f4 0x14163da60
// BSTArray<BShkbUtils::SavedActiveTransitionInfo,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14163da70 {
void BSFixedString_dtor(uint64_t);
void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_Clear_4(int64_t argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  
  if (*(int64_t *)(argument1 + 8) != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value1 = *(int64_t *)(argument1 + 8) + 0x28;
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedString_dtor((uint64_t)(value1));
        BSFixedString_dtor((uint64_t)(value1 + -0x10));
        BSFixedString_dtor((uint64_t)(value1 + -0x20));
        value1 = value1 + 0x48;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      BSScrapArrayAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  return;
}
}   // namespace f4m_14163da70

// @f4 0x14163daf0
// BSTArray<BShkbUtils::SavedIntervalTransitionInfo,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14163db00 {
void BSFixedString_dtor(uint64_t);
void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_Clear_5(int64_t argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *(int64_t *)(argument1 + 8);
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedString_dtor((uint64_t)(value1));
        value1 = value1 + 0x18;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      BSScrapArrayAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  return;
}
}   // namespace f4m_14163db00

// @f4 0x14163db70
// BSTArray<BShkbUtils::SavedLayerData,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14163db80 {
struct ScrapHeap;

struct FixedString
{
    const char* text;
};

struct NamedEntry
{
    FixedString name;
    void* value;
};

struct NamedEntryArray;
void BSFixedString_dtor(FixedString* string);
void BSScrapArrayAllocator_Deallocate(NamedEntryArray* array);

struct NamedEntryArray
{
    ScrapHeap* heap;
    NamedEntry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    void BSTArray_Clear_6(bool releaseStorage);
};

void NamedEntryArray::BSTArray_Clear_6(bool releaseStorage)
{
    NamedEntry* entry = entries;
    if (entry)
    {
        const uint32_t entryCount = count;
        if (entryCount)
        {
            size_t remaining = entryCount;
            do
            {
                BSFixedString_dtor(&entry->name);
                ++entry;
            } while (--remaining);
        }
        if (releaseStorage)
            BSScrapArrayAllocator_Deallocate(this);
        count = 0;
    }
}
}   // namespace f4m_14163db80

// @f4 0x14163dbe0
// BSTArray<BShkbUtils::SavedLookAtModifierBoneData,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14163dbf0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_7(bool enable);
};

void NiCamera::BSTArray_Clear_7(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14163dbf0

// @f4 0x14163dc10
// BSTArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14163dc20 {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_Clear_8(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_14163dc20

// @f4 0x14163e080
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::ClipGeneratorSaveData>,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_14163e090 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item_14163e090 {
    uint64_t a;
    uint64_t b;
    uint64_t pad10;

    ~Item_14163e090() {
        BSFixedString_dtor(&b);
        BSFixedString_dtor(&a);
    }
};

struct Page_14163e090 {
    Item_14163e090 items[32];
    Page_14163e090* next;
};

struct ChunkQueue_14163e090 {
    uint64_t unk00;
    Page_14163e090* head;
    Page_14163e090** tailNext;
    Page_14163e090* tail;
    Page_14163e090* freeList;
    Item_14163e090* headPtr;
    Item_14163e090* curItem;
    uint32_t count;

    void PopFrontPage(Page_14163e090* cur, Page_14163e090* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys queued string pairs and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue_14163e090::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_14163e090();
        Page_14163e090* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_14163e090* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_14163e090

// @f4 0x14163e1e0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedDirectAtModifierData>,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_14163e1f0 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item_14163e1f0 {
    void* str;
    uint8_t unk08[0x88];

    ~Item_14163e1f0() {
        BSFixedString_dtor(this);
    }
};

struct Page_14163e1f0 {
    Item_14163e1f0 items[32];
    Page_14163e1f0* next;
};

struct ChunkQueue_14163e1f0 {
    uint64_t unk00;
    Page_14163e1f0* head;
    Page_14163e1f0** tailNext;
    Page_14163e1f0* tail;
    Page_14163e1f0* freeList;
    Item_14163e1f0* headPtr;
    Item_14163e1f0* curItem;
    uint32_t count;

    void PopFrontPage(Page_14163e1f0* cur, Page_14163e1f0* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining 144-byte items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_14163e1f0::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_14163e1f0();
        Page_14163e1f0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_14163e1f0* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_14163e1f0

// @f4 0x14163e330
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedLayerGeneratorData>,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_14163e340 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item_14163e340 {
    void* str;
    uint64_t unk08;

    ~Item_14163e340() {
        BSFixedString_dtor(this);
    }
};

struct Page_14163e340 {
    Item_14163e340 items[32];
    Page_14163e340* next;
};

struct ChunkQueue_14163e340 {
    uint64_t unk00;
    Page_14163e340* head;
    Page_14163e340** tailNext;
    Page_14163e340* tail;
    Page_14163e340* freeList;
    Item_14163e340* headPtr;
    Item_14163e340* curItem;
    uint32_t count;

    void PopFrontPage(Page_14163e340* cur, Page_14163e340* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining 16-byte items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_14163e340::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_14163e340();
        Page_14163e340* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_14163e340* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_14163e340

// @f4 0x14163e480
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedLookAtModifierData>,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_14163e490 {
// BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedLookAtModifierData>,
//                BSTObjectArenaScrapAlloc, 32>  // src: PDB 1.10.155

struct BSTObjectArenaScrapAlloc
{
    void* pScrapHeap;
    void BSTObjectArenaScrapAlloc_Deallocate(void* pPage);
};

struct BSTObjectArena : public BSTObjectArenaScrapAlloc
{
    struct Page
    {
        char cBuffer[0xB00];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    void Clear(bool abFreeMemory);
};

void BSTObjectArena_ClearFront(BSTObjectArena* pArena, bool abFreeMemory);

// Drops the live elements, then walks the used pages and the free list,
// returning the pages to the free list or to the scrap allocator.
void BSTObjectArena::Clear(bool abFreeMemory)
{
    while (this->Size != 0)
        BSTObjectArena_ClearFront(this, abFreeMemory);

    while (this->pHead != nullptr)
    {
        Page* next = this->pHead->pNext;
        if (this->pHead == this->pCurr)
        {
            this->pCurrAddPos = nullptr;
            this->pCurrHeadPos = nullptr;
            this->ppTail = &this->pHead;
            this->pCurr = nullptr;
        }
        else
        {
            this->pCurrHeadPos = (char*)next;
        }
        if (abFreeMemory)
        {
            this->BSTObjectArenaScrapAlloc_Deallocate(this->pHead);
        }
        else
        {
            this->pHead->pNext = this->pAvail;
            this->pAvail = this->pHead;
        }
        this->pHead = next;
    }

    this->pCurr = nullptr;
    this->pCurrAddPos = nullptr;
    this->pCurrHeadPos = nullptr;
    this->ppTail = &this->pHead;

    if (abFreeMemory && this->pAvail != nullptr)
    {
        do
        {
            Page* pNext = this->pAvail->pNext;
            this->BSTObjectArenaScrapAlloc_Deallocate(this->pAvail);
            this->pAvail = pNext;
        } while (this->pAvail != nullptr);
    }
}
}   // namespace f4m_14163e490

// @f4 0x14163e580
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData>,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_14163e590 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct FixedStr_14163e590 { void* s; ~FixedStr_14163e590() { BSFixedString_dtor(this); } };
struct Item_14163e590 { FixedStr_14163e590 a; FixedStr_14163e590 b; uint8_t pad[8]; };
struct Page_14163e590 { Item_14163e590 items[32]; Page_14163e590* next; };
struct ChunkQueue_14163e590 {
    uint64_t unk00; Page_14163e590* head; Page_14163e590** tailNext; Page_14163e590* tail;
    Page_14163e590* freeList; Item_14163e590* headPtr; Item_14163e590* curItem; uint32_t count;
    void PopFront(bool freePages) {
        Page_14163e590* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        if (freePages) { BSTObjectArenaScrapAlloc_Deallocate(this, head); }
        else { head->next = freeList; freeList = head; }
        head = next;
    }
    void Clear(bool freePages);
};

// Destroys remaining string-pair items and recycles or frees active pages.
// src: reasoned name
void ChunkQueue_14163e590::Clear(bool freePages) {
    while (count != 0) { curItem->~Item_14163e590(); ++curItem; if (curItem >= &head->items[32]) PopFront(freePages); --count; }
    while (head != NULL) { PopFront(freePages); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    if (freePages) {
        while (freeList != NULL) { Page_14163e590* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    }
}
}   // namespace f4m_14163e590

// @f4 0x14163e6e0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedPoseMatchingGenData>,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_14163e6f0 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item_14163e6f0 {
    uint64_t str[2];
    uint64_t pad10[2];
    ~Item_14163e6f0() {
        BSFixedString_dtor(this);
    }
};

struct Page_14163e6f0 {
    Item_14163e6f0 items[32];
    Page_14163e6f0* next;
};

struct ChunkQueue_14163e6f0 {
    uint64_t unk00;
    Page_14163e6f0* head;
    Page_14163e6f0** tailNext;
    Page_14163e6f0* tail;
    Page_14163e6f0* freeList;
    Item_14163e6f0* headPtr;
    Item_14163e6f0* curItem;
    uint32_t count;

    void PopFrontPage(Page_14163e6f0* cur, Page_14163e6f0* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys queued 32-byte string entries and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue_14163e6f0::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_14163e6f0();
        Page_14163e6f0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_14163e6f0* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_14163e6f0

// @f4 0x14163e830
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedStateMachineData>,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_14163e840 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item_14163e840 {
    uint64_t a;
    uint64_t b;
    uint8_t pad10[0x18];

    ~Item_14163e840() {
        BSFixedString_dtor(&b);
        BSFixedString_dtor(&a);
    }
};

struct Page_14163e840 {
    Item_14163e840 items[32];
    Page_14163e840* next;
};

struct ChunkQueue_14163e840 {
    uint64_t unk00;
    Page_14163e840* head;
    Page_14163e840** tailNext;
    Page_14163e840* tail;
    Page_14163e840* freeList;
    Item_14163e840* headPtr;
    Item_14163e840* curItem;
    uint32_t count;

    void PopFrontPage(Page_14163e840* cur, Page_14163e840* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys queued 40-byte string pairs and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue_14163e840::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_14163e840();
        Page_14163e840* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_14163e840* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_14163e840

// @f4 0x14163e990
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedSyncClipGenData>,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_14163e9a0 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item_14163e9a0 {
    void* str;
    uint8_t unk08[0x98];

    ~Item_14163e9a0() {
        BSFixedString_dtor(this);
    }
};

struct Page_14163e9a0 {
    Item_14163e9a0 items[32];
    Page_14163e9a0* next;
};

struct ChunkQueue_14163e9a0 {
    uint64_t unk00;
    Page_14163e9a0* head;
    Page_14163e9a0** tailNext;
    Page_14163e9a0* tail;
    Page_14163e9a0* freeList;
    Item_14163e9a0* headPtr;
    Item_14163e9a0* curItem;
    uint32_t count;

    void PopFrontPage(Page_14163e9a0* cur, Page_14163e9a0* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining 160-byte items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_14163e9a0::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_14163e9a0();
        Page_14163e9a0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_14163e9a0* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_14163e9a0

// @f4 0x14163eae0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedTweenerModifierData>,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_14163eaf0 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item_14163eaf0 {
    void* str;
    uint8_t unk08[0x68];

    ~Item_14163eaf0() {
        BSFixedString_dtor(this);
    }
};

struct Page_14163eaf0 {
    Item_14163eaf0 items[32];
    Page_14163eaf0* next;
};

struct ChunkQueue_14163eaf0 {
    uint64_t unk00;
    Page_14163eaf0* head;
    Page_14163eaf0** tailNext;
    Page_14163eaf0* tail;
    Page_14163eaf0* freeList;
    Item_14163eaf0* headPtr;
    Item_14163eaf0* curItem;
    uint32_t count;

    void PopFrontPage(Page_14163eaf0* cur, Page_14163eaf0* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining 112-byte items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_14163eaf0::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_14163eaf0();
        Page_14163eaf0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_14163eaf0* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_14163eaf0

// @f4 0x14163f1e0
// BSTObjectArena<BShkbUtils::SavedIntervalTransitionInfo,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_14163f1f0 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct FixedStr_14163f1f0 { void* s; ~FixedStr_14163f1f0() { BSFixedString_dtor(this); } };
struct Item_14163f1f0 { FixedStr_14163f1f0 a; FixedStr_14163f1f0 b; uint8_t pad[8]; };
struct Page_14163f1f0 { Item_14163f1f0 items[32]; Page_14163f1f0* next; };
struct ChunkQueue_14163f1f0 {
    uint64_t unk00; Page_14163f1f0* head; Page_14163f1f0** tailNext; Page_14163f1f0* tail;
    Page_14163f1f0* freeList; Item_14163f1f0* headPtr; Item_14163f1f0* curItem; uint32_t count;
    void PopFront(bool freePages) {
        Page_14163f1f0* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        if (freePages) { BSTObjectArenaScrapAlloc_Deallocate(this, head); }
        else { head->next = freeList; freeList = head; }
        head = next;
    }
    void Clear(bool freePages);
};

// Destroys remaining string-pair items and recycles or frees active pages.
// src: reasoned name
void ChunkQueue_14163f1f0::Clear(bool freePages) {
    while (count != 0) { curItem->~Item_14163f1f0(); ++curItem; if (curItem >= &head->items[32]) PopFront(freePages); --count; }
    while (head != NULL) { PopFront(freePages); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    if (freePages) {
        while (freeList != NULL) { Page_14163f1f0* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    }
}
}   // namespace f4m_14163f1f0

// @f4 0x14163f340
// BSTObjectArena<BShkbUtils::SavedLayerData,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_14163f350 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item_14163f350 {
    uint64_t a;
    uint64_t b;
    ~Item_14163f350() {
        BSFixedString_dtor(this);
    }
};

struct Page_14163f350 {
    Item_14163f350 items[32];
    Page_14163f350* next;
};

struct ChunkQueue_14163f350 {
    uint64_t unk00;
    Page_14163f350* head;
    Page_14163f350** tailNext;
    Page_14163f350* tail;
    Page_14163f350* freeList;
    Item_14163f350* headPtr;
    Item_14163f350* curItem;
    uint32_t count;

    void PopFrontPage(Page_14163f350* cur, Page_14163f350* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys queued string items and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue_14163f350::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_14163f350();
        Page_14163f350* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_14163f350* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_14163f350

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

// @f4 0x14163f570
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::ClipGeneratorSaveData>,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_14163f580 {
struct Slot {
    void* field_0;
    void* field_8;
    void* field_10;
};

struct Pool {
    void* field_0;
    Slot* begin;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    Slot* cursor;
    int count;
};

void BSFixedString_dtor(void* object);
void BSTObjectArena_RemoveHeadPage_2(Pool* pool, bool flag);

void BSTObjectArena_ClearFront_3(Pool* pool, bool flag) {
    Slot* slot = pool->cursor;
    BSFixedString_dtor(&slot->field_8);
    BSFixedString_dtor(slot);
    pool->cursor++;
    if (pool->cursor >= pool->begin + 32) {
        BSTObjectArena_RemoveHeadPage_2(pool, flag);
    }
    --pool->count;
}
}   // namespace f4m_14163f580

// @f4 0x14163f5d0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedDirectAtModifierData>,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_14163f5e0 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();

    const char* data;
};

struct Element_14163f5e0
{
    BSFixedString_FUN_141b41e60 name;
    char pad[0x88];
};

class Pool_14163f5e0
{
public:
    void BSTObjectArena_ClearFront_4(uint8_t flag);

    char pad00[8];
    char* base;                         // 0x08
    char pad10[0x20];
    Element_14163f5e0* current;         // 0x30
    uint32_t count;                     // 0x38
};

void BSTObjectArena_RemoveHeadPage_3(Pool_14163f5e0* pool, uint8_t flag);

void Pool_14163f5e0::BSTObjectArena_ClearFront_4(uint8_t flag)
{
    current->name.~BSFixedString_FUN_141b41e60();
    ++current;
    if ((char*)current >= base + 0x1200)
        BSTObjectArena_RemoveHeadPage_3(this, flag);
    --count;
}
}   // namespace f4m_14163f5e0

// @f4 0x14163f620
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedLayerGeneratorData>,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_14163f630 {
struct BSFixedString
{
    uint8_t unknown000[0x10];
    ~BSFixedString();
};

struct Object
{
    uint8_t unknown000[0x8];
    BSFixedString* strings;
    uint8_t unknown010[0x20];
    BSFixedString* cursor;
    uint32_t count;
};

void BSTObjectArena_RemoveHeadPage_4(Object* object, bool flag);

void BSTObjectArena_ClearFront_5(Object* object, bool flag)
{
    object->cursor->~BSFixedString();
    ++object->cursor;
    if (object->cursor >= object->strings + 32)
        BSTObjectArena_RemoveHeadPage_4(object, flag);
    --object->count;
}
}   // namespace f4m_14163f630

// @f4 0x14163f670
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedLookAtModifierData>,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_14163f680 {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

void BSTArrayBase_dtor(BSTArrayBase*) throw();

struct ScrapArray_14163f680 : BSScrapArrayAllocator {
    BSTArrayBase base;                 // 0x18

    void Clear() throw()
    {
        if (data) {
            Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};

struct Entry_14163f680 {
    BSFixedString name;                // 0x00
    uint8_t pad08[0x10];
    ScrapArray_14163f680 first;        // 0x18
    ScrapArray_14163f680 second;       // 0x38

    void Destroy() throw()
    {
        second.Clear();
        first.Clear();
        name.~BSFixedString();
    }
};

struct Pool_14163f680 {
    uint8_t pad00[8];
    uint8_t* block;                    // 0x08
    uint8_t pad10[0x20];
    Entry_14163f680* head;             // 0x30
    int32_t count;                     // 0x38

    void BSTObjectArena_ClearFront(bool freeMemory);
};

void BSTObjectArena_RemoveHeadPage_5(Pool_14163f680* pool, bool freeMemory) throw();

void Pool_14163f680::BSTObjectArena_ClearFront(bool freeMemory)
{
    head->Destroy();
    head = (Entry_14163f680*)((uint8_t*)head + sizeof(Entry_14163f680));
    if ((uint8_t*)head >= block + 0xb00)
        BSTObjectArena_RemoveHeadPage_5(this, freeMemory);
    --count;
}
}   // namespace f4m_14163f680

// @f4 0x14163f710
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData>,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_14163f720 {
struct Slot {
    void* field_0;
    void* field_8;
    void* field_10;
};

struct Pool {
    void* field_0;
    Slot* begin;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    Slot* cursor;
    int count;
};

void BSFixedString_dtor(void* object);
void BSTObjectArena_RemoveHeadPage_6(Pool* pool, bool flag);

void BSTObjectArena_ClearFront_6(Pool* pool, bool flag) {
    Slot* slot = pool->cursor;
    BSFixedString_dtor(&slot->field_8);
    BSFixedString_dtor(slot);
    pool->cursor++;
    if (pool->cursor >= pool->begin + 32) {
        BSTObjectArena_RemoveHeadPage_6(pool, flag);
    }
    --pool->count;
}
}   // namespace f4m_14163f720

// @f4 0x14163f770
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedPoseMatchingGenData>,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_14163f780 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTObjectArena_RemoveHeadPage_7(void* self, uint8_t flag);

struct Cls_14163f780 {
    uint8_t unk00[8];
    void* unk08;
    uint8_t unk10[0x20];
    void* unk30;
    int32_t unk38;
};

extern "C" void BSTObjectArena_ClearFront_7(Cls_14163f780* self, uint8_t flag)
{
    BSFixedString_dtor(self->unk30);
    void* rax = self->unk08;
    self->unk30 = static_cast<uint8_t*>(self->unk30) + 0x20;
    rax = static_cast<uint8_t*>(rax) + 0x400;
    if (self->unk30 >= rax) {
        BSTObjectArena_RemoveHeadPage_7(self, flag);
    }
    --self->unk38;
}
}   // namespace f4m_14163f780

// @f4 0x14163f7c0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedStateMachineData>,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_14163f7d0 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTObjectArena_RemoveHeadPage_8(void* self, uint8_t flag);

struct Cls_14163f7d0 {
    uint8_t unk00[8];
    uint64_t unk08;
    uint8_t unk10[0x20];
    uint64_t unk30;
    uint32_t unk38;
};

extern "C" void BSTObjectArena_ClearFront_8(Cls_14163f7d0* self, uint8_t flag)
{
    uint64_t rbx = self->unk30;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(rbx) + 8);
    BSFixedString_dtor(reinterpret_cast<void*>(rbx));
    uint64_t rax = self->unk08 + 0x500;
    self->unk30 += 0x28;
    if (self->unk30 >= rax) {
        BSTObjectArena_RemoveHeadPage_8(self, flag);
    }
    --self->unk38;
}
}   // namespace f4m_14163f7d0

// @f4 0x14163f820
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedSyncClipGenData>,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_14163f830 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTObjectArena_RemoveHeadPage_9(void* self, uint8_t flag);

struct Cls_14163f830 {
    uint8_t unk00[8];
    uint64_t unk08;
    uint8_t unk10[0x20];
    uint64_t unk30;
    uint32_t unk38;
};

extern "C" void BSTObjectArena_ClearFront_9(Cls_14163f830* self, uint8_t flag)
{
    BSFixedString_dtor(reinterpret_cast<void*>(self->unk30));
    uint64_t limit = self->unk08 + 0x1400;
    self->unk30 += 0xa0;
    if (self->unk30 >= limit) {
        BSTObjectArena_RemoveHeadPage_9(self, flag);
    }
    --self->unk38;
}
}   // namespace f4m_14163f830

// @f4 0x14163f870
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedTweenerModifierData>,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_14163f880 {
// Destroys one BSFixedString in place.
void BSFixedString_dtor(void* a_item);
// Drops the arena's head page, recycling or freeing it.
void BSTObjectArena_RemoveHeadPage_10(void* a_arena, bool a_freeMemory);

// Arena of BSTTuple<BSFixedString, SavedTweenerModifierData>, 32 items per page
//   // src: PDB 1.10.155
namespace saved
{
	// One page: 32 items followed by the link to the next page.
	struct Page
	{
		unsigned char items[0x70 * 32];  // 0x000
		Page* next;                      // 0xE00
	};

	struct Arena
	{
		void* scrapHeap;   // 0x00
		Page* head;        // 0x08
		Page** headLink;   // 0x10
		Page* tail;        // 0x18
		Page* freeList;    // 0x20
		unsigned char* end;  // 0x28
		unsigned char* begin; // 0x30
		uint32_t size;     // 0x38
	};
}

// Arena<...>::ClearFront(bool)  // src: PDB 1.10.155
void BSTObjectArena_ClearFront_10(saved::Arena* a_arena, bool a_freeMemory)
{
	BSFixedString_dtor(a_arena->begin);
	saved::Page* head = a_arena->head;
	a_arena->begin += 0x70;
	if (a_arena->begin >= reinterpret_cast<unsigned char*>(&head->next))
		BSTObjectArena_RemoveHeadPage_10(a_arena, a_freeMemory);
	--a_arena->size;
}
}   // namespace f4m_14163f880

// @f4 0x14163fa00
// BSTObjectArena<BShkbUtils::SavedActiveTransitionInfo,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_14163fa10 {
uint64_t BSFixedString_dtor(uint64_t);
uint64_t BSTObjectArena_RemoveHeadPage_14(uint64_t, uint32_t);

void BSTObjectArena_ClearFront_14(uint64_t arg1, uint8_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    BSFixedString_dtor(value1 + 0x30);
    BSFixedString_dtor(value1 + 0x28);
    BSFixedString_dtor(value1 + 0x18);
    BSFixedString_dtor(value1 + 0x8);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x30) + 0x48);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value8 < (value6 + 0x900))) {
        BSTObjectArena_RemoveHeadPage_14(arg1, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(arg2))));
        *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) - 1);
        return;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) - 1);
    return;
}
}   // namespace f4m_14163fa10

// @f4 0x14163fa80
// BSTObjectArena<BShkbUtils::SavedIntervalTransitionInfo,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_14163fa90 {
struct Slot {
    void* field_0;
    void* field_8;
    void* field_10;
};

struct Pool {
    void* field_0;
    Slot* begin;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    Slot* cursor;
    int count;
};

void BSFixedString_dtor(void* object);
void BSTObjectArena_RemoveHeadPage_15(Pool* pool, bool flag);

void BSTObjectArena_ClearFront_15(Pool* pool, bool flag) {
    Slot* slot = pool->cursor;
    BSFixedString_dtor(&slot->field_8);
    BSFixedString_dtor(slot);
    pool->cursor++;
    if (pool->cursor >= pool->begin + 32) {
        BSTObjectArena_RemoveHeadPage_15(pool, flag);
    }
    --pool->count;
}
}   // namespace f4m_14163fa90

// @f4 0x14163fae0
// BSTObjectArena<BShkbUtils::SavedLayerData,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_14163faf0 {
struct BSFixedString
{
    uint8_t unknown000[0x10];
    ~BSFixedString();
};

struct Object
{
    uint8_t unknown000[0x8];
    BSFixedString* strings;
    uint8_t unknown010[0x20];
    BSFixedString* cursor;
    uint32_t count;
};

void BSTObjectArena_RemoveHeadPage_16(Object* object, bool flag);

void BSTObjectArena_ClearFront_16(Object* object, bool flag)
{
    object->cursor->~BSFixedString();
    ++object->cursor;
    if (object->cursor >= object->strings + 32)
        BSTObjectArena_RemoveHeadPage_16(object, flag);
    --object->count;
}
}   // namespace f4m_14163faf0

// @f4 0x14163fbf0
// BSTArray<BShkbUtils::SavedActiveTransitionInfo,BSScrapArrayAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_14163fc00 {
struct Record_14163fc00
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
    uint64_t unk30;                  
    int32_t unk38;                   
    int32_t unk3c;                   
    int16_t unk40;                   
    uint16_t unk42;                  
    int16_t unk44;                   
    int16_t unk46;                   
};

struct Table_14163fc00
{
    void* unk00;                     
    Record_14163fc00* records;       
};

void SubgraphIdentifier_ctor(uint64_t* value);
void BSFixedString_ctor_2(void*);

void BSTArray_ConstructDefaultItems_2(Table_14163fc00* table, uint32_t index, uint32_t count)
{
    Record_14163fc00* record = table->records + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (record != 0)
        {
            SubgraphIdentifier_ctor(&record->unk00);
            BSFixedString_ctor_2((void*)&record->unk08);
            SubgraphIdentifier_ctor(&record->unk10);
            BSFixedString_ctor_2((void*)&record->unk18);
            SubgraphIdentifier_ctor(&record->unk20);
            BSFixedString_ctor_2((void*)&record->unk28);
            BSFixedString_ctor_2((void*)&record->unk30);
            record->unk38 = -1;
            record->unk3c = 0;
            record->unk40 = -1;
            record->unk42 = 0xffff;
            record->unk44 = -1;
            record->unk46 = 0;
        }
        ++record;
    }
}
}   // namespace f4m_14163fc00

// @f4 0x14163fcb0
// BSTArray<BShkbUtils::SavedIntervalTransitionInfo,BSScrapArrayAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_14163fcc0 {
void BSFixedString_ctor_2(void* object);

struct Pair_14163fcc0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct PairArray_14163fcc0
{
    uint64_t unk00;
    Pair_14163fcc0* data;
};

void BSTArray_ConstructDefaultItems_3(PairArray_14163fcc0* array, uint32_t start, uint32_t count)
{
    Pair_14163fcc0* pair = &array->data[start];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (pair != 0)
        {
            BSFixedString_ctor_2(pair);
            BSFixedString_ctor_2(&pair->unk08);
        }
        ++pair;
    }
}
}   // namespace f4m_14163fcc0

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

// @f4 0x14163ffc0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::ClipGeneratorSaveData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:209
namespace f4m_14163ffd0 {
class BSFixedString { public: BSFixedString(const BSFixedString& o) throw(); void* pData; };
namespace BShkbUtils { struct ClipGeneratorSaveData { BSFixedString Name; int Value; }; }
struct BSTScatterTableEntry
{
    BSFixedString key;
    BShkbUtils::ClipGeneratorSaveData value;
    BSTScatterTableEntry* pNext;
    BSTScatterTableEntry(const BSFixedString& k, const BShkbUtils::ClipGeneratorSaveData& v, BSTScatterTableEntry* n) : key(k), value(v), pNext(n) {}
};
struct Kernel
{
    static void BSTScatterTableKernel_ConstructEntry_3(BSTScatterTableEntry* apEntry, BSTScatterTableEntry* apNext, const BSFixedString& aKey, const BShkbUtils::ClipGeneratorSaveData& aValue);
};
// src: PC_PDB_2019 0x14163ffd0
void Kernel::BSTScatterTableKernel_ConstructEntry_3(BSTScatterTableEntry* apEntry, BSTScatterTableEntry* apNext, const BSFixedString& aKey, const BShkbUtils::ClipGeneratorSaveData& aValue)
{
    new (apEntry) BSTScatterTableEntry(aKey, aValue, apNext);
}
}   // namespace f4m_14163ffd0

// @f4 0x141640020
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedDirectAtModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllo   bstscattertable.h:209
namespace f4m_141640030 {
uint64_t BSTScatterTableDefaultKVStorage_ctor_2(uint64_t, uint64_t, uint64_t);

void BSTScatterTableKernel_ConstructEntry_8(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        BSTScatterTableDefaultKVStorage_ctor_2(arg1, arg3, arg4);
        *reinterpret_cast<uint64_t*>(arg1 + 0x90) = arg2;
    }
}
}   // namespace f4m_141640030

// @f4 0x141640060
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedLayerGeneratorData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:209
namespace f4m_141640070 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor_3(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_4(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor_3(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_141640070

// @f4 0x1416400c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableSc   bstscattertable.h:209
namespace f4m_1416400d0 {
// src: PC_PDB_2019 0x1416400d0
namespace BShkbUtils
{
	// src: PC_PDB_2019 0x1416400d0
	struct SavedManualSelectorGeneratorData
	{
		BSFixedString CurrentGeneratorName;
		short CurrentGeneratorIndex;
		unsigned short ActiveTransitionInfoArrayIndex;
		unsigned short NumActiveTransitions;
	};
}

void BSFixedString_ctor_3(BSFixedString* apDest, const BSFixedString& arSource);

// src: PC_PDB_2019 0x1416400d0
struct BSTScatterTableDefaultKVStorage
{
};

template <class TKey>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class TKey, class TValue, class TStorage>
struct BSTScatterTableEntry : public TStorage
{
	TKey Key;
	TValue Value;
	BSTScatterTableEntry* pNext;
};

template <class TEntry>
struct BSTScatterTableScrapAllocator
{
};

template <class TKey, class TValue, class TStorage, class THashPolicy, class TScrapAllocator>
struct BSTScatterTableTraits
{
};

template <class TTraits, int N>
struct BSTScatterTableKernel
{
	typedef BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, BSTScatterTableDefaultKVStorage> EntryType;

	static void ConstructEntry(EntryType* apEntry, EntryType* apNext, const BSFixedString& aKey, const BShkbUtils::SavedManualSelectorGeneratorData& aValue)
	{
		if (!apEntry)
			return;

		BShkbUtils::SavedManualSelectorGeneratorData& rValue = apEntry->Value;
		BSFixedString_ctor_3(&apEntry->Key, aKey);
		BSFixedString_ctor_3(&rValue.CurrentGeneratorName, aValue.CurrentGeneratorName);
		rValue.CurrentGeneratorIndex = aValue.CurrentGeneratorIndex;
		rValue.ActiveTransitionInfoArrayIndex = aValue.ActiveTransitionInfoArrayIndex;
		rValue.NumActiveTransitions = aValue.NumActiveTransitions;
		apEntry->pNext = apNext;
	}
};

typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, BSTScatterTableDefaultKVStorage> > > BShkbManualSelectorTraits;

template struct BSTScatterTableKernel<BShkbManualSelectorTraits, 8>;
}   // namespace f4m_1416400d0

// @f4 0x1416401a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedSyncClipGenData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator   bstscattertable.h:209
namespace f4m_1416401b0 {
struct ConfiguredObject_1416401b0
{
    uint8_t unk00[0xa0];
    void* unkA0;
};

void BSTScatterTableDefaultKVStorage_ctor_8(ConfiguredObject_1416401b0* object, void* a, void* b);

void BSTScatterTableKernel_ConstructEntry_9(ConfiguredObject_1416401b0* object, void* first, void* second, void* third)
{
    if (object == 0)
        return;
    BSTScatterTableDefaultKVStorage_ctor_8(object, second, third);
    object->unkA0 = first;
}
}   // namespace f4m_1416401b0

// @f4 0x1416401e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedTweenerModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:209
namespace f4m_1416401f0 {
uint64_t BSTScatterTableDefaultKVStorage_ctor_6(uint64_t, uint64_t, uint64_t);

void BSTScatterTableKernel_ConstructEntry_10(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        BSTScatterTableDefaultKVStorage_ctor_6(arg1, arg3, arg4);
        *reinterpret_cast<uint64_t*>(arg1 + 0x70) = arg2;
    }
}
}   // namespace f4m_1416401f0

// @f4 0x1416403a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::ClipGeneratorSaveData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:211
namespace f4m_1416403b0 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
    uint8_t pad10[0x8];
    uintptr_t field18;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableKernel_DestructEntry(Object* obj)
{
    obj->field18 = 0;
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace f4m_1416403b0

// @f4 0x141640400
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableSc   bstscattertable.h:211
namespace f4m_141640410 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
    uint8_t pad10[0x8];
    uintptr_t field18;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableKernel_DestructEntry_2(Object* obj)
{
    obj->field18 = 0;
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace f4m_141640410

// @f4 0x141640440
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedStateMachineData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:211
namespace f4m_141640450 {
uint64_t BSFixedString_dtor(uint64_t);

uint64_t BSTScatterTableKernel_DestructEntry_3(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = 0;
    BSFixedString_dtor((arg1 + 8));
    return BSFixedString_dtor(arg1);
}
}   // namespace f4m_141640450

// @f4 0x1416404e0
// BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo,BSTSmallArrayHeapAllocator<24> >::DestructItems   bstarray.inl:1452
namespace f4m_1416404f0 {
struct Item {
    void* field_0;
    void* field_8;
    void* field_10;
};

// An array with room for its first elements inside itself: the top bit of the capacity word says the elements
// live in the inline storage; otherwise the storage holds a pointer to a heap block.
struct ItemArray {
    uint32_t capacityAndFlags;
    uint32_t field_4;
    union {
        Item* heapItems;
        Item inlineItems[1];
    };

    Item* GetItems() { return (capacityAndFlags & 0x80000000) ? inlineItems : heapItems; }
};

void BSFixedString_dtor(void* object);

// Releases the member at +8 of each element in [index, index + count).
void BSTArray_DestructItems(ItemArray* array, uint32_t index, uint32_t count)
{
    Item* item = &array->GetItems()[index];
    if (count != 0) {
        size_t remaining = count;
        do {
            BSFixedString_dtor(&item->field_8);
            ++item;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_1416404f0

// @f4 0x141640540
// BSTArray<BShkbUtils::SavedActiveTransitionInfo,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141640550 {
// src: PDB 1.10.155

extern "C" void BSFixedString_dtor(void* p);

struct FixedStr_141640550 {
    const char* data;
    ~FixedStr_141640550() { BSFixedString_dtor(this); }
};

struct Elem_141640550 {
    uint64_t f00;
    FixedStr_141640550 s08;
    uint64_t f10;
    FixedStr_141640550 s18;
    uint64_t f20;
    FixedStr_141640550 s28;
    FixedStr_141640550 s30;
    uint64_t f38;
    uint64_t f40;
};

struct ScrapArr_141640550 {
    void* scrapHeap;
    Elem_141640550* pData;
    uint32_t uiCapacity;
    uint32_t uiSize;

    void DestructItems_141640550(uint32_t start, uint32_t count);
};

void ScrapArr_141640550::DestructItems_141640550(uint32_t start, uint32_t count) {
    Elem_141640550* p = &pData[start];
    for (uint32_t i = 0; i < count; ++i) {
        p[i].~Elem_141640550();
    }
}
}   // namespace f4m_141640550

// @f4 0x1416405b0
// BSTArray<BShkbUtils::SavedIntervalTransitionInfo,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1416405c0 {
extern "C" void BSFixedString_dtor(void* apStr);

struct StrWrap_1416405c0 {
    uint64_t data;
    ~StrWrap_1416405c0() { BSFixedString_dtor(this); }
};

struct Elem_1416405c0 {
    StrWrap_1416405c0 s0;
    StrWrap_1416405c0 s1;
    uint64_t f10;
};

struct ScrapArr_1416405c0 {
    void* heap;
    Elem_1416405c0* data;
    uint32_t cap;
    uint32_t size;
    void DestructItems(uint32_t idx, uint32_t count);
};

// src: PC_PDB_2019 0x1416405c0
void ScrapArr_1416405c0::DestructItems(uint32_t idx, uint32_t count) {
    Elem_1416405c0* p = &data[idx];
    for (uint32_t i = 0; i < count; ++i) {
        p->~Elem_1416405c0();
        ++p;
    }
}
}   // namespace f4m_1416405c0

// @f4 0x141640600
// BSTArray<BShkbUtils::SavedLayerData,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141640610 {
// A pooled string.  src: modding community (BSFixedString)
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct NamedValue {
    BSFixedString name;
    uint64_t value;
};

struct NamedValueArray {
    uint64_t unk00;
    NamedValue* data;
};

// Destroys count entries starting at index.
void BSTArray_DestructItems_2(NamedValueArray* array, uint32_t index, uint32_t count) {
    NamedValue* entry = &array->data[index];
    for (uint32_t i = 0; i < count; ++i) {
        entry[i].~NamedValue();
    }
}
}   // namespace f4m_141640610

// @f4 0x141640650
// BSTArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141640660 {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray_141640660
{
    NiRefObject** data;  // 00
};

void BSTArray_DestructItems_3(RefObjectPtrArray_141640660* a_array, uint32_t a_start, uint32_t a_count)
{
    NiRefObject** iter = a_array->data + a_start;
    for (uint32_t i = 0; i < a_count; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace f4m_141640660

// @f4 0x141640bf0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BShkbUtils::ClipGeneratorSaveData,BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::ClipGeneratorSaveData> > >::GetAt   bsthashmap.h:211
namespace f4m_141640c00 {
struct HashTable;

void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_6(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        return BSTScatterTableKernel_GetAt_6(this, entries, hash, key, value);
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
}   // namespace f4m_141640c00

// @f4 0x141640c50
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BShkbUtils::SavedDirectAtModifierData,BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedDirectAtModifierData> > >::GetAt   bsthashmap.h:211
namespace f4m_141640c60 {
struct HashTable;

void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_7(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        return BSTScatterTableKernel_GetAt_7(this, entries, hash, key, value);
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
bool BSTHashMapBase_GetAt_2(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_141640c60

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

// @f4 0x141640d10
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BShkbUtils::SavedPoseMatchingGenData,BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedPoseMatchingGenData> > >::GetAt   bsthashmap.h:211
namespace f4m_141640d20 {
struct HashTable;

void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_2(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        return BSTScatterTableKernel_GetAt_2(this, entries, hash, key, value);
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
bool BSTHashMapBase_GetAt_4(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_141640d20

// @f4 0x141640d70
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BShkbUtils::SavedStateMachineData,BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedStateMachineData> > >::GetAt   bsthashmap.h:211
namespace f4m_141640d80 {
struct HashTable;

void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_3(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        return BSTScatterTableKernel_GetAt_3(this, entries, hash, key, value);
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
bool BSTHashMapBase_GetAt_5(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_141640d80

// @f4 0x141640dd0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BShkbUtils::SavedSyncClipGenData,BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedSyncClipGenData> > >::GetAt   bsthashmap.h:211
namespace f4m_141640de0 {
struct HashTable;

void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_8(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        return BSTScatterTableKernel_GetAt_8(this, entries, hash, key, value);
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
bool BSTHashMapBase_GetAt_6(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_141640de0

// @f4 0x141640e30
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BShkbUtils::SavedTweenerModifierData,BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedTweenerModifierData> > >::GetAt   bsthashmap.h:211
namespace f4m_141640e40 {
struct HashTable;

void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_4(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        return BSTScatterTableKernel_GetAt_4(this, entries, hash, key, value);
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
bool BSTHashMapBase_GetAt_7(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_141640e40

// @f4 0x141640ff0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedLookAtModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:301
namespace f4m_141641000 {
struct HashEntry_141641000 {
    void* key;                    
    uint8_t unk08[0x50];          
    HashEntry_141641000* next;    
};

struct HashTable_141641000 {
    uint32_t unk00;               
    uint32_t bucketCount;         
    uint8_t unk08[0x08];          
    HashEntry_141641000* end;     
};

HashEntry_141641000* BSTScatterTableKernel_GetAt_10(HashTable_141641000* table, HashEntry_141641000* buckets, uint32_t hash, void** key)
{
    HashEntry_141641000* found = 0;
    if (buckets != 0) {
        HashEntry_141641000* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    return found;
}
}   // namespace f4m_141641000

// @f4 0x141641050
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedPoseMatchingGenData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:301
namespace f4m_141641060 {
namespace BShkbUtils {
    struct SavedPoseMatchingGenData;
}

struct BSTScatterTableDefaultKVStorage;

struct BSTScatterTableEntry_BSFixedString_SavedPoseMatchingGenData {
    BSFixedString key;
    char pad08[0x18];
    BSTScatterTableEntry_BSFixedString_SavedPoseMatchingGenData* pNext;
};

struct BSTScatterTableDefaultHashPolicy_BSFixedString;

struct BSTScatterTableScrapAllocator_BSTScatterTableEntry;

struct BSTScatterTableTraits_BSFixedString_SavedPoseMatchingGenData;

template <typename Traits>
class BSTScatterTableKernel;

template <>
class BSTScatterTableKernel<BSTScatterTableTraits_BSFixedString_SavedPoseMatchingGenData> {
public:
    typedef BSTScatterTableEntry_BSFixedString_SavedPoseMatchingGenData Entry;

    Entry const* GetAt(Entry const* apTable, unsigned int aHashValue, BSFixedString const& aKey) const;
};

// src: PC_PDB_2019 0x141641060
BSTScatterTableEntry_BSFixedString_SavedPoseMatchingGenData const* BSTScatterTableKernel<BSTScatterTableTraits_BSFixedString_SavedPoseMatchingGenData>::GetAt(BSTScatterTableEntry_BSFixedString_SavedPoseMatchingGenData const* apTable, unsigned int aHashValue, BSFixedString const& aKey) const
{
    Entry const* result = 0;
    if (apTable) {
        unsigned int mask = *(unsigned int*)((uint8_t*)this + 4) - 1;
        Entry const* entry = &apTable[mask & aHashValue];
        if (entry && entry->pNext) {
            void const* wanted = aKey.pData;
            do {
                if (entry->key.pData == wanted) {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != *(Entry**)((uint8_t*)this + 0x10));
        }
    }
    return result;
}
}   // namespace f4m_141641060

// @f4 0x1416410b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedStateMachineData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:301
namespace f4m_1416410c0 {
struct WideScatterLookupEntry {
    uintptr_t key;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    WideScatterLookupEntry* next;
};

struct WideScatterLookupTable {
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t unknown08;
    uint32_t unknown0c;
    WideScatterLookupEntry* chainEnd;
};

// src: reasoned name from looking up a wide scatter-table bucket by its hashed key.
const WideScatterLookupEntry* FindWideScatterEntry(const WideScatterLookupTable* table,
                                                    const WideScatterLookupEntry* entries,
                                                    uint32_t hash, const uintptr_t& key)
{
    const WideScatterLookupEntry* match = nullptr;
    if (entries) {
        const WideScatterLookupEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            const uintptr_t searchKey = key;
            do {
                if (entry->key == searchKey) {
                    match = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    return match;
}
}   // namespace f4m_1416410c0

// @f4 0x141641340
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::ClipGeneratorSaveData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<   bstscattertable.h:1133
namespace f4m_141641350 {
// BSTScatterTableBase_GetAtImpl_2: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141641350
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_6(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_2(void* const& a_key, void* a_value);
};

void Table_141641350::BSTScatterTableBase_GetAtImpl_2(void* const& a_key, void* a_value)
{
	Table_141641350* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_6(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_141641350

// @f4 0x1416413a0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedDirectAtModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:1133
namespace f4m_1416413b0 {
// BSTScatterTableBase_GetAtImpl_3: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1416413b0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_7(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_3(void* const& a_key, void* a_value);
};

void Table_1416413b0::BSTScatterTableBase_GetAtImpl_3(void* const& a_key, void* a_value)
{
	Table_1416413b0* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_7(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1416413b0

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

// @f4 0x141641460
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedPoseMatchingGenData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:1133
namespace f4m_141641470 {
// BSTScatterTableBase_GetAtImpl_5: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141641470
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_2(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_5(void* const& a_key, void* a_value);
};

void Table_141641470::BSTScatterTableBase_GetAtImpl_5(void* const& a_key, void* a_value)
{
	Table_141641470* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_2(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_141641470

// @f4 0x1416414c0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedStateMachineData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<   bstscattertable.h:1133
namespace f4m_1416414d0 {
// BSTScatterTableBase_GetAtImpl_6: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1416414d0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_3(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_6(void* const& a_key, void* a_value);
};

void Table_1416414d0::BSTScatterTableBase_GetAtImpl_6(void* const& a_key, void* a_value)
{
	Table_1416414d0* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_3(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1416414d0

// @f4 0x141641520
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedSyncClipGenData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<B   bstscattertable.h:1133
namespace f4m_141641530 {
// BSTScatterTableBase_GetAtImpl_7: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141641530
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_8(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_7(void* const& a_key, void* a_value);
};

void Table_141641530::BSTScatterTableBase_GetAtImpl_7(void* const& a_key, void* a_value)
{
	Table_141641530* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_8(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_141641530

// @f4 0x141641580
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedTweenerModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:1133
namespace f4m_141641590 {
// BSTScatterTableBase_GetAtImpl_8: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141641590
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_4(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_8(void* const& a_key, void* a_value);
};

void Table_141641590::BSTScatterTableBase_GetAtImpl_8(void* const& a_key, void* a_value)
{
	Table_141641590* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_4(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_141641590

// @f4 0x141641890
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::ClipGeneratorSaveData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:236
namespace f4m_1416418a0 {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* BSTScatterTableKernel_GetNewEntry_4(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace f4m_1416418a0

// @f4 0x1416418e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedDirectAtModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllo   bstscattertable.h:236
namespace f4m_1416418f0 {
struct Entry
{
    uint8_t unknown000[0x90];
    void* unknown090;
};

struct Table
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint32_t count;
    uint32_t freeIndex;
};

Entry* BSTScatterTableKernel_GetNewEntry_10(Table* table, Entry* entries)
{
    uint32_t count = table->count;
    Entry* entry = 0;
    if (count != 0)
    {
        uint32_t mask = table->capacity - 1;
        do
        {
            table->freeIndex = (table->freeIndex - 1) & mask;
            Entry* candidate = &entries[table->freeIndex];
            if (candidate->unknown090 == 0)
                entry = candidate;
        } while (entry == 0);
        table->count = count - 1;
    }
    return entry;
}
}   // namespace f4m_1416418f0

// @f4 0x141641940
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedLayerGeneratorData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:236
namespace f4m_141641950 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_5(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_5(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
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
}   // namespace f4m_141641950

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

// @f4 0x141641a00
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableSc   bstscattertable.h:236
namespace f4m_141641a10 {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* BSTScatterTableKernel_GetNewEntry_7(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace f4m_141641a10

// @f4 0x141641a50
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedPoseMatchingGenData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:236
namespace f4m_141641a60 {
struct ScatterEntry {
    uint64_t keyLow;
    uint64_t keyHigh;
    uint64_t valueLow;
    uint64_t valueHigh;
    ScatterEntry* next;
};

struct ScatterTable {
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

ScatterEntry* BSTScatterTableKernel_GetNewEntry_11(ScatterTable* table, ScatterEntry* entries)
{
    const uint32_t freeCount = table->freeCount;
    ScatterEntry* freeEntry = nullptr;
    if (freeCount != 0) {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            ScatterEntry* entry = &entries[index];
            freeEntry = entry->next == nullptr ? entry : freeEntry;
        } while (freeEntry == nullptr);

        table->freeCount = freeCount - 1;
    }
    return freeEntry;
}
}   // namespace f4m_141641a60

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

// @f4 0x141641b10
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedSyncClipGenData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator   bstscattertable.h:236
namespace f4m_141641b20 {
class ScatterTable
{
public:
    struct Entry
    {
        uint8_t unknown000[0xa0];
        Entry* next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry_12(Entry* entries);

    uint8_t unknown000[4];
    uint32_t capacity;
    uint32_t count;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry_12(Entry* entries)
{
    uint32_t index = freeIndex;
    Entry* entry = 0;
    if (count != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --count;
    }
    return entry;
}
}   // namespace f4m_141641b20

// @f4 0x141641b70
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedTweenerModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:236
namespace f4m_141641b80 {
// A slot of the table: 0x70 bytes of key and value, then the chain link (null while the slot is free).
struct TableEntry {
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
    TableEntry* next;
};

// The bookkeeping of a scatter table.  src: modding community (BSTScatterTable field names)
struct ScatterTableState {
    TableEntry* BSTScatterTableKernel_GetNewEntry_13(TableEntry* entries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
};

// Takes a free slot: walks the last-good index backwards (wrapping at the capacity) until it finds a slot with
// no chain link. Returns null when no slot is free.
TableEntry* ScatterTableState::BSTScatterTableKernel_GetNewEntry_13(TableEntry* entries)
{
    TableEntry* entry = 0;
    if (free) {
        uint32_t mask = capacity - 1;
        do {
            good = (good - 1) & mask;
            TableEntry* candidate = entries + good;
            if (!candidate->next) {
                entry = candidate;
            }
        } while (!entry);
        --free;
    }
    return entry;
}
}   // namespace f4m_141641b80

// @f4 0x1416420a0
// BSTArray<BShkbUtils::SavedActiveTransitionInfo,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1416420b0 {
// BSTArray_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 72-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1416420b0 {
    void BSTArray_InitialReserve(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_1416420b0::BSTArray_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 72);
}
}   // namespace f4m_1416420b0

// @f4 0x1416420e0
// BSTArray<BShkbUtils::SavedIntervalTransitionInfo,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1416420f0 {
// BSTArray_InitialReserve_2: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 24-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1416420f0 {
    void BSTArray_InitialReserve_2(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_1416420f0::BSTArray_InitialReserve_2(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 24);
}
}   // namespace f4m_1416420f0

// @f4 0x141642120
// BSTArray<BShkbUtils::SavedLayerData,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141642130 {
// BSTArray_InitialReserve_3: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 16-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_141642130 {
    void BSTArray_InitialReserve_3(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_141642130::BSTArray_InitialReserve_3(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 16);
}
}   // namespace f4m_141642130

// @f4 0x141642160
// BSTArray<BShkbUtils::SavedLookAtModifierBoneData,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141642170 {
// BSTArray_InitialReserve_4: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 252-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_141642170 {
    void BSTArray_InitialReserve_4(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_141642170::BSTArray_InitialReserve_4(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 252);
}
}   // namespace f4m_141642170

// @f4 0x1416421a0
// BSTArray<BShkbUtils::SavedActiveTransitionInfo,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_1416421b0 {
class BSScrapArrayAllocator {};

// Reserves storage for a scrap array and initialises its elements.
extern bool BSTArrayBase_InitialReserve(void* array, BSTArrayBase::IAllocatorFunctor* functor, uint32_t count, uint32_t itemSize);
extern void BSTArray_ConstructDefaultItems_2(void* array, uint32_t first, uint32_t count);

struct ScrapArray : BSScrapArrayAllocator {
    void* unk00;
    void* data;
    uint32_t capacity;
    uint32_t unk14;
    BSTArrayBase entries; // size at +0x18

    bool BSTArray_InitialSetup(uint32_t capacityHint, uint32_t count);
};

bool ScrapArray::BSTArray_InitialSetup(uint32_t capacityHint, uint32_t count)
{
    entries.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    bool ok = BSTArrayBase_InitialReserve(&entries, &functor, capacityHint > count ? capacityHint : count, 0x48u);
    if (ok && count) {
        BSTArray_ConstructDefaultItems_2(this, 0, count);
        entries.size = count;
    }
    return ok;
}
}   // namespace f4m_1416421b0

// @f4 0x141642230
// BSTArray<BShkbUtils::SavedIntervalTransitionInfo,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_141642240 {
class BSFixedString_FUN_141b41ca0
{
public:
    BSFixedString_FUN_141b41ca0() throw();

    const char* data;
};

struct Element_141642240
{
    Element_141642240() throw() {}

    BSFixedString_FUN_141b41ca0 first;      // 0x00
    BSFixedString_FUN_141b41ca0 second;     // 0x08
    void* unknown10;                        // 0x10
};

class ScrapArray_141642240 : public BSScrapArrayAllocator
{
public:
    bool BSTArray_InitialSetup_2(uint32_t minCount, uint32_t count);

    BSTArrayBase base;      // 0x18
};

bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

bool ScrapArray_141642240::BSTArray_InitialSetup_2(uint32_t minCount, uint32_t count)
{
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t reserve = minCount > count ? minCount : count;
    bool ok = BSTArrayBase_InitialReserve(&base, functor, reserve, sizeof(Element_141642240));
    if (ok && count)
    {
        Element_141642240* items = (Element_141642240*)data;
        for (uint32_t i = 0; i < count; ++i)
            new (&items[i]) Element_141642240();
        base.size = count;
    }
    return ok;
}
}   // namespace f4m_141642240

// @f4 0x1416424c0
// BSTArray<BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>,BSTSmallArrayHeapAllocator<24> >::Insert   bstarray.inl:745
namespace f4m_1416424d0 {
// src: PC_PDB_2019 0x1416424d0
struct PushediStateInfo {
    unsigned __int64 a;
    unsigned __int64 b;
};
struct BSTTuple_PSI {
    int First;
    PushediStateInfo Second;
};

template <int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* data;
        char local[N];
    };
    void* Items() { return (capacity & 0x80000000) ? (void*)local : data; }
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* apArray, BSTArrayBase::IAllocatorFunctor& arAllocator, void* apItems, uint32_t auiCapacity, uint32_t auiIndex, uint32_t auiItemSize);

class BSTArray_PSI : public BSTSmallArrayHeapAllocator<24>, public BSTArrayBase {
public:
    bool Insert(unsigned int aiIndex, const BSTTuple_PSI& aValue);
};

bool BSTArray_PSI::Insert(unsigned int aiIndex, const BSTTuple_PSI& aValue)
{
    uint32_t uiCapacity = capacity & 0x7fffffff;
    void* pData = Items();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> > kFunctor(this);
    bool bResult = BSTArrayBase_InsertUninitialized(this, kFunctor, pData, uiCapacity, aiIndex, sizeof(BSTTuple_PSI));
    if (bResult) {
        BSTTuple_PSI* pItems = (BSTTuple_PSI*)Items();
        BSTTuple_PSI* pDst = &pItems[aiIndex];
        if (pDst) {
            pDst->First = aValue.First;
            pDst->Second = aValue.Second;
        }
    }
    return bResult;
}
}   // namespace f4m_1416424d0

// @f4 0x141642700
// BSTArray<BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>,BSTSmallArrayHeapAllocator<24> >::InsertUninitialized   bstarray.inl:1024
namespace f4m_141642710 {
// Inline-capacity allocator: the count's high bit says the block is the inline buffer.
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    int32_t count;      // 0x00
    int32_t unused;     // 0x04
    union
    {
        void* block;    // 0x08
        char  inlineData[N];
    };
};

struct Element
{
    uint8_t data[24];
};

// The allocator followed by the element count it backs.
struct InlineArray
{
    BSTSmallArrayHeapAllocator<24> allocator;
    BSTArrayBase                   base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                   const void* items, uint32_t count, uint32_t index, uint32_t itemSize);

void BSTArray_InsertUninitialized(InlineArray* array, uint32_t index)
{
    uint32_t count = (uint32_t)array->allocator.count & 0x7fffffffu;

    const void* items;
    if (array->allocator.count < 0)
    {
        items = array->allocator.inlineData;
    }
    else
    {
        items = array->allocator.block;
    }

    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> > allocator(&array->allocator);

    BSTArrayBase_InsertUninitialized(&array->base, allocator, items, count, index, sizeof(Element));
}
}   // namespace f4m_141642710

// @f4 0x141642750
// BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo,BSTSmallArrayHeapAllocator<24> >::InsertUninitialized   bstarray.inl:1024
namespace f4m_141642760 {
// Inline-capacity allocator: the count's high bit says the block is the inline buffer.
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    int32_t count;      // 0x00
    int32_t unused;     // 0x04
    union
    {
        void* block;    // 0x08
        char  inlineData[N];
    };
};

struct Element
{
    uint8_t data[24];
};

// The allocator followed by the element count it backs.
struct InlineArray
{
    BSTSmallArrayHeapAllocator<24> allocator;
    BSTArrayBase                   base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                   const void* items, uint32_t count, uint32_t index, uint32_t itemSize);

void BSTArray_InsertUninitialized(InlineArray* array, uint32_t index)
{
    uint32_t count = (uint32_t)array->allocator.count & 0x7fffffffu;

    const void* items;
    if (array->allocator.count < 0)
    {
        items = array->allocator.inlineData;
    }
    else
    {
        items = array->allocator.block;
    }

    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> > allocator(&array->allocator);

    BSTArrayBase_InsertUninitialized(&array->base, allocator, items, count, index, sizeof(Element));
}
}   // namespace f4m_141642760

// @f4 0x1416427a0
// BSTArray<BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>,BSTSmallArrayHeapAllocator<24> >::MoveItems   bstarray.inl:1478
namespace f4m_1416427b0 {
struct BSTTupleIntBShkbAnimationGraph_PushediStateInfo;  // BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>, BSTSmallArrayHeapAllocator<24>>
struct BSTTupleIntBShkbAnimationGraph_PushediStateInfoArraySmall24 : BSTSmallArrayHeapAllocator<24>, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleIntBShkbAnimationGraph_PushediStateInfoArraySmall24::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(GetData(), destIndex, srcIndex, count, 24  /* sizeof(BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>) */);
}
}   // namespace f4m_1416427b0

// @f4 0x141642810
// BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo,BSTSmallArrayHeapAllocator<24> >::MoveItems   bstarray.inl:1478
namespace f4m_141642820 {
struct BShkbAnimationGraph_PushedSpeedContourInfo;  // BShkbAnimationGraph::PushedSpeedContourInfo

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24>>
struct BShkbAnimationGraph_PushedSpeedContourInfoArraySmall24 : BSTSmallArrayHeapAllocator<24>, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }
};

// Moves count items from srcIndex to destIndex inside the block.
void BShkbAnimationGraph_PushedSpeedContourInfoArraySmall24::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(GetData(), destIndex, srcIndex, count, 24  /* sizeof(BShkbAnimationGraph::PushedSpeedContourInfo) */);
}
}   // namespace f4m_141642820

// @f4 0x141642880
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::ClipGeneratorSaveData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:148
namespace f4m_141642890 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_4()
{
}
}   // namespace f4m_141642890

// @f4 0x141642890
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedDirectAtModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllo   bstscattertable.h:148
namespace f4m_1416428a0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_5()
{
}
}   // namespace f4m_1416428a0

// @f4 0x1416428a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedLayerGeneratorData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:148
namespace f4m_1416428b0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_6()
{
}
}   // namespace f4m_1416428b0

// @f4 0x1416428b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedLookAtModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:148
namespace f4m_1416428c0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_13()
{
}
}   // namespace f4m_1416428c0

// @f4 0x1416428c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableSc   bstscattertable.h:148
namespace f4m_1416428d0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_7()
{
}
}   // namespace f4m_1416428d0

// @f4 0x1416428d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedPoseMatchingGenData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:148
namespace f4m_1416428e0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_8()
{
}
}   // namespace f4m_1416428e0

// @f4 0x1416428e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedStateMachineData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:148
namespace f4m_1416428f0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_9()
{
}
}   // namespace f4m_1416428f0

// @f4 0x1416428f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedSyncClipGenData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator   bstscattertable.h:148
namespace f4m_141642900 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_10()
{
}
}   // namespace f4m_141642900

// @f4 0x141642900
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedTweenerModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:148
namespace f4m_141642910 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_11()
{
}
}   // namespace f4m_141642910

// @f4 0x141642920
// BSTEventSource<BSMovementDataChangedEvent>::Notify   bstevent.h:207
namespace f4m_141642930 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141642930Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141642930Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141642930;
class Unknown141642930;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141642930 {
public:
    virtual ~UnknownSink141642930();
    virtual int ProcessEvent(const UnknownEvent141642930* event, Unknown141642930* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141642930 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141642930*> sinks;
    BSTArray<UnknownSink141642930*> pendingRegisters;
    BSTArray<UnknownSink141642930*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent141642930* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141642930::BSTEventSource_Notify(const UnknownEvent141642930* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141642930

// @f4 0x141642c20
// BSTEventSource<BSTransformDeltaEvent>::Notify   bstevent.h:207
namespace f4m_141642c30 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141642c30Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141642c30Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141642c30;
class Unknown141642c30;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141642c30 {
public:
    virtual ~UnknownSink141642c30();
    virtual int ProcessEvent(const UnknownEvent141642c30* event, Unknown141642c30* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141642c30 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141642c30*> sinks;
    BSTArray<UnknownSink141642c30*> pendingRegisters;
    BSTArray<UnknownSink141642c30*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent141642c30* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141642c30::BSTEventSource_Notify_2(const UnknownEvent141642c30* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141642c30

// @f4 0x141643290
// BShkbAnimationGraph::PushedSpeedContourInfo::QIsValid   bshkbanimationgraph.h:210
namespace f4m_1416432a0 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	Member8_Object k8;
};

unsigned int BSFixedString_QLength(void*);

unsigned char BShkbAnimationGraph_PushedSpeedContourInfo_QIsValid(Object* apThis)
{
	if (apThis->u0)
	{
	unsigned int r0 = BSFixedString_QLength(&apThis->k8);
	unsigned __int64 v0 = r0;
	if ((unsigned int)v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1416432a0

// @f4 0x141643b80
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::ClipGeneratorSaveData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<   bstscattertable.h:916
namespace f4m_141643b90 {
struct HashEntry
{
    unsigned long long key;
    unsigned long long value[2];
    HashEntry* next;
};

void* ScrapHeap_Allocate(void* allocator, unsigned long long size, unsigned int alignment);
void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned long long key, unsigned int seed);

struct HashTable
{
    unsigned int pad0;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    unsigned long long pad10;
    void* allocator;
    HashEntry* entries;

    void BSTScatterTableKernel_SetAt_19(HashEntry* table, unsigned int hash, HashEntry* entry);
    void BSTScatterTableBase_Rehash_6();
};

void HashTable::BSTScatterTableBase_Rehash_6()
{
    unsigned int oldCapacity = capacity;
    HashEntry* oldEntries = entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    HashEntry* newEntries = (HashEntry*)ScrapHeap_Allocate(allocator, (unsigned long long)newCapacity * sizeof(HashEntry), 16);
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries) {
        for (unsigned int i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }

    if (oldEntries) {
        HashEntry* entry = oldEntries;
        while (oldCapacity) {
            --oldCapacity;
            if (entry->next) {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_19(entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(allocator, oldEntries);
    }
}
}   // namespace f4m_141643b90

// @f4 0x141643c50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedDirectAtModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:916
namespace f4m_141643c60 {
// Grows a scrap-heap scatter table to twice its size and moves every used entry into the new block.

// A per-thread bump allocator for short-lived blocks.  src: PC_PDB_2019
class ScrapHeap {
public:
    // src: PC_PDB_2019 0x141b13f70
    void* Allocate(size_t size, size_t alignment);
    // src: PC_PDB_2019 0x141b14580
    void Deallocate(void* block);
};

// src: PC_PDB_2019
namespace BSCRC32 {
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

// src: PC_PDB_2019
namespace BShkbUtils {

// src: PC_PDB_2019
struct SavedDirectAtModifierData {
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
};

}

// src: PC_PDB_2019
struct BSTScatterTableDefaultKVStorage {
};

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    uint32_t operator()(const BSFixedString& key) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key.pData), 0);
        return crc;
    }
};

// One slot of a scatter table; `next` is null while the slot is free.  src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// Keeps the entry block on the scrap heap.  src: PC_PDB_2019
template <class Entry>
class BSTScatterTableScrapAllocator {
public:
    ScrapHeap* heap;
    Entry* entries;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
    enum { MinimumSize = MinSize };
};

// The table bookkeeping and the algorithms on a block of entries.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::EntryType Entry;

    // src: PC_PDB_2019
    bool SetAt(Entry* entries, uint32_t hash, Entry* source);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
};

// A scatter table with its entry block.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::HashPolicyType HashPolicy;

    typename Traits::AllocatorType allocator;

private:
    // src: PC_PDB_2019
    void Rehash();
};

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    uint32_t oldCapacity = this->capacity;
    Entry* oldEntries = allocator.entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : Traits::MinimumSize;
    Entry* newEntries = static_cast<Entry*>(allocator.heap->Allocate(newCapacity * sizeof(Entry), 16));
    this->capacity = newCapacity;
    this->free = newCapacity;
    this->lastFree = newCapacity;
    allocator.entries = newEntries;
    if (newEntries) {
        for (uint32_t i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }
    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t count = oldCapacity;
        while (count) {
            --count;
            if (entry->next) {
                this->SetAt(allocator.entries, HashPolicy()(entry->key), entry);
            }
            ++entry;
        }
        allocator.heap->Deallocate(oldEntries);
    }
}

typedef BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedDirectAtModifierData, BSTScatterTableDefaultKVStorage> SavedDirectAtEntry;
typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedDirectAtModifierData, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<SavedDirectAtEntry>, 8> SavedDirectAtTraits;

// src: PC_PDB_2019 0x141643c60
template void BSTScatterTableBase<SavedDirectAtTraits>::Rehash();

}   // namespace f4m_141643c60

// @f4 0x141643d30
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedLayerGeneratorData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:916
namespace f4m_141643d40 {
// Element of the hashed array (0x18 bytes).
struct Node141643d40 {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls141643d40 {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node141643d40* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash_8();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_20(Cls141643d40*, Node141643d40*, int, Node141643d40*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls141643d40::BSTScatterTableBase_Rehash_8()
{
    uint32_t count = f04;
    Node141643d40* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node141643d40* data = (Node141643d40*)ScrapHeap_Allocate(f18, (uint64_t)cap * sizeof(Node141643d40), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node141643d40* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node141643d40* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_20(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace f4m_141643d40

// @f4 0x141643e00
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedLookAtModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:916
namespace f4m_141643e10 {
struct Entry_141643e10 {
    uint64_t key;
    uint8_t pad_key[80];
    Entry_141643e10* next;
};

extern "C" Entry_141643e10* ScrapHeap_Allocate(void* alloc, size_t size, size_t align);
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
extern "C" void BSTScatterTableKernel_SetAt_21(void* table, Entry_141643e10* entries, uint32_t hash, Entry_141643e10* src);
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);

struct ScatterTable_141643e10 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    void* sentinel;
    void* alloc;
    Entry_141643e10* entries;
    void Rehash();
};

static inline Entry_141643e10* AllocEntries_141643e10(void* alloc, uint32_t n) {
    return ScrapHeap_Allocate(alloc, sizeof(Entry_141643e10) * n, 0x10);
}

// Doubles scatter table capacity, clears buckets, and re-inserts active entries.
// src: reasoned name
void ScatterTable_141643e10::Rehash()
{
    uint32_t oldCap = capacity;
    Entry_141643e10* oldEntries = entries;
    uint32_t newCap = oldCap ? oldCap * 2 : 8;
    Entry_141643e10* newEntries = AllocEntries_141643e10(alloc, newCap);
    capacity = newCap;
    freeCount = newCap;
    entries = newEntries;
    lastFree = newCap;
    if (newEntries != NULL && newCap != 0) {
        Entry_141643e10* p = newEntries;
        uint32_t n = newCap;
        do {
            p->next = NULL;
            ++p;
            --n;
        } while (n != 0);
    }
    if (oldEntries != NULL) {
        Entry_141643e10* cur = oldEntries;
        while (oldCap != 0) {
            --oldCap;
            if (cur->next != NULL) {
                uint32_t h;
                BSCRC32_GenerateCRC(&h, cur->key, 0);
                BSTScatterTableKernel_SetAt_21(this, entries, h, cur);
            }
            ++cur;
        }
        ScrapHeap_Deallocate(alloc, oldEntries);
    }
}
}   // namespace f4m_141643e10

// @f4 0x141643ed0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScra   bstscattertable.h:916
namespace f4m_141643ee0 {
struct HashEntry
{
    unsigned long long key;
    unsigned long long value[2];
    HashEntry* next;
};

void* ScrapHeap_Allocate(void* allocator, unsigned long long size, unsigned int alignment);
void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned long long key, unsigned int seed);

struct HashTable
{
    unsigned int pad0;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    unsigned long long pad10;
    void* allocator;
    HashEntry* entries;

    void BSTScatterTableKernel_SetAt_22(HashEntry* table, unsigned int hash, HashEntry* entry);
    void BSTScatterTableBase_Rehash_10();
};

void HashTable::BSTScatterTableBase_Rehash_10()
{
    unsigned int oldCapacity = capacity;
    HashEntry* oldEntries = entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    HashEntry* newEntries = (HashEntry*)ScrapHeap_Allocate(allocator, (unsigned long long)newCapacity * sizeof(HashEntry), 16);
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries) {
        for (unsigned int i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }

    if (oldEntries) {
        HashEntry* entry = oldEntries;
        while (oldCapacity) {
            --oldCapacity;
            if (entry->next) {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_22(entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(allocator, oldEntries);
    }
}
}   // namespace f4m_141643ee0

// @f4 0x141643fa0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedPoseMatchingGenData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:916
namespace f4m_141643fb0 {
struct Entry_141643fb0 {
    uint64_t key;
    uint8_t pad_key[24];
    Entry_141643fb0* next;
};

extern "C" Entry_141643fb0* ScrapHeap_Allocate(void* alloc, size_t size, size_t align);
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
extern "C" void BSTScatterTableKernel_SetAt_23(void* table, Entry_141643fb0* entries, uint32_t hash, Entry_141643fb0* src);
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);

struct ScatterTable_141643fb0 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    void* sentinel;
    void* alloc;
    Entry_141643fb0* entries;
    void Rehash();
};

static inline Entry_141643fb0* AllocEntries_141643fb0(void* alloc, uint32_t n) {
    return ScrapHeap_Allocate(alloc, sizeof(Entry_141643fb0) * n, 0x10);
}

// Doubles scatter table capacity, clears buckets, and re-inserts active entries.
// src: reasoned name
void ScatterTable_141643fb0::Rehash()
{
    uint32_t oldCap = capacity;
    Entry_141643fb0* oldEntries = entries;
    uint32_t newCap = oldCap ? oldCap * 2 : 8;
    Entry_141643fb0* newEntries = AllocEntries_141643fb0(alloc, newCap);
    capacity = newCap;
    freeCount = newCap;
    entries = newEntries;
    lastFree = newCap;
    if (newEntries != NULL && newCap != 0) {
        Entry_141643fb0* p = newEntries;
        uint32_t n = newCap;
        do {
            p->next = NULL;
            ++p;
            --n;
        } while (n != 0);
    }
    if (oldEntries != NULL) {
        Entry_141643fb0* cur = oldEntries;
        while (oldCap != 0) {
            --oldCap;
            if (cur->next != NULL) {
                uint32_t h;
                BSCRC32_GenerateCRC(&h, cur->key, 0);
                BSTScatterTableKernel_SetAt_23(this, entries, h, cur);
            }
            ++cur;
        }
        ScrapHeap_Deallocate(alloc, oldEntries);
    }
}
}   // namespace f4m_141643fb0

// @f4 0x141644070
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedStateMachineData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<   bstscattertable.h:916
namespace f4m_141644080 {
struct Entry_141644080 {
    uint64_t key;
    uint8_t pad_key[32];
    Entry_141644080* next;
};

extern "C" Entry_141644080* ScrapHeap_Allocate(void* alloc, size_t size, size_t align);
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
extern "C" void BSTScatterTableKernel_SetAt_24(void* table, Entry_141644080* entries, uint32_t hash, Entry_141644080* src);
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);

struct ScatterTable_141644080 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    void* sentinel;
    void* alloc;
    Entry_141644080* entries;
    void Rehash();
};

static inline Entry_141644080* AllocEntries_141644080(void* alloc, uint32_t n) {
    return ScrapHeap_Allocate(alloc, sizeof(Entry_141644080) * n, 0x10);
}

// Doubles scatter table capacity, clears buckets, and re-inserts active entries.
// src: reasoned name
void ScatterTable_141644080::Rehash()
{
    uint32_t oldCap = capacity;
    Entry_141644080* oldEntries = entries;
    uint32_t newCap = oldCap ? oldCap * 2 : 8;
    Entry_141644080* newEntries = AllocEntries_141644080(alloc, newCap);
    capacity = newCap;
    freeCount = newCap;
    entries = newEntries;
    lastFree = newCap;
    if (newEntries != NULL && newCap != 0) {
        Entry_141644080* p = newEntries;
        uint32_t n = newCap;
        do {
            p->next = NULL;
            ++p;
            --n;
        } while (n != 0);
    }
    if (oldEntries != NULL) {
        Entry_141644080* cur = oldEntries;
        while (oldCap != 0) {
            --oldCap;
            if (cur->next != NULL) {
                uint32_t h;
                BSCRC32_GenerateCRC(&h, cur->key, 0);
                BSTScatterTableKernel_SetAt_24(this, entries, h, cur);
            }
            ++cur;
        }
        ScrapHeap_Deallocate(alloc, oldEntries);
    }
}
}   // namespace f4m_141644080

// @f4 0x141644140
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedSyncClipGenData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<B   bstscattertable.h:916
namespace f4m_141644150 {
struct ScrapHeap_141644150;
void* ScrapHeap_Allocate(ScrapHeap_141644150* heap, uint64_t size, uint64_t alignment) throw();
void ScrapHeap_Deallocate(ScrapHeap_141644150* heap, void* ptr) throw();
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t data, uint32_t seed) throw();

struct Entry_141644150
{
    const char* key;            // 0x00
    char value[0x98];           // 0x08
    Entry_141644150* next;      // 0xa0
};

struct Table_141644150
{
    char pad00[4];
    uint32_t capacity;          // 0x04
    uint32_t freeCount;         // 0x08
    uint32_t freeIdx;           // 0x0c
    char pad10[8];
    ScrapHeap_141644150* heap;  // 0x18
    Entry_141644150* entries;   // 0x20
};

bool BSTScatterTableKernel_SetAt_25(Table_141644150* table, Entry_141644150* entries, uint32_t hash, Entry_141644150* entry) throw();

// src: PC_PDB_2019 0x141644150
void BSTScatterTableBase_Rehash_13(Table_141644150* table)
{
    uint32_t oldCapacity = table->capacity;
    Entry_141644150* oldEntries = table->entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
    Entry_141644150* newEntries = (Entry_141644150*)ScrapHeap_Allocate(table->heap, (uint64_t)newCapacity * sizeof(Entry_141644150), 16);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->freeIdx = newCapacity;
    table->entries = newEntries;
    if (newEntries)
    {
        Entry_141644150* p = newEntries;
        for (uint32_t n = newCapacity; n != 0; n--, p++)
            p->next = 0;
    }
    if (oldEntries)
    {
        Entry_141644150* it = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0)
        {
            remaining--;
            if (it->next)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, (uint64_t)it->key, 0);
                BSTScatterTableKernel_SetAt_25(table, table->entries, hash, it);
            }
            it++;
        }
        ScrapHeap_Deallocate(table->heap, oldEntries);
    }
}
}   // namespace f4m_141644150

// @f4 0x141644220
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedTweenerModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:916
namespace f4m_141644230 {
void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);  // CRC32 of the key

struct TableEntry
{
	void*       key;          // 00
	uint8_t     value[0x68];  // 08
	TableEntry* next;         // 70 (nullptr = empty slot)
};

struct TableAllocator
{
	void* ScrapHeap_Allocate(uint64_t a_size, uint32_t a_alignment);  // allocate
	void ScrapHeap_Deallocate(void* a_block);                           // free
};

// src: reasoned - doubles the scatter table (8 slots when empty) and re-inserts every entry.
struct GrowableTable
{
	void BSTScatterTableKernel_SetAt_26(TableEntry* a_entries, uint32_t a_hash, TableEntry* a_entry);  // insert during rehash
	void BSTScatterTableBase_Rehash_14();

	uint32_t        unk00;      // 00
	uint32_t        capacity;   // 04
	uint32_t        freeCount;  // 08
	uint32_t        goodSize;   // 0C
	uint64_t        unk10;      // 10
	TableAllocator* allocator;  // 18
	TableEntry*     entries;    // 20
};

void GrowableTable::BSTScatterTableBase_Rehash_14()
{
	uint32_t oldCapacity = capacity;
	TableEntry* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	TableEntry* fresh = static_cast<TableEntry*>(allocator->ScrapHeap_Allocate(static_cast<uint64_t>(newCapacity) * sizeof(TableEntry), 0x10));
	capacity = newCapacity;
	freeCount = newCapacity;
	goodSize = newCapacity;
	entries = fresh;
	if (fresh) {
		TableEntry* entry = fresh;
		for (uint32_t n = newCapacity; n; --n, ++entry)
			entry->next = 0;
	}
	if (oldEntries) {
		TableEntry* entry = oldEntries;
		for (uint32_t n = oldCapacity; n; ++entry) {
			--n;
			if (entry->next) {
				uint32_t hash;
				BSCRC32_GenerateCRC(&hash, entry->key, 0);
				BSTScatterTableKernel_SetAt_26(entries, hash, entry);
			}
		}
		allocator->ScrapHeap_Deallocate(oldEntries);
	}
}
}   // namespace f4m_141644230

// @f4 0x1416443c0
// BSTArray<BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>,BSTSmallArrayHeapAllocator<24> >::Remove   bstarray.inl:1040
namespace f4m_1416443d0 {
// src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity : 31;     // 0x00
    uint32_t isLocal : 1;       // bit 31: elements stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct BSTTuple_int_PushediStateInfo
{
    char data[24];
};

template <class T, class Allocator>
class BSTArray;

template <>
class BSTArray<BSTTuple_int_PushediStateInfo, BSTSmallArrayHeapAllocator<24> > : public BSTSmallArrayHeapAllocator<24>
{
public:
    void Remove(uint32_t aiIndex, uint32_t aiHowMany);
    void* Data() { return isLocal ? (void*)local : heap; }

    BSTArrayBase base;          // 0x20
};

// src: PC_PDB_2019 0x1416443d0
void BSTArray<BSTTuple_int_PushediStateInfo, BSTSmallArrayHeapAllocator<24> >::Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == base.size)
    {
        if (Data())
            base.size = 0;
        return;
    }
    uint32_t count = base.size - aiIndex - aiHowMany;
    base.MoveItems(Data(), aiIndex, aiIndex + aiHowMany, count, sizeof(BSTTuple_int_PushediStateInfo));
    base.size -= aiHowMany;
}
}   // namespace f4m_1416443d0

// @f4 0x141644520
// BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo,BSTSmallArrayHeapAllocator<24> >::Remove   bstarray.inl:1040
namespace f4m_141644530 {
// A fixed string is one pointer, with an out-of-line destructor.  src: PC_PDB_2019
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

namespace BShkbAnimationGraph {

// A pushed speed contour entry: the fixed string lies at offset 0x08.  src: PC_PDB_2019
struct PushedSpeedContourInfo {
    uint64_t contourId;
    BSFixedString contourName;
    uint64_t speed;
};

}  // namespace BShkbAnimationGraph

// The small-array allocator keeps one element inline when the high bit of flags is set.  src: RTTI
template <unsigned int ITEM_SIZE>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t flags;
    uint32_t reserved;
    union {
        void* heapData;
        uint8_t inlineStorage[ITEM_SIZE];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Remove(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x141644530
template <>
void BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo,
              BSTSmallArrayHeapAllocator<24> >::Remove(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef BShkbAnimationGraph::PushedSpeedContourInfo T;
    uint32_t* pSize = &this->BSTArrayBase::size;
    const uint32_t count = *pSize;

    if (aiHowMany == count)
    {
        T* elements = (flags >> 31) ? reinterpret_cast<T*>(inlineStorage)
                                    : reinterpret_cast<T*>(heapData);
        if (elements)
        {
            T* cursor = (flags >> 31) ? reinterpret_cast<T*>(inlineStorage)
                                      : reinterpret_cast<T*>(heapData);
            for (uint32_t i = 0; i < count; ++i)
                cursor[i].contourName.~BSFixedString();
            *pSize = 0;
        }
    }
    else
    {
        T* elements = (flags & 0x80000000u) ? reinterpret_cast<T*>(inlineStorage)
                                            : reinterpret_cast<T*>(heapData);
        T* first = elements + aiIndex;
        for (uint32_t i = 0; i < aiHowMany; ++i)
            first[i].contourName.~BSFixedString();

        const uint32_t remaining = *pSize - aiIndex - aiHowMany;
        T* moved = (flags & 0x80000000u) ? reinterpret_cast<T*>(inlineStorage)
                                         : reinterpret_cast<T*>(heapData);
        reinterpret_cast<BSTArrayBase*>(pSize)->MoveItems(moved, aiIndex, aiIndex + aiHowMany,
                                                          remaining, sizeof(T));
        *pSize -= aiHowMany;
    }
}
}   // namespace f4m_141644530

// @f4 0x141644630
// BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo,BSTSmallArrayHeapAllocator<24> >::RemoveAt   bstarray.inl:1076
namespace f4m_141644640 {
// One stored element; 0x18 bytes each.  src: reasoned name
struct Element {
    char data[0x18];
};

// A cursor that points at one element of a SmallArray.  src: reasoned name
struct Iterator {
    Element* item;
};

// A small array that keeps one element inline until it grows.  src: reasoned name
struct SmallArray {
    uint32_t flags;          // +0x00, bit 31 set while the element is inline
    uint32_t pad04;          // +0x04
    union {
        void* heap;          // +0x08
        char inlineData[0x18];
    } storage;
    uint32_t count;          // +0x20
};

// src: reasoned name
inline Element* Begin(SmallArray* self)
{
    if ((self->flags & 0x80000000u) != 0)
        return (Element*)&self->storage;
    return (Element*)self->storage.heap;
}

extern "C" void BSTArray_Remove_3(SmallArray* self, uint32_t index, uint32_t count);

// Removes the element at the cursor's position and reports the new element at
// that index, or NULL when the array is now empty.  src: reasoned name
extern "C" Element** BSTArray_RemoveAt(SmallArray* self, Element** result, Iterator* position)
{
    Iterator item = *position;
    uint32_t index = (uint32_t)(item.item - Begin(self));
    BSTArray_Remove_3(self, index, 1);
    if (self->count == 0)
        *result = NULL;
    else
        *result = Begin(self) + index;
    return result;
}
}   // namespace f4m_141644640

// @f4 0x1416446d0
// BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo,BSTSmallArrayHeapAllocator<24> >::RemoveFast   bstarray.inl:1121
namespace f4m_1416446e0 {
// One stored element; 0x18 bytes each.  src: reasoned name
struct Element {
    char data[0x18];
};

// A cursor that points at one element of a SmallArray.  src: reasoned name
struct Iterator {
    Element* item;
};

// A small array that keeps one element inline until it grows.  src: reasoned name
struct SmallArray {
    uint32_t flags;          // +0x00, bit 31 set while the element is inline
    uint32_t pad04;          // +0x04
    union {
        void* heap;          // +0x08
        char inlineData[0x18];
    } storage;
    uint32_t count;          // +0x20
};

// src: reasoned name
inline Element* Begin(SmallArray* self)
{
    if ((self->flags & 0x80000000u) != 0)
        return (Element*)&self->storage;
    return (Element*)self->storage.heap;
}

extern "C" void BSTArray_RemoveFast(SmallArray* self, uint32_t index, uint32_t count);

// Removes the element at the cursor's position and reports the new element at
// that index, or NULL when the array is now empty.  src: reasoned name
extern "C" Element** BSTArray_RemoveFast_2(SmallArray* self, Element** result, Iterator* position)
{
    Iterator item = *position;
    uint32_t index = (uint32_t)(item.item - Begin(self));
    BSTArray_RemoveFast(self, index, 1);
    if (self->count == 0)
        *result = NULL;
    else
        *result = Begin(self) + index;
    return result;
}
}   // namespace f4m_1416446e0

// @f4 0x141644770
// BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo,BSTSmallArrayHeapAllocator<24> >::RemoveFast   bstarray.inl:1146
namespace f4m_141644780 {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

class BShkbAnimationGraph {
public:
    struct PushedSpeedContourInfo {
        unsigned char prefix[8];
        BSFixedString name;
        unsigned char suffix[8];
    };
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        void* heap;
        unsigned char local[N];
    };
    void* buffer() { return (capacity & 0x80000000U) ? local : heap; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x141644780
template <>
void BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24> >::RemoveFast(
    unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef BShkbAnimationGraph::PushedSpeedContourInfo Element;
    const unsigned int remaining = size - aiIndex - aiHowMany;
    const unsigned int moved = remaining < aiHowMany ? remaining : aiHowMany;
    Element* item = static_cast<Element*>(buffer()) + aiIndex;
    if (aiHowMany) {
        size_t count = aiHowMany;
        do {
            item->~Element();
            ++item;
        } while (--count);
    }
    const unsigned int source = size - moved;
    MoveItems(buffer(), aiIndex, source, moved, sizeof(Element));
    size -= aiHowMany;
}
}   // namespace f4m_141644780

// @f4 0x141644940
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::ClipGeneratorSaveData>,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_141644950 {
struct Node
{
    uint8_t unknown000[0x300];
    Node* unknown300;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_2(Object* object, bool removeNow)
{
    Node* node = object->head;
    Node* next = node->unknown300;
    if (node == object->tail)
    {
        object->headLink = &object->head;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (removeNow)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->head = next;
    }
    else
    {
        node->unknown300 = object->unknown020;
        Node* previousHead = object->head;
        object->head = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_141644950

// @f4 0x1416449c0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedDirectAtModifierData>,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1416449d0 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* queue, void* page);

struct Page_1416449d0 {
    uint8_t items[0x1200];
    Page_1416449d0* next;
};

struct ChunkQueue_1416449d0 {
    uint64_t unk00;
    Page_1416449d0* head;
    Page_1416449d0** tailNext;
    Page_1416449d0* tail;
    Page_1416449d0* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_1416449d0(ChunkQueue_1416449d0* queue, bool freePages) {
    Page_1416449d0* cur = queue->head;
    Page_1416449d0* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (freePages) {
        BSTObjectArenaScrapAlloc_Deallocate(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace f4m_1416449d0

// @f4 0x141644a40
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedLayerGeneratorData>,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_141644a50 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_4(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_141644a50

// @f4 0x141644ac0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedLookAtModifierData>,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_141644ad0 {
// Released when the current link is dropped: src: shared symbol map (callee of the target).
void BSTObjectArenaScrapAlloc_Deallocate(void* obj);

// An element of the intrusive list.  Its link pointer sits at offset 0xb00; the
// preceding storage is a stand-in field until the real type joins the headers.
struct ListNode {
    uint64_t unk000[0x160];   // storage ahead of the link
    ListNode* link;           // +0xb00
};

// The list header embedded in the owning object.  Stand-in fields are named at
// their offsets until the real header is added to the shared headers.
struct ListHeader {
    void*       unk00;   // +0x00
    ListNode*   cur;     // +0x08
    ListNode**  unk10;   // +0x10, points back at &cur
    ListNode*   unk18;   // +0x18
    ListNode*   unk20;   // +0x20
    ListNode*   unk28;   // +0x28
    ListNode*   unk30;   // +0x30
};

// Advances the current link, releasing the previous owner when requested.
void BSTObjectArena_RemoveHeadPage_5(ListHeader* self, bool release)
{
    int flag = release;
    ListNode** slot = &self->cur;
    ListNode* node = *slot;
    ListNode* prev = node->link;
    if (node == self->unk18) {
        self->unk10 = slot;
        self->unk28 = nullptr;
        self->unk30 = nullptr;
        self->unk18 = nullptr;
    } else {
        self->unk30 = prev;
    }
    if ((unsigned char)flag) {
        BSTObjectArenaScrapAlloc_Deallocate(self);
        *slot = prev;
    } else {
        ListNode* saved = self->unk20;
        node->link = saved;
        ListNode* old = *slot;
        *slot = prev;
        self->unk20 = old;
    }
}
}   // namespace f4m_141644ad0

// @f4 0x141644b40
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData>,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_141644b50 {
// Queue node; the link to the next node is at 0x300.
struct QueueNode
{
    uint8_t data[0x300];
    QueueNode* next;  // 0x300
};

// Intrusive queue with a free list of recycled nodes.
struct NodeQueue
{
    uint64_t unk00;
    QueueNode* head;       // 0x08
    QueueNode** tailLink;  // 0x10
    QueueNode* tail;       // 0x18
    QueueNode* freeList;   // 0x20
    QueueNode* unk28;      // 0x28
    QueueNode* cursor;     // 0x30

    void BSTObjectArena_RemoveHeadPage_6(bool release);
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node, either releasing it or putting it on the free list.
void NodeQueue::BSTObjectArena_RemoveHeadPage_6(bool release)
{
    QueueNode* node = head;
    QueueNode* next = node->next;
    if (node == tail)
    {
        tailLink = &head;
        unk28 = 0;
        cursor = 0;
        tail = 0;
    }
    else
    {
        cursor = next;
    }
    if (release)
    {
        BSTObjectArenaScrapAlloc_Deallocate(this, node);
        head = next;
    }
    else
    {
        node->next = freeList;
        freeList = head;
        head = next;
    }
}
}   // namespace f4m_141644b50

// @f4 0x141644bc0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedPoseMatchingGenData>,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_141644bd0 {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(List* list, Entry* entry);

void BSTObjectArena_RemoveHeadPage_7(List* list, bool removeNow)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (removeNow)
    {
        BSTObjectArenaScrapAlloc_Deallocate(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace f4m_141644bd0

// @f4 0x141644c40
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedStateMachineData>,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_141644c50 {
struct Node
{
    uint8_t unknown000[0x500];
    Node* unknown500;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_8(Object* object, bool flag)
{
    Node** headLink = &object->unknown008;
    Node* node = *headLink;
    Node* next = node->unknown500;
    if (node == object->unknown018)
    {
        object->unknown010 = headLink;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        *headLink = next;
        return;
    }
    node->unknown500 = object->unknown020;
    Node* previousHead = *headLink;
    *headLink = next;
    object->unknown020 = previousHead;
}
}   // namespace f4m_141644c50

// @f4 0x141644cc0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedSyncClipGenData>,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_141644cd0 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* queue, void* page);

struct Page_141644cd0 {
    uint8_t items[0x1400];
    Page_141644cd0* next;
};

struct ChunkQueue_141644cd0 {
    uint64_t unk00;
    Page_141644cd0* head;
    Page_141644cd0** tailNext;
    Page_141644cd0* tail;
    Page_141644cd0* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_141644cd0(ChunkQueue_141644cd0* queue, bool freePages) {
    Page_141644cd0* cur = queue->head;
    Page_141644cd0* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (freePages) {
        BSTObjectArenaScrapAlloc_Deallocate(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace f4m_141644cd0

// @f4 0x141644d40
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedTweenerModifierData>,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_141644d50 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* queue, void* page);

struct Page_141644d50 {
    uint8_t items[0xe00];
    Page_141644d50* next;
};

struct ChunkQueue_141644d50 {
    uint64_t unk00;
    Page_141644d50* head;
    Page_141644d50** tailNext;
    Page_141644d50* tail;
    Page_141644d50* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_141644d50(ChunkQueue_141644d50* queue, bool freePages) {
    Page_141644d50* cur = queue->head;
    Page_141644d50* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (freePages) {
        BSTObjectArenaScrapAlloc_Deallocate(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace f4m_141644d50

// @f4 0x141644f40
// BSTObjectArena<BShkbUtils::SavedActiveTransitionInfo,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_141644f50 {
// A 0x900-byte block of pooled items followed by the link to the next block.
struct PoolBlock
{
    uint8_t items[0x900];
    PoolBlock* next;  // 0x900
};

// Pool of chained blocks with a list of free blocks for reuse.
struct BlockPool
{
    void* owner;              // 0x00
    PoolBlock* head;          // 0x08
    PoolBlock** tailLink;     // 0x10
    PoolBlock* currentBlock;  // 0x18
    PoolBlock* freeBlocks;    // 0x20
    void* cursor;             // 0x28
    PoolBlock* readBlock;     // 0x30

    void BSTObjectArena_RemoveHeadPage_14(bool release);
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockPool* pool, PoolBlock* block);

// Removes the first block from the chain, releasing it or keeping it on the free list.
void BlockPool::BSTObjectArena_RemoveHeadPage_14(bool release)
{
    PoolBlock* block = head;
    PoolBlock* next = block->next;
    if (block == currentBlock)
    {
        tailLink = &head;
        cursor = 0;
        readBlock = 0;
        currentBlock = 0;
    }
    else
    {
        readBlock = next;
    }
    if (release)
    {
        BSTObjectArenaScrapAlloc_Deallocate(this, block);
        head = next;
    }
    else
    {
        block->next = freeBlocks;
        PoolBlock* removed = head;
        head = next;
        freeBlocks = removed;
    }
}
}   // namespace f4m_141644f50

// @f4 0x141644fc0
// BSTObjectArena<BShkbUtils::SavedIntervalTransitionInfo,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_141644fd0 {
struct Node
{
    uint8_t unknown000[0x300];
    Node* unknown300;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_15(Object* object, bool removeNow)
{
    Node* node = object->head;
    Node* next = node->unknown300;
    if (node == object->tail)
    {
        object->headLink = &object->head;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (removeNow)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->head = next;
    }
    else
    {
        node->unknown300 = object->unknown020;
        Node* previousHead = object->head;
        object->head = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_141644fd0

// @f4 0x141645040
// BSTObjectArena<BShkbUtils::SavedLayerData,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_141645050 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_16(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_141645050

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

// @f4 0x141645410
// BSTArray<BShkbAnimationGraph::DeferredMove,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_141645420 {
struct BShkbAnimationGraph_DeferredMove;  // BShkbAnimationGraph::DeferredMove
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BShkbAnimationGraph::DeferredMove, BSTArrayHeapAllocator>
struct BShkbAnimationGraph_DeferredMoveArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BShkbAnimationGraph_DeferredMoveArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 48  /* sizeof(BShkbAnimationGraph::DeferredMove) */);
}
}   // namespace f4m_141645420

// @f4 0x141645490
// BSTArray<BShkbUtils::SavedLookAtModifierBoneData,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1416454a0 {
struct BShkbUtils_SavedLookAtModifierBoneData;  // BShkbUtils::SavedLookAtModifierBoneData
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BShkbUtils::SavedLookAtModifierBoneData, BSScrapArrayAllocator>
struct BShkbUtils_SavedLookAtModifierBoneDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BShkbUtils_SavedLookAtModifierBoneDataArrayScrap::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 252  /* sizeof(BShkbUtils::SavedLookAtModifierBoneData) */);
}
}   // namespace f4m_1416454a0

// @f4 0x141645b60
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::ClipGeneratorSaveData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:370
namespace f4m_141645b70 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_19(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_141645b70

// @f4 0x141645d00
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedDirectAtModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllo   bstscattertable.h:370
namespace f4m_141645d10 {
struct ScatterEntry_141645d10 {
    uint64_t key;
    uint8_t val[136];
    ScatterEntry_141645d10* next;
};

struct ScatterTable_141645d10;

extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_141645d10 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141645d10* sentinel;

    __forceinline ScatterEntry_141645d10* GetNewEntry(ScatterEntry_141645d10* entries) {
        ScatterEntry_141645d10* freeEntry = 0;
        if (freeCount) {
            uint32_t mask = capacity - 1;
            do {
                lastFreeIndex = (lastFreeIndex - 1) & mask;
                ScatterEntry_141645d10* cand = &entries[lastFreeIndex];
                if (!cand->next) {
                    freeEntry = cand;
                }
            } while (!freeEntry);
            --freeCount;
        }
        return freeEntry;
    }
    bool SetAt(ScatterEntry_141645d10* entries, uint32_t hash, ScatterEntry_141645d10* srcEntry);
};

// src: PC_PDB_2019 0x141645d10
bool ScatterTable_141645d10::SetAt(ScatterEntry_141645d10* entries, uint32_t hash, ScatterEntry_141645d10* srcEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry_141645d10* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry_141645d10), srcEntry, sizeof(ScatterEntry_141645d10));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141645d10* freeEntry = GetNewEntry(entries);
            uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
            ScatterEntry_141645d10* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry_141645d10), srcEntry, sizeof(ScatterEntry_141645d10));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry_141645d10), entry, sizeof(ScatterEntry_141645d10));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry_141645d10), srcEntry, sizeof(ScatterEntry_141645d10));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_141645d10

// @f4 0x141645ec0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedLayerGeneratorData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:370
namespace f4m_141645ed0 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_5(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_20(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_5(table, entries);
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
}   // namespace f4m_141645ed0

// @f4 0x141646010
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedLookAtModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:370
namespace f4m_141646020 {
extern "C" uint32_t __fastcall BSCRC32_GenerateCRC(uint32_t* hashOut, uint64_t key, uint32_t seed);

struct _141646020_Entry {
    uint64_t key;
    uint8_t data[0x50];
    _141646020_Entry* next;
};


class _141646020_Table {
public:
    uint32_t unk0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t freeCursor;
    _141646020_Entry* sentinel;

    // src: reasoned name
    bool InsertEntry(_141646020_Entry* entries, uint32_t hash, const _141646020_Entry* src);
};


// Inserts a 48-byte scatter-table entry with Robin-Hood-style chain relocation.
bool _141646020_Table::InsertEntry(_141646020_Entry* entries, uint32_t hash, const _141646020_Entry* src) {
    if (entries) {
        uint32_t mask = cap - 1;
        _141646020_Entry* slot = entries + (hash & mask);
        if (!slot->next) {
            memcpy_s(slot, sizeof(*slot), src, sizeof(*slot));
            slot->next = sentinel;
            --freeCount;
            return true;
        }
        _141646020_Entry* freeSlot = 0;
        if (freeCount) {
            do {
                freeCursor = (freeCursor - 1) & mask;
                _141646020_Entry* cand = entries + freeCursor;
                if (!cand->next) {
                    freeSlot = cand;
                }
            } while (!freeSlot);
            --freeCount;
        }
        uint32_t bh;
        BSCRC32_GenerateCRC(&bh, slot->key, 0);
        _141646020_Entry* head = entries + (bh & (cap - 1));
        if (slot == head) {
            memcpy_s(freeSlot, sizeof(*slot), src, sizeof(*slot));
            freeSlot->next = slot->next;
            slot->next = freeSlot;
        } else {
            _141646020_Entry* prev = head;
            while (prev->next != slot) {
                prev = prev->next;
            }
            memcpy_s(freeSlot, sizeof(*slot), slot, sizeof(*slot));
            prev->next = freeSlot;
            memcpy_s(slot, sizeof(*slot), src, sizeof(*slot));
            slot->next = sentinel;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_141646020

// @f4 0x1416461b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableSc   bstscattertable.h:370
namespace f4m_1416461c0 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_22(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_1416461c0

// @f4 0x141646350
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedPoseMatchingGenData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:370
namespace f4m_141646360 {
struct HashEntry
{
    uint64_t key;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_11(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts an entry into a chained scatter table, moving the resident entry when it is not in its home bucket.
bool BSTScatterTableKernel_SetAt_23(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_11(table, entries);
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
}   // namespace f4m_141646360

// @f4 0x1416464a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedStateMachineData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:370
namespace f4m_1416464b0 {
extern "C" uint32_t __fastcall BSCRC32_GenerateCRC(uint32_t* hashOut, uint64_t key, uint32_t seed);

struct _1416464b0_Entry {
    uint64_t key;
    uint8_t data[0x20];
    _1416464b0_Entry* next;
};


class _1416464b0_Table {
public:
    uint32_t unk0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t freeCursor;
    _1416464b0_Entry* sentinel;

    // src: reasoned name
    bool InsertEntry(_1416464b0_Entry* entries, uint32_t hash, const _1416464b0_Entry* src);
};


// Inserts a 48-byte scatter-table entry with Robin-Hood-style chain relocation.
bool _1416464b0_Table::InsertEntry(_1416464b0_Entry* entries, uint32_t hash, const _1416464b0_Entry* src) {
    if (entries) {
        uint32_t mask = cap - 1;
        _1416464b0_Entry* slot = entries + (hash & mask);
        if (!slot->next) {
            memcpy_s(slot, sizeof(*slot), src, sizeof(*slot));
            slot->next = sentinel;
            --freeCount;
            return true;
        }
        _1416464b0_Entry* freeSlot = 0;
        if (freeCount) {
            do {
                freeCursor = (freeCursor - 1) & mask;
                _1416464b0_Entry* cand = entries + freeCursor;
                if (!cand->next) {
                    freeSlot = cand;
                }
            } while (!freeSlot);
            --freeCount;
        }
        uint32_t bh;
        BSCRC32_GenerateCRC(&bh, slot->key, 0);
        _1416464b0_Entry* head = entries + (bh & (cap - 1));
        if (slot == head) {
            memcpy_s(freeSlot, sizeof(*slot), src, sizeof(*slot));
            freeSlot->next = slot->next;
            slot->next = freeSlot;
        } else {
            _1416464b0_Entry* prev = head;
            while (prev->next != slot) {
                prev = prev->next;
            }
            memcpy_s(freeSlot, sizeof(*slot), slot, sizeof(*slot));
            prev->next = freeSlot;
            memcpy_s(slot, sizeof(*slot), src, sizeof(*slot));
            slot->next = sentinel;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1416464b0

// @f4 0x141646640
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedSyncClipGenData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator   bstscattertable.h:370
namespace f4m_141646650 {
struct ScatterEntry_141646650 {
    uint64_t key;
    uint8_t val[152];
    ScatterEntry_141646650* next;
};

struct ScatterTable_141646650;

extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_141646650 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141646650* sentinel;

    __forceinline ScatterEntry_141646650* GetNewEntry(ScatterEntry_141646650* entries) {
        ScatterEntry_141646650* freeEntry = 0;
        if (freeCount) {
            uint32_t mask = capacity - 1;
            do {
                lastFreeIndex = (lastFreeIndex - 1) & mask;
                ScatterEntry_141646650* cand = &entries[lastFreeIndex];
                if (!cand->next) {
                    freeEntry = cand;
                }
            } while (!freeEntry);
            --freeCount;
        }
        return freeEntry;
    }
    bool SetAt(ScatterEntry_141646650* entries, uint32_t hash, ScatterEntry_141646650* srcEntry);
};

// src: PC_PDB_2019 0x141646650
bool ScatterTable_141646650::SetAt(ScatterEntry_141646650* entries, uint32_t hash, ScatterEntry_141646650* srcEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry_141646650* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry_141646650), srcEntry, sizeof(ScatterEntry_141646650));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141646650* freeEntry = GetNewEntry(entries);
            uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
            ScatterEntry_141646650* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry_141646650), srcEntry, sizeof(ScatterEntry_141646650));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry_141646650), entry, sizeof(ScatterEntry_141646650));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry_141646650), srcEntry, sizeof(ScatterEntry_141646650));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_141646650

// @f4 0x141646800
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedTweenerModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:370
namespace f4m_141646810 {
struct ScatterEntry_141646810 {
    uint64_t key;
    uint8_t val[104];
    ScatterEntry_141646810* next;
};

struct ScatterTable_141646810;

extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_141646810 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141646810* sentinel;

    __forceinline ScatterEntry_141646810* GetNewEntry(ScatterEntry_141646810* entries) {
        ScatterEntry_141646810* freeEntry = 0;
        if (freeCount) {
            uint32_t mask = capacity - 1;
            do {
                lastFreeIndex = (lastFreeIndex - 1) & mask;
                ScatterEntry_141646810* cand = &entries[lastFreeIndex];
                if (!cand->next) {
                    freeEntry = cand;
                }
            } while (!freeEntry);
            --freeCount;
        }
        return freeEntry;
    }
    bool SetAt(ScatterEntry_141646810* entries, uint32_t hash, ScatterEntry_141646810* srcEntry);
};

// src: PC_PDB_2019 0x141646810
bool ScatterTable_141646810::SetAt(ScatterEntry_141646810* entries, uint32_t hash, ScatterEntry_141646810* srcEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry_141646810* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry_141646810), srcEntry, sizeof(ScatterEntry_141646810));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141646810* freeEntry = GetNewEntry(entries);
            uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
            ScatterEntry_141646810* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry_141646810), srcEntry, sizeof(ScatterEntry_141646810));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry_141646810), entry, sizeof(ScatterEntry_141646810));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry_141646810), srcEntry, sizeof(ScatterEntry_141646810));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_141646810

// @f4 0x141646d30
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::ClipGeneratorSaveData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<   bstscattertable.h:1077
namespace f4m_141646d40 {
struct HashMap_141646d40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_10(HashMap_141646d40* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_6(HashMap_141646d40* map);

void BSTScatterTableBase_SetAtImpl_19(HashMap_141646d40* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_10(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_6(map);
}
}   // namespace f4m_141646d40

// @f4 0x141646dc0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedDirectAtModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:1077
namespace f4m_141646dd0 {
struct HashMap_141646dd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_11(HashMap_141646dd0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_7(HashMap_141646dd0* map);

void BSTScatterTableBase_SetAtImpl_20(HashMap_141646dd0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_11(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_7(map);
}
}   // namespace f4m_141646dd0

// @f4 0x141646e50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedLayerGeneratorData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:1077
namespace f4m_141646e60 {
struct HashMap_141646e60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_4(HashMap_141646e60* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_8(HashMap_141646e60* map);

void BSTScatterTableBase_SetAtImpl_21(HashMap_141646e60* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_4(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_8(map);
}
}   // namespace f4m_141646e60

// @f4 0x141646ee0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedLookAtModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:1077
namespace f4m_141646ef0 {
struct HashMap_141646ef0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_5(HashMap_141646ef0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_9(HashMap_141646ef0* map);

void BSTScatterTableBase_SetAtImpl_22(HashMap_141646ef0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_5(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_9(map);
}
}   // namespace f4m_141646ef0

// @f4 0x141646f70
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScra   bstscattertable.h:1077
namespace f4m_141646f80 {
struct HashMap_141646f80
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_6(HashMap_141646f80* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_10(HashMap_141646f80* map);

void BSTScatterTableBase_SetAtImpl_23(HashMap_141646f80* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_6(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_10(map);
}
}   // namespace f4m_141646f80

// @f4 0x141647000
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedPoseMatchingGenData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:1077
namespace f4m_141647010 {
struct HashMap_141647010
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_12(HashMap_141647010* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_11(HashMap_141647010* map);

void BSTScatterTableBase_SetAtImpl_24(HashMap_141647010* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_12(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_11(map);
}
}   // namespace f4m_141647010

// @f4 0x141647090
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedStateMachineData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<   bstscattertable.h:1077
namespace f4m_1416470a0 {
struct HashMap_1416470a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_7(HashMap_1416470a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_12(HashMap_1416470a0* map);

void BSTScatterTableBase_SetAtImpl_25(HashMap_1416470a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_7(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_12(map);
}
}   // namespace f4m_1416470a0

// @f4 0x141647120
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedSyncClipGenData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<B   bstscattertable.h:1077
namespace f4m_141647130 {
struct HashMap_141647130
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_13(HashMap_141647130* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_13(HashMap_141647130* map);

void BSTScatterTableBase_SetAtImpl_26(HashMap_141647130* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_13(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_13(map);
}
}   // namespace f4m_141647130

// @f4 0x1416471b0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedTweenerModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:1077
namespace f4m_1416471c0 {
struct HashMap_1416471c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_14(HashMap_1416471c0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_14(HashMap_1416471c0* map);

void BSTScatterTableBase_SetAtImpl_27(HashMap_1416471c0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_14(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_14(map);
}
}   // namespace f4m_1416471c0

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

// @f4 0x141647450
// BSTArray<BShkbUtils::SavedLookAtModifierBoneData,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_141647460 {
// src: reasoned name. BSTArray<T, BSScrapArrayAllocator>::resize for a 0xfc-byte element type (the allocator layout
// {scrap heap, data, capacity} and its functor come from RTTI): grows the block when needed (first allocation or
// reallocation keeping the current items), default-constructs any added items and sets the new size.

class ScrapHeap;

struct Item0FC;

struct Item0FCScrapArray : BSScrapArrayAllocator
{
    bool resize(uint32_t newSize);
    void BSTArray_ConstructDefaultItems_4(uint32_t index, uint32_t count);   // default-constructs items [index, index + count)

    uint32_t size;       // 18
};

bool Item0FCScrapArray::resize(uint32_t newSize)
{
    bool ok = true;
    if (newSize == 0) {
        if (data)
            size = 0;
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0)
            ok = Allocate(newSize, 0xfc);
        else
            ok = Reallocate(newSize, size, 0, 0, 0xfc);
        if (ok)
            BSTArray_ConstructDefaultItems_4(size, newSize - size);
    } else if (newSize >= size) {
        BSTArray_ConstructDefaultItems_4(size, newSize - size);
    }
    if (ok)
        size = newSize;
    return ok;
}
}   // namespace f4m_141647460

// @f4 0x141647630
// BSTScatterTableDefaultKVStorage<BSFixedString,BShkbUtils::ClipGeneratorSaveData>::SetValue   bstscattertable.h:1617
namespace f4m_141647640 {
struct Inner
{
    uint8_t unknown000[8];
    uint32_t value;
};

struct Object
{
    uint8_t unknown000[8];
    Inner inner;
};

void BSFixedString_op_assign(Inner* inner);

void BSTScatterTableDefaultKVStorage_SetValue(Object* object, const Inner* source)
{
    Inner* nested = &object->inner;
    BSFixedString_op_assign(nested);
    nested->value = source->value;
}
}   // namespace f4m_141647640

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

// @f4 0x141647750
// BSTScatterTableDefaultKVStorage<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData>::SetValue   bstscattertable.h:1617
namespace f4m_141647760 {
// Copies the shared base part of the record.  src: reasoned name
extern "C" void BSFixedString_op_assign(void* aDestination, const void* aSource);

// The record body: an 8-byte base followed by three 16-bit fields.
// src: reasoned name
struct RecordBody
{
    char m_base[0x08];           // +0x00
    unsigned short m_usField08;  // +0x08
    unsigned short m_usField0A;  // +0x0A
    unsigned short m_usField0C;  // +0x0C
};

// The destination record: an 8-byte pad then the body.
// src: reasoned name
struct RecordDestination
{
    char pad0[0x08];
    RecordBody m_body;  // +0x08
};

// Copies the record body into the destination.
// src: reasoned name
void BSTScatterTableDefaultKVStorage_SetValue_3(RecordDestination* self, const RecordBody* src)
{
    RecordBody* body = &self->m_body;
    BSFixedString_op_assign(body, src);
    body->m_usField08 = src->m_usField08;
    body->m_usField0A = src->m_usField0A;
    body->m_usField0C = src->m_usField0C;
}
}   // namespace f4m_141647760

// @f4 0x1416477b0
// BSTScatterTableDefaultKVStorage<BSFixedString,BShkbUtils::SavedStateMachineData>::SetValue   bstscattertable.h:1617
namespace f4m_1416477c0 {
struct Object
{
    uint8_t unknown000[8];
    uint64_t field008;
    uint32_t field010;
    uint16_t field014;
    uint16_t field016;
    uint16_t field018;
    uint16_t field01a;
};

struct Container
{
    uint8_t unknown000[8];
    Object object;
};

void BSFixedString_op_assign(Object* object);

void BSTScatterTableDefaultKVStorage_SetValue_4(Container* container, const Object* source)
{
    Object* target = &container->object;
    BSFixedString_op_assign(target);
    target->field008 = source->field008;
    target->field010 = source->field010;
    target->field014 = source->field014;
    target->field016 = source->field016;
    target->field018 = source->field018;
    target->field01a = source->field01a;
}
}   // namespace f4m_1416477c0

// @f4 0x141647980
// BSTScatterTableEntry<BSFixedString,BShkbUtils::ClipGeneratorSaveData,BSTScatterTableDefaultKVStorage>::SetValue   bstscattertable.h:79
namespace f4m_141647990 {
struct Inner
{
    uint8_t unknown000[8];
    uint32_t value;
};

struct Object
{
    uint8_t unknown000[8];
    Inner inner;
};

void BSFixedString_op_assign(Inner* inner);

void BSTScatterTableEntry_SetValue(Object* object, const Inner* source)
{
    Inner* nested = &object->inner;
    BSFixedString_op_assign(nested);
    nested->value = source->value;
}
}   // namespace f4m_141647990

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

// @f4 0x141647aa0
// BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData,BSTScatterTableDefaultKVStorage>::SetValue   bstscattertable.h:79
namespace f4m_141647ab0 {
struct NameHandle_141647ab0 {
    const char* data;
};

struct Settings_141647ab0 {
    NameHandle_141647ab0 name;      // 0x00
    uint16_t first;                 // 0x08
    uint16_t second;                // 0x0a
    uint16_t third;                 // 0x0c
};

struct Owner_141647ab0 {
    char pad00[8];
    Settings_141647ab0 settings;    // 0x08
};

NameHandle_141647ab0* BSFixedString_op_assign(NameHandle_141647ab0* dst, const NameHandle_141647ab0* src) throw();

void BSTScatterTableEntry_SetValue_3(Owner_141647ab0* self, const Settings_141647ab0* src)
{
    Settings_141647ab0* dst = &self->settings;
    BSFixedString_op_assign(&dst->name, &src->name);
    dst->first = src->first;
    dst->second = src->second;
    dst->third = src->third;
}
}   // namespace f4m_141647ab0

// @f4 0x141647b00
// BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedStateMachineData,BSTScatterTableDefaultKVStorage>::SetValue   bstscattertable.h:79
namespace f4m_141647b10 {
struct Object
{
    uint8_t unknown000[8];
    uint64_t field008;
    uint32_t field010;
    uint16_t field014;
    uint16_t field016;
    uint16_t field018;
    uint16_t field01a;
};

struct Container
{
    uint8_t unknown000[8];
    Object object;
};

void BSFixedString_op_assign(Object* object);

void BSTScatterTableEntry_SetValue_4(Container* container, const Object* source)
{
    Object* target = &container->object;
    BSFixedString_op_assign(target);
    target->field008 = source->field008;
    target->field010 = source->field010;
    target->field014 = source->field014;
    target->field016 = source->field016;
    target->field018 = source->field018;
    target->field01a = source->field01a;
}
}   // namespace f4m_141647b10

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

// @f4 0x141647ef0
// hkArrayBase<hkaSkeleton::LocalFrameOnBone>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141647f00 {
// hkArrayBase_clearAndDeallocate_3: empties an array of 16-byte entries that each hold a reference-counted object pointer, releasing each
// reference from the last entry to the first, and gives the buffer back to the given allocator unless the array does
// not own it.
// Written after the Havok 2014.1.0 SDK headers (hkArrayBase, hkArrayUtil, hkRefPtr, hkReferencedObject,
// hkMemoryAllocator), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until
// include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void hkArrayBase_clearAndDeallocate_3(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
void hkArrayBase<T>::hkArrayBase_clearAndDeallocate_3(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        int numBytes = getCapacity() * sizeof(T);
        alloc.bufFree(m_data, numBytes);
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

struct Entry
{
    hkRefPtr<hkReferencedObject> object;
    uint8_t unknown008[0x8];
};

template void hkArrayBase<Entry>::hkArrayBase_clearAndDeallocate_3(hkMemoryAllocator& alloc);
}   // namespace f4m_141647f00

// @f4 0x141647fc0
// hkArrayBase<hkaSkeleton::Partition>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141647fd0 {
class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkaSkeleton
{
	struct Partition
	{
		hkStringPtr m_name;
		unsigned __int64 m_rest;
	};
}

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkaSkeleton::Partition>;
}   // namespace f4m_141647fd0

// @f4 0x141648120
// hkArrayBase<hkQsTransformf>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141648130 {
// The allocator-like interface whose release slot frees a block.
struct BlockReleaseTarget {
    virtual void reserved0() = 0;
    virtual void reserved1() = 0;
    virtual void reserved2() = 0;
    virtual void reserved3() = 0;
    virtual void release(void* data, uint32_t bytes) = 0;
};

// A block with a data pointer and a count whose high bit marks it released.
struct OwnedBlock {
    void* data;
    int field08;
    int count;
};

void hkArrayBase_clearAndDeallocate_4(OwnedBlock* block, BlockReleaseTarget* target)
{
    block->field08 = 0;
    int count = block->count;
    if (count >= 0) {
        target->release(block->data, (count & 0x3fffffff) * 48);
    }
    block->data = nullptr;
    block->count = (int)0x80000000;
}
}   // namespace f4m_141648130

// @f4 0x141648290
// hkArrayBase<hkaSkeleton::LocalFrameOnBone>::_reserve   hkarray.inl:76
namespace f4m_1416482a0 {
// src: reasoned (a growth result: the new block, or empty)
struct Block_1416482a0
{
    Block_1416482a0() : data(0) {}
    uint32_t data;
};

Block_1416482a0 hkArrayUtil_reserve(void* allocator, void* array, int32_t capacity, int32_t itemSize);

// src: reasoned (a small array with a 30-bit capacity at 0x0C)
struct Array_1416482a0
{
    Block_1416482a0 hkArrayBase_reserve(void* allocator, int32_t wanted);

    void*    data;
    uint32_t size;
    uint32_t capacityAndFlags; // 0x0C
};

// Grows the 16-byte-element array to at least the wanted capacity (doubling where that is more); empty when it is big enough.
Block_1416482a0 Array_1416482a0::hkArrayBase_reserve(void* allocator, int32_t wanted)
{
    int32_t capacity = capacityAndFlags & 0x3FFFFFFF;
    if (capacity < wanted)
    {
        int32_t doubled = capacity * 2;
        if (wanted < doubled)
            wanted = doubled;
        return hkArrayUtil_reserve(allocator, this, wanted, 0x10);
    }
    return Block_1416482a0();
}
}   // namespace f4m_1416482a0

// @f4 0x1416482e0
// hkArrayBase<hkaSkeleton::Partition>::_reserve   hkarray.inl:76
namespace f4m_1416482f0 {
class hkMemoryAllocator;

// Havok's result code; its constructor makes functions return it through a hidden pointer.
struct hkResult {
    enum Value { HK_SUCCESS = 0, HK_FAILURE = 1 };
    hkResult(Value value) : m_enum(value) {}
    Value m_enum;
};

extern hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int capacity, int elementSize);

// An hkArray of 16-byte elements.
struct hkArray161416482f0 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkResult reserve_1416482f0(hkMemoryAllocator& alloc, int n);
};

// src: reasoned name (Havok hkArrayBase::reserve_1416482f0 for a 16-byte element: grow to max(n, 2 * capacity))
hkResult hkArray161416482f0::reserve_1416482f0(hkMemoryAllocator& alloc, int n)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < n) {
        int doubled = 2 * capacity;
        return hkArrayUtil_reserve(alloc, this, n < doubled ? doubled : n, 16);
    }
    return hkResult::HK_SUCCESS;
}
}   // namespace f4m_1416482f0

// @f4 0x1416484e0
// hkTaskGraph::addTaskAndDontIncrementReference   hktaskgraph.inl:21
namespace f4m_1416484f0 {
class Shared_1416484f0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((uint16_t)desired == 0)
                Destroy();
        }
    }
};

struct Entry_1416484f0
{
    Entry_1416484f0() throw() : ptr(0) {}

    Shared_1416484f0* ptr;
    uint32_t value;
    uint32_t pad;
};

inline void* operator new(size_t, void* p) throw() { return p; }

void hkArrayUtil_reserveMore(void* allocator, void* array, int elemSize);
extern char hkContainerHeapAllocator_s_alloc;

struct Array_1416484f0
{
    Entry_1416484f0* data;      // 0x00
    uint32_t pad08;
    uint32_t capacityAndFlags;  // 0x0c

    uint16_t* hkTaskGraph_addTaskAndDontIncrementReference(uint16_t* outSize, Shared_1416484f0* ptr, uint32_t value);
};

uint16_t* Array_1416484f0::hkTaskGraph_addTaskAndDontIncrementReference(uint16_t* outSize, Shared_1416484f0* ptr, uint32_t value)
{
    int* sizePtr = (int*)&pad08;
    *outSize = (uint16_t)*sizePtr;
    if (*sizePtr == (int)(capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, 0x10);
    new (&data[*sizePtr]) Entry_1416484f0();
    Entry_1416484f0* e = &data[*sizePtr];
    ++*sizePtr;
    Shared_1416484f0* old = e->ptr;
    if (old && old != ptr)
        old->Release();
    e->ptr = ptr;
    e->value = value;
    return outSize;
}
}   // namespace f4m_1416484f0

// @f4 0x141648700
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedDirectAtModifierData>,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_141648710 {
struct Page
{
    unsigned char data[0x1200];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x1200 && page->next)
            where = page->next->data;
        return where;
    }

    Position* BSTObjectArena_begin_2(Position* result) const;

    uint8_t unknown000[0x8];
    void* owner;
    uint8_t unknown010[0x8];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::BSTObjectArena_begin_2(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace f4m_141648710

// @f4 0x141648770
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedLayerGeneratorData>,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_141648780 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_begin_3();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_begin_3() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace f4m_141648780

// @f4 0x1416487e0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData>,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_1416487f0 {
struct _Page_1416487f0 {
    uint64_t items[0x60];
    _Page_1416487f0* next;
};

struct _Iter_1416487f0 {
    uint64_t* cur;
    _Page_1416487f0* page;
    _Iter_1416487f0(uint64_t* c, _Page_1416487f0* p) : cur(c), page(p) {}
};

struct _ChunkQ_1416487f0 {
    uint64_t alloc;
    _Page_1416487f0* head;
    _Page_1416487f0** tailNext;
    _Page_1416487f0* tail;
    _Page_1416487f0* freeList;
    uint64_t* tailEnd;
    uint64_t* headPtr;

    uint64_t* EndPtr() const {
        uint64_t* e = tailEnd;
        if (tail && e >= tail->items + 0x60 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _Iter_1416487f0 Begin_1416487f0() const;
};

// Returns the start iterator of a chunked pointer queue, stepping across full pages.
// src: reasoned name
_Iter_1416487f0 _ChunkQ_1416487f0::Begin_1416487f0() const {
    return (headPtr == tailEnd)
        ? _Iter_1416487f0(EndPtr(), NULL)
        : _Iter_1416487f0(head ? headPtr : NULL, head);
}
}   // namespace f4m_1416487f0

// @f4 0x1416488c0
// BSTObjectArena<BShkbUtils::SavedLayerData,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_1416488d0 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_begin_5();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_begin_5() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace f4m_1416488d0

// @f4 0x141648ad0
// hkArrayBase<hkaSkeleton::LocalFrameOnBone>::clear   hkarray.inl:90
namespace f4m_141648ae0 {
// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};


// src: RTTI (class key)
class hkaSkeleton {
public:
    // class key unknown (no RTTI)
    struct LocalFrameOnBone {
    public:
        hkRefPtr<hkReferencedObject> m_object;  // src: reasoned (the one member with a destructor)
        uint8_t pad08[0x8];  // src: reasoned (the loop step)
    };
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};

// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item; keeps the block.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkaSkeleton::LocalFrameOnBone>::clear()
{
    hkaSkeleton::LocalFrameOnBone* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~LocalFrameOnBone();
    }
    m_size = 0;
}
}   // namespace f4m_141648ae0

// @f4 0x141648b80
// hkArrayBase<hkaSkeleton::Partition>::clear   hkarray.inl:90
namespace f4m_141648b90 {
struct hkStringPtr {
    unsigned char m_storage[16];
    ~hkStringPtr();
};

struct hkArrayBasePartition {
    hkStringPtr* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayBase_clear(hkArrayBasePartition* self) {
    hkStringPtr* data = self->m_data;
    for (int i = self->m_size - 1; i >= 0; --i) {
        data[i].~hkStringPtr();
    }
    self->m_size = 0;
}
}   // namespace f4m_141648b90

// @f4 0x141648e70
// hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141648e80 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& getAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unknown08();
    virtual void unknown10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (m_memSize != 0)
        {
            unsigned int newValue;
            long oldValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((unsigned short)newValue == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    union
    {
        volatile long m_memSizeAndRefCount;
        struct
        {
            unsigned short m_refCount;
            unsigned short m_memSize;
        };
    };
};

struct Entry
{
    hkReferencedObject* object;
    unsigned long long value;
};

struct EntryArray
{
    Entry* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_4(EntryArray* array)
{
    Entry* data = array->m_data;
    for (long long i = array->m_size - 1; i >= 0; --i)
    {
        hkReferencedObject* object = data[i].object;
        if (object)
        {
            object->removeReference();
        }
        data[i].object = 0;
    }
    array->m_size = 0;
    if (array->m_capacityAndFlags >= 0)
    {
        getAllocator().bufFree(array->m_data, (array->m_capacityAndFlags & 0x3fffffff) * 16);
    }
    array->m_data = 0;
    array->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141648e80

// @f4 0x141649090
// hkArray<hkQsTransformf,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1416490a0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// A 48-byte array element; its fields are not used here.
struct hkArrayElement1416490a0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc; // container heap allocator

template <typename T>
struct hkArray {
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: reasoned name (hkArray::clearAndDeallocate with the container heap, 48-byte element)
void hkArray_ClearAndDeallocate_1416490a0(hkArray<hkArrayElement1416490a0>* array)
{
    array->_clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
}
}   // namespace f4m_1416490a0

// @f4 0x141649320
// hkArrayBase<hkaSkeleton::LocalFrameOnBone>::copy   hkarray.inl:99
namespace f4m_141649330 {
class Shared_141649330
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

    void AddRef() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old + 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
        }
    }

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((desired & 0xffff) == 0)
                Destroy();
        }
    }
};

struct Entry_141649330
{
    Shared_141649330* ptr;
    uint16_t value;

    Entry_141649330& operator=(const Entry_141649330& other) throw()
    {
        Shared_141649330* p = other.ptr;
        if (p)
            p->AddRef();
        Shared_141649330* old = ptr;
        if (old)
            old->Release();
        ptr = other.ptr;
        value = other.value;
        return *this;
    }
};

void hkArrayBase_copy_2(Entry_141649330* dst, Entry_141649330* src, int count)
{
    for (int i = 0; i < count; ++i)
        dst[i] = src[i];
}
}   // namespace f4m_141649330

// @f4 0x1416493f0
// hkArrayBase<hkaSkeleton::Partition>::copy   hkarray.inl:99
namespace f4m_141649400 {
// Copy the reference member.
void hkStringPtr_op_assign(void** destination, void* const* source);

// A 16-byte element: a reference member, then two 16-bit values.
struct Element141649400 {
    Element141649400& operator=(const Element141649400& other)
    {
        hkStringPtr_op_assign(&reference, &other.reference);
        first = other.first;
        second = other.second;
        return *this;
    }

    void* reference;  // 00
    uint16_t first;   // 08
    uint16_t second;  // 0A
    char pad0c[4];
};

// Copy `count` elements from `source` to `destination` (hkArrayUtil-style element copy).
void hkArrayBase_copy_3(Element141649400* destination, const Element141649400* source, int32_t count)
{
    for (int32_t i = 0; i < count; ++i)
    {
        destination[i] = source[i];
    }
}
}   // namespace f4m_141649400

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

// @f4 0x141649610
// hkArrayBase<float>::copyFromArray   hkarray.inl:119
namespace f4m_141649620 {
class Allocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void* Allocate(int32_t* size);
    virtual void Free(void* data, uint32_t size);
};

struct IntArray {
    float* data;
    int32_t size;
    int32_t capacity;
};

IntArray* hkArrayBase_copyFromArray(IntArray* self, Allocator* allocator, const IntArray* source)
{
    int32_t capacity = self->capacity;
    if ((capacity & 0x3fffffff) < source->size) {
        if (capacity >= 0)
            allocator->Free(self->data, (capacity & 0x3fffffff) * 4);
        int32_t bytes = source->size * 4;
        self->data = (float*)allocator->Allocate(&bytes);
        self->capacity = bytes / 4;
    }
    int32_t n = source->size;
    self->size = n;
    float* from = source->data;
    float* dest = self->data;
    for (int32_t i = 0; i < n; ++i)
        dest[i] = from[i];
    return self;
}
}   // namespace f4m_141649620

// @f4 0x141649710
// hkArrayBase<hkaSkeleton::LocalFrameOnBone>::copyFromArray   hkarray.inl:137
namespace f4m_141649720 {
class hkMemoryAllocator {};

struct hkResult {
    int32_t m_enum;
    hkResult() {}
};

struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& other);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject() {}
    virtual void calcContentStatistics(void*, void*) const {}
    virtual void pad2() {}
    virtual void deleteThis() const = 0;

    union RefCountWord {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        volatile long m_word;
    };
    mutable RefCountWord m_refCount;

    __forceinline void addReference() const
    {
        if (m_refCount.m_memSizeAndFlags != 0) {
            long cur, next;
            do {
                cur = m_refCount.m_word;
                next = (((cur + 1) ^ cur) & 0xffff) ^ cur;
            } while (_InterlockedCompareExchange(&m_refCount.m_word, next, cur) != cur);
        }
    }

    __forceinline void removeReference() const
    {
        if (m_refCount.m_memSizeAndFlags != 0) {
            long cur, next;
            do {
                cur = m_refCount.m_word;
                next = (((cur - 1) ^ cur) & 0xffff) ^ cur;
            } while (_InterlockedCompareExchange(&m_refCount.m_word, next, cur) != cur);
            if (static_cast<uint16_t>(next) == 0) {
                deleteThis();
            }
        }
    }
};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;

    __forceinline hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
};

class hkaSkeleton {
public:
    struct LocalFrameOnBone {
        hkRefPtr<hkReferencedObject> m_localFrame;
        int16_t m_boneIndex;
        LocalFrameOnBone& operator=(const LocalFrameOnBone& other);
    };
};

// src: PC_PDB_2019 0x141649720
template <>
hkArrayBase<hkaSkeleton::LocalFrameOnBone>&
hkArrayBase<hkaSkeleton::LocalFrameOnBone>::copyFromArray(
    hkMemoryAllocator& a,
    const hkArrayBase<hkaSkeleton::LocalFrameOnBone>& other,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(a, this, nextCap, sizeof(hkaSkeleton::LocalFrameOnBone));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, other.m_data, common);
    construct(m_data + common, other.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace f4m_141649720

// @f4 0x141649a00
// hkArrayBase<hkQsTransformf>::copyFromArray   hkarray.inl:119
namespace f4m_141649a10 {
// src: PDB 1.10.155

struct hkTrait {
    template <bool B> struct TraitBool {};
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4f {
    __m128 m_quad;
    __forceinline hkVector4f& operator=(const hkVector4f& o) { m_quad = o.m_quad; return *this; }
};

class __declspec(align(16)) hkQsTransformf {
public:
    hkVector4f m_translation;
    hkVector4f m_rotation;
    hkVector4f m_scale;
    __forceinline hkQsTransformf& operator=(const hkQsTransformf& o) {
        m_translation = o.m_translation;
        m_rotation = o.m_rotation;
        m_scale = o.m_scale;
        return *this;
    }
};



template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkArrayBase<T>& copyFromArray_141649a10(hkMemoryAllocator& alloc, const hkArrayBase<T>& a, hkTrait::TraitBool<true>);
};

template <>
hkArrayBase<hkQsTransformf>& hkArrayBase<hkQsTransformf>::copyFromArray_141649a10(hkMemoryAllocator& alloc, const hkArrayBase<hkQsTransformf>& a, hkTrait::TraitBool<true>) {
    int oldCap = getCapacity();
    if (oldCap < a.m_size) {
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, oldCap * static_cast<int>(sizeof(hkQsTransformf)));
        }
        int numBytes = a.m_size * static_cast<int>(sizeof(hkQsTransformf));
        m_data = static_cast<hkQsTransformf*>(alloc.bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / static_cast<int>(sizeof(hkQsTransformf));
    }
    int n = a.m_size;
    m_size = n;
    hkQsTransformf* dst = m_data;
    const hkQsTransformf* src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace f4m_141649a10

// @f4 0x14164a250
// `anonymous namespace'::hkBSFinishGraphPhysicsUpdateTask::getName   bshkbanimationgraph.cpp:279
namespace f4m_14164a260 {
void hkStringBuf_op_assign(void*, const char*);

void hkBSFinishGraphPhysicsUpdateTask_getName(void* apArg1, void* apArg2)
{
    hkStringBuf_op_assign(apArg2, "Graph Finish Physics Step");
}
}   // namespace f4m_14164a260

// @f4 0x14164a260
// hkbGeneratorOutput::getNumBoneWeights   hkbgeneratoroutput.inl:340
namespace f4m_14164a270 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct Tracks
{
    uint8_t unknown000[0x4];
    int32_t unknown004;
    uint8_t unknown008[0x2a];
    int16_t unknown032;
    uint8_t unknown034[0x8];
    uint8_t unknown03c;
};

struct hkbGeneratorOutput
{
    Tracks* m_tracks;
    bool m_deleteTracks;
};

int hkbGeneratorOutput_getNumBoneWeights(const hkbGeneratorOutput* object)
{
    Tracks* tracks = object->m_tracks;
    if (tracks->unknown004 > 2)
    {
        if ((tracks->unknown03c & 0x10) == 0)
            return tracks->unknown032 + 1;
    }
    return 0;
}
}   // namespace f4m_14164a270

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

// @f4 0x14164a640
// hkRefPtr<hkaSkeleton const >::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_14164a650 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_14164a650

// @f4 0x14164a6b0
// hkRefPtr<hkaSkeletonMapper const >::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_14164a6c0 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount_2(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_14164a6c0

// @f4 0x14164a720
// hkRefPtr<hkbCharacterSetup const >::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_14164a730 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount_3(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_14164a730

// @f4 0x14164aae0
// hkQsTransformf::setMulMulInverse   hkqstransformf.inl:315
namespace f4m_14164aaf0 {
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
void (hkQsTransformf::*force_emit)(const hkQsTransformf&, const hkQsTransformf&) = &hkQsTransformf::setMulMulInverse;
}   // namespace f4m_14164aaf0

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
