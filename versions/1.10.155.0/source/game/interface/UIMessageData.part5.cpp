#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <new>

// @f4 0x1412b9330
// ConsoleData::~ConsoleData   uimessagedata.cpp:29
namespace f4m_1412b9340 {
// The derived and base virtual tables this destructor installs.
extern const void* const DAT_142c9c148[];
extern const void* const DAT_142c9c110[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, void* block, int mode);

// Returns a block to the shared heap.
static inline void Free_1412b9340(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
}

struct OwnedMember_1412b9340
{
    virtual ~OwnedMember_1412b9340();
};

// A block holding one separately allocated buffer.
struct BufferHolder_1412b9340
{
    void* buffer;
};

struct Message_1412b9340
{
    const void* const* vtable;       // 0x00
    uint8_t unk08[0x18];
    BufferHolder_1412b9340* holder;  // 0x20
    uint64_t unk28;
    OwnedMember_1412b9340* member;   // 0x30

};

void UIMessage_dtor(Message_1412b9340* message);

void ConsoleData_dtor(Message_1412b9340* message)
{
    message->vtable = DAT_142c9c148;

    BufferHolder_1412b9340* owned = message->holder;
    if (owned)
    {
        void* buf = owned->buffer;
        if (buf)
        {
            Free_1412b9340(buf);
            owned->buffer = 0;
        }
        Free_1412b9340(owned);
    }

    if (message->member)
        delete message->member;

    message->vtable = DAT_142c9c110;
    UIMessage_dtor(message);
}
}   // namespace f4m_1412b9340

// @f4 0x1412b95a0
// SendUIMessage::SetImmediateWhiteFullFade   uimessagedata.cpp:68
namespace f4m_1412b95b0 {
struct MemoryManager;
struct FaderMessage;
struct FixedString;
struct UIMessageQueue;

struct MessageDispatch
{
    void (*destroy)(FaderMessage* message, uint32_t flags);
};

struct UIMessage
{
    const MessageDispatch* dispatch;
    const char* menuName;
    uint32_t type;
};

struct FaderMessage : UIMessage
{
    struct FadeState
    {
        void* callback;
        uint32_t flags;
        uint32_t fadeId;

        void Clear()
        {
            callback = 0;
            flags = 0;
            fadeId = 0;
        }
    } state;
    float opacity;
    uint8_t fadeMode;
    bool fadeIn;
    bool pause;
    bool hold;
    bool reset;
    bool applyImmediately;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const MessageDispatch DAT_142d8d468;
extern UIMessageQueue* DAT_1458d0ac8;
extern __declspec(thread) int32_t etMemContextS;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
UIMessage* UIMessage_ctor(UIMessage* message);
const FixedString* InterfaceStrings_QFaderMenu();
void UIMessageQueue_AddMessage(UIMessageQueue* queue, const FixedString* menu, uint32_t operation,
    FaderMessage** message);

inline FaderMessage* InitializeFaderMessage(FaderMessage* message)
{
    UIMessage_ctor(message);
    message->dispatch = &DAT_142d8d468;
    message->state.Clear();
    message->opacity = 1.0f;
    message->fadeMode = 6;
    message->fadeIn = true;
    message->pause = true;
    message->hold = false;
    message->reset = false;
    message->applyImmediately = true;
    return message;
}

struct AllocationContextScope
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

void SendUIMessage_SetImmediateWhiteFullFade()
{
    AllocationContextScope context;
    context.Enter(0x42);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    FaderMessage* memory = static_cast<FaderMessage*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(FaderMessage), 0, false));
    FaderMessage* data = memory ? InitializeFaderMessage(memory) : 0;
    data->state.flags |= 2;
    FaderMessage* message = data;
    UIMessageQueue* queue = DAT_1458d0ac8;
    const FixedString* menu = InterfaceStrings_QFaderMenu();
    UIMessageQueue_AddMessage(queue, menu, 1, &message);
    if (message)
        message->dispatch->destroy(message, 1);
    context.Leave();
}
}   // namespace f4m_1412b95b0

// @f4 0x142bf67b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf67c0 {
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
void DestroyNiPtrArray_142bf67c0() {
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
}   // namespace f4m_142bf67c0
