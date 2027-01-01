#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>

// @f4 0x140ba8a90
// IPromptMenuRequest::IPromptMenuRequest   promptmenu.cpp:29
namespace f4m_140ba8aa0 {
extern float DAT_143781fc0;
extern void BSFixedString_ctor(void* text);
extern void BSFixedStringCS_ctor(void* text);
struct PromptRequestReferenceCount
{
    unsigned int references;
    PromptRequestReferenceCount() : references(0) {}
};
class IPromptMenuRequest : public PromptRequestReferenceCount
{
public:
    IPromptMenuRequest();
    virtual ~IPromptMenuRequest();
    void* title;
    void* message;
    float timeout;
    bool active;
};
// src: RTTI IPromptMenuRequest identifies the initialized request interface.
IPromptMenuRequest::IPromptMenuRequest()
{
    BSFixedString_ctor(&title);
    BSFixedStringCS_ctor(&message);
    timeout = DAT_143781fc0;
    active = false;
}
}   // namespace f4m_140ba8aa0

// @f4 0x140ba8ae0
// IPromptMenuRequest::~IPromptMenuRequest   promptmenu.cpp:34
namespace f4m_140ba8af0 {
void BSFixedString_dtor(char*);
void BSFixedStringCS_dtor(char*);
extern char DAT_142d244f0[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void IPromptMenuRequest_dtor(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0x18) - 0x18)) = DAT_142d244f0;
    BSFixedStringCS_dtor((arg0 + 0x18));
    BSFixedString_dtor((arg0 + 0x10));
}
}   // namespace f4m_140ba8af0

// @f4 0x140ba8b20
// IPromptMenuRequest::Continue   promptmenu.cpp:39
namespace f4m_140ba8b30 {
namespace nsLevelUpMenu {
class LevelUpPromptRequest;
}

bool IPromptMenuRequest_Continue(const nsLevelUpMenu::LevelUpPromptRequest*)
{
    return true;
}
}   // namespace f4m_140ba8b30

// @f4 0x140ba9040
// PromptMenu::AcquireRequestObject   promptmenu.cpp:140
namespace f4m_140ba9050 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PromptMenu_AcquireRequestObject(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg1))[2](arg1);
    if (result2 != 0) {
        char* value3 = *reinterpret_cast<char**>(arg1);
        char* result4 = (*reinterpret_cast<char* (***)(char*)>(arg1))[2](arg1);
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x100));
        char* value6 = *reinterpret_cast<char**>((result4 + 0x18));
        if (value6 != value5) {
            if (value6 != 0) {
                long value7 = _InterlockedIncrement(reinterpret_cast<long*>((value6 + 0x8)));
            }
            *reinterpret_cast<char**>((arg0 + 0x100)) = value6;
            if (value5 != 0) {
                long value8 = _InterlockedDecrement(reinterpret_cast<long*>((value5 + 0x8)));
                if (value8 == 0) {
                    char* value9 = *reinterpret_cast<char**>(value5);
                    (*reinterpret_cast<void (***)(char*, uint32_t)>(value5))[0](value5, 1);
                }
            }
        }
    }
}
}   // namespace f4m_140ba9050

// @f4 0x140ba91c0
// PromptMenu::MapCodeObjectFunctions   promptmenu.cpp:182
namespace f4m_140ba91d0 {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void PromptMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "getButtonFromUserEvent", 0);
}
}   // namespace f4m_140ba91d0

// @f4 0x140ba92f0
// PromptMenu::ShouldHandleEvent   promptmenu.cpp:209
namespace f4m_140ba9300 {
struct Object;
class Arg1;
struct Type2_f0;

struct Object
{
	char pad00[0x51];
	unsigned char u51;
	char pad52[0x9e];
	Type2_f0* pf0;
};

class Arg1
{

public:
	virtual void V0();
	virtual unsigned char V1();
	char pad08[0x20];
	unsigned __int64 u28;
};

struct Type2_f0
{
	char pad00[0x10];
	unsigned __int64 u10;
};



unsigned char PromptMenu_ShouldHandleEvent(Object* apThis, Arg1* apArg1)
{
	if (apThis->u51)
	{
	if (apThis->pf0)
	{
	unsigned char r0 = apArg1->V1();
	if ((unsigned char)r0)
	{
	Type2_f0* v0 = apThis->pf0;
	if (apArg1->u28 == apThis->pf0->u10)
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_140ba9300

// @f4 0x140ba94f0
// PromptMenu::ProcessEvent   promptmenu.cpp:241
namespace f4m_140ba9500 {
extern "C" void* InterfaceStrings_QPromptMenu(void* self);
extern "C" void PromptMenu_UpdateVisibility(void* self);

extern "C" int PromptMenu_ProcessEvent(void* self, void** other)
{
    void* p = InterfaceStrings_QPromptMenu(self);
    void* value = *reinterpret_cast<void**>(p);
    if (*other != value) {
        PromptMenu_UpdateVisibility(reinterpret_cast<uint8_t*>(self) - 0xE0);
    }
    return 0;
}
}   // namespace f4m_140ba9500

// @f4 0x140ba9600
// <lambda_4bc8a9b28fb89e866b5d422dff5a2abe>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ba9610 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_4bc8a9b2_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ba9610

// @f4 0x140ba9680
// <lambda_5688f077791bf2750ba991a0037d0bdd>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ba9690 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5688f077_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ba9690

// @f4 0x140ba9710
// <lambda_a1cf9fd7c6250acde9c40be06b389e3b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ba9720 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a1cf9fd7_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140ba9720

// @f4 0x140ba9760
// <lambda_a1cf9fd7c6250acde9c40be06b389e3b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ba9770 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a1cf9fd7(ManagedObject* const& object)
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
}   // namespace f4m_140ba9770

// @f4 0x140ba97e0
// <lambda_cb9a9228bf32bd5a09a1fd2e2ed9f026>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ba97f0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_cb9a9228_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ba97f0

// @f4 0x140ba9800
// <lambda_cb9a9228bf32bd5a09a1fd2e2ed9f026>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ba9810 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_cb9a9228(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140ba9810

// @f4 0x140ba9920
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Value,char const [36]>   bsgfxobject.h:91
namespace f4m_140ba9930 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor(memory, first, second) : 0));
}
}   // namespace f4m_140ba9930

// @f4 0x140ba9a00
// TMenuFactory<PromptMenu,&g_pPromptMenuNameA>::TMenuFactory<PromptMenu,&g_pPromptMenuNameA>   tmenufactory.h:39
namespace f4m_140ba9a10 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the PromptMenu creator with the UI, creating the UI on first use.  src: STRING "PromptMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "PromptMenu", TMenuFactory_CreateMenu, argument);
    return registration;
}
}   // namespace f4m_140ba9a10

// @f4 0x140ba9a90
// PromptMenuData::PromptMenuData   uimessagedata.h:103
namespace f4m_140ba9aa0 {
extern uint8_t DAT_142d24630[];
void UIMessage_ctor();

uint64_t * PromptMenuData_ctor(uint64_t *argument1,int64_t argument2)

{
  UIMessage_ctor();
  *argument1 = (uint64_t)DAT_142d24630;
  argument1[3] = argument2;
  if (argument2 != 0) {
        _InterlockedIncrement((long *)((int *)(argument2 + 8)));
  }
  return argument1;
}
}   // namespace f4m_140ba9aa0

// @f4 0x140ba9af0
// PromptMenuData::~PromptMenuData
namespace f4m_140ba9b00 {
void UIMessage_dtor(char*);
extern char DAT_142c9c110[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PromptMenuData_dtor(char* arg0)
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
}   // namespace f4m_140ba9b00

// @f4 0x140ba9b30
// BSTSmartPointer<IPromptMenuRequest,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140ba9b40 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_op_assign(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_op_assign(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140ba9b40

// @f4 0x140ba9bc0
// IPromptMenuRequest::`scalar deleting destructor'
namespace f4m_140ba9bd0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d244f0[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* BSFixedStringCS_dtor(void*, int);

void* IPromptMenuRequest_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d244f0;
    BSFixedStringCS_dtor(&apArg1->m18, apArg2);
    BSFixedString_dtor(&apArg1->m10);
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
}   // namespace f4m_140ba9bd0

// @f4 0x140ba9c30
// PromptMenu::`scalar deleting destructor'
namespace f4m_140ba9c40 {
extern "C" void PromptMenu_dtor(void *obj);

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
    void *PromptMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::PromptMenu_scalar_deleting_destructor(unsigned int flag)
{
    PromptMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_140ba9c40

// @f4 0x140ba9c70
// PromptMenuData::`scalar deleting destructor'
namespace f4m_140ba9c80 {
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

void* PromptMenuData_scalar_deleting_destructor(Object* apArg1, int apArg2)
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
}   // namespace f4m_140ba9c80

// @f4 0x140ba9d00
// BSTValueEventSink<SaveLoadMessageStringEvent>::CopyEventData   bstvalueevent.h:218
namespace f4m_140ba9d10 {
// src: PDB 1.10.155

extern "C" void BSFixedStringCS_ctor_2(void* dst, const void* src);
extern "C" void BSFixedString_ctor_2(void* dst, const void* src);

struct StrA_140ba9d10 {
    uint64_t val;
    void CopyFrom(const StrA_140ba9d10& o) { BSFixedStringCS_ctor_2(this, &o); }
};
struct StrB_140ba9d10 {
    uint64_t val;
    void CopyFrom(const StrB_140ba9d10& o) { BSFixedString_ctor_2(this, &o); }
};

struct EvData_140ba9d10 {
    StrA_140ba9d10 a;
    StrB_140ba9d10 b;
    bool bValid;
    uint8_t f11;
    uint16_t f12;
    uint32_t f14;
    uint8_t bFlag;
    uint8_t f19;
    uint16_t f1a;
    uint32_t f1c;

    EvData_140ba9d10() : bValid(false) {}
    EvData_140ba9d10(const EvData_140ba9d10& o) : bValid(false) {
        if (o.bValid) {
            a.CopyFrom(o.a);
            b.CopyFrom(o.b);
            bValid = true;
        }
        bFlag = o.bFlag;
    }
};

struct Sink_140ba9d10 {
    uint64_t vft;
    EvData_140ba9d10 data;
    mutable BSSpinLock lock;

    EvData_140ba9d10 CopyEventData_140ba9d10() const;
};

EvData_140ba9d10 Sink_140ba9d10::CopyEventData_140ba9d10() const {
    BSAutoLock<BSSpinLock> guard(lock);
    return data;
}
}   // namespace f4m_140ba9d10

// @f4 0x140ba9e40
// BSTValueEventSink<SaveLoadMessageStringEvent>::GetEventReceived   bstvalueevent.h:256
namespace f4m_140ba9e50 {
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

// src: reasoned name. An object with a latch byte at +0x20 under its spin lock at +0x28.
struct LockedLatch_28_20 {
    char unk000[0x20];
    bool latch;  // 20
    char unk021[0x7];
    BSSpinLock lock;  // 28
};

// src: reasoned name (one instance of a template). Under the lock, reads the latch and clears it when the mode is 1;
// returns what it was.
bool BSTValueEventSink_GetEventReceived(LockedLatch_28_20* owner, int32_t mode)
{
    BSAutoSpinLock locker(&owner->lock);
    bool latched = owner->latch;
    if (mode == 1) {
        owner->latch = false;
    }
    return latched;
}
}   // namespace f4m_140ba9e50

// @f4 0x142a8a0b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a8a0c0 {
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
}   // namespace f4m_142a8a0c0

// @f4 0x142a8a0e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a8a0f0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a8a0f0

// @f4 0x142a8a0f0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a8a100 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a8a100()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a8a100

// @f4 0x142a8a140
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a8a150 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a8a150

// @f4 0x142a8a150
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a8a160 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a8a160

// @f4 0x142a8a160
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a8a170 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a8a170

// @f4 0x142a8a250
// `dynamic initializer for 'g_PromptMenuFactory''   promptmenu.cpp:23
namespace f4m_142a8a260 {
struct Menu;
struct MenuContext;
struct MenuRegistry;
struct MenuRegistryStorage;

typedef Menu* (*MenuCreator)(const MenuContext&);
typedef void (*MenuInitializer)(Menu&);

extern MenuRegistry* DAT_1458d0898;
extern MenuRegistryStorage DAT_145a66dd0;
MenuRegistry* UI_ctor(MenuRegistryStorage* storage);
void UI_RegisterMenu(MenuRegistry* registry, const char* name, MenuCreator create, MenuInitializer initialize);
Menu* TMenuFactory_CreateMenu(const MenuContext& context);

void init_g_PromptMenuFactory()
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);

    return UI_RegisterMenu(DAT_1458d0898, "PromptMenu", TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142a8a260

// @f4 0x142bcfbb0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcfbc0 {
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
}   // namespace f4m_142bcfbc0

// @f4 0x142bcfc10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bcfc20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bcfc20

// @f4 0x142bcfc20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bcfc30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bcfc30

// @f4 0x142bcfcb0
// `PromptMenu::Call'::`7'::`dynamic atexit destructor for 'strtemp''
namespace f4m_142bcfcc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* strtemp_f;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void Call_7_destroy_strtemp()
{
    void* rbx = strtemp_f;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, rbx, 0);
        strtemp_f = 0;
    }
}
}   // namespace f4m_142bcfcc0
