#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <type_traits>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141b2cfd0
// ButtonEvent::ButtonEvent   bsinputevent.cpp:22
namespace f4m_141b2cfe0 {
struct Object;
struct Arg1;

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
	char pad14[0x10];
	unsigned int u24;
	Member28_Object k28;
	unsigned int u30;
	unsigned char u34;
	char pad35[0x3];
	unsigned int u38;
	unsigned int u3c;
};

struct Member28_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	char pad0c[0x18];
	unsigned int u24;
	Member28_Arg1 k28;
	unsigned int u30;
	unsigned char u34;
	char pad35[0x3];
	unsigned int u38;
	unsigned int u3c;
};

extern void* DAT_142d1e238[];
void IDEvent_ctor();
void BSFixedString_op_assign(void*, void*);

Object* ButtonEvent_ctor(Object* apThis, Arg1* apArg1)
{
	IDEvent_ctor();
	apThis->u10 = 0;
	apThis->pVtable = DAT_142d1e238;
	apThis->u8 = apArg1->u8;
	apThis->u24 = apArg1->u24;
	apThis->u30 = apArg1->u30;
	apThis->u38 = apArg1->u38;
	apThis->u3c = apArg1->u3c;
	BSFixedString_op_assign(&apThis->k28, &apArg1->k28);
	apThis->u34 = (unsigned char)apArg1->u34;
	return apThis;
}
}   // namespace f4m_141b2cfe0

// @f4 0x141b2d040
// ButtonEvent::Init   bsinputevent.cpp:41
namespace f4m_141b2d050 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    uint8_t pad10[0x14];
    int m24; // +0x24
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    int m30; // +0x30
    unsigned char m34; // +0x34
    uint8_t pad35[0x3];
    float m38; // +0x38
    float m3c; // +0x3c
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* BSFixedString_ctor(void*, void*, int, int);
void* BSFixedString_op_assign(void*, void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void ButtonEvent_Init(Object* apArg1, int apArg2, int apArg3, int apArg4, float apArg5, float apArg6)
{
    apArg1->m8 = apArg2;
    apArg1->m24 = 0;
    apArg1->mc = apArg3;
    apArg1->m30 = apArg4;
    apArg1->m38 = apArg5;
    apArg1->m3c = apArg6;
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83, apArg3, apArg4);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    BSFixedString_op_assign(&apArg1->m28, DAT_1458d4170);
    apArg1->m34 = 0;
}
}   // namespace f4m_141b2d050

// @f4 0x141b2d0d0
// MouseMoveEvent::Init   bsinputevent.cpp:58
namespace f4m_141b2d0e0 {
struct FixedString
{
    const char* entry;
};

extern FixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];
void QEmptyString_2_destroy_empty_2();
int atexit_f(void (*cleanup)());
void BSFixedString_ctor(FixedString* string, const char* text);
void BSFixedString_op_assign(FixedString* destination, const FixedString* source);

inline const FixedString* EmptyString()
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    return &DAT_1458d4170;
}

struct NamedRequest
{
    void* owner;
    uint32_t state;
    uint32_t requestId;
    std::aligned_storage<0x14, 4>::type requestState;
    uint32_t progress;
    FixedString name;
    uint32_t nameFlags;
    bool complete;
    uint32_t firstValue;
    uint32_t secondValue;

    void MouseMoveEvent_Init(uint32_t id, uint32_t first, uint32_t second);
};

void NamedRequest::MouseMoveEvent_Init(uint32_t id, uint32_t first, uint32_t second)
{
    state = 1;
    requestId = id;
    progress = 0;
    firstValue = first;
    secondValue = second;
    BSFixedString_op_assign(&name, EmptyString());
    complete = false;
}
}   // namespace f4m_141b2d0e0

// @f4 0x141b2d150
// CursorMoveEvent::Init   bsinputevent.cpp:74
namespace f4m_141b2d160 {
extern const unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
extern unsigned DAT_1458d4178;

extern void BSFixedString_ctor(void* aString, const void* aSource);
extern void BSFixedString_op_assign(void* aThis, const void* aOther);
extern void atexit_f(void (*aFunc)());
extern void QEmptyString_2_destroy_empty();

// CursorMoveEvent // src: PDB 1.10.155
struct CursorMoveEvent {
    void* vtable;
    int eDevice;
    int iDeviceID;
    char reserved0[0x14];
    int eHandled;
    char strUserEvent[0xc];
    bool bDisabled;
    char reserved1[3];
    int iCursorPosX;
    int iCursorPosY;
};

// CursorMoveEvent::Init // src: PDB 1.10.155
void CursorMoveEvent_Init(CursorMoveEvent* event, int aDeviceID, int aiPosX, int aiPosY)
{
    event->eDevice = 1;
    event->iDeviceID = aDeviceID;
    event->eHandled = 0;
    event->iCursorPosX = aiPosX;
    event->iCursorPosY = aiPosY;

    unsigned guard = DAT_1458d4178;
    CursorMoveEvent* self = event;
    if ((guard & 1) == 0) {
        DAT_1458d4178 = guard | 1;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    BSFixedString_op_assign(&self->strUserEvent, DAT_1458d4170);
    self->bDisabled = false;
}
}   // namespace f4m_141b2d160

// @f4 0x141b2d1d0
// ThumbstickEvent::Init   bsinputevent.cpp:103
namespace f4m_141b2d1e0 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern FixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];

void BSFixedString_ctor(FixedString* string, const char* text);
void BSFixedString_op_assign(FixedString* string, const FixedString* other);
int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty_2();

// The empty name, built on first use and released at exit.
inline const FixedString* EmptyName()
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    return &DAT_1458d4170;
}

struct TimedEvent
{
    uint64_t unknown00;
    uint32_t type;      // 0x08
    uint32_t id;        // 0x0c
    uint8_t unknown10[0x14];
    uint32_t counter;   // 0x24
    FixedString name;   // 0x28
    uint32_t target;    // 0x30
    bool handled;       // 0x34
    float start;        // 0x38
    float duration;     // 0x3c
    uint32_t flags;     // 0x40
    uint32_t priority;  // 0x44

    void ThumbstickEvent_Init(uint32_t eventID, uint32_t eventTarget, float eventStart, float eventDuration,
                       uint32_t eventFlags, uint32_t eventPriority);
};

// Sets the event up as a type 2 event with the given timing and an empty name.
void TimedEvent::ThumbstickEvent_Init(uint32_t eventID, uint32_t eventTarget, float eventStart, float eventDuration,
                               uint32_t eventFlags, uint32_t eventPriority)
{
    type = 2;
    id = eventID;
    counter = 0;
    target = eventTarget;
    start = eventStart;
    duration = eventDuration;
    flags = eventFlags;
    priority = eventPriority;
    BSFixedString_op_assign(&name, EmptyName());
    handled = false;
}
}   // namespace f4m_141b2d1e0

// @f4 0x141b2d2a0
// KinectEvent::Init   bsinputevent.cpp:131
namespace f4m_141b2d2b0 {
void BSFixedString_op_assign(void* target, void* source);

struct Event_141b2d2b0 {
    char unk00[0x24];
    unsigned int value;  // 24
    char first[0xc];     // 28
    bool handled;        // 34
    char unk35[3];
    char second[8];      // 38
};

// src: reasoned; resets the event value, copies both names (BSFixedString_op_assign) and clears the handled flag. Name unknown.
void KinectEvent_Init(Event_141b2d2b0* event, void* first, void* second)
{
    event->value = 0;
    BSFixedString_op_assign(event->first, first);
    BSFixedString_op_assign(event->second, second);
    event->handled = false;
}
}   // namespace f4m_141b2d2b0

// @f4 0x141b2d390
// BSInputEventQueue::RestartTimeCount   bsinputevent.cpp:311
namespace f4m_141b2d3a0 {
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

struct ScopedReadLock_141b2d3a0
{
    ScopedReadLock_141b2d3a0(void* lock) : held(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~ScopedReadLock_141b2d3a0()
    {
        if (held != 0)
            BSReadWriteLock_UnlockRead(held);
    }

    void* held;
};

struct OwnerState_141b2d3a0
{
    char pad000[0xed8];
    void* lock;
    char pad_ee0[0xef0 - 0xed8 - sizeof(void*)];
    uint32_t value;
};

struct OutputState_141b2d3a0
{
    uint64_t unk00;
    uint32_t unk08;
};

void BSInputEventQueue_RestartTimeCount(OwnerState_141b2d3a0* self, OutputState_141b2d3a0* output)
{
    ScopedReadLock_141b2d3a0 lock((void*)&self->lock);

    output->unk08 = self->value;
}
}   // namespace f4m_141b2d3a0

// @f4 0x141b2d3e0
// BSInputEventQueue::AddButtonEvent   bsinputevent.cpp:146
namespace f4m_141b2d3f0 {
struct Cmd { void ButtonEvent_Init(unsigned int, unsigned int, unsigned int, float, float); };
struct Queue {
    void* vt; char pool[8];
    Cmd* BSInputEventQueue_GetCachedEvent(unsigned int, void*, unsigned char);
    void BSInputEventQueue_PushOntoInputQueue(Cmd*);
    void BSInputEventQueue_AddButtonEvent(unsigned int a, unsigned int b, unsigned int c, float d, float e);
};
void Queue::BSInputEventQueue_AddButtonEvent(unsigned int a, unsigned int b, unsigned int c, float d, float e) {
    Cmd* cmd = BSInputEventQueue_GetCachedEvent(0, pool, 0x1e);
    if (cmd) {
        cmd->ButtonEvent_Init(a, b, c, d, e);
        BSInputEventQueue_PushOntoInputQueue(cmd);
    }
}
}   // namespace f4m_141b2d3f0

// @f4 0x141b2d480
// BSInputEventQueue::AddCharEvent   bsinputevent.cpp:159
namespace f4m_141b2d490 {
extern "C" void* BSInputEventQueue_GetCachedEvent_2(void* self, uint32_t a, void* b, uint8_t c);
extern "C" void BSInputEventQueue_PushOntoInputQueue(void* self, void* node);

struct Cls_141b2d490 {
    uint8_t unk00[0x788];
    uint8_t unk788;
};

struct Node_141b2d490 {
    uint8_t unk00[8];
    uint32_t f08;
    uint8_t unk0c[0x18];
    uint32_t f24;
    uint32_t f28;
};

extern "C" void BSInputEventQueue_AddCharEvent(Cls_141b2d490* self, uint32_t value)
{
    Node_141b2d490* node = static_cast<Node_141b2d490*>(BSInputEventQueue_GetCachedEvent_2(self, 3, &self->unk788, 0xF));
    if (node != nullptr) {
        node->f28 = value;
        node->f08 = 0;
        node->f24 = 0;
        BSInputEventQueue_PushOntoInputQueue(self, node);
    }
}
}   // namespace f4m_141b2d490

// @f4 0x141b2d4d0
// BSInputEventQueue::AddMouseMoveEvent   bsinputevent.cpp:192
namespace f4m_141b2d4e0 {
extern "C" void* BSInputEventQueue_GetCachedEvent_3(void* self, uint32_t a2, void* a3, uint8_t a4);
extern "C" void MouseMoveEvent_Init(void* self, uint32_t a2, uint32_t a3, uint32_t a4);
extern "C" void BSInputEventQueue_PushOntoInputQueue(void* self, void* a2);

extern "C" void BSInputEventQueue_AddMouseMoveEvent(void* self, uint32_t a2, uint32_t a3, uint32_t a4)
{
    void* result = BSInputEventQueue_GetCachedEvent_3(self, 1, (uint8_t*)self + 0xa58, 3);
    if (result != nullptr) {
        MouseMoveEvent_Init(result, a2, a3, a4);
        BSInputEventQueue_PushOntoInputQueue(self, result);
    }
}
}   // namespace f4m_141b2d4e0

// @f4 0x141b2d550
// BSInputEventQueue::AddCursorMoveEvent   bsinputevent.cpp:207
namespace f4m_141b2d560 {
struct FUN_141b2d560_Entry
{
    void CursorMoveEvent_Init(int32_t a, int32_t b, int32_t c); // sets the entry's values
};

// Reasoned: takes a type-2 entry from the pool at 0xb18, fills it in and queues it.
struct FUN_141b2d560_Queue
{
    FUN_141b2d560_Entry* BSInputEventQueue_GetCachedEvent_4(int32_t type, void* pool, uint8_t flags);
    void                 BSInputEventQueue_PushOntoInputQueue(FUN_141b2d560_Entry* entry);
    void                 BSInputEventQueue_AddCursorMoveEvent(int32_t a, int32_t b, int32_t c);

    uint8_t unk000[0xb18];
    uint8_t pool[8]; // 0xb18
};

void FUN_141b2d560_Queue::BSInputEventQueue_AddCursorMoveEvent(int32_t a, int32_t b, int32_t c)
{
    FUN_141b2d560_Entry* entry = BSInputEventQueue_GetCachedEvent_4(2, pool, 3);
    if (entry)
    {
        entry->CursorMoveEvent_Init(a, b, c);
        BSInputEventQueue_PushOntoInputQueue(entry);
    }
}
}   // namespace f4m_141b2d560

// @f4 0x141b2d5d0
// BSInputEventQueue::AddThumbstickEvent   bsinputevent.cpp:177
namespace f4m_141b2d5e0 {
struct Owner_141b2d5e0 {
    uint8_t unk00[0xbd8];
    uint8_t unkBD8[8];
};

struct Item_141b2d5e0;

Item_141b2d5e0* BSInputEventQueue_GetCachedEvent_5(Owner_141b2d5e0* owner, int type, void* container, uint8_t flags);
void ThumbstickEvent_Init(Item_141b2d5e0* item, int a, int b, float x, float y, int c, int d);
void BSInputEventQueue_PushOntoInputQueue(Owner_141b2d5e0* owner, Item_141b2d5e0* item);

void BSInputEventQueue_AddThumbstickEvent(Owner_141b2d5e0* owner, int a, int b, float x, float y, int c, int d)
{
    Item_141b2d5e0* item = BSInputEventQueue_GetCachedEvent_5(owner, 4, owner->unkBD8, 6);
    if (item)
    {
        ThumbstickEvent_Init(item, a, b, x, y, c, d);
        BSInputEventQueue_PushOntoInputQueue(owner, item);
    }
}
}   // namespace f4m_141b2d5e0

// @f4 0x141b2d680
// BSInputEventQueue::AddConnectEvent   bsinputevent.cpp:222
namespace f4m_141b2d690 {
// src: RTTI (DeviceConnectEvent); fields from the queue code that fills and links them
class DeviceConnectEvent {
public:
    const void* const* vtable;
    uint32_t device;
    int32_t deviceID;
    uint32_t eventType;
    DeviceConnectEvent* next;
    uint32_t timeCode;
    uint32_t handled;
    bool connected;
};

struct DeviceConnectEventPool {
    DeviceConnectEvent first;
};

struct BSInputEventQueue {
    DeviceConnectEvent* BSInputEventQueue_GetCachedEvent_6(uint32_t eventType, DeviceConnectEventPool* pool, uint8_t poolSize);
    void BSInputEventQueue_PushOntoInputQueue(DeviceConnectEvent* event);
    void AddConnectEvent(uint32_t device, int32_t deviceID, bool connected);

    DeviceConnectEventPool* GetConnectEvents()
    {
        return reinterpret_cast<DeviceConnectEventPool*>(reinterpret_cast<uint8_t*>(this) + 0xd88);
    }
};

// Takes a free device-connect event (type 5) from the three-entry pool, fills it and queues it.
void BSInputEventQueue::AddConnectEvent(uint32_t device, int32_t deviceID, bool connected)  // src: reasoned name
{
    DeviceConnectEvent* event = BSInputEventQueue_GetCachedEvent_6(5, GetConnectEvents(), 3);
    if (event) {
        event->device = device;
        event->deviceID = deviceID;
        event->connected = connected;
        event->handled = 0;
        BSInputEventQueue_PushOntoInputQueue(event);
    }
}
}   // namespace f4m_141b2d690

// @f4 0x141b2d6f0
// BSInputEventQueue::AddKinectEvent   bsinputevent.cpp:232
namespace f4m_141b2d700 {
struct Object;
struct Result0;

struct Membere18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xe18];
	Membere18_Object ke18;
};

struct Member28_Result0
{
	char data[0xc];
};

struct Member38_Result0
{
	char data[0x8];
};

struct Result0
{
	char pad00[0x24];
	unsigned int u24;
	Member28_Result0 k28;
	unsigned char u34;
	char pad35[0x3];
	Member38_Result0 k38;
};

Result0* BSInputEventQueue_GetCachedEvent_7(Object*, unsigned int, void*, unsigned char);
void BSFixedString_op_assign(void*, unsigned __int64);
void BSInputEventQueue_PushOntoInputQueue(Object*, Result0*);

void BSInputEventQueue_AddKinectEvent(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Result0* r0 = BSInputEventQueue_GetCachedEvent_7(apThis, 6, &apThis->ke18, 3);
	if (r0)
	{
	r0->u24 = 0;
	BSFixedString_op_assign(&r0->k28, auiArg1);
	BSFixedString_op_assign(&r0->k38, auiArg2);
	r0->u34 = 0;
	BSInputEventQueue_PushOntoInputQueue(apThis, r0);
	}
}
}   // namespace f4m_141b2d700

// @f4 0x141b2d780
// BSInputEventQueue::GetQueueHead   bsinputevent.cpp:273
namespace f4m_141b2d790 {
struct ListNode_141b2d790 {
    uint8_t pad0[0x18];
    void* pNext;
    uint32_t uiCount;
};

void BSReadWriteLock_LockForRead(void*);
void BSReadWriteLock_UnlockRead(void*);

struct ReadGuard_141b2d790 {
    void* pLock;

    ReadGuard_141b2d790(void* lock) : pLock(lock) { BSReadWriteLock_LockForRead(pLock); }
    ~ReadGuard_141b2d790() { if (pLock) BSReadWriteLock_UnlockRead(pLock); }
};

struct Queue_141b2d790 {
    char pad0[0xed8];
    char lock;
    ListNode_141b2d790* pHead;
    ListNode_141b2d790* pTail;
    uint32_t uiCount;

    void* BSInputEventQueue_GetQueueHead(uint32_t& arTimeCount);
};

static inline bool ShouldAdvance_141b2d790(ListNode_141b2d790* cur, uint32_t* time) {
    return cur != 0 && cur->uiCount < *time;
}

void* Queue_141b2d790::BSInputEventQueue_GetQueueHead(uint32_t& arTimeCount) {
    ReadGuard_141b2d790 guard(&lock);

    ListNode_141b2d790* cur = pHead;
    while (ShouldAdvance_141b2d790(cur, &arTimeCount))
        cur = (ListNode_141b2d790*)cur->pNext;

    arTimeCount = uiCount;

    return cur;
}
}   // namespace f4m_141b2d790

// @f4 0x141b2d800
// BSInputEventQueue::PushOntoInputQueue   bsinputevent.cpp:244
namespace f4m_141b2d810 {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        BSReadWriteLock_LockForWrite(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct Node_141b2d810 {
    uint8_t unk00[0x0c];
    uint32_t type0c;
    uint8_t unk10[8];
    Node_141b2d810* next18;
    uint32_t id20;
};

struct Obj_141b2d810 {
    uint8_t unk00[0xed8];
    BSReadWriteLock lock;
    Node_141b2d810* head;
    Node_141b2d810* tail;
    uint32_t nextId;
};

extern "C" {
extern uint8_t DAT_143846358;
extern void* DAT_1459da210;
void ControlMap_MapToUserEvent(void* p, Node_141b2d810* node);
}

void BSInputEventQueue_PushOntoInputQueue(Obj_141b2d810* self, Node_141b2d810* node) {
    AutoWriteLock guard(&self->lock);
    if (!self->head) {
        self->head = node;
    }
    if (self->tail) {
        self->tail->next18 = node;
    }
    self->tail = node;
    node->id20 = self->nextId++;
    node->next18 = 0;
    if (!DAT_143846358 || node->type0c != 1) {
        ControlMap_MapToUserEvent(DAT_1459da210, node);
    }
}
}   // namespace f4m_141b2d810

// @f4 0x141b2d8a0
// BSInputEventQueue::GetCachedEvent<ButtonEvent>   bsinputevent.h:312
namespace f4m_141b2d8b0 {
struct BSReadWriteLock_141b2d8b0 {
    uint8_t data[8];
};

extern "C" {
    void BSReadWriteLock_LockForWrite(BSReadWriteLock_141b2d8b0* lock);
    void BSReadWriteLock_UnlockWrite(BSReadWriteLock_141b2d8b0* lock);
}

struct AutoWriteLock_141b2d8b0 {
    BSReadWriteLock_141b2d8b0* lock;
    AutoWriteLock_141b2d8b0(BSReadWriteLock_141b2d8b0* l) : lock(l) {
        BSReadWriteLock_LockForWrite(lock);
    }
    ~AutoWriteLock_141b2d8b0() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct InputEvent_141b2d8b0 {
    uint8_t pad00[0x10];
    uint32_t eventType;
    uint32_t pad14;
    InputEvent_141b2d8b0* next;
    int32_t state;
    uint8_t pad24[0x1c];
};

struct BSInputEventQueue_141b2d8b0 {
    uint8_t pad00[0xed8];
    BSReadWriteLock_141b2d8b0 rwLock;
    InputEvent_141b2d8b0* head;
    InputEvent_141b2d8b0* tail;

    InputEvent_141b2d8b0* GetCachedEvent(uint32_t eventType, InputEvent_141b2d8b0* cache, uint8_t count);
};

// Finds an available cached input event or reclaims a matching entry from the active queue.
// src: PC_PDB_2019 0x141b2d8b0
InputEvent_141b2d8b0* BSInputEventQueue_141b2d8b0::GetCachedEvent(uint32_t eventType, InputEvent_141b2d8b0* cache, uint8_t count) {
    InputEvent_141b2d8b0* result = cache;
    uint8_t idx = 1;
    while (result && result->state != -1) {
        if (idx >= count) {
            break;
        }
        result = &cache[idx++];
    }
    if (!result || result->state != -1) {
        AutoWriteLock_141b2d8b0 guard(&rwLock);
        InputEvent_141b2d8b0* cur = head;
        InputEvent_141b2d8b0* found = 0;
        InputEvent_141b2d8b0* prev = 0;
        while (!found && cur) {
            if (cur->eventType == eventType && cur->state != -1) {
                found = cur;
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
        if (found) {
            if (prev) {
                prev->next = found->next;
            }
            if (found == head) {
                head = head->next;
            }
            if (found == tail) {
                tail = prev;
            }
            found->state = -1;
            found->next = 0;
            result = found;
        }
    }
    return result;
}
}   // namespace f4m_141b2d8b0

// @f4 0x141b2d9a0
// BSInputEventQueue::GetCachedEvent<CharacterEvent>   bsinputevent.h:312
namespace f4m_141b2d9b0 {
struct BSReadWriteLock_141b2d9b0 {
    uint8_t data[8];
};

extern "C" {
    void BSReadWriteLock_LockForWrite(BSReadWriteLock_141b2d9b0* lock);
    void BSReadWriteLock_UnlockWrite(BSReadWriteLock_141b2d9b0* lock);
}

struct AutoWriteLock_141b2d9b0 {
    BSReadWriteLock_141b2d9b0* lock;
    AutoWriteLock_141b2d9b0(BSReadWriteLock_141b2d9b0* l) : lock(l) {
        BSReadWriteLock_LockForWrite(lock);
    }
    ~AutoWriteLock_141b2d9b0() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct InputEvent_141b2d9b0 {
    uint8_t pad00[0x10];
    uint32_t eventType;
    uint32_t pad14;
    InputEvent_141b2d9b0* next;
    int32_t state;
    uint8_t pad24[0xc];
};

struct BSInputEventQueue_141b2d9b0 {
    uint8_t pad00[0xed8];
    BSReadWriteLock_141b2d9b0 rwLock;
    InputEvent_141b2d9b0* head;
    InputEvent_141b2d9b0* tail;

    InputEvent_141b2d9b0* GetCachedEvent(uint32_t eventType, InputEvent_141b2d9b0* cache, uint8_t count);
};

// Finds an available cached input event or reclaims a matching entry from the active queue.
// src: PC_PDB_2019 0x141b2d9b0
InputEvent_141b2d9b0* BSInputEventQueue_141b2d9b0::GetCachedEvent(uint32_t eventType, InputEvent_141b2d9b0* cache, uint8_t count) {
    InputEvent_141b2d9b0* result = cache;
    uint8_t idx = 1;
    while (result && result->state != -1) {
        if (idx >= count) {
            break;
        }
        result = &cache[idx++];
    }
    if (!result || result->state != -1) {
        AutoWriteLock_141b2d9b0 guard(&rwLock);
        InputEvent_141b2d9b0* cur = head;
        InputEvent_141b2d9b0* found = 0;
        InputEvent_141b2d9b0* prev = 0;
        while (!found && cur) {
            if (cur->eventType == eventType && cur->state != -1) {
                found = cur;
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
        if (found) {
            if (prev) {
                prev->next = found->next;
            }
            if (found == head) {
                head = head->next;
            }
            if (found == tail) {
                tail = prev;
            }
            found->state = -1;
            found->next = 0;
            result = found;
        }
    }
    return result;
}
}   // namespace f4m_141b2d9b0

// @f4 0x141b2dab0
// BSInputEventQueue::GetCachedEvent<CursorMoveEvent>   bsinputevent.h:312
namespace f4m_141b2dac0 {
struct BSReadWriteLock_141b2dac0 {
    uint8_t data[8];
};

extern "C" {
    void BSReadWriteLock_LockForWrite(BSReadWriteLock_141b2dac0* lock);
    void BSReadWriteLock_UnlockWrite(BSReadWriteLock_141b2dac0* lock);
}

struct AutoWriteLock_141b2dac0 {
    BSReadWriteLock_141b2dac0* lock;
    AutoWriteLock_141b2dac0(BSReadWriteLock_141b2dac0* l) : lock(l) {
        BSReadWriteLock_LockForWrite(lock);
    }
    ~AutoWriteLock_141b2dac0() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct InputEvent_141b2dac0 {
    uint8_t pad00[0x10];
    uint32_t eventType;
    uint32_t pad14;
    InputEvent_141b2dac0* next;
    int32_t state;
    uint8_t pad24[0x1c];
};

struct BSInputEventQueue_141b2dac0 {
    uint8_t pad00[0xed8];
    BSReadWriteLock_141b2dac0 rwLock;
    InputEvent_141b2dac0* head;
    InputEvent_141b2dac0* tail;

    InputEvent_141b2dac0* GetCachedEvent(uint32_t eventType, InputEvent_141b2dac0* cache, uint8_t count);
};

// Finds an available cached input event or reclaims a matching entry from the active queue.
// src: PC_PDB_2019 0x141b2dac0
InputEvent_141b2dac0* BSInputEventQueue_141b2dac0::GetCachedEvent(uint32_t eventType, InputEvent_141b2dac0* cache, uint8_t count) {
    InputEvent_141b2dac0* result = cache;
    uint8_t idx = 1;
    while (result && result->state != -1) {
        if (idx >= count) {
            break;
        }
        result = &cache[idx++];
    }
    if (!result || result->state != -1) {
        AutoWriteLock_141b2dac0 guard(&rwLock);
        InputEvent_141b2dac0* cur = head;
        InputEvent_141b2dac0* found = 0;
        InputEvent_141b2dac0* prev = 0;
        while (!found && cur) {
            if (cur->eventType == eventType && cur->state != -1) {
                found = cur;
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
        if (found) {
            if (prev) {
                prev->next = found->next;
            }
            if (found == head) {
                head = head->next;
            }
            if (found == tail) {
                tail = prev;
            }
            found->state = -1;
            found->next = 0;
            result = found;
        }
    }
    return result;
}
}   // namespace f4m_141b2dac0

// @f4 0x141b2dbb0
// BSInputEventQueue::GetCachedEvent<DeviceConnectEvent>   bsinputevent.h:312
namespace f4m_141b2dbc0 {
enum INPUT_EVENT_TYPE {
    INPUT_EVENT_TYPE_BUTTON = 0
};

// src: PC_PDB_2019 (InputEvent: queued events are chained through pNext; a cached event is free while its
// timestamp is -1)
class InputEvent {
public:
    virtual ~InputEvent();
    uint8_t unk08[8];
    INPUT_EVENT_TYPE eEventType;   // 10
    InputEvent* pNext;             // 18
    int iTimeCode;                 // 20
};

// src: PC_PDB_2019 (0x30 bytes)
class DeviceConnectEvent : public InputEvent {
public:
    bool bConnected;   // 28
};

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock {
public:
    // src: BSReadWriteLock::LockForWrite
    void BSReadWriteLock_LockForWrite();
    // src: BSReadWriteLock::UnlockWrite
    void BSReadWriteLock_UnlockWrite();

    uint32_t uiWriterThread;
    volatile int32_t uiLock;
};

// Holds a read-write lock for writing while in scope.
class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->BSReadWriteLock_LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->BSReadWriteLock_UnlockWrite();
    }
    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (layout, 0xef8 bytes)
class BSInputEventQueue {
public:
    DeviceConnectEvent* GetCachedEvent(INPUT_EVENT_TYPE aeType, DeviceConnectEvent* const aArrayHeadA,
                                       unsigned char aCacheSize);

    uint8_t unk000[0xed8];
    BSReadWriteLock InputLock;   // ed8
    InputEvent* pQueueHead;      // ee0
    InputEvent* pQueueTail;      // ee8
    unsigned int uiEventTimeCounter;
};

// Returns a free event from the cache array; when all of them are in use, takes the oldest queued event of the
// same type out of the queue and reuses it.
// src: PC_PDB_2019 0x141b2dbc0
DeviceConnectEvent* BSInputEventQueue::GetCachedEvent(INPUT_EVENT_TYPE aeType,
                                                                          DeviceConnectEvent* const aArrayHeadA,
                                                                          unsigned char aCacheSize)
{
    DeviceConnectEvent* event = aArrayHeadA;
    unsigned char i = 1;
    while (event && event->iTimeCode != -1 && i < aCacheSize)
        event = &aArrayHeadA[i++];
    if (!event || event->iTimeCode != -1) {
        BSAutoWriteLock lock(&InputLock);
        InputEvent* found = 0;
        InputEvent* previous = 0;
        InputEvent* current = pQueueHead;
        while (!found && current) {
            if (current->eEventType == aeType && current->iTimeCode != -1) {
                found = current;
            } else {
                previous = current;
                current = current->pNext;
            }
        }
        if (found) {
            if (previous)
                previous->pNext = found->pNext;
            if (found == pQueueHead)
                pQueueHead = pQueueHead->pNext;
            if (found == pQueueTail)
                pQueueTail = previous;
            found->iTimeCode = -1;
            found->pNext = 0;
            event = (DeviceConnectEvent*)found;
        }
    }
    return event;
}
}   // namespace f4m_141b2dbc0

// @f4 0x141b2dcc0
// BSInputEventQueue::GetCachedEvent<KinectEvent>   bsinputevent.h:312
namespace f4m_141b2dcd0 {
class BSReadWriteLock
{
public:
    uint32_t writerThread;
    uint32_t lockCount;

    void BSReadWriteLock_LockForWrite();
    void UnlockWrite();
};

struct WriteLockScope
{
    BSReadWriteLock* lock;
};

struct InputEvent
{
    const void* const* vtable;
    uint32_t device;
    int32_t deviceID;
    uint32_t eventType;
    uint32_t unk14;
    InputEvent* next;
    uint32_t timeCode;
    uint32_t handled;
};

struct KinectEvent : InputEvent
{
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct BSInputEventQueue
{
    uint8_t unk000[0xed8];
    BSReadWriteLock inputLock;
    InputEvent* queueHead;
    InputEvent* queueTail;

    KinectEvent* BSInputEventQueue_GetCachedEvent_7(uint32_t eventType, KinectEvent* cache, uint8_t cacheSize);
};

KinectEvent* BSInputEventQueue::BSInputEventQueue_GetCachedEvent_7(uint32_t eventType, KinectEvent* cache, uint8_t cacheSize)
{
    KinectEvent* result = cache;
    uint8_t index = 1;
    while (result && result->timeCode != 0xFFFFFFFF)
    {
        if (index >= cacheSize)
            break;
        result = &cache[index++];
    }
    if (result && result->timeCode == 0xFFFFFFFF)
        return result;

    WriteLockScope scope = {&inputLock};
    scope.lock->BSReadWriteLock_LockForWrite();
    InputEvent* current = queueHead;
    InputEvent* found = 0;
    InputEvent* previous = 0;
    while (!found && current)
    {
        if (current->eventType == eventType && current->timeCode != 0xFFFFFFFF)
        {
            found = current;
        }
        else
        {
            previous = current;
            current = current->next;
        }
    }
    if (found)
    {
        if (previous)
            previous->next = found->next;
        if (found == queueHead)
            queueHead = queueHead->next;
        if (found == queueTail)
            queueTail = previous;
        found->timeCode = 0xFFFFFFFF;
        found->next = 0;
        result = static_cast<KinectEvent*>(found);
    }
    if (scope.lock)
        scope.lock->UnlockWrite();
    return result;
}
}   // namespace f4m_141b2dcd0

// @f4 0x141b2ddc0
// BSInputEventQueue::GetCachedEvent<MouseMoveEvent>   bsinputevent.h:312
namespace f4m_141b2ddd0 {
struct BSReadWriteLock_141b2ddd0 {
    uint8_t data[8];
};

extern "C" {
    void BSReadWriteLock_LockForWrite(BSReadWriteLock_141b2ddd0* lock);
    void BSReadWriteLock_UnlockWrite(BSReadWriteLock_141b2ddd0* lock);
}

struct AutoWriteLock_141b2ddd0 {
    BSReadWriteLock_141b2ddd0* lock;
    AutoWriteLock_141b2ddd0(BSReadWriteLock_141b2ddd0* l) : lock(l) {
        BSReadWriteLock_LockForWrite(lock);
    }
    ~AutoWriteLock_141b2ddd0() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct InputEvent_141b2ddd0 {
    uint8_t pad00[0x10];
    uint32_t eventType;
    uint32_t pad14;
    InputEvent_141b2ddd0* next;
    int32_t state;
    uint8_t pad24[0x1c];
};

struct BSInputEventQueue_141b2ddd0 {
    uint8_t pad00[0xed8];
    BSReadWriteLock_141b2ddd0 rwLock;
    InputEvent_141b2ddd0* head;
    InputEvent_141b2ddd0* tail;

    InputEvent_141b2ddd0* GetCachedEvent(uint32_t eventType, InputEvent_141b2ddd0* cache, uint8_t count);
};

// Finds an available cached input event or reclaims a matching entry from the active queue.
// src: PC_PDB_2019 0x141b2ddd0
InputEvent_141b2ddd0* BSInputEventQueue_141b2ddd0::GetCachedEvent(uint32_t eventType, InputEvent_141b2ddd0* cache, uint8_t count) {
    InputEvent_141b2ddd0* result = cache;
    uint8_t idx = 1;
    while (result && result->state != -1) {
        if (idx >= count) {
            break;
        }
        result = &cache[idx++];
    }
    if (!result || result->state != -1) {
        AutoWriteLock_141b2ddd0 guard(&rwLock);
        InputEvent_141b2ddd0* cur = head;
        InputEvent_141b2ddd0* found = 0;
        InputEvent_141b2ddd0* prev = 0;
        while (!found && cur) {
            if (cur->eventType == eventType && cur->state != -1) {
                found = cur;
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
        if (found) {
            if (prev) {
                prev->next = found->next;
            }
            if (found == head) {
                head = head->next;
            }
            if (found == tail) {
                tail = prev;
            }
            found->state = -1;
            found->next = 0;
            result = found;
        }
    }
    return result;
}
}   // namespace f4m_141b2ddd0

// @f4 0x141b2dec0
// BSInputEventQueue::GetCachedEvent<ThumbstickEvent>   bsinputevent.h:312
namespace f4m_141b2ded0 {
struct BSReadWriteLock_141b2ded0 {
    uint8_t data[8];
};

extern "C" {
    void BSReadWriteLock_LockForWrite(BSReadWriteLock_141b2ded0* lock);
    void BSReadWriteLock_UnlockWrite(BSReadWriteLock_141b2ded0* lock);
}

struct AutoWriteLock_141b2ded0 {
    BSReadWriteLock_141b2ded0* lock;
    AutoWriteLock_141b2ded0(BSReadWriteLock_141b2ded0* l) : lock(l) {
        BSReadWriteLock_LockForWrite(lock);
    }
    ~AutoWriteLock_141b2ded0() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct InputEvent_141b2ded0 {
    uint8_t pad00[0x10];
    uint32_t eventType;
    uint32_t pad14;
    InputEvent_141b2ded0* next;
    int32_t state;
    uint8_t pad24[0x24];
};

struct BSInputEventQueue_141b2ded0 {
    uint8_t pad00[0xed8];
    BSReadWriteLock_141b2ded0 rwLock;
    InputEvent_141b2ded0* head;
    InputEvent_141b2ded0* tail;

    InputEvent_141b2ded0* GetCachedEvent(uint32_t eventType, InputEvent_141b2ded0* cache, uint8_t count);
};

// Finds an available cached input event or reclaims a matching entry from the active queue.
// src: PC_PDB_2019 0x141b2ded0
InputEvent_141b2ded0* BSInputEventQueue_141b2ded0::GetCachedEvent(uint32_t eventType, InputEvent_141b2ded0* cache, uint8_t count) {
    InputEvent_141b2ded0* result = cache;
    uint8_t idx = 1;
    while (result && result->state != -1) {
        if (idx >= count) {
            break;
        }
        result = &cache[idx++];
    }
    if (!result || result->state != -1) {
        AutoWriteLock_141b2ded0 guard(&rwLock);
        InputEvent_141b2ded0* cur = head;
        InputEvent_141b2ded0* found = 0;
        InputEvent_141b2ded0* prev = 0;
        while (!found && cur) {
            if (cur->eventType == eventType && cur->state != -1) {
                found = cur;
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
        if (found) {
            if (prev) {
                prev->next = found->next;
            }
            if (found == head) {
                head = head->next;
            }
            if (found == tail) {
                tail = prev;
            }
            found->state = -1;
            found->next = 0;
            result = found;
        }
    }
    return result;
}
}   // namespace f4m_141b2ded0

// @f4 0x142aed6f0
// `dynamic initializer for 'IDEvent::DisabledEventSC''   bsinputevent.cpp:15
namespace f4m_142aed700 {
class BSFixedString;

extern BSFixedString IDEvent_DisabledEventSC;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_DisabledEventSC();
extern int atexit_f(void (*cleanup)());

void init_DisabledEventSC()
{
    BSFixedString_ctor(&IDEvent_DisabledEventSC, "DISABLED");
    atexit_f(destroy_DisabledEventSC);
}
}   // namespace f4m_142aed700

// @f4 0x142aed720
// `dynamic initializer for 'IDEvent::UnmappedEventSC''   bsinputevent.cpp:14
namespace f4m_142aed730 {
class BSFixedString;

extern BSFixedString IDEvent_UnmappedEventSC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_UnmappedEventSC();

// src: The initializer's string literal supplies the name.
void InitializeUnmappedFixedString()
{
    BSFixedString_ctor(&IDEvent_UnmappedEventSC, "Unmapped");
    atexit_f(destroy_UnmappedEventSC);
}
}   // namespace f4m_142aed730

// @f4 0x142bfd9e0
// `dynamic atexit destructor for 'IDEvent::DisabledEventSC''
namespace f4m_142bfd9f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IDEvent_DisabledEventSC;
void BSFixedString_dtor(void *object);

void destroy_DisabledEventSC() { BSFixedString_dtor(&IDEvent_DisabledEventSC); }
}   // namespace f4m_142bfd9f0

// @f4 0x142bfd9f0
// `dynamic atexit destructor for 'IDEvent::UnmappedEventSC''
namespace f4m_142bfda00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IDEvent_UnmappedEventSC;
void BSFixedString_dtor(void *object);

void destroy_UnmappedEventSC() { BSFixedString_dtor(&IDEvent_UnmappedEventSC); }
}   // namespace f4m_142bfda00
