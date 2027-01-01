#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include <memory>

// @f4 0x140a83b20
// HUDQuestVaultBoy::HUDQuestVaultBoy   hudquestnotifications.cpp:33
namespace f4m_140a83b30 {
uint64_t nsHUDModes_QQuestUpdateModesA();
uint64_t HUDComponentBase_ctor(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSTValueEventSink_ctor(uint64_t);
uint64_t HUDComponentBase_DisableWidgetDisplay(uint64_t);

extern unsigned char DAT_142d180f8[];
extern unsigned char DAT_142d18148[];
extern float DAT_14376bec8;

uint64_t HUDQuestVaultBoy_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult1 = nsHUDModes_QQuestUpdateModesA();
    HUDComponentBase_ctor(arg1, arg2, arg3, callResult1);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d180f8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = reinterpret_cast<uintptr_t>(DAT_142d18148);
    BSTValueEventSink_ctor(arg1 + 0xf8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x120) = 0;
    HUDComponentBase_DisableWidgetDisplay(arg1);
    const float value8 = DAT_14376bec8;
    *reinterpret_cast<float*>(arg1 + 0xe8) = value8;
    return arg1;
}
}   // namespace f4m_140a83b30

// @f4 0x140a84190
// HUDObjectiveUpdates::~HUDObjectiveUpdates   hudquestnotifications.cpp:90
namespace f4m_140a841a0 {
struct ActionTemp_140a8ac10;

extern uint8_t DAT_142d18228;
extern uint8_t DAT_142d18278;
extern uint8_t DAT_142d18208;
extern uint8_t DAT_142d181f0;
extern uint8_t DAT_142d181d8;
extern uint8_t DAT_142d181c0;
extern uint8_t* DAT_145a64c40;
extern uint8_t* DAT_145a64c30;

void BSTArray_dtor(void* subobject);
void BSTEventSource_UnregisterSink(void* manager, void* sink);
void BSTEventSource_UnregisterSink_2(void* manager, void* sink);
void BSFixedStringCS_dtor(ActionTemp_140a8ac10*);
void BSTValueEventSource_dtor(void* object);
void BSTValueEventSource_dtor_2(void* object);
void BSTArray_dtor_2(void* nested);
void Value_ObjectInterface_ObjectRelease(void* item, void* owner, void* extra);
void HUDComponentBase_dtor(void* object);

struct Block_140a841a0
{
    void* item;              
    uint32_t flags;          
    uint32_t unk0c;          
    void* unk10;             
    uint64_t unk18;          
    void* nested;            
    uint64_t unk28;          
    uint64_t unk30;          
};

struct DisplaySink_140a841a0
{
    void* vptr;              
    uint8_t list[0x10];      
    uint8_t registered;      
    uint8_t unk19[7];        
};

struct ShowExpSink_140a841a0
{
    void* vptr;              
    uint8_t unk08;           
    uint8_t registered;      
    uint8_t unk0a[6];        
    uint64_t unk10;          
};

struct ObjectiveHUD_140a841a0
{
    void* unk00;                                    
    uint8_t unk08[0x48];                            
    void* colorSinkVptr;                            
    uint8_t unk58[0xa0];                            
    Block_140a841a0 blockF8;                        
    Block_140a841a0 block130;                       
    Block_140a841a0 block168;                       
    uint8_t unk1a0[0x18];                           
    uint8_t unk1b8[0x18];                           
    DisplaySink_140a841a0 displaySink;              
    uint8_t unk1f0[0x10];                           
    ShowExpSink_140a841a0 expSink;                  
    uint8_t unk218[8];                              
};

static inline void ResetBlock_140a841a0(Block_140a841a0* block)
{
    BSTArray_dtor_2(&block->nested);
    uint32_t flags = block->flags;
    if ((uint8_t)(flags >> 6) & 1)
    {
        Value_ObjectInterface_ObjectRelease(block->item, block, block->unk10);
        block->item = 0;
    }
    block->flags = 0;
}

void HUDObjectiveUpdates_dtor(ObjectiveHUD_140a841a0* hud)
{
    hud->unk00 = &DAT_142d18228;
    hud->colorSinkVptr = &DAT_142d18278;
    BSTArray_dtor(&hud->unk218);

    hud->expSink.vptr = &DAT_142d18208;
    if (DAT_145a64c40)
        BSTEventSource_UnregisterSink(DAT_145a64c40 + 0x10, &hud->expSink);

    if (hud->expSink.registered)
        hud->expSink.registered = 0;

    hud->expSink.vptr = &DAT_142d181f0;
    DisplaySink_140a841a0* display = &hud->displaySink;
    display->vptr = &DAT_142d181d8;
    if (DAT_145a64c30)
        BSTEventSource_UnregisterSink_2(DAT_145a64c30 + 0x10, display);

    if (display->registered)
    {
        BSFixedStringCS_dtor((ActionTemp_140a8ac10*)display->list);
        display->registered = 0;
    }

    display->vptr = &DAT_142d181c0;
    BSTValueEventSource_dtor(&hud->unk1b8);
    BSTValueEventSource_dtor_2(&hud->unk1a0);

    ResetBlock_140a841a0(&hud->block168);
    ResetBlock_140a841a0(&hud->block130);
    ResetBlock_140a841a0(&hud->blockF8);

    return HUDComponentBase_dtor(hud);
}
}   // namespace f4m_140a841a0

// @f4 0x140a84a90
// <lambda_4fa3d27f37e1e5aaf2c1f6aee74477da>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a84aa0 {
struct Resource;
struct ResourcePriorityQueue;

struct ResourceManager
{
    ResourcePriorityQueue& GetPriorityQueue()
    {
        const size_t priorityQueueOffset = 0x200;
        return *reinterpret_cast<ResourcePriorityQueue*>(reinterpret_cast<char*>(this) + priorityQueueOffset);
    }
};

extern ResourceManager* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(ResourcePriorityQueue* queue, Resource* resource, uint32_t priority);

struct SetResourcePriority
{
    uint32_t priority;

    bool lambda_4fa3d27f_op_call(Resource* const& entry) const;
};

bool SetResourcePriority::lambda_4fa3d27f_op_call(Resource* const& entry) const
{
    Resource* resource = entry;
    if (resource)
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->GetPriorityQueue(), resource, priority);
    return false;
}
}   // namespace f4m_140a84aa0

// @f4 0x140a84b10
// <lambda_7516fdc5e513a6fbfe9f33b29f716a67>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a84b20 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_7516fdc5_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a84b20

// @f4 0x140a84ba0
// <lambda_acd249b4fe78212153d70e5904adcba7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a84bb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_acd249b4_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a84bb0

// @f4 0x140a84bf0
// <lambda_acd249b4fe78212153d70e5904adcba7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a84c00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_acd249b4(ManagedObject* const& object)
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
}   // namespace f4m_140a84c00

// @f4 0x140a84c70
// <lambda_d04a5026fe358b8a270652b3e8789993>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a84c80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_d04a5026_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a84c80

// @f4 0x140a84c90
// <lambda_d04a5026fe358b8a270652b3e8789993>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a84ca0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_d04a5026(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a84ca0

// @f4 0x140a84cc0
// BSTArray<std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >,BSTSmallArrayHeapAllocator<64> >::Add<BSGFxShaderFXTarget *>   bstarray.inl:629
namespace f4m_140a84cd0 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64>>): the allocator of small arrays that keep
// up to 64 bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

class PushedItem;

// A small array of item pointers: the allocator at +0 and the count at +0x48.
struct SmallPointerArray : public BSTSmallArrayHeapAllocator<64>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T*>::push_back, one instance of the template). Appends the item and returns its
// index, or -1 when the array could not grow.
uint32_t BSTArray_Add(SmallPointerArray* array, PushedItem* item)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64> > functor(array);
    uint32_t index = array->AddUninitialized(functor, array->capacityAndFlag & 0x7fffffff, sizeof(PushedItem*));
    if (index != static_cast<uint32_t>(-1)) {
        PushedItem** items = (array->capacityAndFlag & 0x80000000)
                                 ? reinterpret_cast<PushedItem**>(array->inlineData)
                                 : static_cast<PushedItem**>(array->heapData);
        new (&items[index]) PushedItem*(item);
    }
    return index;
}
}   // namespace f4m_140a84cd0

// @f4 0x140a84e00
// Find<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP> > *,BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP> > *>   bstarrayalg.h:197
namespace f4m_140a84e10 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a84e10

// @f4 0x140a84e50
// Find<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP> > *>   bstarrayalg.h:220
namespace f4m_140a84e60 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a84e60

// @f4 0x140a84ea0
// Find<BSTEventSink<ObjectivesInWayOfXP> *,ArrayEqualFunctor<BSTEventSink<ObjectivesInWayOfXP> *,BSTEventSink<ObjectivesInWayOfXP> *>,BSTArrayHeapAllocator,BSTEventSink<ObjectivesInWayOfXP> *>   bstarrayalg.h:197
namespace f4m_140a84eb0 {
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
}   // namespace f4m_140a84eb0

// @f4 0x140a84ef0
// Find<BSTEventSink<ObjectivesInWayOfXP> *,BSTArrayHeapAllocator,BSTEventSink<ObjectivesInWayOfXP> *>   bstarrayalg.h:220
namespace f4m_140a84f00 {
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
}   // namespace f4m_140a84f00

// @f4 0x140a84f40
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a84f50 {
extern unsigned char DAT_145a65710[];
extern void* DAT_145a65700;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDM_InitSDM(void* apArg1)
{
    if (DAT_145a65700 == 0)
    {
        DAT_145a65700 = BSTGlobalEvent_EventSource_ctor(DAT_145a65710, apArg1);
    }
}
}   // namespace f4m_140a84f50

// @f4 0x140a84f70
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a84f80 {
extern unsigned char DAT_145a65780[];
extern void* DAT_145a65708;
void* BSTGlobalEvent_EventSource_ctor_2(void*, void*);

void BSTSingletonSDM_InitSDM_2(void* apArg1)
{
    if (DAT_145a65708 == 0)
    {
        DAT_145a65708 = BSTGlobalEvent_EventSource_ctor_2(DAT_145a65780, apArg1);
    }
}
}   // namespace f4m_140a84f80

// @f4 0x140a84fa0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayO   bstsingleton.h:111
namespace f4m_140a84fb0 {
extern unsigned char DAT_145a65710[];
extern void* DAT_145a65700;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM(void* apArg1)
{
    if (DAT_145a65700 == 0)
    {
        DAT_145a65700 = BSTGlobalEvent_EventSource_ctor(DAT_145a65710, apArg1);
    }
}
}   // namespace f4m_140a84fb0

// @f4 0x140a84fd0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP> > > >::InitSDM<BSTGlobalEvent::KillSDME   bstsingleton.h:111
namespace f4m_140a84fe0 {
extern unsigned char DAT_145a65780[];
extern void* DAT_145a65708;
void* BSTGlobalEvent_EventSource_ctor_2(void*, void*);

void BSTSingletonSDMBase_InitSDM_2(void* apArg1)
{
    if (DAT_145a65708 == 0)
    {
        DAT_145a65708 = BSTGlobalEvent_EventSource_ctor_2(DAT_145a65780, apArg1);
    }
}
}   // namespace f4m_140a84fe0

// @f4 0x140a85000
// IsInArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP> > *,BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>   bstarrayalg.h:305
namespace f4m_140a85010 {
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP;  // BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>*, BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP* a, const BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray& array, BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP*& key, BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a85010

// @f4 0x140a85060
// IsInArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP> > *>   bstarrayalg.h:310
namespace f4m_140a85070 {
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP;  // BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray& array, BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a85070

// @f4 0x140a850c0
// IsInArray<BSTEventSink<ObjectivesInWayOfXP> *,ArrayEqualFunctor<BSTEventSink<ObjectivesInWayOfXP> *,BSTEventSink<ObjectivesInWayOfXP> *>,BSTArrayHeapAllocator,BSTEventSink<ObjectivesInWayOfXP> *>   bstarrayalg.h:305
namespace f4m_140a850d0 {
struct BSTEventSinkObjectivesInWayOfXP;  // BSTEventSink<ObjectivesInWayOfXP>

// BSTArray<BSTEventSink<ObjectivesInWayOfXP>*, BSTArrayHeapAllocator>
struct BSTEventSinkObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ObjectivesInWayOfXP>*, BSTEventSink<ObjectivesInWayOfXP>*>: tells whether two items are the same.
struct BSTEventSinkObjectivesInWayOfXPEqualFunctor {
    bool operator()(const BSTEventSinkObjectivesInWayOfXP* a, const BSTEventSinkObjectivesInWayOfXP* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkObjectivesInWayOfXPPtrArray& array, BSTEventSinkObjectivesInWayOfXP*& key, BSTEventSinkObjectivesInWayOfXPEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkObjectivesInWayOfXP**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a850d0

// @f4 0x140a85120
// IsInArray<BSTEventSink<ObjectivesInWayOfXP> *,BSTArrayHeapAllocator,BSTEventSink<ObjectivesInWayOfXP> *>   bstarrayalg.h:310
namespace f4m_140a85130 {
struct BSTEventSinkObjectivesInWayOfXP;  // BSTEventSink<ObjectivesInWayOfXP>

// BSTArray<BSTEventSink<ObjectivesInWayOfXP>*, BSTArrayHeapAllocator>
struct BSTEventSinkObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkObjectivesInWayOfXPPtrArray& array, BSTEventSinkObjectivesInWayOfXP*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkObjectivesInWayOfXP**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a85130

// @f4 0x140a85180
// BSTGlobalEvent::Notify<BSTValueRequestEvent<HUDNotificationDisplayEvent> >   bstglobalevent.h:86
namespace f4m_140a85190 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a64c08;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a64e10;
Owner* BSTGlobalEvent_EventSource_ctor_3(Pool* pool, Part* part);
void BSTEventSource_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify(Item* item)
{
    if (!DAT_145a64c08)
        DAT_145a64c08 = BSTGlobalEvent_EventSource_ctor_3(&DAT_145a64e10, &DAT_1458cec18->part);
    BSTEventSource_Notify(&DAT_145a64c08->part, item);
}
}   // namespace f4m_140a85190

// @f4 0x140a851d0
// BSTGlobalEvent::Notify<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >   bstglobalevent.h:86
namespace f4m_140a851e0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a64c00;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a64da0;
Owner* BSTGlobalEvent_EventSource_ctor_4(Pool* pool, Part* part);
void BSTEventSource_Notify_2(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_2(Item* item)
{
    if (!DAT_145a64c00)
        DAT_145a64c00 = BSTGlobalEvent_EventSource_ctor_4(&DAT_145a64da0, &DAT_1458cec18->part);
    BSTEventSource_Notify_2(&DAT_145a64c00->part, item);
}
}   // namespace f4m_140a851e0

// @f4 0x140a85220
// BSTGlobalEvent::Notify<BSTValueRequestEvent<ShowingExperienceEvent> >   bstglobalevent.h:86
namespace f4m_140a85230 {
struct Manager140a85230 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a85230 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a85230* DAT_145a64c10;
extern Source140a85230* DAT_1458cec18;
extern char DAT_145a64e80[];
Manager140a85230* BSTGlobalEvent_EventSource_ctor_5(void* storage, void* source);
void BSTEventSource_Notify_3(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_3(void* item)
{
    Manager140a85230* manager = DAT_145a64c10;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_5(DAT_145a64e80, DAT_1458cec18->data);
        DAT_145a64c10 = manager;
    }
    BSTEventSource_Notify_3(manager->items, item);
}
}   // namespace f4m_140a85230

// @f4 0x140a85270
// BSTGlobalEvent::Notify<CanDisplayNextHUDObjective>   bstglobalevent.h:86
namespace f4m_140a85280 {
struct Manager140a85280 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a85280 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a85280* DAT_145a64c18;
extern Source140a85280* DAT_1458cec18;
extern char DAT_145a64ef0[];
Manager140a85280* BSTGlobalEvent_EventSource_ctor_6(void* storage, void* source);
void BSTEventSource_Notify_4(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_4(void* item)
{
    Manager140a85280* manager = DAT_145a64c18;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_6(DAT_145a64ef0, DAT_1458cec18->data);
        DAT_145a64c18 = manager;
    }
    BSTEventSource_Notify_4(manager->items, item);
}
}   // namespace f4m_140a85280

// @f4 0x140a852c0
// BSTGlobalEvent::Notify<ObjectivesInWayOfXP>   bstglobalevent.h:86
namespace f4m_140a852d0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a65708;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a65780;
Owner* BSTGlobalEvent_EventSource_ctor_2(Pool* pool, Part* part);
void BSTEventSource_Notify_5(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_5(Item* item)
{
    if (!DAT_145a65708)
        DAT_145a65708 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a65780, &DAT_1458cec18->part);
    BSTEventSource_Notify_5(&DAT_145a65708->part, item);
}
}   // namespace f4m_140a852d0

// @f4 0x140a85540
// BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a85550 {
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
}   // namespace f4m_140a85550

// @f4 0x140a85560
// BSTArray<BSTEventSink<ObjectivesInWayOfXP> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<ObjectivesInWayOfXP> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a85570 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a85570

// @f4 0x140a85580
// BSTArray<std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >,BSTSmallArrayHeapAllocator<64> >::BSTArray<std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFX   bstarray.inl:43
namespace f4m_140a85590 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_3(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace f4m_140a85590

// @f4 0x140a856a0
// BSTEventSource<BSTValueRequestEvent<ObjectivesInWayOfXP> >::BSTEventSource<BSTValueRequestEvent<ObjectivesInWayOfXP> >   bstevent.h:126
namespace f4m_140a856b0 {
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
struct LockedLists140A856B0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A856B0();
};

// Starts unlocked with empty lists.
LockedLists140A856B0::LockedLists140A856B0() : flag(false)
{
}
}   // namespace f4m_140a856b0

// @f4 0x140a85710
// BSTEventSource<ObjectivesInWayOfXP>::BSTEventSource<ObjectivesInWayOfXP>   bstevent.h:126
namespace f4m_140a85720 {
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
struct LockedLists140A85720 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A85720();
};

// Starts unlocked with empty lists.
LockedLists140A85720::LockedLists140A85720() : flag(false)
{
}
}   // namespace f4m_140a85720

// @f4 0x140a85780
// BSTOptional<HUDNotificationDisplayData>::BSTOptional<HUDNotificationDisplayData>   bstoptional.h:142
namespace f4m_140a85790 {
// src: reasoned name. An optional pair of strings: both strings and whether there are any (+0x10).
struct OptionalStringPairCopy {
    void* first;   // 00
    void* second;  // 08
    bool present;  // 10
};

void BSFixedStringCS_ctor(void* string, const void* other);  // copies one string

// src: reasoned name (one instance of an optional's copy constructor, written out as a free function). Copies both
// strings when the other has a value; returns the copy.
OptionalStringPairCopy* BSTOptional_ctor(OptionalStringPairCopy* optional, const OptionalStringPairCopy* other)
{
    optional->present = false;
    if (other->present) {
        BSFixedStringCS_ctor(&optional->first, &other->first);
        BSFixedStringCS_ctor(&optional->second, &other->second);
        optional->present = true;
    }
    return optional;
}
}   // namespace f4m_140a85790

// @f4 0x140a857c0
// BSTOptional<nsHUDTypes::ObjectiveData>::BSTOptional<nsHUDTypes::ObjectiveData>   bstoptional.h:142
namespace f4m_140a857d0 {
struct Optional_140a857d0;
void BSFixedStringCS_ctor(Optional_140a857d0* target, const Optional_140a857d0* source); // copies the value's first member

// An optional value: two flag bytes after the value's first member, engaged flag at 0x10.
struct Optional_140a857d0
{
    Optional_140a857d0* BSTOptional_ctor_2(const Optional_140a857d0* other); // copy constructor

    // The value.
    struct Value
    {
        void CopyFrom(const Value& other)
        {
            BSFixedStringCS_ctor((Optional_140a857d0*)this, (const Optional_140a857d0*)&other);
            a = other.a;
            b = other.b;
        }

        uint8_t unk00[8];
        uint8_t a; // 0x08
        uint8_t b; // 0x09
    } value;
    uint8_t unk0A[6];
    bool    engaged; // 0x10
};

Optional_140a857d0* Optional_140a857d0::BSTOptional_ctor_2(const Optional_140a857d0* other)
{
    engaged = false;
    if (other->engaged)
    {
        value.CopyFrom(other->value);
        engaged = true;
    }
    return this;
}
}   // namespace f4m_140a857d0

// @f4 0x140a858e0
// BSTSmallArray<std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >,8>::BSTSmallArray<std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >,8>   bstsmallarray.inl:129
namespace f4m_140a858f0 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace f4m_140a858f0

// @f4 0x140a85910
// BSTValueEventSink<HUDNotificationDisplayEvent>::BSTValueEventSink<HUDNotificationDisplayEvent>   bstvalueevent.h:192
namespace f4m_140a85920 {
// vtable of BSTValueEventSink<HUDNotificationDisplayEvent> (src: RTTI)
extern const void* const DAT_142d182a8[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140a85920 {
    const void* const* vtable;
    SinkVtableSlot140a85920() : vtable(DAT_142d182a8) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140a85920 {
    bool value;
    SinkFlag140a85920() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140a85920 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140a85920() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<HUDNotificationDisplayEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_HUDNotificationDisplayEvent {
public: // members
    BSTValueEventSink_HUDNotificationDisplayEvent();

    SinkVtableSlot140a85920 vtable;
    uint8_t value[16];
    SinkFlag140a85920 hasValue;
    uint8_t pad19[7];
    SinkFlag140a85920 pending;
    uint8_t pad21[7];
    SinkLock140a85920 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a64c38;
extern char* DAT_145a64c08;
extern uint8_t DAT_145a650b0[];
extern uint8_t DAT_145a64e10[];
extern char* DAT_1458cec18;
char* BSTGlobalEvent_EventSource_ctor_7(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_3(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_RegisterSink(void* source, BSTValueEventSink_HUDNotificationDisplayEvent* sink);
void BSTEventSource_Notify(void* source, BSTValueEventSink_HUDNotificationDisplayEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<HUDNotificationDisplayEvent> (registers with the value event source)
BSTValueEventSink_HUDNotificationDisplayEvent::BSTValueEventSink_HUDNotificationDisplayEvent()
{
    char* source = DAT_145a64c38;
    if (!source) {
        source = BSTGlobalEvent_EventSource_ctor_7(DAT_145a650b0, DAT_1458cec18 + 0x10);
        DAT_145a64c38 = source;
    }
    BSTEventSource_RegisterSink(source + 0x10, this);
    BSTValueEventSink_HUDNotificationDisplayEvent* self = this;
    char* requests = DAT_145a64c08;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_3(DAT_145a64e10, DAT_1458cec18 + 0x10);
        DAT_145a64c08 = requests;
    }
    BSTEventSource_Notify(requests + 0x10, &self);
}
}   // namespace f4m_140a85920

// @f4 0x140a859c0
// BSTValueEventSink<HUDObjectiveDisplayEvent>::BSTValueEventSink<HUDObjectiveDisplayEvent>   bstvalueevent.h:192
namespace f4m_140a859d0 {
// vtable of BSTValueEventSink<HUDObjectiveDisplayEvent> (src: RTTI)
extern const void* const DAT_142d181d8[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140a859d0 {
    const void* const* vtable;
    SinkVtableSlot140a859d0() : vtable(DAT_142d181d8) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140a859d0 {
    bool value;
    SinkFlag140a859d0() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140a859d0 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140a859d0() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<HUDObjectiveDisplayEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_HUDObjectiveDisplayEvent {
public: // members
    BSTValueEventSink_HUDObjectiveDisplayEvent();

    SinkVtableSlot140a859d0 vtable;
    uint8_t value[16];
    SinkFlag140a859d0 hasValue;
    uint8_t pad19[7];
    SinkFlag140a859d0 pending;
    uint8_t pad21[7];
    SinkLock140a859d0 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a64c30;
extern char* DAT_145a64c00;
extern uint8_t DAT_145a65040[];
extern uint8_t DAT_145a64da0[];
extern char* DAT_1458cec18;
char* BSTGlobalEvent_EventSource_ctor_8(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_4(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_RegisterSink_2(void* source, BSTValueEventSink_HUDObjectiveDisplayEvent* sink);
void BSTEventSource_Notify_2(void* source, BSTValueEventSink_HUDObjectiveDisplayEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<HUDObjectiveDisplayEvent> (registers with the value event source)
BSTValueEventSink_HUDObjectiveDisplayEvent::BSTValueEventSink_HUDObjectiveDisplayEvent()
{
    char* source = DAT_145a64c30;
    if (!source) {
        source = BSTGlobalEvent_EventSource_ctor_8(DAT_145a65040, DAT_1458cec18 + 0x10);
        DAT_145a64c30 = source;
    }
    BSTEventSource_RegisterSink_2(source + 0x10, this);
    BSTValueEventSink_HUDObjectiveDisplayEvent* self = this;
    char* requests = DAT_145a64c00;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_4(DAT_145a64da0, DAT_1458cec18 + 0x10);
        DAT_145a64c00 = requests;
    }
    BSTEventSource_Notify_2(requests + 0x10, &self);
}
}   // namespace f4m_140a859d0

// @f4 0x140a85a70
// BSTValueEventSink<ShowingExperienceEvent>::BSTValueEventSink<ShowingExperienceEvent>   bstvalueevent.h:192
namespace f4m_140a85a80 {
// Value event ShowingExperienceEvent.  src: RTTI
class ShowingExperienceEvent {
public:
    bool value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and its flags.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false), requested(false) {}

    T value;
    bool hasValue;
    bool requested;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a64c40;
extern GlobalEventSourceHolder* DAT_145a64c10;
extern char DAT_145a65120[];
extern char DAT_145a64e80[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_9(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_5(void* buffer, void* manager);
void BSTEventSource_RegisterSink_3(void* source, BSTEventSink<ShowingExperienceEvent>* sink);
void BSTEventSource_Notify_3(void* source, BSTValueRequestEvent<ShowingExperienceEvent>* event);

template <>
BSTValueEventSink<ShowingExperienceEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a64c40;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ctor_9(DAT_145a65120, DAT_1458cec18 + 0x10);
        DAT_145a64c40 = holder;
    }
    BSTEventSource_RegisterSink_3(holder->source, this);

    BSTValueRequestEvent<ShowingExperienceEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a64c10;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_5(DAT_145a64e80, DAT_1458cec18 + 0x10);
        DAT_145a64c10 = requestHolder;
    }
    BSTEventSource_Notify_3(requestHolder->source, &request);
}
}   // namespace f4m_140a85a80

// @f4 0x140a85b20
// BSTValueEventSource<CanDisplayNextHUDObjective>::BSTValueEventSource<CanDisplayNextHUDObjective>   bstvalueevent.h:332
namespace f4m_140a85b30 {
// The event type the source holds.  src: RTTI
class CanDisplayNextHUDObjective {
public:
    bool value;
};

// A value that may be unset.  src: reasoned name
template <class T>
struct OptionalValue {
    T value;
    bool hasValue;

    OptionalValue(const T& v) : hasValue(false) { value = v; hasValue = true; }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct SourceLock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SourceLock() : owningThread(0), lockCount(0) {}
};

// The manager that owns the event dispatchers; the dispatcher sits at +0x10.  src: reasoned name
struct EventHub {
    char unknown000[0x10];
    char dispatcher[8];
};

// src: reasoned name
struct HubKey {
    char unknown000[0x10];
    char key[8];
};

extern EventHub* DAT_145a64c20;
extern char DAT_145a64f60;
extern HubKey* DAT_1458cec18;
EventHub* BSTGlobalEvent_EventSource_ctor_10(void* storage, void* key);
void BSTEventSource_RegisterSink_4(void* dispatcher, void* sink);

// An event source that remembers the last value it sent.  src: RTTI
template <class T>
class BSTValueEventSource {
public:
    BSTValueEventSource(const T& initial);
    virtual void Notify();

    OptionalValue<T> current;
    SourceLock lock;
};

void BSTValueEventSource_BroadcastEvent(BSTValueEventSource<CanDisplayNextHUDObjective>* source);

// Starts holding the initial value, registers with the hub's dispatcher and sends the value.
template <>
BSTValueEventSource<CanDisplayNextHUDObjective>::BSTValueEventSource(const CanDisplayNextHUDObjective& initial)
    : current(initial)
{
    if (!DAT_145a64c20)
        DAT_145a64c20 = BSTGlobalEvent_EventSource_ctor_10(&DAT_145a64f60, DAT_1458cec18->key);
    BSTEventSource_RegisterSink_4(DAT_145a64c20->dispatcher, this);
    BSTValueEventSource_BroadcastEvent(this);
}
}   // namespace f4m_140a85b30

// @f4 0x140a85ba0
// BSTValueEventSource<ObjectivesInWayOfXP>::BSTValueEventSource<ObjectivesInWayOfXP>   bstvalueevent.h:332
namespace f4m_140a85bb0 {
// The event type the source holds.  src: RTTI
class ObjectivesInWayOfXP {
public:
    bool value;
};

// A value that may be unset.  src: reasoned name
template <class T>
struct OptionalValue {
    T value;
    bool hasValue;

    OptionalValue(const T& v) : hasValue(false) { value = v; hasValue = true; }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct SourceLock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SourceLock() : owningThread(0), lockCount(0) {}
};

// The manager that owns the event dispatchers; the dispatcher sits at +0x10.  src: reasoned name
struct EventHub {
    char unknown000[0x10];
    char dispatcher[8];
};

// src: reasoned name
struct HubKey {
    char unknown000[0x10];
    char key[8];
};

extern EventHub* DAT_145a65700;
extern char DAT_145a65710;
extern HubKey* DAT_1458cec18;
EventHub* BSTGlobalEvent_EventSource_ctor(void* storage, void* key);
void BSTEventSource_RegisterSink_5(void* dispatcher, void* sink);

// An event source that remembers the last value it sent.  src: RTTI
template <class T>
class BSTValueEventSource {
public:
    BSTValueEventSource(const T& initial);
    virtual void Notify();

    OptionalValue<T> current;
    SourceLock lock;
};

void BSTValueEventSource_BroadcastEvent_2(BSTValueEventSource<ObjectivesInWayOfXP>* source);

// Starts holding the initial value, registers with the hub's dispatcher and sends the value.
template <>
BSTValueEventSource<ObjectivesInWayOfXP>::BSTValueEventSource(const ObjectivesInWayOfXP& initial)
    : current(initial)
{
    if (!DAT_145a65700)
        DAT_145a65700 = BSTGlobalEvent_EventSource_ctor(&DAT_145a65710, DAT_1458cec18->key);
    BSTEventSource_RegisterSink_5(DAT_145a65700->dispatcher, this);
    BSTValueEventSource_BroadcastEvent_2(this);
}
}   // namespace f4m_140a85bb0

// @f4 0x140a85db0
// BSTValueEventSink<HUDNotificationDisplayEvent>::BSTEventValueData::BSTEventValueData
namespace f4m_140a85dc0 {
// src: reasoned name. An optional pair of strings (flag at +0x10) followed by a byte at +0x18.
struct OptionalStringPairWithByte {
    void* first;      // 00
    void* second;     // 08
    bool present;     // 10
    char unk11[7];    // 11
    uint8_t trailing; // 18
};

void BSFixedStringCS_ctor(void* string, const void* other);  // copies one string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies both strings when
// the other has a value, then the trailing byte; returns the copy.
OptionalStringPairWithByte* BSTValueEventSink_BSTEventValueData_ctor(OptionalStringPairWithByte* optional, const OptionalStringPairWithByte* other)
{
    optional->present = false;
    if (other->present) {
        BSFixedStringCS_ctor(&optional->first, &other->first);
        BSFixedStringCS_ctor(&optional->second, &other->second);
        optional->present = true;
    }
    optional->trailing = other->trailing;
    return optional;
}
}   // namespace f4m_140a85dc0

// @f4 0x140a85e10
// BSTValueEventSink<HUDObjectiveDisplayEvent>::BSTEventValueData::BSTEventValueData
namespace f4m_140a85e20 {
struct FlagsRecordB;

void BSFixedStringCS_ctor(FlagsRecordB* self, const FlagsRecordB* rhs);

struct FlagsRecordB {
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint32_t unk0c;
    uint8_t hasValue;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t flag18;
};

static inline void CopyTwoFlags_140a85e20(FlagsRecordB* dst, const FlagsRecordB* src)
{
    dst->unk08 = src->unk08;
    dst->unk09 = src->unk09;
}

FlagsRecordB* BSTValueEventSink_BSTEventValueData_ctor_2(FlagsRecordB* self, const FlagsRecordB* rhs)
{
    uint8_t* present = &self->hasValue;
    *present = 0;
    if (rhs->hasValue != 0)
    {
        BSFixedStringCS_ctor(self, rhs);
        CopyTwoFlags_140a85e20(self, rhs);
        *present = 1;
    }
    self->flag18 = rhs->flag18;
    return self;
}
}   // namespace f4m_140a85e20

// @f4 0x140a85ee0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a85ef0 {
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP;  // BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a85ef0

// @f4 0x140a85f20
// BSTArray<BSTEventSink<ObjectivesInWayOfXP> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<ObjectivesInWayOfXP> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a85f30 {
struct BSTEventSinkObjectivesInWayOfXP;  // BSTEventSink<ObjectivesInWayOfXP>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ObjectivesInWayOfXP>*, BSTArrayHeapAllocator>
struct BSTEventSinkObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkObjectivesInWayOfXPPtrArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a85f30

// @f4 0x140a85f60
// BSTArray<std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >,BSTSmallArrayHeapAllocator<64> >::~BSTArray<std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderF   bstarray.inl:155
namespace f4m_140a85f70 {
struct Item_140a85f70
{
    virtual void* Delete(uint32_t flags);
};

struct SmallArray_140a85f70
{
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        Item_140a85f70* local[8];
        Item_140a85f70** heap;
    };
    BSTArrayBase base;          // 0x48

    void BSTArray_dtor();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);
void BSTArrayBase_dtor(BSTArrayBase* base);

void SmallArray_140a85f70::BSTArray_dtor()
{
    uint32_t inl = capacityAndFlags >> 31;
    Item_140a85f70** first = local;
    if (!inl)
        first = heap;
    if (first)
    {
        uint32_t count = base.size;
        Item_140a85f70** items = local;
        if (!inl)
            items = heap;
        if (count != 0)
        {
            for (uint64_t i = count; i != 0; --i, ++items)
            {
                if (*items)
                    (*items)->Delete(1);
            }
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_140a85f70

// @f4 0x140a860e0
// BSTEventSource<BSTValueRequestEvent<ObjectivesInWayOfXP> >::~BSTEventSource<BSTValueRequestEvent<ObjectivesInWayOfXP> >
namespace f4m_140a860f0 {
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
void BSTEventSource_dtor(Object* object) {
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
}   // namespace f4m_140a860f0

// @f4 0x140a86180
// BSTEventSource<ObjectivesInWayOfXP>::~BSTEventSource<ObjectivesInWayOfXP>
namespace f4m_140a86190 {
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
}   // namespace f4m_140a86190

// @f4 0x140a862f0
// BSTValueEventSink<HUDObjectiveDisplayEvent>::~BSTValueEventSink<HUDObjectiveDisplayEvent>   bstvalueevent.h:201
namespace f4m_140a86300 {
template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (HUDObjectiveDisplayEvent): the event, seen only as its 0x10 bytes.
class HUDObjectiveDisplayEvent {
public:
    char unk[0x10];
};

extern BSTValueEventSourceSingleton<HUDObjectiveDisplayEvent>* DAT_145a64c30;  // the event's value source

void BSTEventSource_UnregisterSink_2(void* eventSource, void* sink) throw();  // removes the sink from the event source
void BSFixedStringCS_dtor(HUDObjectiveDisplayEvent* value) throw();  // destroys the value

// src: reasoned name. Destroys a sink's kept value, when there is one, as it goes out of scope.
struct KeptValueRelease_HUDObjectiveDisplayEvent {
    ~KeptValueRelease_HUDObjectiveDisplayEvent()
    {
        if (*present) {
            BSFixedStringCS_dtor(value);
            *present = false;
        }
    }

    HUDObjectiveDisplayEvent* value;
    bool* present;
};

// Takes the sink off the value source; the kept value is destroyed last.
template <>
inline BSTValueEventSink<HUDObjectiveDisplayEvent>::~BSTValueEventSink()
{
    KeptValueRelease_HUDObjectiveDisplayEvent release = { &value, &hasValue };
    if (DAT_145a64c30) {
        BSTEventSource_UnregisterSink_2(DAT_145a64c30->eventSource, this);
    }
}

// src: RTTI (BSTValueEventSink<HUDObjectiveDisplayEvent>'s destructor, written out as a free function).
void BSTValueEventSink_dtor(BSTValueEventSink<HUDObjectiveDisplayEvent>* sink)
{
    sink->BSTValueEventSink<HUDObjectiveDisplayEvent>::~BSTValueEventSink();
}
}   // namespace f4m_140a86300

// @f4 0x140a86350
// BSTValueEventSink<ShowingExperienceEvent>::~BSTValueEventSink<ShowingExperienceEvent>   bstvalueevent.h:201
namespace f4m_140a86360 {
// BSTValueEventSink<ShowingExperienceEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_ShowingExperienceEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<ShowingExperienceEvent> and of its base BSTEventSink<ShowingExperienceEvent> (src: RTTI)
extern const void* const DAT_142d18208[];
extern const void* const DAT_142d181f0[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a64c40;
// BSTEventSource<ShowingExperienceEvent>::UnregisterSink
void BSTEventSource_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<ShowingExperienceEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_ShowingExperienceEvent(BSTValueEventSink_ShowingExperienceEvent* sink)
{
    sink->vtable = DAT_142d18208;
    if (DAT_145a64c40) {
        BSTEventSource_UnregisterSink(DAT_145a64c40 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d181f0;
}
}   // namespace f4m_140a86360

// @f4 0x140a863a0
// BSTValueEventSource<CanDisplayNextHUDObjective>::~BSTValueEventSource<CanDisplayNextHUDObjective>   bstvalueevent.h:343
namespace f4m_140a863b0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (CanDisplayNextHUDObjective): the event; its value is one byte.
class CanDisplayNextHUDObjective {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<CanDisplayNextHUDObjective>>* DAT_145a64c20;  // where requests come from

void BSTEventSource_UnregisterSink_3(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void BSTValueEventSource_BroadcastEvent(BSTValueEventSource<CanDisplayNextHUDObjective>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<CanDisplayNextHUDObjective>::~BSTValueEventSource()
{
    if (DAT_145a64c20) {
        BSTEventSource_UnregisterSink_3(DAT_145a64c20->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        BSTValueEventSource_BroadcastEvent(this);
    }
}

// src: RTTI (BSTValueEventSource<CanDisplayNextHUDObjective>'s destructor, written out as a free function).
void BSTValueEventSource_dtor_2(BSTValueEventSource<CanDisplayNextHUDObjective>* source)
{
    source->BSTValueEventSource<CanDisplayNextHUDObjective>::~BSTValueEventSource();
}
}   // namespace f4m_140a863b0

// @f4 0x140a86430
// BSTValueEventSource<ObjectivesInWayOfXP>::~BSTValueEventSource<ObjectivesInWayOfXP>   bstvalueevent.h:343
namespace f4m_140a86440 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (ObjectivesInWayOfXP): the event; its value is one byte.
class ObjectivesInWayOfXP {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<ObjectivesInWayOfXP>>* DAT_145a65700;  // where requests come from

void BSTEventSource_UnregisterSink_4(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void BSTValueEventSource_BroadcastEvent_2(BSTValueEventSource<ObjectivesInWayOfXP>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<ObjectivesInWayOfXP>::~BSTValueEventSource()
{
    if (DAT_145a65700) {
        BSTEventSource_UnregisterSink_4(DAT_145a65700->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        BSTValueEventSource_BroadcastEvent_2(this);
    }
}

// src: RTTI (BSTValueEventSource<ObjectivesInWayOfXP>'s destructor, written out as a free function).
void BSTValueEventSource_dtor(BSTValueEventSource<ObjectivesInWayOfXP>* source)
{
    source->BSTValueEventSource<ObjectivesInWayOfXP>::~BSTValueEventSource();
}
}   // namespace f4m_140a86440

// @f4 0x140a864c0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP> >::~EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP> >
namespace f4m_140a864d0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a65700;

struct EventSource140a864d0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a864d0::BSTGlobalEvent_EventSource_dtor()
{
    BSTEventSource_dtor(source);
    vftable = DAT_142c4b900;
    DAT_145a65700 = NULL;
}
}   // namespace f4m_140a864d0

// @f4 0x140a864f0
// BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>::~EventSource<ObjectivesInWayOfXP>
namespace f4m_140a86500 {
struct RegisteredObject140a86500 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_2(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a65708;

void BSTGlobalEvent_EventSource_dtor_2(RegisteredObject140a86500* self)
{
    BSTEventSource_dtor_2(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a65708 = nullptr;
}
}   // namespace f4m_140a86500

// @f4 0x140a86520
// BSTValueEventSink<HUDNotificationDisplayEvent>::BSTEventValueData::~BSTEventValueData
namespace f4m_140a86530 {
void BSFixedStringCS_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTValueEventSink_BSTEventValueData_dtor(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x10));
    if (value1 != 0) {
        BSFixedStringCS_dtor((arg0 + 0x8));
        BSFixedStringCS_dtor(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x10)) = 0;
    }
}
}   // namespace f4m_140a86530

// @f4 0x140a86550
// BSTValueEventSink<HUDObjectiveDisplayEvent>::BSTEventValueData::~BSTEventValueData
namespace f4m_140a86560 {
extern "C" void BSFixedStringCS_dtor(void* param);

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint8_t flag_10;
};

void BSTValueEventSink_BSTEventValueData_dtor_2(TargetObject* self) {
    if (self->flag_10 != 0) {
        BSFixedStringCS_dtor(self);
        self->flag_10 = 0;
    }
}
}   // namespace f4m_140a86560

// @f4 0x140a865a0
// BSTOptional<HUDNotificationDisplayData>::operator=   bstoptional.h:200
namespace f4m_140a865b0 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringPair {
    void* first;   // 00 (a BSFixedString)
    void* second;  // 08 (a BSFixedString)
};

void BSFixedStringCS_op_assign(void* string, const void* other);  // BSFixedString::operator=
void BSFixedStringCS_ctor(void* string, const void* other);  // BSFixedString's copy constructor
void BSFixedStringCS_dtor(void* string);                     // BSFixedString's destructor

// src: reasoned name. An optional pair of strings: the value and whether there is one.
struct OptionalStringPair {
    PooledStringPair value;  // 00
    bool present;            // 10
};

// src: reasoned name (the copy assignment of an optional two-string event value, one instance of the template).
// Copies or constructs both strings from the other value, or destroys them (second first) when the other is
// empty; returns this.
OptionalStringPair* BSTOptional_op_assign(OptionalStringPair* self, const OptionalStringPair* other)
{
    if (other != self) {
        if (other->present) {
            if (self->present) {
                BSFixedStringCS_op_assign(&self->value.first, &other->value.first);
                BSFixedStringCS_op_assign(&self->value.second, &other->value.second);
            } else {
                BSFixedStringCS_ctor(&self->value.first, &other->value.first);
                BSFixedStringCS_ctor(&self->value.second, &other->value.second);
                self->present = true;
            }
        } else if (self->present) {
            BSFixedStringCS_dtor(&self->value.second);
            BSFixedStringCS_dtor(&self->value.first);
            self->present = false;
        }
    }
    return self;
}
}   // namespace f4m_140a865b0

// @f4 0x140a86630
// BSTOptional<nsHUDTypes::ObjectiveData>::operator=   bstoptional.h:200
namespace f4m_140a86640 {
// src: reasoned name. An optional value (0x10 bytes) with its flag at +0x10.
struct AssignedOptional10 {
    char value[0x10];  // 00
    bool present;        // 10
};

void BSTOptional_SetValue(AssignedOptional10* optional, const AssignedOptional10* other);  // takes the other's value
void BSFixedStringCS_dtor(AssignedOptional10* optional);  // destroys the value

// src: reasoned name (one instance of an optional assignment template, written out). Takes the other's value when it
// has one; otherwise destroys ours and marks the optional empty. Returns it.
AssignedOptional10* BSTOptional_op_assign_2(AssignedOptional10* optional, const AssignedOptional10* other)
{
    if (other != optional) {
        if (other->present) {
            BSTOptional_SetValue(optional, other);
        } else if (optional->present) {
            BSFixedStringCS_dtor(optional);
            optional->present = false;
        }
    }
    return optional;
}
}   // namespace f4m_140a86640

// @f4 0x140a867c0
// BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective> >::`scalar deleting destructor'
namespace f4m_140a867d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d18160[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTEventSink_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142d18160;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a867d0

// @f4 0x140a86810
// BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP> >::`scalar deleting destructor'
namespace f4m_140a86820 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d18190[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTEventSink_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_142d18190;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a86820

// @f4 0x140a86860
// BSTEventSink<HUDNotificationDisplayEvent>::`scalar deleting destructor'
namespace f4m_140a86870 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class HUDNotificationDisplayEvent;

// src: RTTI (BSTEventSink<HUDNotificationDisplayEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_3(unsigned int flags);
};

template <>
void* BSTEventSink<HUDNotificationDisplayEvent>::BSTEventSink_scalar_deleting_destructor_3(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a86870

// @f4 0x140a868b0
// BSTEventSink<HUDObjectiveDisplayEvent>::`scalar deleting destructor'
namespace f4m_140a868c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class HUDObjectiveDisplayEvent;

// src: RTTI (BSTEventSink<HUDObjectiveDisplayEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_4(unsigned int flags);
};

template <>
void* BSTEventSink<HUDObjectiveDisplayEvent>::BSTEventSink_scalar_deleting_destructor_4(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a868c0

// @f4 0x140a86900
// BSTEventSink<ShowingExperienceEvent>::`scalar deleting destructor'
namespace f4m_140a86910 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class ShowingExperienceEvent;

// src: RTTI (BSTEventSink<ShowingExperienceEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_5(unsigned int flags);
};

template <>
void* BSTEventSink<ShowingExperienceEvent>::BSTEventSink_scalar_deleting_destructor_5(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a86910

// @f4 0x140a86aa0
// BSTValueEventSink<ShowingExperienceEvent>::`scalar deleting destructor'
namespace f4m_140a86ab0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (ShowingExperienceEvent): the event; its value is one byte.
class ShowingExperienceEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<ShowingExperienceEvent>* DAT_145a64c40;  // the event's value source

void BSTEventSource_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<ShowingExperienceEvent>::~BSTValueEventSink()
{
    if (DAT_145a64c40) {
        BSTEventSource_UnregisterSink(DAT_145a64c40->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<ShowingExperienceEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<ShowingExperienceEvent>* BSTValueEventSink_scalar_deleting_destructor(BSTValueEventSink<ShowingExperienceEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<ShowingExperienceEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a86ab0

// @f4 0x140a86b30
// BSTValueEventSource<CanDisplayNextHUDObjective>::`scalar deleting destructor'
namespace f4m_140a86b40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTValueEventSource_dtor_2(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTValueEventSource_dtor_2(apArg1, apArg2);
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
}   // namespace f4m_140a86b40

// @f4 0x140a86b90
// BSTValueEventSource<ObjectivesInWayOfXP>::`scalar deleting destructor'
namespace f4m_140a86ba0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTValueEventSource_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    BSTValueEventSource_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a86ba0

// @f4 0x140a86bf0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP> >::`scalar deleting destructor'
namespace f4m_140a86c00 {
extern void* DAT_145a65700;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventObjectivesInWayOfXP; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventObjectivesInWayOfXP(void* object, uint32_t flags) {
    BSTEventSource_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65700 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a86c00

// @f4 0x140a86c60
// BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>::`scalar deleting destructor'
namespace f4m_140a86c70 {
extern void* DAT_145a65708;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_2(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfObjectivesInWayOfXP; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfObjectivesInWayOfXP(void* object, uint32_t flags) {
    BSTEventSource_dtor_2(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65708 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a86c70

// @f4 0x140a86cd0
// HUDObjectiveUpdates::`scalar deleting destructor'
namespace f4m_140a86ce0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDObjectiveUpdates_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDObjectiveUpdates_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDObjectiveUpdates_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a86ce0

// @f4 0x140a86d30
// HUDQuestUpdates::`scalar deleting destructor'
namespace f4m_140a86d40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDQuestUpdates_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDQuestUpdates_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDQuestUpdates_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a86d40

// @f4 0x140a86d90
// HUDQuestVaultBoy::`scalar deleting destructor'
namespace f4m_140a86da0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDQuestVaultBoy_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDQuestVaultBoy_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDQuestVaultBoy_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a86da0

// @f4 0x140a86df0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a86e00 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_2(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a86e00

// @f4 0x140a86e50
// BSTArray<BSTEventSink<ObjectivesInWayOfXP> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a86e60 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a86e60

// @f4 0x140a86eb0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a86ec0 {
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP;  // BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP*));
}
}   // namespace f4m_140a86ec0

// @f4 0x140a86ef0
// BSTArray<BSTEventSink<ObjectivesInWayOfXP> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a86f00 {
struct BSTEventSinkObjectivesInWayOfXP;  // BSTEventSink<ObjectivesInWayOfXP>

// BSTArray<BSTEventSink<ObjectivesInWayOfXP>*, BSTArrayHeapAllocator>
struct BSTEventSinkObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkObjectivesInWayOfXPPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkObjectivesInWayOfXP*));
}
}   // namespace f4m_140a86f00

// @f4 0x140a86f30
// BSTArray<std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >,BSTSmallArrayHeapAllocator<64> >::AddUninitialized   bstarray.inl:731
namespace f4m_140a86f40 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x40 bytes inline (count after the inline space).
struct SmallArray40 : public BSTSmallArrayHeapAllocator<0x40>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x8-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized(SmallArray40* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x40>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0x8);
}
}   // namespace f4m_140a86f40

// @f4 0x140a86f70
// BSTValueEventSource<CanDisplayNextHUDObjective>::BroadcastEvent   bstvalueevent.h:412
namespace f4m_140a86f80 {
struct Request {
    uint8_t value;
    uint8_t hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* DAT_145a64c18;
extern char DAT_145a64ef0;
extern char* DAT_1458cec18;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
Manager* BSTGlobalEvent_EventSource_ctor_6(void* table, char* name);
void BSTEventSource_Notify_4(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        lock->Unlock();
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void BSTValueEventSource_BroadcastEvent(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!DAT_145a64c18)
            DAT_145a64c18 = BSTGlobalEvent_EventSource_ctor_6(&DAT_145a64ef0, DAT_1458cec18 + 0x10);
        BSTEventSource_Notify_4(&DAT_145a64c18->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!DAT_145a64c18)
            DAT_145a64c18 = BSTGlobalEvent_EventSource_ctor_6(&DAT_145a64ef0, DAT_1458cec18 + 0x10);
        BSTEventSource_Notify_4(&DAT_145a64c18->registry, &request);
    }
    Release(lock);
}
}   // namespace f4m_140a86f80

// @f4 0x140a87040
// BSTValueEventSource<ObjectivesInWayOfXP>::BroadcastEvent   bstvalueevent.h:412
namespace f4m_140a87050 {
struct Request {
    uint8_t value;
    uint8_t hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* DAT_145a65708;
extern char DAT_145a65780;
extern char* DAT_1458cec18;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
Manager* BSTGlobalEvent_EventSource_ctor_2(void* table, char* name);
void BSTEventSource_Notify_5(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        lock->Unlock();
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void BSTValueEventSource_BroadcastEvent_2(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!DAT_145a65708)
            DAT_145a65708 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a65780, DAT_1458cec18 + 0x10);
        BSTEventSource_Notify_5(&DAT_145a65708->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!DAT_145a65708)
            DAT_145a65708 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a65780, DAT_1458cec18 + 0x10);
        BSTEventSource_Notify_5(&DAT_145a65708->registry, &request);
    }
    Release(lock);
}
}   // namespace f4m_140a87050

// @f4 0x140a87110
// BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a87120 {
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP;  // BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a87120

// @f4 0x140a87140
// BSTArray<BSTEventSink<ObjectivesInWayOfXP> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a87150 {
struct BSTEventSinkObjectivesInWayOfXP;  // BSTEventSink<ObjectivesInWayOfXP>

// BSTArray<BSTEventSink<ObjectivesInWayOfXP>*, BSTArrayHeapAllocator>
struct BSTEventSinkObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkObjectivesInWayOfXPPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a87150

// @f4 0x140a87170
// BSTArray<std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >,BSTSmallArrayHeapAllocator<64> >::Clear   bstarray.inl:1188
namespace f4m_140a87180 {
// src: PC_PDB_2019 0x140a87180
// void BSTArray<std::unique_ptr<BSGFxShaderFXTarget>, BSTSmallArrayHeapAllocator<64> >::Clear(bool abFreeMemory)
// (Game/Interface/HUD/HUDQuestNotifications.cpp): deletes the owned targets and, when asked, frees the storage.

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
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
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSGFxShaderFXTarget, reduced)
class BSGFxShaderFXTarget
{
public:
    virtual ~BSGFxShaderFXTarget();
};

template void BSTArray<std::unique_ptr<BSGFxShaderFXTarget>, BSTSmallArrayHeapAllocator<64> >::Clear(
    bool abFreeMemory);
}   // namespace f4m_140a87180

// @f4 0x140a87200
// BSTValueEventSource<CanDisplayNextHUDObjective>::ClearValue   bstvalueevent.h:392
namespace f4m_140a87210 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x1-byte held value, its flag at
// +0x9 and the lock at +0xc.
struct ValueSourceFieldsF9LC {
    void* vtable;            // 00
    char value[0x1];        // 08
    bool present;            // 9
    char pada[0x2];     // a
    BSSpinLock lock;         // c
};

void BSTValueEventSource_BroadcastEvent(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_ClearValue(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_BroadcastEvent(source);
}
}   // namespace f4m_140a87210

// @f4 0x140a87260
// BSTValueEventSource<ObjectivesInWayOfXP>::ClearValue   bstvalueevent.h:392
namespace f4m_140a87270 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x1-byte held value, its flag at
// +0x9 and the lock at +0xc.
struct ValueSourceFieldsF9LC {
    void* vtable;            // 00
    char value[0x1];        // 08
    bool present;            // 9
    char pada[0x2];     // a
    BSSpinLock lock;         // c
};

void BSTValueEventSource_BroadcastEvent_2(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_ClearValue_2(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_BroadcastEvent_2(source);
}
}   // namespace f4m_140a87270

// @f4 0x140a87470
// BSTValueEventSink<ShowingExperienceEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_140a87480 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.AlignedBuffer);
            hasValue = true;
        }
    }
    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T AlignedBuffer;     // +0x00
    bool hasValue;       // +0x01
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

class ShowingExperienceEvent : public BSTValueEvent<bool> {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<bool> OptionalValue;     // +0x00
        bool EventReceived;     // +0x02
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x0c
};

// src: PC_PDB_2019 0x140a87480
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<ShowingExperienceEvent>::BSTEventValueData
BSTValueEventSink<ShowingExperienceEvent>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace f4m_140a87480

// @f4 0x140a87550
// BSTArray<std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >,BSTSmallArrayHeapAllocator<64> >::DestructItems   bstarray.inl:1452
namespace f4m_140a87560 {
class Object_140a87560
{
public:
    virtual void Destroy(uint32_t flags);
};

class Array_140a87560
{
public:
    void BSTArray_DestructItems(uint32_t start, uint32_t count);

    uint32_t flags;                 // 0x00; bit 31 = elements stored inline
    uint32_t pad04;
    Object_140a87560* items[1];     // 0x08 inline, or the pointer to heap storage
};

void Array_140a87560::BSTArray_DestructItems(uint32_t start, uint32_t count)
{
    Object_140a87560** base;
    if (flags & 0x80000000)
        base = items;
    else
        base = *(Object_140a87560***)items;
    Object_140a87560** it = base + start;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (*it)
            (*it)->Destroy(1);
        ++it;
    }
}
}   // namespace f4m_140a87560

// @f4 0x140a875d0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a875e0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXP {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXP();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXP* g_145a65700;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXPSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXPSDM::KillSDM()
{
    if (g_145a65700) {
        g_145a65700->~BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXP();
        g_145a65700 = nullptr;
    }
}
}   // namespace f4m_140a875e0

// @f4 0x140a87600
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a87610 {
// BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceObjectivesInWayOfXP {
public:
    virtual ~BSTGlobalEvent_EventSourceObjectivesInWayOfXP();
};

extern BSTGlobalEvent_EventSourceObjectivesInWayOfXP* g_145a65708;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceObjectivesInWayOfXPSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceObjectivesInWayOfXPSDM::KillSDM()
{
    if (g_145a65708) {
        g_145a65708->~BSTGlobalEvent_EventSourceObjectivesInWayOfXP();
        g_145a65708 = nullptr;
    }
}
}   // namespace f4m_140a87610

// @f4 0x140a87630
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayO   bstsingleton.h:128
namespace f4m_140a87640 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXP {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXP();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXP* g_145a65700;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXPSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXPSDMBase::KillSDM()
{
    if (g_145a65700) {
        g_145a65700->~BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXP();
        g_145a65700 = nullptr;
    }
}
}   // namespace f4m_140a87640

// @f4 0x140a87660
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a87670 {
// BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceObjectivesInWayOfXP {
public:
    virtual ~BSTGlobalEvent_EventSourceObjectivesInWayOfXP();
};

extern BSTGlobalEvent_EventSourceObjectivesInWayOfXP* g_145a65708;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>>>>
struct BSTGlobalEvent_EventSourceObjectivesInWayOfXPSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceObjectivesInWayOfXPSDMBase::KillSDM()
{
    if (g_145a65708) {
        g_145a65708->~BSTGlobalEvent_EventSourceObjectivesInWayOfXP();
        g_145a65708 = nullptr;
    }
}
}   // namespace f4m_140a87670

// @f4 0x140a87690
// BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a876a0 {
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP;  // BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP*));
}
}   // namespace f4m_140a876a0

// @f4 0x140a876c0
// BSTArray<BSTEventSink<ObjectivesInWayOfXP> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a876d0 {
struct BSTEventSinkObjectivesInWayOfXP;  // BSTEventSink<ObjectivesInWayOfXP>

// BSTArray<BSTEventSink<ObjectivesInWayOfXP>*, BSTArrayHeapAllocator>
struct BSTEventSinkObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkObjectivesInWayOfXPPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkObjectivesInWayOfXP*));
}
}   // namespace f4m_140a876d0

// @f4 0x140a876f0
// BSTEventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent> >::Notify   bstevent.h:207
namespace f4m_140a87700 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a87700Functor {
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
        Unknown140a87700Functor functor;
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

class UnknownEvent140a87700;
class Unknown140a87700;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a87700 {
public:
    virtual ~UnknownSink140a87700();
    virtual int ProcessEvent(const UnknownEvent140a87700* event, Unknown140a87700* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a87700 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a87700*> sinks;
    BSTArray<UnknownSink140a87700*> pendingRegisters;
    BSTArray<UnknownSink140a87700*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140a87700* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a87700::BSTEventSource_Notify(const UnknownEvent140a87700* event)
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
}   // namespace f4m_140a87700

// @f4 0x140a879f0
// BSTEventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >::Notify   bstevent.h:207
namespace f4m_140a87a00 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a87a00Functor {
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
        Unknown140a87a00Functor functor;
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

class UnknownEvent140a87a00;
class Unknown140a87a00;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a87a00 {
public:
    virtual ~UnknownSink140a87a00();
    virtual int ProcessEvent(const UnknownEvent140a87a00* event, Unknown140a87a00* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a87a00 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a87a00*> sinks;
    BSTArray<UnknownSink140a87a00*> pendingRegisters;
    BSTArray<UnknownSink140a87a00*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent140a87a00* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a87a00::BSTEventSource_Notify_2(const UnknownEvent140a87a00* event)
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
}   // namespace f4m_140a87a00

// @f4 0x140a87cf0
// BSTEventSource<BSTValueRequestEvent<ShowingExperienceEvent> >::Notify   bstevent.h:207
namespace f4m_140a87d00 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a87d00Functor {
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
        Unknown140a87d00Functor functor;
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

class UnknownEvent140a87d00;
class Unknown140a87d00;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a87d00 {
public:
    virtual ~UnknownSink140a87d00();
    virtual int ProcessEvent(const UnknownEvent140a87d00* event, Unknown140a87d00* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a87d00 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a87d00*> sinks;
    BSTArray<UnknownSink140a87d00*> pendingRegisters;
    BSTArray<UnknownSink140a87d00*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_3(const UnknownEvent140a87d00* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a87d00::BSTEventSource_Notify_3(const UnknownEvent140a87d00* event)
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
}   // namespace f4m_140a87d00

// @f4 0x140a87ff0
// BSTEventSource<CanDisplayNextHUDObjective>::Notify   bstevent.h:207
namespace f4m_140a88000 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a88000Functor {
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
        Unknown140a88000Functor functor;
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

class UnknownEvent140a88000;
class Unknown140a88000;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a88000 {
public:
    virtual ~UnknownSink140a88000();
    virtual int ProcessEvent(const UnknownEvent140a88000* event, Unknown140a88000* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a88000 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a88000*> sinks;
    BSTArray<UnknownSink140a88000*> pendingRegisters;
    BSTArray<UnknownSink140a88000*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_4(const UnknownEvent140a88000* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a88000::BSTEventSource_Notify_4(const UnknownEvent140a88000* event)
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
}   // namespace f4m_140a88000

// @f4 0x140a882f0
// BSTEventSource<ObjectivesInWayOfXP>::Notify   bstevent.h:207
namespace f4m_140a88300 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a88300Functor {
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
        Unknown140a88300Functor functor;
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

class UnknownEvent140a88300;
class Unknown140a88300;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a88300 {
public:
    virtual ~UnknownSink140a88300();
    virtual int ProcessEvent(const UnknownEvent140a88300* event, Unknown140a88300* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a88300 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a88300*> sinks;
    BSTArray<UnknownSink140a88300*> pendingRegisters;
    BSTArray<UnknownSink140a88300*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_5(const UnknownEvent140a88300* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a88300::BSTEventSource_Notify_5(const UnknownEvent140a88300* event)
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
}   // namespace f4m_140a88300

// @f4 0x140a885f0
// BSTValueEventSink<HUDNotificationDisplayEvent>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140a88600 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A value-event sink or source with a 0x18-byte optional value at +8, a flag at +0x20 and its
// lock at +0x28, seen as its fields.
struct LockedValueFields18 {
    void* vtable;      // 00
    char value[0x18];  // 08  the optional value (its flag is part of it)
    bool changed;      // 20
    char pad21[7];     // 21
    BSSpinLock lock;   // 28
};

void BSTOptional_op_assign(void* value, const void* event) throw();  // assigns the optional value from the event

// src: reasoned name (one instance of the BSTValueEventSink<Event> template; which event is not recorded where it
// can be read). Under the lock, stores the value sent and marks it changed.
void BSTValueEventSink_OnEventReceived(LockedValueFields18* sink, const void* event)
{
    BSAutoSpinLock locker(&sink->lock);
    BSTOptional_op_assign(sink->value, event);
    sink->changed = true;
}
}   // namespace f4m_140a88600

// @f4 0x140a88660
// BSTValueEventSink<HUDObjectiveDisplayEvent>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140a88670 {
struct EventData_140a88670 {
    uint64_t f00;
    uint64_t f08;
    uint8_t hasVal;
    uint8_t f11[7];
};

extern "C" {
void __fastcall BSTOptional_SetValue(EventData_140a88670* dst, const EventData_140a88670* src);
void __fastcall BSFixedStringCS_dtor(EventData_140a88670* dst);
}

class HUDObjectiveSink_140a88670 {
public:
    void* vftable;
    EventData_140a88670 data;
    uint8_t dirty;
    uint8_t f21[7];
    BSSpinLock lock;

    void __fastcall OnEventReceived(const EventData_140a88670* src);
};

// src: PC_PDB_2019 0x140a88670
void __fastcall HUDObjectiveSink_140a88670::OnEventReceived(const EventData_140a88670* src) {
    BSAutoLock<BSSpinLock> guard(lock);
    EventData_140a88670* dst = &data;
    if (src != dst) {
        if (src->hasVal) {
            BSTOptional_SetValue(dst, src);
        } else if (dst->hasVal) {
            BSFixedStringCS_dtor(dst);
            dst->hasVal = 0;
        }
    }
    dirty = 1;
}
}   // namespace f4m_140a88670

// @f4 0x140a886f0
// BSTValueEventSink<ShowingExperienceEvent>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140a88700 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: RTTI (ShowingExperienceEvent): the event; its value is one byte.
class ShowingExperienceEvent {
public:
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<ShowingExperienceEvent>, called from its ProcessEvent at 0x140a887c0). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_OnEventReceived_2(ValueEventSinkFields<ShowingExperienceEvent>* sink, const OptionalEventValue<ShowingExperienceEvent>* value)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *value;
    sink->changed = true;
}
}   // namespace f4m_140a88700

// @f4 0x140a88790
// BSTValueEventSink<HUDNotificationDisplayEvent>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140a887a0 {
void BSTValueEventSink_OnEventReceived();

int BSTValueEventSink_ProcessEvent()
{
    BSTValueEventSink_OnEventReceived();
    return 0;
}
}   // namespace f4m_140a887a0

// @f4 0x140a887a0
// BSTValueEventSink<HUDObjectiveDisplayEvent>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140a887b0 {
void BSTValueEventSink_OnEventReceived_3();

int BSTValueEventSink_ProcessEvent_2()
{
    BSTValueEventSink_OnEventReceived_3();
    return 0;
}
}   // namespace f4m_140a887b0

// @f4 0x140a887b0
// BSTValueEventSink<ShowingExperienceEvent>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140a887c0 {
class ShowingExperienceEvent;

// An event sink that keeps the latest value of its event.  src: RTTI
template <class Event>
class BSTValueEventSink {
public:
    virtual void Unknown0();
    virtual uint32_t ProcessEvent(const Event& event, void* source);

    void BSTValueEventSink_OnEventReceived_2(const Event& event);
};

// Takes the event's value and lets the event continue (0).
// src: modding community (BSTEventSink virtual function 1, ProcessEvent)
template <class Event>
uint32_t BSTValueEventSink<Event>::ProcessEvent(const Event& event, void* source)
{
    BSTValueEventSink_OnEventReceived_2(event);
    return 0;
}

template uint32_t BSTValueEventSink<ShowingExperienceEvent>::ProcessEvent(const ShowingExperienceEvent& event,
                                                                         void* source);
}   // namespace f4m_140a887c0

// @f4 0x140a887c0
// BSTValueEventSource<CanDisplayNextHUDObjective>::ProcessEvent   bstvalueevent.h:437
namespace f4m_140a887d0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (CanDisplayNextHUDObjective): the event; its value is one byte.
class CanDisplayNextHUDObjective {
public:
    uint8_t value;
};

// src: RTTI (BSTValueEvent<Event>): a value event, carrying the value or saying there is none.
template <class Event>
class BSTValueEvent {
public:
    BSTValueEvent() : present(false) {}
    explicit BSTValueEvent(const Event& value) : value(value), present(true) {}

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. The sink that asked for the value, seen through its first two virtual slots (it is a
// BSTEventSink<BSTValueEvent<Event>>); the game keeps no unwind state across the call.
template <class Event>
class ValueEventReceiver {
public:
    virtual ~ValueEventReceiver();
    virtual uint32_t ProcessEvent(const BSTValueEvent<Event>& event, void* source) throw();

    // Hands the value to the sink that asked (no unwind state is kept across the call).
    static uint32_t Send(ValueEventReceiver* requester, const BSTValueEvent<Event>& event, void* source) throw()
    {
        return requester->ProcessEvent(event, source);
    }
};

// src: RTTI (slot 1 of BSTValueEventSource<CanDisplayNextHUDObjective>'s vtable, its ProcessEvent for value requests, written out as a
// free function). Under the lock, sends the current value (or "none") straight to the sink that asked; returns
// 0 (continue).
uint32_t BSTValueEventSource_ProcessEvent(BSTValueEventSource<CanDisplayNextHUDObjective>* source, const BSTValueRequestEvent<CanDisplayNextHUDObjective>* request)
{
    BSAutoSpinLock locker(&source->lock);
    ValueEventReceiver<CanDisplayNextHUDObjective>* requester = static_cast<ValueEventReceiver<CanDisplayNextHUDObjective>*>(request->requester);
    if (source->value.present) {
        ValueEventReceiver<CanDisplayNextHUDObjective>::Send(requester, BSTValueEvent<CanDisplayNextHUDObjective>(source->value.value), 0);
    } else {
        ValueEventReceiver<CanDisplayNextHUDObjective>::Send(requester, BSTValueEvent<CanDisplayNextHUDObjective>(), 0);
    }
    return 0;
}
}   // namespace f4m_140a887d0

// @f4 0x140a88860
// BSTValueEventSource<ObjectivesInWayOfXP>::ProcessEvent   bstvalueevent.h:437
namespace f4m_140a88870 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (ObjectivesInWayOfXP): the event; its value is one byte.
class ObjectivesInWayOfXP {
public:
    uint8_t value;
};

// src: RTTI (BSTValueEvent<Event>): a value event, carrying the value or saying there is none.
template <class Event>
class BSTValueEvent {
public:
    BSTValueEvent() : present(false) {}
    explicit BSTValueEvent(const Event& value) : value(value), present(true) {}

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. The sink that asked for the value, seen through its first two virtual slots (it is a
// BSTEventSink<BSTValueEvent<Event>>); the game keeps no unwind state across the call.
template <class Event>
class ValueEventReceiver {
public:
    virtual ~ValueEventReceiver();
    virtual uint32_t ProcessEvent(const BSTValueEvent<Event>& event, void* source) throw();

    // Hands the value to the sink that asked (no unwind state is kept across the call).
    static uint32_t Send(ValueEventReceiver* requester, const BSTValueEvent<Event>& event, void* source) throw()
    {
        return requester->ProcessEvent(event, source);
    }
};

// src: RTTI (slot 1 of BSTValueEventSource<ObjectivesInWayOfXP>'s vtable, its ProcessEvent for value requests, written out as a
// free function). Under the lock, sends the current value (or "none") straight to the sink that asked; returns
// 0 (continue).
uint32_t BSTValueEventSource_ProcessEvent_2(BSTValueEventSource<ObjectivesInWayOfXP>* source, const BSTValueRequestEvent<ObjectivesInWayOfXP>* request)
{
    BSAutoSpinLock locker(&source->lock);
    ValueEventReceiver<ObjectivesInWayOfXP>* requester = static_cast<ValueEventReceiver<ObjectivesInWayOfXP>*>(request->requester);
    if (source->value.present) {
        ValueEventReceiver<ObjectivesInWayOfXP>::Send(requester, BSTValueEvent<ObjectivesInWayOfXP>(source->value.value), 0);
    } else {
        ValueEventReceiver<ObjectivesInWayOfXP>::Send(requester, BSTValueEvent<ObjectivesInWayOfXP>(), 0);
    }
    return 0;
}
}   // namespace f4m_140a88870

// @f4 0x140a88900
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a88910 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class ObjectivesInWayOfXP;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_5(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP > >* g_145a65700;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_5(this);
    if (g_145a65700) {
        g_145a65700->~EventSource();
        g_145a65700 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a88910

// @f4 0x140a88940
// BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a88950 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class ObjectivesInWayOfXP;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_5(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<ObjectivesInWayOfXP >* g_145a65708;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ObjectivesInWayOfXP >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_5(this);
    if (g_145a65708) {
        g_145a65708->~EventSource();
        g_145a65708 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a88950

// @f4 0x140a88b30
// BSTEventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> >::RegisterSink   bstevent.h:131
namespace f4m_140a88b40 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_4(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a88b40

// @f4 0x140a88ce0
// BSTEventSource<BSTValueRequestEvent<ObjectivesInWayOfXP> >::RegisterSink   bstevent.h:131
namespace f4m_140a88cf0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_5(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a88cf0

// @f4 0x140a88e90
// BSTEventSource<HUDNotificationDisplayEvent>::RegisterSink   bstevent.h:131
namespace f4m_140a88ea0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a88ea0

// @f4 0x140a89040
// BSTEventSource<HUDObjectiveDisplayEvent>::RegisterSink   bstevent.h:131
namespace f4m_140a89050 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_2(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140a89050

// @f4 0x140a891f0
// BSTEventSource<ShowingExperienceEvent>::RegisterSink   bstevent.h:131
namespace f4m_140a89200 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_3(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140a89200

// @f4 0x140a893a0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a893b0 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a893b0

// @f4 0x140a89400
// BSTArray<BSTEventSink<ObjectivesInWayOfXP> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a89410 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a89410

// @f4 0x140a895c0
// BSTEventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> >::UnregisterSink   bstevent.h:166
namespace f4m_140a895d0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_3(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink_3(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_3(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_3(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a895d0

// @f4 0x140a89760
// BSTEventSource<BSTValueRequestEvent<ObjectivesInWayOfXP> >::UnregisterSink   bstevent.h:166
namespace f4m_140a89770 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink_4(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_4(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a89770

// @f4 0x140a89900
// BSTEventSource<HUDNotificationDisplayEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140a89910 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_4(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink_6(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_6(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_4(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a89910

// @f4 0x140a89aa0
// BSTEventSource<HUDObjectiveDisplayEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140a89ab0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_5(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink_2(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_2(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_5(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a89ab0

// @f4 0x140a89c40
// BSTEventSource<ShowingExperienceEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140a89c50 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_6(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_6(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a89c50

// @f4 0x142a80760
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a80770 {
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
}   // namespace f4m_142a80770

// @f4 0x142a80790
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a807a0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a807a0

// @f4 0x142a807a0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a807b0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a807b0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a807b0

// @f4 0x142a807f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a80800 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a80800

// @f4 0x142a80800
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a80810 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a80810

// @f4 0x142a80810
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a80820 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a80820

// @f4 0x142bca900
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bca910 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bca910

// @f4 0x142bca960
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bca970 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bca970

// @f4 0x142bca970
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bca980 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bca980
