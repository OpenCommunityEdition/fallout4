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
