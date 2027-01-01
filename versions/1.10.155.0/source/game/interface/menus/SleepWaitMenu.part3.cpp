#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>

// @f4 0x1412b1370
// SleepWaitMenu::OnButtonEventRelease   sleepwaitmenu.cpp:259
namespace f4m_1412b1380 {
void BSFixedString_ctor(char**, const char*);
void atexit_f(char*);
void SleepWaitMenu_OnAccept(char*);
char* UserEvents_QCancel();
char* InterfaceStrings_QSleepWaitMenu(char*);
void UIMessageQueue_AddMessage(char*, char*, uint32_t);
extern char QActivate_2_destroy_ActivateStr[];
extern char QAccept_2_destroy_AcceptStr[];
extern char* DAT_1458d0ac8;
extern char* DAT_145a65830;
extern char* DAT_145a67198;
extern uint32_t DAT_145a65838;
extern uint32_t DAT_145a671a0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool SleepWaitMenu_OnButtonEventRelease(char* arg0, char* arg1)
{
    uint32_t value1 = DAT_145a671a0;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        DAT_145a671a0 = value2;
        BSFixedString_ctor(&DAT_145a67198, "Accept");
        atexit_f(QAccept_2_destroy_AcceptStr);
    }
    char* value6 = DAT_145a67198;
    char* value7 = *reinterpret_cast<char**>(arg1);
    if (value7 != value6) {
        uint32_t value8 = DAT_145a65838;
        if ((value8 & 1) == 0) {
            uint32_t value9 = value8 | 1;
            DAT_145a65838 = value9;
            BSFixedString_ctor(&DAT_145a65830, "Activate");
            atexit_f(QActivate_2_destroy_ActivateStr);
        }
        char* value13 = DAT_145a65830;
        char* value14 = *reinterpret_cast<char**>(arg1);
        if (value14 != value13) {
            char* result16 = UserEvents_QCancel();
            char* value17 = *reinterpret_cast<char**>(result16);
            char* value18 = *reinterpret_cast<char**>(arg1);
            if (value18 == value17) {
                char* value19 = DAT_1458d0ac8;
                char* result20 = InterfaceStrings_QSleepWaitMenu(value17);
                UIMessageQueue_AddMessage(value19, result20, 3);
                return true;
            }
            return false;
        }
        SleepWaitMenu_OnAccept(arg0);
        return true;
    }
    SleepWaitMenu_OnAccept(arg0);
    return true;
}
}   // namespace f4m_1412b1380

// @f4 0x1412b14a0
// SleepWaitMenu::Call   sleepwaitmenu.cpp:241
namespace f4m_1412b14b0 {
class BSFixedString;

// Arguments of a call from the menu's movie into code; the user data holds the function index given at registration.
struct FunctionParams {
    void* returnValue;
    void* movie;
    void* thisValue;
    void* argsWithThis;
    void* args;
    uint32_t argCount;
    void* userData;

    uint32_t GetFunctionIndex() const { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(userData)); }
};

struct UIMessageQueue {
    void UIMessageQueue_AddMessage(const BSFixedString& menuName, uint32_t message);
};

extern UIMessageQueue* DAT_1458d0ac8;
const BSFixedString& InterfaceStrings_QSleepWaitMenu();

class SleepWaitMenu {
public:
    void SleepWaitMenu_Call(const FunctionParams& params);
    void SleepWaitMenu_OnAccept();
};

// Dispatches the menu's code functions by index: 0 runs the menu's handler, 1 queues message 3 (hide) for the menu.
void SleepWaitMenu::SleepWaitMenu_Call(const FunctionParams& params)
{
    switch (params.GetFunctionIndex()) {
    case 0:
        SleepWaitMenu_OnAccept();
        break;
    case 1: {
        UIMessageQueue* queue = DAT_1458d0ac8;
        queue->UIMessageQueue_AddMessage(InterfaceStrings_QSleepWaitMenu(), 3);
        break;
    }
    }
}
}   // namespace f4m_1412b14b0

// @f4 0x1412b1650
// SleepWaitMenu::UpdateCurrentTime   sleepwaitmenu.cpp:328
namespace f4m_1412b1660 {
struct Object
{
    uint8_t pad0[0x20];
    void* m20;
    int m28;
    uint8_t pad2c[0x4];
    void* m30;
};

extern void* DAT_1458d0ac0;
void Calendar_GetTimeDateString(void*, void*, int, int) throw();
void Value_ObjectInterface_Invoke(void*, void*, int, const char*, void*, __int64, unsigned char) throw();
void Value_ObjectInterface_ObjectRelease(void*, void*, void*) throw();

struct StackObj40
{
    void* m0;
    uint32_t m8;
    uint8_t padc[0x4];
    void* m10;

    bool HasManagedValue() const throw()
    {
        return ((m8 >> 6) & 1) != 0;
    }

    ~StackObj40() throw()
    {
        if (HasManagedValue())
        {
            Value_ObjectInterface_ObjectRelease(m0, this, m10);
        }
    }
};

void SleepWaitMenu_UpdateCurrentTime(Object* apArg1)
{
    unsigned char tmp[272];
    if (((unsigned int)((apArg1->m28 & 0x8f) - 8)) <= 3)
    {
        Calendar_GetTimeDateString(DAT_1458d0ac0, tmp, 0x104, 0);
        void* value2 = apArg1->m30;
        void* value3 = apArg1->m20;
        StackObj40 tmp2;
        tmp2.m0 = 0;
        tmp2.m10 = tmp;
        int value4 = apArg1->m28;
        tmp2.m8 = 6;
        Value_ObjectInterface_Invoke(value3, value2, 0, "SetCurrentTime", &tmp2, 1, ((value4 & 0x8f) == 0xa));
    }
}
}   // namespace f4m_1412b1660

// @f4 0x1412b1910
// HoursPassed::`anonymous namespace'::QEventSource   sleepwaitmenu.cpp:50
namespace f4m_1412b1920 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int DAT_145adc488;
extern EventSource evtSource_f;
void QEventSource_2_destroy_evtSource();
int atexit_f(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* HoursPassed_QEventSource()
{
	if (!(DAT_145adc488 & 1))
	{
		DAT_145adc488 |= 1;
		evtSource_f.kLock.owningThread = 0;
		evtSource_f.kLock.lockCount = 0;
		(void)evtSource_f.kLock;
		InitArray(&evtSource_f.kSinks);
		InitArray(&evtSource_f.kPendingRegister);
		InitArray(&evtSource_f.kPendingUnregister);
		evtSource_f.ucNotifying = 0;
		atexit_f(QEventSource_2_destroy_evtSource);
	}
	return &evtSource_f;
}
}   // namespace f4m_1412b1920

// @f4 0x1412b19b0
// HoursPassed::NotifyOfHoursPassed   sleepwaitmenu.cpp:67
namespace f4m_1412b19c0 {
char* HoursPassed_QEventSource();
void BSTEventSource_Notify(char*, uint8_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void HoursPassed_NotifyOfHoursPassed(uint8_t arg0)
{
    uint8_t out1;
    out1 = arg0;
    char* result1 = HoursPassed_QEventSource();
    BSTEventSource_Notify(result1, &out1);
}
}   // namespace f4m_1412b19c0

// @f4 0x1412b20c0
// BSTEventSource<HoursPassed::Event>::~BSTEventSource<HoursPassed::Event>
namespace f4m_1412b20d0 {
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
}   // namespace f4m_1412b20d0

// @f4 0x1412b2220
// SleepWaitMenu::`scalar deleting destructor'
namespace f4m_1412b2230 {
extern "C" void SleepWaitMenu_dtor(void *obj);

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
    void *SleepWaitMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::SleepWaitMenu_scalar_deleting_destructor(unsigned int flag)
{
    SleepWaitMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_1412b2230

// @f4 0x142acec90
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aceca0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aceca0

// @f4 0x142aceca0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142acecb0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142acecb0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142acecb0

// @f4 0x142acee20
// `dynamic initializer for 'g_SleepWaitMenuFactory''   sleepwaitmenu.cpp:33
namespace f4m_142acee30 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreateMenu();

uint64_t init_g_SleepWaitMenuFactory()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    }

    return UI_RegisterMenu(DAT_1458d0898, "SleepWaitMenu", (void*)&TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142acee30

// @f4 0x142bf5400
// `HoursPassed::`anonymous namespace'::QEventSource'::`2'::`dynamic atexit destructor for 'evtSource''
namespace f4m_142bf5410 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145adc468;
extern ElementArray DAT_145adc450;
extern ElementArray DAT_145adc438;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void QEventSource_2_destroy_evtSource() {
    DestroyArray(&DAT_145adc468);
    DestroyArray(&DAT_145adc450);
    DestroyArray(&DAT_145adc438);
}
}   // namespace f4m_142bf5410
