#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <memory>
#include "MemoryManager.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140ae1e80
// SendHUDMessage::ShowHUDMessage   sendhudmessage.cpp:460
namespace f4m_140ae1e90 {
struct OwnerData_140ae26e0;

// src: PC_PDB_2019 0x140ae1e90
struct BSFixedString {
    void* data;                 
    ~BSFixedString();
};

struct Output_140ae1e90 {
    BSFixedString first;     
    BSFixedString second;    
    uint64_t unk10;          
    uint64_t unk18;          
};

extern OwnerData_140ae26e0* DAT_1458cec18;
extern "C" {
    extern uint8_t* DAT_145a620d8;
    extern uint8_t DAT_145a62150;
}

void* ShowHUDMessageEvent_ctor(Output_140ae1e90* output, void* arg1, void* arg2, uint8_t arg3, uint8_t arg4, uint8_t zero);
uint8_t* BSTGlobalEvent_EventSource_ctor(uint8_t* context, uint8_t* source);
void BSTEventSource_Notify(uint8_t* target, void* value);

void SendHUDMessage_ShowHUDMessage(void* arg1, void* arg2, uint8_t arg3, uint8_t arg4)
{
    Output_140ae1e90 output;
    void* value = ShowHUDMessageEvent_ctor(&output, arg1, arg2, arg3, arg4, 0);
    uint8_t* instance = DAT_145a620d8;
    if (!instance) {
        instance = BSTGlobalEvent_EventSource_ctor(&DAT_145a62150, (*reinterpret_cast<uint8_t**>(&DAT_1458cec18)) + 0x10);
        DAT_145a620d8 = instance;
    }
    BSTEventSource_Notify(instance + 0x10, value);
}
}   // namespace f4m_140ae1e90

// @f4 0x140ae1f00
// SendHUDMessage::ShowHUD   sendhudmessage.cpp:178
namespace f4m_140ae1f10 {
// A pooled, case-insensitive game string.  class key unknown (no RTTI)
class BSFixedString;

// What a UI message asks a menu to do.  src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kUpdate = 0,
    kShow = 1,
    kReshow = 2,
    kHide = 3,
    kForceHide = 4
};

// The queue of messages for the menus.  class key unknown (no RTTI)
class UIMessageQueue {
public:
    // UIMessageQueue::AddMessage  // src: modding community (Buffout 4 PDB)
    void UIMessageQueue_AddMessage(BSFixedString& menu, UI_MESSAGE_TYPE type);
};

// The UIMessageQueue singleton.  src: reasoned
extern UIMessageQueue* DAT_1458d0ac8;

// The menus' names.  src: modding community (Buffout 4 PDB)
namespace InterfaceStrings {
    // InterfaceStrings::QHUDMenu  // src: modding community (Buffout 4 PDB)
    BSFixedString& InterfaceStrings_QHUDMenu();
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace SendHUDMessage {

// Asks the HUDMenu to open.  src: modding community (Buffout 4 PDB)
void ShowHUD()
{
    MemoryContextScope context(66);
    UIMessageQueue* queue = DAT_1458d0ac8;
    queue->UIMessageQueue_AddMessage(InterfaceStrings::InterfaceStrings_QHUDMenu(), kShow);
}
}
}   // namespace f4m_140ae1f10

// @f4 0x140ae1f70
// SendHUDMessage::CloseHUD   sendhudmessage.cpp:168
namespace f4m_140ae1f80 {
// A pooled, case-insensitive game string.  class key unknown (no RTTI)
class BSFixedString;

// What a UI message asks a menu to do.  src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kUpdate = 0,
    kShow = 1,
    kReshow = 2,
    kHide = 3,
    kForceHide = 4
};

// The queue of messages for the menus.  class key unknown (no RTTI)
class UIMessageQueue {
public:
    // UIMessageQueue::AddMessage  // src: modding community (Buffout 4 PDB)
    void UIMessageQueue_AddMessage(BSFixedString& menu, UI_MESSAGE_TYPE type);
};

// The UIMessageQueue singleton.  src: reasoned
extern UIMessageQueue* DAT_1458d0ac8;

// The menus' names.  src: modding community (Buffout 4 PDB)
namespace InterfaceStrings {
    // InterfaceStrings::QHUDMenu  // src: modding community (Buffout 4 PDB)
    BSFixedString& InterfaceStrings_QHUDMenu();
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace SendHUDMessage {

// Asks the HUDMenu to close.  src: modding community (Buffout 4 PDB)
void CloseHUD()
{
    MemoryContextScope context(66);
    UIMessageQueue* queue = DAT_1458d0ac8;
    queue->UIMessageQueue_AddMessage(InterfaceStrings::InterfaceStrings_QHUDMenu(), kHide);
}
}
}   // namespace f4m_140ae1f80

// @f4 0x140ae2c00
// SendHUDMessage::ShowVATSCritAppliedAnimation   sendhudmessage.cpp:434
namespace f4m_140ae2c10 {
// BSFixedString: a pooled engine string, one pointer wide (the game's own destructor is called).
class BSFixedString
{
public:
	~BSFixedString();

	const char* m_data;
};

// BSFixedString's default constructor (the empty string), not bound by name in the symbol map.
void* BSFixedString_ctor(BSFixedString* a_string);

// The event sent below: a name and two flags after a pointer.
struct Event_140ae2c10
{
	BSFixedString name;  // 00
	void* unk08;         // 08
	bool flag10;         // 10
	bool flag11;         // 11
	bool flag12;         // 12
};

// The event source the event goes to, created on first use.
struct EventSource_140ae2c10
{
	void* unk00;  // 00
	void* unk08;  // 08
	void* sinks;  // 10
};

struct SourceOwner_140ae2c10
{
	void* unk00;  // 00
	void* unk08;  // 08
	void* unk10;  // 10
};

extern EventSource_140ae2c10* DAT_145a65370;
extern char DAT_145a653a0;
extern SourceOwner_140ae2c10* DAT_1458cec18;
EventSource_140ae2c10* BSTGlobalEvent_EventSource_ctor_2(void* a_storage, void* a_owner);
void BSTEventSource_Notify_2(void* a_sinks, Event_140ae2c10* a_event);

// Sends an event with an empty name and the first flag set to the event source (created on first use).
void SendHUDMessage_ShowVATSCritAppliedAnimation()
{
	Event_140ae2c10 event;
	BSFixedString_ctor(&event.name);
	event.unk08 = 0;
	event.flag11 = false;
	event.flag12 = false;
	event.flag10 = true;
	EventSource_140ae2c10* source = DAT_145a65370;
	if (!source) {
		source = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a653a0, &DAT_1458cec18->unk10);
		DAT_145a65370 = source;
	}
	BSTEventSource_Notify_2(&source->sinks, &event);
}
}   // namespace f4m_140ae2c10

// @f4 0x140ae2c70
// SendHUDMessage::ShowVATSCritBarFilledAnimation   sendhudmessage.cpp:442
namespace f4m_140ae2c80 {
// BSFixedString: a pooled engine string, one pointer wide (the game's own destructor is called).
class BSFixedString
{
public:
	~BSFixedString();

	const char* m_data;
};

// BSFixedString's default constructor (the empty string), not bound by name in the symbol map.
void* BSFixedString_ctor(BSFixedString* a_string);

// The event sent below: a name and two flags after a pointer.
struct Event_140ae2c10
{
	BSFixedString name;  // 00
	void* unk08;         // 08
	bool flag10;         // 10
	bool flag11;         // 11
	bool flag12;         // 12
};

// The event source the event goes to, created on first use.
struct EventSource_140ae2c10
{
	void* unk00;  // 00
	void* unk08;  // 08
	void* sinks;  // 10
};

struct SourceOwner_140ae2c10
{
	void* unk00;  // 00
	void* unk08;  // 08
	void* unk10;  // 10
};

extern EventSource_140ae2c10* DAT_145a65370;
extern char DAT_145a653a0;
extern SourceOwner_140ae2c10* DAT_1458cec18;
EventSource_140ae2c10* BSTGlobalEvent_EventSource_ctor_2(void* a_storage, void* a_owner);
void BSTEventSource_Notify_2(void* a_sinks, Event_140ae2c10* a_event);

// Sends an event with an empty name and the second flag set to the event source (created on first use).
void SendHUDMessage_ShowVATSCritBarFilledAnimation()
{
	Event_140ae2c10 event;
	BSFixedString_ctor(&event.name);
	event.unk08 = 0;
	event.flag10 = false;
	event.flag11 = true;
	event.flag12 = false;
	EventSource_140ae2c10* source = DAT_145a65370;
	if (!source) {
		source = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a653a0, &DAT_1458cec18->unk10);
		DAT_145a65370 = source;
	}
	BSTEventSource_Notify_2(&source->sinks, &event);
}
}   // namespace f4m_140ae2c80

// @f4 0x140ae2ec0
// `anonymous namespace'::GenerateHUDMessage   sendhudmessage.cpp:103
namespace f4m_140ae2ed0 {
// src: PC_PDB_2019 0x140ae2ed0
// Queues one HUD message. The message is built out of the HUD heap (the
// thread-local heap selector picks it for the scope of the call) and handed to
// the message queue as an owned pointer.

extern unsigned int DAT_1438cce00;
extern __declspec(thread) unsigned int etMemContextS;
extern class UIMessageQueue* DAT_1458d0ac8;

class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arOther);

    void* pData;                    // 0x00
};

class BSFixedStringCS
{
public:
    BSFixedStringCS();

    void* pData;                    // 0x00
};

enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_TYPE_ZERO = 0
};

// The memory manager and its allocation entry point; the manager initialises
// itself on the first allocation.
class MemoryManager
{
public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abZero);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apuiFence);

    friend void* operator new(size_t uiSize);
};

extern MemoryManager DAT_1438cc980;

inline void* operator new(size_t uiSize)
{
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(uiSize, 0, false);
}

// Selects the thread's heap for the duration of a scope; the previous heap id
// is put back when the scope ends.
class ThreadScrapHeapScope
{
public:
    explicit ThreadScrapHeapScope(unsigned int auiHeapID) : m_uiSavedHeapID(etMemContextS)
    {
        etMemContextS = auiHeapID;
    }
    ~ThreadScrapHeapScope()
    {
        etMemContextS = m_uiSavedHeapID;
    }

private:
    unsigned int m_uiSavedHeapID;
};

// The base of everything the message queue carries: a virtual object with two
// bookkeeping words after its vftable.
class UIMessage
{
public:
    virtual ~UIMessage();

    void* pUnk08;                   // 0x08
    void* pUnk10;                   // 0x10
};

// One HUD message: the message type name, the sound to play, the text and the
// flag the caller passed.
class HUDData : public UIMessage
{
public:
    HUDData();
    virtual ~HUDData();

    BSFixedString strType;          // 0x18
    unsigned int uiPriority;        // 0x20
    BSFixedStringCS strSound;       // 0x28
    BSFixedString strText;          // 0x30
    unsigned int uiFlags;           // 0x38
    bool bFlag;                     // 0x3c
    void* pUnk40;                   // 0x40
    unsigned int uiUnk48;           // 0x48
};

class UIMessageQueue
{
public:
    static UIMessageQueue* GetSingleton()
    {
        return DAT_1458d0ac8;
    }

    // UIMessageQueue::AddMessage<HUDData> in the original; the shared headers
    // do not declare it yet.
    void UIMessageQueue_AddMessage_2(const BSFixedString& arName, UI_MESSAGE_TYPE aeType,
                       std::unique_ptr<HUDData>&& apMessage);
};

namespace InterfaceStrings
{
    const BSFixedString& QHUDMenu();
}

namespace
{

void GenerateHUDMessage(const BSFixedString& arType, bool abFlag,
                        const BSFixedString& arFixedString)
{
    ThreadScrapHeapScope l_heapScope(0x42);

    if (UIMessageQueue::GetSingleton())
    {
        HUDData* phudData = new HUDData();
        std::unique_ptr<HUDData> spHudData(phudData);

        phudData->strType = arType;
        phudData->bFlag = abFlag;
        phudData->strText = arFixedString;

        UIMessageQueue::GetSingleton()->UIMessageQueue_AddMessage_2(
            InterfaceStrings::QHUDMenu(), UI_MESSAGE_TYPE_ZERO,
            std::move(spHudData));
    }
}

}
}   // namespace f4m_140ae2ed0

// @f4 0x140ae2fd0
// `anonymous namespace'::GenerateHUDMessage   sendhudmessage.cpp:124
namespace f4m_140ae2fe0 {
// The engine's global operator new goes through its memory manager.
inline void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }

extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory context

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

namespace BSStringPool
{
class Entry;
}

// src: PC_PDB_2019 (class BSFixedString, 8 bytes)
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arString);

    BSStringPool::Entry* pData;
};

// src: PC_PDB_2019 (class BSFixedStringCS, 8 bytes)
class BSFixedStringCS
{
public:
    BSFixedStringCS& operator<<(const char* apString);

    BSStringPool::Entry* pData;
};

namespace InterfaceStrings
{
const BSFixedString& QHUDMenu();
}

// src: PC_PDB_2019 (enum UI_MESSAGE_TYPE); value 0 named by reason
enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_UPDATE = 0
};

// src: PC_PDB_2019 (class HUDData, 0x50 bytes, base HUDDataBase); only what is used here is declared
class HUDData
{
public:
    HUDData();
    virtual ~HUDData();

    // src: reasoned names (set from GenerateHUDMessage's parameters)
    char cPad08[0x18 - 0x08];
    BSFixedString sType;        // 18
    char cPad20[0x28 - 0x20];
    BSFixedStringCS sText;      // 28
    char cPad30[0x3c - 0x30];
    bool bFlag;                 // 3C
    char cPad3D[0x48 - 0x3d];
    float fValue;               // 48
    char cPad4C[0x50 - 0x4c];
};

// src: PC_PDB_2019 (class UIMessageQueue); only what is used here is declared
class UIMessageQueue
{
public:
    template <class T>
    void AddMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aeType, std::unique_ptr<T>& arData);
};

extern UIMessageQueue* DAT_1458d0ac8;   // UIMessageQueue singleton (no map name)

namespace
{
// src: PC_PDB_2019 0x140ae2fe0
void GenerateHUDMessage(const BSFixedString& arType, bool abFlag, const char* apString, float afValue)
{
    MemoryContextScope kContext(0x42);
    if (DAT_1458d0ac8)
    {
        std::unique_ptr<HUDData> phudData(new HUDData);
        HUDData* pData = phudData.get();   // Q14: the fields are filled through the raw pointer (kept in a register across the calls)
        pData->sType = arType;
        pData->bFlag = abFlag;
        pData->sText << apString;
        pData->fValue = afValue;
        UIMessageQueue* pQueue = DAT_1458d0ac8;   // Q14: the queue is read before the menu name is fetched
        pQueue->AddMessage(InterfaceStrings::QHUDMenu(), UI_MESSAGE_UPDATE, phudData);
    }
}
}
}   // namespace f4m_140ae2fe0

// @f4 0x140ae3110
// `anonymous namespace'::GenerateHUDMessage   sendhudmessage.cpp:146
namespace f4m_140ae3120 {
// src: PC_PDB_2019 0x140ae3120

struct TlsScopeGuard {
    uint32_t saved;
    TlsScopeGuard(uint32_t val) : saved(etMemContextS) { etMemContextS = val; }
    ~TlsScopeGuard() { etMemContextS = saved; }
};

class MemoryManager {
protected:
    static void UpdateInitState(char* apMemoryManager, unsigned int* apInitState);
public:
    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);
    static MemoryManager* GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager* MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

class BSFixedString {
public:
    BSFixedString();
    BSFixedString& operator=(const BSFixedString& rhs);
    const char* data;
};

namespace InterfaceStrings {
    const BSFixedString& QHUDMenu();
}

enum UI_MESSAGE_TYPE {
    kUIMessage_0 = 0
};

class HUDData {
public:
    HUDData();
    virtual ~HUDData();

    uint64_t f08;
    uint64_t f10;
    BSFixedString Type;        // +0x18
    uint64_t f20[3];           // +0x20..+0x37
    uint32_t f38;              // +0x38
    bool bFlag;                // +0x3c
    unsigned int uiValue;      // +0x40
    unsigned int uiValue2;     // +0x44
    float fValue;              // +0x48
    uint32_t pad4C;            // +0x4c
};

class UIMessageQueue {
public:
    template <typename T>
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, std::unique_ptr<T>& apData);
};

extern UIMessageQueue* DAT_1458d0ac8;

namespace {

// src: PC_PDB_2019 0x140ae3120
void GenerateHUDMessage(
    const BSFixedString& arType,
    bool abFlag,
    unsigned int auiValue,
    unsigned int auiValue2)
{
    TlsScopeGuard guard(0x42);
    if (DAT_1458d0ac8) {
        void* pMem = MemoryManager::GetSingleton()->Allocate(sizeof(HUDData), 0, false);
        HUDData* pRaw = pMem ? new (pMem) HUDData() : 0;
        std::unique_ptr<HUDData> phudData(pRaw);
        pRaw->Type = arType;
        pRaw->bFlag = abFlag;
        pRaw->uiValue = auiValue;
        pRaw->uiValue2 = auiValue2;
        UIMessageQueue* pQueue = DAT_1458d0ac8;
        pQueue->AddMessage(InterfaceStrings::QHUDMenu(), kUIMessage_0, phudData);
    }
}

} // namespace
}   // namespace f4m_140ae3120

// @f4 0x140ae3510
// UIMessageQueue::AddMessage<HUDData>   uimessagequeue.h:69
namespace f4m_140ae3520 {
template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heapData;
        char localData[Size];
    };
};

struct Object {
    virtual ~Object();
};

struct SmallArray {
    BSTSmallArrayHeapAllocator<512> allocator;
    BSTArrayBase base;
};

struct Container {
    char field_000[8];
    SmallArray array;
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, int spin);
void UIMessage_SetMenuAndType(Object* object, void* source, int count);

struct SpinLockGuard {
    BSSpinLock* lock;
    SpinLockGuard(BSSpinLock* target) : lock(target) { BSSpinLock_Lock(lock, 0); }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Hands an object to a helper, then appends it to the container's array under the lock.
void UIMessageQueue_AddMessage_2(Container* self, void* source, int count, Object** objectSlot)
{
    SpinLockGuard guard(&self->lock);
    UIMessage_SetMenuAndType(*objectSlot, source, count);
    Object* object = *objectSlot;
    *objectSlot = 0;
    SmallArray* array = &self->array;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512> > functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity & 0x7fffffff, 8);
    Object** data = (array->allocator.capacity & 0x80000000) ? reinterpret_cast<Object**>(&array->allocator.localData) : static_cast<Object**>(array->allocator.heapData);
    Object** slot = &data[index];
    if (slot)
        *slot = object;
    else if (object)
        delete object;
}
}   // namespace f4m_140ae3520
