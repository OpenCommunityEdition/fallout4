#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>

// @f4 0x1412b0a90
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412b0aa0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412b0aa0

// @f4 0x1412b0ae0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412b0af0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1412b0af0

// @f4 0x1412b0b30
// HoursPassed::RegisterSink   sleepwaitmenu.cpp:57
namespace f4m_1412b0b40 {
struct Object;
struct Owner;
Owner* HoursPassed_QEventSource(Object* object);
void BSTEventSource_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void HoursPassed_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink(HoursPassed_QEventSource(object), object);
}
}   // namespace f4m_1412b0b40

// @f4 0x1412b0b60
// HoursPassed::UnregisterSink   sleepwaitmenu.cpp:62
namespace f4m_1412b0b70 {
extern void* HoursPassed_QEventSource();
extern void BSTEventSource_UnregisterSink(void* manager, void* object);
// src: reasoned name; forwards an object to a lazily initialized singleton manager.
void DispatchObjectToSingletonManager(void* object)
{
    BSTEventSource_UnregisterSink(HoursPassed_QEventSource(), object);
}
}   // namespace f4m_1412b0b70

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

// @f4 0x1412b1460
// SleepWaitMenu::MapCodeObjectFunctions   sleepwaitmenu.cpp:233
namespace f4m_1412b1470 {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void SleepWaitMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "Accept", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "Cancel", 1);
}
}   // namespace f4m_1412b1470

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

// @f4 0x1412b1640
// SleepWaitMenu::ProcessEvent   sleepwaitmenu.cpp:339
namespace f4m_1412b1650 {
struct Record_1412b1650
{
    unsigned __int64 field00, field08, field10, field18;
    unsigned int field20;
    unsigned short field24;
    unsigned char value;
};

// src: reasoned - copies a byte into the record and returns zero.
int CopyRecordByte(Record_1412b1650* record, const unsigned char* value)
{
    record->value = *value;
    return 0;
}
}   // namespace f4m_1412b1650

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

// @f4 0x1412b18c0
// <lambda_ce429ba9a1b59870316bdb494d632cbd>::operator()   aiprocess.h:1380
namespace f4m_1412b18d0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_ce429ba9_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1412b18d0

// @f4 0x1412b18f0
// <lambda_8575f60ff97645549b21f4b9cd93669e>::operator()   aiprocess.h:1395
namespace f4m_1412b1900 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_8575f60f_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1412b1900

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

// @f4 0x1412b19f0
// <lambda_47ef62d34d2f5ce55e99f9efb65c79b7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412b1a00 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_47ef62d3_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412b1a00

// @f4 0x1412b1a70
// <lambda_740dba3e10204d23462d14ef7bd6aead>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412b1a80 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_740dba3e_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412b1a80

// @f4 0x1412b1b00
// <lambda_b5c52bef2389f9079ff1d373225037a0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412b1b10 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1412b1b10 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1412b1b10 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1412b1b10* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry1412b1b10* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_b5c52bef_op_call(void* context, Entry1412b1b10** item)
{
    EntryManager1412b1b10* manager = DAT_1438ccfd0;
    Entry1412b1b10* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412b1b10

// @f4 0x1412b1b50
// <lambda_b5c52bef2389f9079ff1d373225037a0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412b1b60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b5c52bef(ManagedObject* const& object)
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
}   // namespace f4m_1412b1b60

// @f4 0x1412b1bd0
// <lambda_9bbf68258ce15044ea115fb2bcb0f71e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412b1be0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_9bbf6825_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412b1be0

// @f4 0x1412b1bf0
// <lambda_9bbf68258ce15044ea115fb2bcb0f71e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412b1c00 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_9bbf6825(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412b1c00

// @f4 0x1412b1c60
// <lambda_5e040b706f1f5206556679e2a65b3303>::operator()   aiprocess.h:1441
namespace f4m_1412b1c70 {
struct EntryFilter1412b1c70 { const uint8_t* acceptedType; void** receiver; };
void BSTArray_Add(void* receiver, const void* const* entry);

int lambda_5e040b70_op_call(const EntryFilter1412b1c70* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_Add(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_1412b1c70

// @f4 0x1412b1ca0
// <lambda_5dc8ed8761222225c1d82e55fdd552cb>::operator()   aiprocess.h:1453
namespace f4m_1412b1cb0 {
// One weapon equipped on an actor.  src: PDB 1.10.155
struct EquippedWeapon;

// The game's fixed-allocation array.  src: PDB 1.10.155
template <class T> struct BSScrapArray;

// BSTArray<EquippedWeapon, BSScrapArrayAllocator>::Add  // src: PDB 1.10.155
void BSTArray_Add_2(BSScrapArray<EquippedWeapon>* arArray, const EquippedWeapon* arEquippedWeapon);

// The functor the weapon walk fills; it owns the array the lambda appends to.  src: reasoned
struct EquippedWeaponCollector
{
    BSScrapArray<EquippedWeapon>* arEquippedWeaponArray;   // src: PDB 1.10.155
};

// The lambda's closure: it captures the collector functor by pointer.  src: reasoned
struct EquippedWeaponCollectorLambda
{
    const EquippedWeaponCollector* arFunctor;   // src: PDB 1.10.155
};

// <lambda_5dc8ed8761222225c1d82e55fdd552cb>::operator(): appends the weapon to the collector's array.  src: PDB 1.10.155
__int64 lambda_5dc8ed87_op_call(const EquippedWeaponCollectorLambda* self, const EquippedWeapon* arEquippedWeapon)
{
    BSTArray_Add_2(self->arFunctor->arEquippedWeaponArray, arEquippedWeapon);
    return 1;
}
}   // namespace f4m_1412b1cb0

// @f4 0x1412b1ce0
// <lambda_351f9c8fff10c964a5da50469fe52d11>::operator()   aiprocess.h:1441
namespace f4m_1412b1cf0 {
struct Form_1412b1cf0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1412b1cf0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_1412b1cf0** form);

struct Functor_1412b1cf0
{
    const uint8_t* formType;
    Collector_1412b1cf0** collector;

    uint32_t operator()(Form_1412b1cf0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_351f9c8f_op_call(Functor_1412b1cf0* self, Form_1412b1cf0** form)
{
    return (*self)(form);
}
}   // namespace f4m_1412b1cf0

// @f4 0x1412b1fd0
// TMenuFactory<SleepWaitMenu,&g_pSleepWaitMenuNameA>::TMenuFactory<SleepWaitMenu,&g_pSleepWaitMenuNameA>   tmenufactory.h:39
namespace f4m_1412b1fe0 {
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

// Registers the SleepWaitMenu creator with the UI, creating the UI on first use.  src: STRING "SleepWaitMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "SleepWaitMenu", TMenuFactory_CreateMenu, argument);
    return registration;
}
}   // namespace f4m_1412b1fe0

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

// @f4 0x142acec60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142acec70 {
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
}   // namespace f4m_142acec70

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

// @f4 0x142acecf0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aced00 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aced00

// @f4 0x142aced00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aced10 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142aced10

// @f4 0x142aced10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142aced20 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142aced20

// @f4 0x142aced20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aced30 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142aced30

// @f4 0x142aced70
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aced80 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aced80

// @f4 0x142aced80
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aced90 {
extern const float DAT_142c48d60;
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Initializes the cached scale from the configured divisor.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = DAT_142c48d60 / fHk2BSScaleSC;
}
}   // namespace f4m_142aced90

// @f4 0x142aceda0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142acedb0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142acedb0

// @f4 0x142acedc0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142acedd0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142acedd0

// @f4 0x142acede0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142acedf0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142acedf0

// @f4 0x142acee00
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142acee10 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142acee10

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

// @f4 0x142aceec0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aceed0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adc424;
extern float DAT_145adc428;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adc424 = fBS2HkScaleSC_f;
	DAT_145adc428 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aceed0

// @f4 0x142aceef0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142acef00 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adc414;
extern float DAT_145adc418;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adc414 = fHk2BSScaleSC;
	DAT_145adc418 = fHk2BSScaleSC;
}
}   // namespace f4m_142acef00

// @f4 0x142bf5360
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf5370 {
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
void DestroyNiPtrArray_142bf5370() {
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
}   // namespace f4m_142bf5370

// @f4 0x142bf53c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bf53d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bf53d0

// @f4 0x142bf53d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bf53e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bf53e0

// @f4 0x142bf53e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bf53f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bf53f0

// @f4 0x142bf53f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bf5400 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bf5400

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
