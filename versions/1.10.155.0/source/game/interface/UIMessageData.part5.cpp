#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <new>

// @f4 0x1412b9290
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412b92a0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412b92a0

// @f4 0x1412b92e0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412b92f0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1412b92f0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1412b92f0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1412b92f0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1412b92f0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1412b92f0** item)
{
    EntryManager1412b92f0* manager = DAT_1458cd0a0;
    Entry1412b92f0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412b92f0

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

// @f4 0x1412b9c90
// DialogueMenuUtils::OpenMenu   uimessagedata.cpp:134
namespace f4m_1412b9ca0 {
class BSFixedString;

enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_TYPE_UPDATE = 0,
    UI_MESSAGE_TYPE_SHOW = 1
};

namespace InterfaceStrings
{
    const BSFixedString& QWorkshopMenu() throw();
    const BSFixedString& QDialogueMenu() throw();
}

class UI
{
public:
    bool GetMenuOpen(const BSFixedString& name) throw();
};

class UIMessageQueue
{
public:
    void AddMessage(const BSFixedString& menuName, UI_MESSAGE_TYPE type) throw();
};

class WorkshopMenu
{
public:
    static void CloseWorkshop(bool force) throw();
};

extern UI* DAT_1458d0898;
extern UIMessageQueue* DAT_1458d0ac8;
extern __declspec(thread) unsigned int etMemContextS;

class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(unsigned int context) throw() : previous(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = previous; }

private:
    unsigned int previous;
};

namespace DialogueMenuUtils
{
// src: PC_PDB_2019 0x1412b9ca0
void OpenMenu()
{
    const ScopedMemoryContext context(0x42);
    UI* ui = DAT_1458d0898;
    if (ui->GetMenuOpen(InterfaceStrings::QWorkshopMenu()))
        WorkshopMenu::CloseWorkshop(false);
    UIMessageQueue* queue = DAT_1458d0ac8;
    queue->AddMessage(InterfaceStrings::QDialogueMenu(), UI_MESSAGE_TYPE_SHOW);
}
}
}   // namespace f4m_1412b9ca0

// @f4 0x1412ba3c0
// <lambda_2a1f3e6977735ad330634cb644555905>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412ba3d0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_2a1f3e69_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412ba3d0

// @f4 0x1412ba440
// <lambda_9bb256e5d9dc70e07cf4ea9e8cbfaa3e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412ba450 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_9bb256e5_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412ba450

// @f4 0x1412ba4c0
// <lambda_4617e4ed7ea3ee37a597f9bfe500cc3d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412ba4d0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_4617e4ed_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412ba4d0

// @f4 0x1412ba540
// <lambda_b35d5f2f77e39e00c0b460f48e58fba1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412ba550 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b35d5f2f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412ba550

// @f4 0x1412ba5c0
// <lambda_0049365a8d87bbd5a2cc15fd8f7405ec>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412ba5d0 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0049365a_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412ba5d0

// @f4 0x1412ba650
// <lambda_0221c6aacb07ecbfa4029ce0d127379a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412ba660 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0221c6aa_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1412ba660

// @f4 0x1412ba6a0
// <lambda_0221c6aacb07ecbfa4029ce0d127379a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412ba6b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0221c6aa(ManagedObject* const& object)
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
}   // namespace f4m_1412ba6b0

// @f4 0x1412ba720
// <lambda_b054ebabbe446e1aa9fccf3fc9228e37>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412ba730 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_b054ebab_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412ba730

// @f4 0x1412ba740
// <lambda_b054ebabbe446e1aa9fccf3fc9228e37>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412ba750 {
extern unsigned __int64 DAT_1438ccfd8;

// BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>::Force // src: PDB 1.10.155
void __fastcall BSResource_EntryDB_Force(unsigned __int64 instance, const void* handle);

// <lambda_b054ebabbe446e1aa9fccf3fc9228e37>::<helper_func_cdecl> // src: PDB 1.10.155
char __fastcall lambda_b054ebab(const void* handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return 1;
}
}   // namespace f4m_1412ba750

// @f4 0x1412ba770
// <lambda_86ef61b1f8783929d038bfbc86893ebf>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412ba780 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_86ef61b1_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1412ba780

// @f4 0x1412ba7c0
// <lambda_86ef61b1f8783929d038bfbc86893ebf>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412ba7d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_86ef61b1(ManagedObject* const& object)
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
}   // namespace f4m_1412ba7d0

// @f4 0x1412ba820
// <lambda_155c51724b921954ec4ed2d6c2ba371d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412ba830 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_155c5172_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1412ba830

// @f4 0x1412ba840
// <lambda_155c51724b921954ec4ed2d6c2ba371d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412ba850 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force_2(void* owner, void* entry);

bool lambda_155c5172(void* entry)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, entry);
    return true;
}
}   // namespace f4m_1412ba850

// @f4 0x1412ba870
// <lambda_267a5cbff54f80ccc1252c559479eb45>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412ba880 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_267a5cbf_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_1412ba880

// @f4 0x1412ba890
// <lambda_267a5cbff54f80ccc1252c559479eb45>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412ba8a0 {
extern void* DAT_1458cf070;
void BSResource_EntryDB_Force_3(void* owner, void* entry);

bool lambda_267a5cbf(void* entry)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, entry);
    return true;
}
}   // namespace f4m_1412ba8a0

// @f4 0x1412baeb0
// UIMessageDataFactory::CreateT<FaderData>   iuimessagedata.h:32
namespace f4m_1412baec0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* UIMessageDataFactory_CreateT();
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
    uint8_t m30;
    uint8_t m30_hi; // +0x30
};

extern int DAT_1438cce00;
extern bool DAT_142d8d468[];
extern unsigned char DAT_1438cc980[];
Object2* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* UIMessage_ctor(Object2*);

void* Object::UIMessageDataFactory_CreateT()
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Object2* __restrict result2 = (Object2*)(MemoryManager_Allocate(DAT_1438cc980, 0 + 0x38, 0, 0));
    if (result2)
    {
        UIMessage_ctor(result2);
        this->m0 = result2;
        result2->m0 = DAT_142d8d468;
        (&result2->m18)[0] = 0;
        result2->m20 = 0;
        result2->m28 = 0x3f800000;
        result2->m2c = 0x10106;
        result2->m30 = 0x0; (&result2->m30_hi)[0] = 0x1;
        return this;
    }
    this->m0 = result2;
    return this;
}
}   // namespace f4m_1412baec0

// @f4 0x1412baff0
// UIMessageDataFactory::CreateT<InventoryUpdateData>   iuimessagedata.h:32
namespace f4m_1412bb000 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
};

extern int DAT_1438cce00;
extern int BSUntypedPointerHandle_hNull;
extern unsigned char DAT_142d1a928[];
extern unsigned char DAT_1438cc980[];
Object2* MemoryManager_Allocate(void*, int, int32_t, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* UIMessage_ctor(Object2*);

void* UIMessageDataFactory_CreateT_2(Object* __restrict apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Object2* result2;
    result2 = (Object2*)(MemoryManager_Allocate(DAT_1438cc980, 0 + 0x28, 0, 0));
    if (0 != result2)
    {
        UIMessage_ctor(result2);
        (&apArg1->m0)[0] = result2;
        result2->m0 = DAT_142d1a928;
        (&result2->m18)[0] = BSUntypedPointerHandle_hNull;
        result2->m20 = 0;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1412bb000

// @f4 0x1412bb080
// UIMessageDataFactory::CreateT<LoadingMenuData>   iuimessagedata.h:32
namespace f4m_1412bb090 {
struct MemoryManager;
struct FixedString
{
    const char* text;
};
struct UIMessage
{
    const void* vtable;
    FixedString menuName;
    uint32_t type;
};
struct LoadingMenuData
{
    UIMessage message;
    FixedString loadingText;
    uint64_t payload;
    uint64_t payloadState;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142d8d4c8[];
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
UIMessage* UIMessage_ctor(UIMessage* message);
FixedString* BSFixedString_ctor(FixedString* string);

inline LoadingMenuData* InitializeLoadingMenuData(LoadingMenuData* data)
{
    UIMessage_ctor(&data->message);
    data->message.vtable = DAT_142d8d4c8;
    BSFixedString_ctor(&data->loadingText);
    return data;
}

LoadingMenuData** UIMessageDataFactory_CreateT_3(LoadingMenuData** result)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    LoadingMenuData* data = static_cast<LoadingMenuData*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(LoadingMenuData), 0, false));
    *result = data ? InitializeLoadingMenuData(data) : 0;
    return result;
}
}   // namespace f4m_1412bb090

// @f4 0x1412bb110
// UIMessageDataFactory::CreateT<RefHandleUIData>   iuimessagedata.h:32
namespace f4m_1412bb120 {
struct ConstructedObject;

extern const void* const DAT_142d8d488[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

// src: RTTI
struct RefHandleUIData
{
    const void* const* vtable; 
    uint64_t unk08;
    uint64_t unk10;
    int unk18;                 
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);
void UIMessage_ctor(ConstructedObject*);

RefHandleUIData** UIMessageDataFactory_CreateT_4(RefHandleUIData** out)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    RefHandleUIData* data = (RefHandleUIData*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
    if (data)
    {
        UIMessage_ctor((ConstructedObject*)data);
        *out = data;
        data->vtable = DAT_142d8d488;
        data->unk18 = 0;
    }
    else
    {
        *out = 0;
    }

    return out;
}
}   // namespace f4m_1412bb120

// @f4 0x1412bb1a0
// UIMessageDataFactory::CreateT<TESFormUIData>   iuimessagedata.h:32
namespace f4m_1412bb1b0 {
// src: PC_PDB_2019 0x1412bb1b0
extern const char DAT_142d8d4a8;
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct TESFormUIData_1412bb1b0
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};
struct ConstructedObject;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);
void UIMessage_ctor(ConstructedObject* data);

TESFormUIData_1412bb1b0** UIMessageDataFactory_CreateT_5(TESFormUIData_1412bb1b0** out)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    TESFormUIData_1412bb1b0* data = (TESFormUIData_1412bb1b0*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
    if (data)
    {
        UIMessage_ctor((ConstructedObject*)data);
        *out = data;
        data->vtable = (const void* const*)&DAT_142d8d4a8;
    }
    else
    {
        *out = 0;
    }

    return out;
}
}   // namespace f4m_1412bb1b0

// @f4 0x1412bb220
// BSTGlobalEvent::Notify<InventoryUpdateEvent>   bstglobalevent.h:86
namespace f4m_1412bb230 {
struct Registry {
    void BSTEventSource_Notify(void* item);
};

struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    Registry registry;
};

struct Settings {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t name;
};

struct HolderTable;
extern HolderTable DAT_145a66730;
extern Settings* DAT_1458cec18;
extern Holder* DAT_145a66380;

Holder* BSTGlobalEvent_EventSource_ctor(HolderTable* table, uint64_t* name);

// The shared holder, looked up by the settings' name on first use.
inline Holder* GetHolder()
{
    if (!DAT_145a66380) {
        DAT_145a66380 = BSTGlobalEvent_EventSource_ctor(&DAT_145a66730, &DAT_1458cec18->name);
    }
    return DAT_145a66380;
}

// Passes the item on to the shared holder's registry.
void BSTGlobalEvent_Notify(void* item)
{
    GetHolder()->registry.BSTEventSource_Notify(item);
}
}   // namespace f4m_1412bb230

// @f4 0x1412bb4d0
// FaderData::FaderData   uimessagedata.h:229
namespace f4m_1412bb4e0 {
class UIMessage {
protected:
    UIMessage();

public:
    virtual ~UIMessage();

    BSFixedString menu;
    uint32_t type;
};

class IUIMessageData : public UIMessage {
};

class IFadeDoneCallback;

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}

    T* pObject;
};

struct FaderData : public IUIMessageData {
    FaderData();

    BSTSmartPointer<IFadeDoneCallback> spCallback;
    uint32_t DataFlags;
    float fMinSeconds;
    float fFadeDurationSecs;
    uint8_t ucFaderDepth;
    bool bFadeOut;
    bool bBlackFade;
    bool bRemainVisible;
    bool bFreezeFrame;
    bool bBlockPlayerInput;
};

// src: PC_PDB_2019 0x1412bb4e0
FaderData::FaderData()
    : DataFlags(0), fMinSeconds(0.0f), fFadeDurationSecs(1.0f), ucFaderDepth(6), bFadeOut(true), bBlackFade(true), bRemainVisible(false), bFreezeFrame(false), bBlockPlayerInput(true)
{
}
}   // namespace f4m_1412bb4e0

// @f4 0x1412bb520
// LoadingMenuData::LoadingMenuData
namespace f4m_1412bb530 {
struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
void UIMessage_ctor(Object* apThis);
extern void* DAT_142d8d4c8[];
void BSFixedString_ctor(void* apThis);

Object* LoadingMenuData_ctor(Object* apThis)
{
	UIMessage_ctor(apThis);
	apThis->pVtable = DAT_142d8d4c8;
	BSFixedString_ctor(&apThis->k18);
	return apThis;
}
}   // namespace f4m_1412bb530

// @f4 0x1412bb550
// RefHandleUIData::RefHandleUIData
namespace f4m_1412bb560 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	volatile unsigned int uiValue;
};
extern void* DAT_142d8d488[];
void UIMessage_ctor(Object* apThis);

Object* RefHandleUIData_ctor(Object* apThis)
{
	UIMessage_ctor(apThis);
	apThis->pVtable = DAT_142d8d488;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_1412bb560

// @f4 0x1412bb580
// TESFormUIData::TESFormUIData
namespace f4m_1412bb590 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void UIMessage_ctor(ConstructedObject* object);

extern const char DAT_142d8d4a8;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* TESFormUIData_ctor(ConstructedObject* object)
{
    UIMessage_ctor(object);
    object->vtable = &DAT_142d8d4a8;
    return object;
}
}   // namespace f4m_1412bb590

// @f4 0x1412bb670
// DialogueMenuUtils::DialogueMessageData::~DialogueMessageData
namespace f4m_1412bb680 {
struct BSFixedString { void* data; ~BSFixedString(); };
struct PoolState { int state; };
struct MemoryManager { unsigned char pad[0x10]; void Deallocate(void*, bool); };
extern MemoryManager DAT_1438cc980;
extern PoolState DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, PoolState*);
class IUIMessageData {
public:
    virtual ~IUIMessageData() {}
    char pad[0x18];
};
void UIMessage_dtor(IUIMessageData*);
class NameMessage : public IUIMessageData {
public:
    void* buffer; char pad2[8]; BSFixedString name;
    void DialogueMenuUtils_DialogueMessageData_dtor();
};
void NameMessage::DialogueMenuUtils_DialogueMessageData_dtor() {
    name.~BSFixedString();
    void* p = buffer;
    if (p) {
        if (DAT_1438cce00.state != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(p, false);
        buffer = 0;
    }
    this->IUIMessageData::~IUIMessageData();
    UIMessage_dtor(this);
}
}   // namespace f4m_1412bb680

// @f4 0x1412bb6f0
// FaderData::~FaderData
namespace f4m_1412bb700 {
void UIMessage_dtor(char*);
extern char DAT_142c9c110[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FaderData_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x18));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
    }
    *reinterpret_cast<char**>(arg0) = DAT_142c9c110;
    UIMessage_dtor(arg0);
}
}   // namespace f4m_1412bb700

// @f4 0x1412bb740
// LoadingMenuData::~LoadingMenuData
namespace f4m_1412bb750 {
extern "C" {
    void BSFixedString_dtor(void* param);
    void UIMessage_dtor(void* param);
}

extern "C" {
    const void* DAT_142c9c110[];
}

void LoadingMenuData_dtor(void* param) {
    BSFixedString_dtor((uint8_t*)param + 0x18);
    *(const void**)param = DAT_142c9c110;
    UIMessage_dtor(param);
}
}   // namespace f4m_1412bb750

// @f4 0x1412bb900
// DialogueMenuUtils::DialogueMessageData::`scalar deleting destructor'
namespace f4m_1412bb910 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void DialogueMenuUtils_DialogueMessageData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* DialogueMenuUtils_DialogueMessageData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    DialogueMenuUtils_DialogueMessageData_dtor(apArg1, apArg2);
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
}   // namespace f4m_1412bb910

// @f4 0x1412bb960
// FaderData::`scalar deleting destructor'
namespace f4m_1412bb970 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c9c110[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* UIMessage_dtor(void*);

void* FaderData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        Object2* value = apArg1->m18;
        if (_InterlockedDecrement((long*)&apArg1->m18->m8) == 0)
        {
            value->vf0(1);
        }
    }
    apArg1->m0 = DAT_142c9c110;
    UIMessage_dtor(apArg1);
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
}   // namespace f4m_1412bb970

// @f4 0x1412bb9e0
// LoadingMenuData::`scalar deleting destructor'
namespace f4m_1412bb9f0 {
class IUIMessageData;
struct BSFixedString;

void BSFixedString_dtor(BSFixedString* str) throw();
void UIMessage_dtor(IUIMessageData* data) throw();
void MemoryManager_UpdateInitState(void* pool, int32_t* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int32_t alignment);

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980[];

// Interned engine string handle.  src: modding community
struct BSFixedString {
    const char* data;
    ~BSFixedString() { BSFixedString_dtor(this); }
};

// Payload attached to a UI message.  src: RTTI
class IUIMessageData {
public:
    virtual ~IUIMessageData() { UIMessage_dtor(this); }

    uint64_t type;
    uint64_t unknown10;
};

// UI message data carrying one string.  src: RTTI (BSUIMessageData layout)
class StringUIMessageData : public IUIMessageData {
public:
    BSFixedString text;
};

// Scalar deleting destructor of a UI message data object that carries one string.  src: reasoned name
StringUIMessageData* LoadingMenuData_scalar_deleting_destructor(StringUIMessageData* data, uint32_t flags)
{
    data->StringUIMessageData::~StringUIMessageData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, data, 0);
    }
    return data;
}
}   // namespace f4m_1412bb9f0

// @f4 0x1412bba50
// RefHandleUIData::`scalar deleting destructor'
namespace f4m_1412bba60 {
class IUIMessageData {
public:
    virtual ~IUIMessageData() {}
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void UIMessage_dtor(IUIMessageData*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, IUIMessageData*, int);

IUIMessageData* RefHandleUIData_scalar_deleting_destructor(IUIMessageData* self, uint32_t flags)
{
    self->IUIMessageData::IUIMessageData();
    UIMessage_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1412bba60

// @f4 0x1412bbab0
// TESFormUIData::`scalar deleting destructor'
namespace f4m_1412bbac0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void UIMessage_dtor(void* object);

// src: RTTI (IUIMessageData, vtable slot 0 is its scalar deleting destructor)
class IUIMessageData
{
public:
	virtual ~IUIMessageData() { UIMessage_dtor(this); }

	void* TESFormUIData_scalar_deleting_destructor(unsigned int flags);
};

void* IUIMessageData::TESFormUIData_scalar_deleting_destructor(unsigned int flags)
{
	this->IUIMessageData::~IUIMessageData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1412bbac0

// @f4 0x1412bbb10
// FaderData::Init   uimessagedata.h:232
namespace f4m_1412bbb20 {
// src: reasoned (a reference-counted object, deleting destructor in slot 0)
struct Object_1412bbb20
{
    virtual void DeleteThis(uint32_t free); // slot 0

    volatile long refCount; // 0x08
};

// src: reasoned
struct Settings_1412bbb20
{
    void FaderData_Init();

    uint8_t           unk00[0x18];
    Object_1412bbb20* object; // 0x18
    void*             unk20;  // 0x20
    float             scale;  // 0x28
    uint8_t           mode;   // 0x2C
    bool              flag2D; // 0x2D
    bool              flag2E; // 0x2E
    bool              flag2F; // 0x2F
    bool              flag30; // 0x30
    bool              flag31; // 0x31
};

// Resets the settings to their defaults and drops the object.
void Settings_1412bbb20::FaderData_Init()
{
    Object_1412bbb20* old = object;
    if (old)
    {
        object = NULL;
        if (_InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis(1);
    }
    unk20 = NULL;
    scale = 1.0f;
    mode = 6;
    flag2D = true;
    flag2E = true;
    flag2F = false;
    flag30 = false;
    flag31 = true;
}
}   // namespace f4m_1412bbb20

// @f4 0x1412bbb60
// BSTEventSource<InventoryUpdateEvent>::Notify   bstevent.h:207
namespace f4m_1412bbb70 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1412bbb70Functor {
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
        Unknown1412bbb70Functor functor;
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

class UnknownEvent1412bbb70;
class Unknown1412bbb70;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1412bbb70 {
public:
    virtual ~UnknownSink1412bbb70();
    virtual int ProcessEvent(const UnknownEvent1412bbb70* event, Unknown1412bbb70* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1412bbb70 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1412bbb70*> sinks;
    BSTArray<UnknownSink1412bbb70*> pendingRegisters;
    BSTArray<UnknownSink1412bbb70*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent1412bbb70* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1412bbb70::BSTEventSource_Notify(const UnknownEvent1412bbb70* event)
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
}   // namespace f4m_1412bbb70

// @f4 0x142ad1220
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ad1230 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ad1230

// @f4 0x142ad1240
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ad1250 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ad1250

// @f4 0x142ad1260
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ad1270 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ad1270

// @f4 0x142ad1270
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ad1280 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ad1280

// @f4 0x142ad1290
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ad12a0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ad12a0

// @f4 0x142ad12b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ad12c0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ad12c0

// @f4 0x142ad12d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ad12e0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ad12e0

// @f4 0x142ad12f0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ad1300 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adc5d4;
extern float DAT_145adc5d8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adc5d4 = fBS2HkScaleSC_f;
	DAT_145adc5d8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ad1300

// @f4 0x142ad1320
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ad1330 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adc5c4;
extern float DAT_145adc5c8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adc5c4 = fHk2BSScaleSC;
	DAT_145adc5c8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ad1330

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
