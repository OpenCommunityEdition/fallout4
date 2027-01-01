#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x14126a370
// CreditsMenu::~CreditsMenu   creditsmenu.cpp:62
namespace f4m_14126a380 {
uint64_t InterfaceStrings_QMainMenu();
uint64_t BSUIMessageData_SendUIBoolMessage(uint64_t, uint32_t, uint8_t);
uint64_t GameMenuBase_dtor(uint64_t);
class DispatchInterface14126a380_5a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface14126a380_44 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142d86798[];
extern unsigned char DAT_142d86848[];

uint64_t CreditsMenu_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d86798);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(DAT_142d86848);
    const uint64_t callResult1 = InterfaceStrings_QMainMenu();
    BSUIMessageData_SendUIBoolMessage(callResult1, 0, 1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe8);
    if (value5 == 0) {
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
        if (value6 == 0) {
            return GameMenuBase_dtor(arg1);
        }
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6);
        const uint64_t callResult3 = reinterpret_cast<DispatchInterface14126a380_5a*>(value6)->Invoke(1);
        return GameMenuBase_dtor(arg1);
    }
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface14126a380_44*>(value5)->Invoke(1);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    if (value8 == 0) {
        return GameMenuBase_dtor(arg1);
    }
    reinterpret_cast<DispatchInterface14126a380_5a*>(value8)->Invoke(1);
    return GameMenuBase_dtor(arg1);
}
}   // namespace f4m_14126a380

// @f4 0x14126a3e0
// CreditsMenu::ProcessMessage   creditsmenu.cpp:72
namespace f4m_14126a3f0 {
struct EventState
{
	uint32_t m_code;  // 00
};

struct EventData
{
	void* unk00;            // 00
	void* unk08;            // 08
	void* unk10;            // 10
	EventState* m_state;    // 18
};

struct InputEvent
{
	virtual ~InputEvent();
	virtual void Unk01();
	virtual EventData* GetData();

	void* unk08;        // 08
	uint32_t m_type;    // 10
};

struct EventHandler;
uint32_t IMenu_ProcessMessage(EventHandler* a_handler, InputEvent* a_event);

struct EventHandler
{
	uint32_t CreditsMenu_ProcessMessage(InputEvent* a_event);
};

// Passes every event on to IMenu_ProcessMessage; for an event of type 5 whose state code is 3 the result is 2, for other
// events of type 5 it is 0, and other events return what IMenu_ProcessMessage returns.
uint32_t EventHandler::CreditsMenu_ProcessMessage(InputEvent* a_event)
{
	uint32_t result = 0;
	if (a_event->m_type != 5) {
		return IMenu_ProcessMessage(this, a_event);
	}
	if (a_event->GetData()->m_state->m_code == 3) {
		result = 2;
	}
	IMenu_ProcessMessage(this, a_event);
	return result;
}
}   // namespace f4m_14126a3f0

// @f4 0x14126a450
// CreditsMenu::MapCodeObjectFunctions   creditsmenu.cpp:96
namespace f4m_14126a460 {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void CreditsMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "requestCredits", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "getScrollSpeed", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "closeMenu", 2);
}
}   // namespace f4m_14126a460

// @f4 0x14126a4a0
// CreditsMenu::Call   creditsmenu.cpp:106
namespace f4m_14126a4b0 {
struct ValueHolder_14126a4b0
{
    void* handle;                            
    uint32_t flags;                          
    uint32_t unk0c;                          
    double value;                            
};

struct Object_14126a4b0
{
    ValueHolder_14126a4b0* holder;           
    uint64_t unk08;                          
    uint64_t unk10;                          
    uint64_t unk18;                          
    uint64_t unk20;                          
    uint64_t unk28;                          
    uint32_t kind;                           
};

extern void* DAT_1458d0ac8;
extern float DAT_1437314f8;
extern void* DAT_143805e30;

void CreditsMenu_SendCreditsText(void* object, void* fallback);
void* InterfaceStrings_QCreditsMenu(void* object, Object_14126a4b0* config);
void UIMessageQueue_AddMessage(void* target, void* result, uint32_t value);
void Value_ObjectInterface_ObjectRelease(void* handle, ValueHolder_14126a4b0* holder, uint64_t bits);

void CreditsMenu_Call(void* object, Object_14126a4b0* config)
{
    switch (config->kind)
    {
    case 0:
        return CreditsMenu_SendCreditsText(object, DAT_143805e30);
    case 1:
        {
            ValueHolder_14126a4b0* holder = config->holder;
            double unit = DAT_1437314f8;
            if (((uint8_t)(holder->flags >> 6) & 1) != 0)
            {
                Value_ObjectInterface_ObjectRelease(holder->handle, holder, *(uint64_t*)&holder->value);
                holder->handle = 0;
            }
            holder->value = unit;
            holder->flags = 5;
        }
        return;
    case 2:
        {
            void* target = DAT_1458d0ac8;
            void* result = InterfaceStrings_QCreditsMenu(object, config);
            UIMessageQueue_AddMessage(target, result, 3);
        }
        return;
    }
}
}   // namespace f4m_14126a4b0

// @f4 0x14126a550
// CreditsMenu::SendCreditsText   creditsmenu.cpp:128
namespace f4m_14126a560 {
struct CreditContext_14126a560
{
    uint64_t unk00;               
    uint64_t unk08;               
    uint64_t unk10;               
    uint64_t unk18;               
    void* unk20;                  
    uint32_t unk28;               
    uint32_t unk2c;               
    void* unk30;                  
};

struct ParseState_14126a560
{
    void* result;                 
    uint32_t flags;               
    uint32_t unk0c;               
    char* line;                   
    uint64_t unk18;               
};

struct FileReader_14126a560
{
    virtual void unk00();
    virtual bool IsReady();
    uint64_t unk08;               
    uint64_t unk10;               
    uint64_t unk18;               
    uint64_t unk20;               
    uint64_t unk28;               
};

extern "C" void BSResourceNiBinaryStream_ctor(FileReader_14126a560* reader, void* source, uint32_t arg3, uint32_t arg4, bool arg5);
extern "C" void BSResourceNiBinaryStream_dtor(FileReader_14126a560* reader);
extern "C" uint32_t BSResourceNiBinaryStream_GetLine(FileReader_14126a560* reader, char* buffer, uint32_t size, uint32_t delimiter);
struct ValueHolder_14126a4b0;
void Value_ObjectInterface_ObjectRelease(void* handle, ValueHolder_14126a4b0* holder, uint64_t bits);
extern "C" void Value_ObjectInterface_Invoke(void* arg1, void* arg2, uint32_t mode, const char* command, ParseState_14126a560* state, uint64_t count, bool flag);

static inline FileReader_14126a560* ReaderPtr_14126a560(uint64_t* storage)
{
    return reinterpret_cast<FileReader_14126a560*>(storage);
}

static inline void ReleaseResult_14126a560(ParseState_14126a560& state)
{
    uint32_t bits = state.flags;
    bits >>= 6;
    uint8_t owned = static_cast<uint8_t>(bits & 1);
    if (owned)
        Value_ObjectInterface_ObjectRelease(state.result, reinterpret_cast<ValueHolder_14126a4b0*>(&state), reinterpret_cast<uint64_t>(state.line));
}

static inline void ReleaseAndClear_14126a560(ParseState_14126a560& state)
{
    uint32_t bits = state.flags;
    bits >>= 6;
    uint8_t owned = static_cast<uint8_t>(bits & 1);
    if (owned)
    {
        Value_ObjectInterface_ObjectRelease(state.result, reinterpret_cast<ValueHolder_14126a4b0*>(&state), reinterpret_cast<uint64_t>(state.line));
        state.result = 0;
    }
}

void CreditsMenu_SendCreditsText(CreditContext_14126a560* context, void* source)
{
    ParseState_14126a560 state;
    uint64_t readerStorage[6];
    char line[0x104];

    BSResourceNiBinaryStream_ctor(ReaderPtr_14126a560(readerStorage), source, 0, 0, false);

    if (ReaderPtr_14126a560(readerStorage)->IsReady())
    {
        line[0] = 0;
        memset(line + 1, 0, sizeof(line) - 1);

        state.result = 0;
        state.flags = 0;

        if (BSResourceNiBinaryStream_GetLine(ReaderPtr_14126a560(readerStorage), line, sizeof(line), 10) != 0)
        {
            do
            {
                ReleaseAndClear_14126a560(state);

                void* arg1 = context->unk20;
                void* arg2 = context->unk30;
                state.line = line;
                uint32_t raw = context->unk28;
                uint32_t masked = raw & 0x8f;
                state.flags = 6;
                bool flag = (masked == 0xa);
                Value_ObjectInterface_Invoke(arg1, arg2, 0, "appendCredits", &state, 1, flag);
            } while (BSResourceNiBinaryStream_GetLine(ReaderPtr_14126a560(readerStorage), line, sizeof(line), 10) != 0);
        }

        ReleaseResult_14126a560(state);
    }

    BSResourceNiBinaryStream_dtor(ReaderPtr_14126a560(readerStorage));
}
}   // namespace f4m_14126a560

// @f4 0x14126a6d0
// <lambda_32b8b680f6009bdafccd6e6984b20792>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14126a6e0 {
struct Manager14126a6e0 {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager14126a6e0* DAT_1438ccfd0;
// Register (id, object) in the manager's handle table.
void BSResource_Streamer_RescheduleEntry(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct Visitor14126a6e0 {
    uint32_t id;

    bool lambda_32b8b680_op_call(void* const* object);
};

bool Visitor14126a6e0::lambda_32b8b680_op_call(void* const* object)
{
    if (*object != NULL)
    {
        BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0->handles, *object, id);
    }
    return false;
}
}   // namespace f4m_14126a6e0

// @f4 0x14126a750
// <lambda_953bc5b76a7bfa3689ecfe5097ea1697>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14126a760 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_953bc5b7_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14126a760

// @f4 0x14126a7e0
// <lambda_0cb85053b86254de79e89ecbc22944bf>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14126a7f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0cb85053_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14126a7f0

// @f4 0x14126a830
// <lambda_0cb85053b86254de79e89ecbc22944bf>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14126a840 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0cb85053(ManagedObject* const& object)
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
}   // namespace f4m_14126a840

// @f4 0x14126a8b0
// <lambda_9ca78eade85116dea4e5a31b31257390>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14126a8c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_9ca78ead_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14126a8c0

// @f4 0x14126a8d0
// <lambda_9ca78eade85116dea4e5a31b31257390>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14126a8e0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_9ca78ead(void* item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14126a8e0

// @f4 0x14126a900
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,BSGFxShaderFXTarget,char const [17]>   bsgfxobject.h:91
namespace f4m_14126a910 {
struct Object {
    virtual void* Destroy(unsigned int flags);
};

Object* BSGFxShaderFXTarget_ctor(void* memory, void* source, void* argument);
void* MemoryManager_Allocate(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Constructs a new object from a source and stores it in a smart-pointer slot, releasing the old one.
void BSGFxObject_make_unique_ptr(Object** slot, char* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    Object* created;
    if (memory) {
        if (source)
            source += 8;
        created = BSGFxShaderFXTarget_ctor(memory, source, argument);
    } else {
        created = 0;
    }
    void* self = &slot;
    if (slot != self) {
        if (created != *slot) {
            if (*slot)
                (*slot)->Destroy(1);
            *slot = created;
        }
    } else if (created) {
        created->Destroy(1);
    }
}
}   // namespace f4m_14126a910

// @f4 0x14126a9d0
// TMenuFactory<CreditsMenu,&g_pCreditsMenuNameA>::TMenuFactory<CreditsMenu,&g_pCreditsMenuNameA>   tmenufactory.h:39
namespace f4m_14126a9e0 {
extern "C" {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0[];
void* UI_ctor(void* initData);
void UI_RegisterMenu(void* manager, const char* name, void* creator, void* userData);
void TMenuFactory_CreateMenu();
}

// Lazily creates the menu manager, then registers the credits menu with it.
void* TMenuFactory_ctor(void* self, void* userData)
{
    void* manager = DAT_1458d0898;
    if (!manager) {
        manager = UI_ctor(&DAT_145a66dd0);
        DAT_1458d0898 = manager;
    }
    UI_RegisterMenu(manager, "CreditsMenu", (void*)&TMenuFactory_CreateMenu, userData);
    return self;
}
}   // namespace f4m_14126a9e0

// @f4 0x14126aa40
// CreditsMenu::`scalar deleting destructor'
namespace f4m_14126aa50 {
extern "C" void CreditsMenu_dtor(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *CreditsMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::CreditsMenu_scalar_deleting_destructor(unsigned int flag)
{
    CreditsMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_14126aa50

// @f4 0x142ac7bc0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ac7bd0 {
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
}   // namespace f4m_142ac7bd0

// @f4 0x142ac7bf0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ac7c00 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ac7c00

// @f4 0x142ac7c00
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142ac7c10 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ac7c10()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142ac7c10

// @f4 0x142ac7c50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ac7c60 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ac7c60

// @f4 0x142ac7c60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ac7c70 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ac7c70

// @f4 0x142ac7c70
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ac7c80 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ac7c80

// @f4 0x142ac7c80
// `dynamic initializer for 'g_CreditsMenuFactory''   creditsmenu.cpp:21
namespace f4m_142ac7c90 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreateMenu();

uint64_t init_g_CreditsMenuFactory()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    }

    return UI_RegisterMenu(DAT_1458d0898, "CreditsMenu", (void*)&TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142ac7c90

// @f4 0x142bf1070
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf1080 {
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
void DestroyNiPtrArray_142bf1080() {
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
}   // namespace f4m_142bf1080

// @f4 0x142bf10d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bf10e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bf10e0

// @f4 0x142bf10e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bf10f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bf10f0
