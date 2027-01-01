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
