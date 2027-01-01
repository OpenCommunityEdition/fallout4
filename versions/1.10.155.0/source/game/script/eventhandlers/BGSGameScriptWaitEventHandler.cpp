#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include "BSSpinLock.h"
#include <new>
#include <string.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x14147f7d0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_14147f7e0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14147f7e0

// @f4 0x14147f7f0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_14147f800 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool StoreIfPicksAgree(void **item);
};

bool HolderStub::StoreIfPicksAgree(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14147f800

// @f4 0x14147f830
// GameScript::WaitEventHandler::WaitEventHandler   bgsgamescriptwaiteventhandler.cpp:35
namespace f4m_14147f840 {
void Internal_BroadcastEventManager_ctor(void* p);

extern void* DAT_145add3d0;
extern void* DAT_1458d3308;
extern char DAT_142db6128[];
extern char DAT_142db6140[];

struct IVirtualMachine
{
    virtual void Destroy(int) = 0;
    long refCount;
};

struct BSTSmartPointer
{
    IVirtualMachine* ptr;

    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        IVirtualMachine* old = ptr;
        IVirtualMachine* neu = rhs.ptr;
        if (neu != old)
        {
            if (neu)
            {
                _InterlockedIncrement(&neu->refCount);
            }
            ptr = neu;
            if (old)
            {
                if (_InterlockedDecrement(&old->refCount) == 0)
                {
                    old->Destroy(1);
                }
            }
        }
        return *this;
    }
};

struct SleepEventHandler
{
    void* vt0;
    void* vt8;
    void* pad;
    BSTSmartPointer spVM;
    uint8_t eventManager[0x20];
};

void* GameScript_WaitEventHandler_ctor(SleepEventHandler* self)
{
    void* p = (uint8_t*)self + 0x10;
    DAT_145add3d0 = p ? (void*)((uint8_t*)p - 0x10) : 0;

    self->vt0 = (void*)DAT_142db6128;
    (&self->vt8)[0] = (void*)DAT_142db6140;
    self->spVM.ptr = 0;
    Internal_BroadcastEventManager_ctor((uint8_t*)self + 0x20);
    self->spVM = *(BSTSmartPointer*)((uint8_t*)DAT_1458d3308 + 0xb0);
    return self;
}
}   // namespace f4m_14147f840

// @f4 0x14147f8d0
// GameScript::WaitEventHandler::~WaitEventHandler   bgsgamescriptwaiteventhandler.cpp:41
namespace f4m_14147f8e0 {
uint64_t BSTArray_Clear(uint64_t, uint8_t);
uint64_t BSTArrayBase_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_dtor(uint64_t);
class DispatchInterface14147f8e0_56 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142db6128[];
extern unsigned char DAT_142db6140[];
extern unsigned char DAT_142d3d320[];
extern unsigned char DAT_142d3d308[];
extern uint64_t DAT_145add3d0;

uint64_t GameScript_WaitEventHandler_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142db6128);
    *reinterpret_cast<uint64_t*>((arg1 + 0x28) - 0x20) = reinterpret_cast<uintptr_t>(DAT_142db6140);
    BSTArray_Clear((arg1 + 0x28), 1);
    BSTArrayBase_dtor(arg1 + 0x38);
    BSTArrayHeapAllocator_dtor(arg1 + 0x28);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (value6 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d3d320);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d3d308);
        DAT_145add3d0 = 0;
        return reinterpret_cast<uintptr_t>(DAT_142d3d308);
    }
    const uint32_t atomicValue7 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value6 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue7 != 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d3d320);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d3d308);
        DAT_145add3d0 = 0;
        return reinterpret_cast<uintptr_t>(DAT_142d3d308);
    }
    reinterpret_cast<DispatchInterface14147f8e0_56*>(value6)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d3d320);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d3d308);
    DAT_145add3d0 = 0;
    return reinterpret_cast<uintptr_t>(DAT_142d3d308);
}
}   // namespace f4m_14147f8e0

// @f4 0x14147f960
// GameScript::WaitEventHandler::RegisterForAllGameEvents   bgsgamescriptwaiteventhandler.cpp:47
namespace f4m_14147f970 {
void TESObjectREFR_Events_RegisterForWaitStartEvent(void* object);
void TESObjectREFR_Events_RegisterForWaitStopEvent(void* part);

struct Object_14147f970 {
    void* unk00;   // 00
    char part[8];  // 08
};

// src: reasoned; TESObjectREFR_Events_RegisterForWaitStartEvent on the object, then TESObjectREFR_Events_RegisterForWaitStopEvent on its +8 base part (null-safe). Name unknown.
void GameScript_WaitEventHandler_RegisterForAllGameEvents(Object_14147f970* object)
{
    TESObjectREFR_Events_RegisterForWaitStartEvent(object);
    TESObjectREFR_Events_RegisterForWaitStopEvent(object ? object->part : 0);
}
}   // namespace f4m_14147f970

// @f4 0x14147f9a0
// GameScript::WaitEventHandler::UnregisterForAllGameEvents   bgsgamescriptwaiteventhandler.cpp:54
namespace f4m_14147f9b0 {
void TESObjectREFR_Events_UnregisterForWaitStartEvent(void* object);
void TESObjectREFR_Events_UnregisterForWaitStopEvent(void* part);

struct Object_14147f9b0 {
    void* unk00;   // 00
    char part[8];  // 08
};

// src: reasoned; TESObjectREFR_Events_UnregisterForWaitStartEvent on the object, then TESObjectREFR_Events_UnregisterForWaitStopEvent on its +8 base part (null-safe). Name unknown.
void GameScript_WaitEventHandler_UnregisterForAllGameEvents(Object_14147f9b0* object)
{
    TESObjectREFR_Events_UnregisterForWaitStartEvent(object);
    TESObjectREFR_Events_UnregisterForWaitStopEvent(object ? object->part : 0);
}
}   // namespace f4m_14147f9b0

// @f4 0x14147f9e0
// GameScript::WaitEventHandler::DropAllRunningData   bgsgamescriptwaiteventhandler.cpp:61
namespace f4m_14147f9f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void Internal_BroadcastEventManager_DropAllRunningData(void*);

void GameScript_WaitEventHandler_DropAllRunningData(Object* apArg1)
{
    Internal_BroadcastEventManager_DropAllRunningData(&apArg1->m20);
}
}   // namespace f4m_14147f9f0

// @f4 0x14147f9f0
// GameScript::WaitEventHandler::SaveGame   bgsgamescriptwaiteventhandler.cpp:70
namespace f4m_14147fa00 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void Internal_BroadcastEventManager_SaveGame(void*);

void GameScript_WaitEventHandler_SaveGame(Object* apArg1)
{
    Internal_BroadcastEventManager_SaveGame(&apArg1->m20);
}
}   // namespace f4m_14147fa00

// @f4 0x14147fa00
// GameScript::WaitEventHandler::LoadGame   bgsgamescriptwaiteventhandler.cpp:80
namespace f4m_14147fa10 {
struct Object;

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	Member20_Object k20;
};

extern char DAT_142db53d4[];
void Internal_BroadcastEventManager_LoadGame(void*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

void GameScript_WaitEventHandler_LoadGame(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	Internal_BroadcastEventManager_LoadGame(&apThis->k20, auiArg1, auiArg2, auiArg3, DAT_142db53d4, apThis->u18);
}
}   // namespace f4m_14147fa10

// @f4 0x14147fa30
// GameScript::WaitEventHandler::RegisterObjForEvents   bgsgamescriptwaiteventhandler.cpp:87
namespace f4m_14147fa40 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void Internal_BroadcastEventManager_Register(void*);

void GameScript_WaitEventHandler_RegisterObjForEvents(Object* apArg1)
{
    Internal_BroadcastEventManager_Register(&apArg1->m20);
}
}   // namespace f4m_14147fa40

// @f4 0x14147fa40
// GameScript::WaitEventHandler::UnregisterObjForEvents   bgsgamescriptwaiteventhandler.cpp:94
namespace f4m_14147fa50 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void Internal_BroadcastEventManager_Unregister(void*);

void GameScript_WaitEventHandler_UnregisterObjForEvents(Object* apArg1)
{
    Internal_BroadcastEventManager_Unregister(&apArg1->m20);
}
}   // namespace f4m_14147fa50

// @f4 0x14147fc30
// GameScript::WaitEventHandler::DumpEventInformationToLog   bgsgamescriptwaiteventhandler.cpp:140
namespace f4m_14147fc40 {
// src: PC_PDB_2019 0x14147fc40 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c4bb83[];
extern uint8_t DAT_142d8e0e0[];
extern uint8_t DAT_142db53d4[];
extern uint8_t DAT_142db6198[];
void BSStringT_SPrintF(uint8_t*, uint8_t*, uint8_t*);
void Internal_BroadcastEventManager_DumpEventInformationToLog(uint8_t*, uint8_t*, uint8_t*, uint64_t, uint8_t*, uint8_t*);
void BSFixedString_ctor(uint8_t*);
void BSFixedString_dtor(uint8_t*);
void BSScript_ICachedErrorMessage_ctor(uint8_t*);
void BSScript_ICachedErrorMessage_dtor(uint8_t*);
void BSScript_ErrorLogger_PostCachedError(uint8_t*, uint8_t*, int32_t);

void GameScript_WaitEventHandler_DumpEventInformationToLog(uint8_t* self, uint8_t* a1, uint64_t a2, uint8_t* a3, uint8_t* a4)
{
    uint64_t l78[2];
    uint64_t l68[2];
    uint64_t l58[10];
    uint64_t h8;
    *(uint64_t*)((uint8_t*)l58 + 0x40) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)l58 + 0x48) = 0;
    BSStringT_SPrintF(((uint8_t*)l58), DAT_142d8e0e0, a1);
    h8 = (uint64_t)a1;
    BSScript_ICachedErrorMessage_ctor(((uint8_t*)l78));
    *(uint64_t*)((uint8_t*)l78) = (uint64_t)DAT_142db6198;
    *(uint64_t*)((uint8_t*)l78 + 0x8) = (uint64_t)(uint8_t*)&h8;
    BSFixedString_ctor(((uint8_t*)l68));
    BSScript_ErrorLogger_PostCachedError((uint8_t*)a4, ((uint8_t*)l78), 0);
    BSFixedString_dtor(((uint8_t*)l68));
    BSScript_ICachedErrorMessage_dtor(((uint8_t*)l78));
    Internal_BroadcastEventManager_DumpEventInformationToLog((self + 0x20), (uint8_t*)((*(uint64_t*)((uint8_t*)l58 + 0x40) != (uint64_t)0) ? *(uint64_t*)((uint8_t*)l58 + 0x40) : (uint64_t)DAT_142c4bb83), DAT_142db53d4, a2, (uint8_t*)a3, (uint8_t*)a4);
}
}   // namespace f4m_14147fc40

// @f4 0x14147ff50
// <lambda_231741e1bf1630cc3289131b16070523>::operator()   bgsgamescriptwaiteventhandler.cpp:146
namespace f4m_14147ff60 {
// src: modding community (shared symbol map)
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

struct LocalString_14147ff60
{
    char buffer[0x400];         // 0x000
    char* text;                 // 0x400
    uint32_t length;            // 0x408

    LocalString_14147ff60() : text(0), length(0) {}
    const char* c_str() const { return text ? text : ""; }
};

void BSStringT_SPrintF_2(LocalString_14147ff60* string, const char* format, ...);

// Builds "<prefix>Wait Events:" (src: STRING "%sWait Events:") into the fixed string.
void lambda_231741e1_op_call(const char** prefix, BSFixedString* result)
{
    LocalString_14147ff60 text;
    BSStringT_SPrintF_2(&text, "%sWait Events:", *prefix);
    *result = text.c_str();
}
}   // namespace f4m_14147ff60

// @f4 0x14147ffc0
// <lambda_f84bc338befd773c1f22d9565a0daf78>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14147ffd0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f84bc338_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14147ffd0

// @f4 0x141480040
// <lambda_3b89cbdc855884abf22fc7592352be98>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141480050 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3b89cbdc_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141480050

// @f4 0x1414800d0
// <lambda_6327d2db55c5f8f953e4bdc044ea116a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1414800e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6327d2db_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1414800e0

// @f4 0x141480120
// <lambda_6327d2db55c5f8f953e4bdc044ea116a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141480130 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6327d2db(ManagedObject* const& object)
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
}   // namespace f4m_141480130

// @f4 0x1414801a0
// <lambda_04e5917e41014c257e63e0415e2117c5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1414801b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_04e5917e_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1414801b0

// @f4 0x1414801c0
// <lambda_04e5917e41014c257e63e0415e2117c5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1414801d0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_04e5917e(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1414801d0

// @f4 0x141480710
// BSScript::ErrorLogger::PostError<<lambda_231741e1bf1630cc3289131b16070523> >   bsscripterrorlogger.h:236
namespace f4m_141480720 {
extern char DAT_142db6198;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142db6198;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141480720

// @f4 0x141480b80
// BSScript::Internal::CachedErrorMessageImpl<<lambda_231741e1bf1630cc3289131b16070523> >::CachedErrorMessageImpl<<lambda_231741e1bf1630cc3289131b16070523> >   bsscripterrorlogger.h:159
namespace f4m_141480b90 {
extern char DAT_142db6198;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142db6198;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141480b90

// @f4 0x141480c90
// BSScript::Internal::CachedErrorMessageImpl<<lambda_231741e1bf1630cc3289131b16070523> >::~CachedErrorMessageImpl<<lambda_231741e1bf1630cc3289131b16070523> >
namespace f4m_141480ca0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_141480ca0

// @f4 0x141480ce0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_231741e1bf1630cc3289131b16070523> >::`scalar deleting destructor'
namespace f4m_141480cf0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_231741e1 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_231741e1* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_231741e1* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_231741e1* CachedErrorMessageImpl_231741e1::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141480cf0

// @f4 0x141480d50
// std::_Func_impl<std::_Callable_obj<<lambda_4c3a9600039c37368088ffe3a15909dc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_141480d60 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142ca2068[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink141480d60 {
    const void* const* vftable;

    EventSink141480d60* std_Func_impl_scalar_deleting_destructor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink141480d60* EventSink141480d60::std_Func_impl_scalar_deleting_destructor(uint32_t flags)
{
    vftable = DAT_142ca2068;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141480d60

// @f4 0x141480da0
// std::_Func_impl<std::_Callable_obj<<lambda_4d6e63e22afb2d37e36510106c6a6393>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_141480db0 {
extern char DAT_142ca2068;
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls141480db0 {
public:
    void* vtbl;         // +0x00

    Cls141480db0* std_Func_impl_scalar_deleting_destructor_2(int flags);
};

Cls141480db0* Cls141480db0::std_Func_impl_scalar_deleting_destructor_2(int flags)
{
    vtbl = &DAT_142ca2068;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_141480db0

// @f4 0x141480df0
// GameScript::WaitEventHandler::`scalar deleting destructor'
namespace f4m_141480e00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void GameScript_WaitEventHandler_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_WaitEventHandler_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GameScript_WaitEventHandler_dtor(apArg1, apArg2);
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
}   // namespace f4m_141480e00

// @f4 0x141480e50
// BSScript::Internal::CachedErrorMessageImpl<<lambda_231741e1bf1630cc3289131b16070523> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141480e60 {
// src: PC_PDB_2019 0x141480e60
// BSScript::Internal::CachedErrorMessageImpl<lambda>::GetErrorMsg, for the wait events message

void BSFixedString_dtor(void* apString) throw();  // BSFixedString destructor

class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() { BSFixedString_dtor(this); }

    BSFixedString& operator=(const char* apString);
    BSFixedString& operator=(const BSFixedString& arString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    const char* pData;
};

class FixedLengthMemoryManagementPol
{
};

template <class T, unsigned int SIZE, class POLICY>
class BSStringT
{
public:
    BSStringT() : pString(0), uiLength(0) {}
    int SPrintF(const char* apFormat, ...);
    const char* c_str() const { return pString ? pString : ""; }

    char cBuffer[SIZE];        // 000
    char* pString;             // 400
    unsigned int uiLength;     // 408
};

typedef BSStringT<char, 1024, FixedLengthMemoryManagementPol> ErrorText;

struct WaitEventsMessageFunctor
{
    static void Print(BSFixedString& arMessage, const char* apPrefix)
    {
        ErrorText message;
        message.SPrintF("%sWait Events:", apPrefix);
        arMessage = message.c_str();
    }

    void operator()(BSFixedString& arMessage) const { Print(arMessage, *ppPrefix); }

    const char* const* ppPrefix;    // reference capture
};

class __declspec(novtable) ICachedErrorMessage
{
public:
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const;
};

class CachedWaitEventsMessage : public ICachedErrorMessage
{
public:
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

    WaitEventsMessageFunctor functor;     // 08 lambda
    mutable BSFixedString sCachedMessage;   // 10
};

extern uint32_t DAT_1458d4178;          // guard of the shared empty string
extern BSFixedString DAT_1458d4170;     // empty BSFixedString
void QEmptyString_2_destroy_empty();                   // atexit destructor of the empty string
extern "C" int atexit(void (*apFunc)());

void CachedWaitEventsMessage::GetErrorMsg(BSFixedString& arMessage) const
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString("");
        atexit(QEmptyString_2_destroy_empty);
    }
    if (sCachedMessage == DAT_1458d4170) {
        functor(sCachedMessage);
    }
    arMessage = sCachedMessage;
}
}   // namespace f4m_141480e60

// @f4 0x141480f20
// std::_Func_impl<std::_Callable_obj<<lambda_4c3a9600039c37368088ffe3a15909dc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141480f30 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db61f8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_4c3a9600039c37368088ffe3a15909dc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_4c3a9600_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db61f8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141480f30

// @f4 0x141480fa0
// std::_Func_impl<std::_Callable_obj<<lambda_4d6e63e22afb2d37e36510106c6a6393>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141480fb0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db61b8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_4d6e63e22afb2d37e36510106c6a6393>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_4d6e63e2_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db61b8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141480fb0

// @f4 0x141481020
// std::_Func_impl<std::_Callable_obj<<lambda_4c3a9600039c37368088ffe3a15909dc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141481030 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_4c3a9600...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda4c3a9600FuncImpl
{
    virtual Lambda4c3a9600FuncImpl* _Copy(void* where) = 0;
    virtual Lambda4c3a9600FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda4c3a9600FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda4c3a9600FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141481030

// @f4 0x141481080
// std::_Func_impl<std::_Callable_obj<<lambda_4d6e63e22afb2d37e36510106c6a6393>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141481090 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_4d6e63e2...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda4d6e63e2FuncImpl
{
    virtual Lambda4d6e63e2FuncImpl* _Copy(void* where) = 0;
    virtual Lambda4d6e63e2FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda4d6e63e2FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda4d6e63e2FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141481090

// @f4 0x1414810e0
// std::_Func_impl<std::_Callable_obj<<lambda_4c3a9600039c37368088ffe3a15909dc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1414810f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_4c3a9600_op_call(void*);

void std_Func_impl_Do_call(Object* apArg1)
{
    lambda_4c3a9600_op_call(&apArg1->m8);
}
}   // namespace f4m_1414810f0

// @f4 0x1414810f0
// std::_Func_impl<std::_Callable_obj<<lambda_4d6e63e22afb2d37e36510106c6a6393>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141481100 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_4d6e63e2_op_call(void*);

void std_Func_impl_Do_call_2(Object* apArg1)
{
    lambda_4d6e63e2_op_call(&apArg1->m8);
}
}   // namespace f4m_141481100

// @f4 0x141481100
// std::_Callable_base<<lambda_4c3a9600039c37368088ffe3a15909dc>,0>::_Get   xrefwrap:326
namespace f4m_141481110 {
void* std_Callable_base_Get(void* value)
{
    return value;
}
}   // namespace f4m_141481110

// @f4 0x141481110
// std::_Callable_base<<lambda_4c3a9600039c37368088ffe3a15909dc>,0>::_Get   xrefwrap:321
namespace f4m_141481120 {
void* std_Callable_base_Get_2(void* value)
{
    return value;
}
}   // namespace f4m_141481120

// @f4 0x141481120
// std::_Callable_base<<lambda_4d6e63e22afb2d37e36510106c6a6393>,0>::_Get   xrefwrap:326
namespace f4m_141481130 {
void* std_Callable_base_Get_3(void* value)
{
    return value;
}
}   // namespace f4m_141481130

// @f4 0x141481130
// std::_Callable_base<<lambda_4d6e63e22afb2d37e36510106c6a6393>,0>::_Get   xrefwrap:321
namespace f4m_141481140 {
void* std_Callable_base_Get_4(void* value)
{
    return value;
}
}   // namespace f4m_141481140

// @f4 0x141481140
// std::_Func_impl<std::_Callable_obj<<lambda_4c3a9600039c37368088ffe3a15909dc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141481150 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141481150

// @f4 0x141481150
// std::_Func_impl<std::_Callable_obj<<lambda_4d6e63e22afb2d37e36510106c6a6393>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141481160 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141481160

// @f4 0x141481160
// std::_Func_impl<std::_Callable_obj<<lambda_4c3a9600039c37368088ffe3a15909dc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141481170 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db61f8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_4c3a9600039c37368088ffe3a15909dc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_4c3a9600_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db61f8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141481170

// @f4 0x1414811e0
// std::_Func_impl<std::_Callable_obj<<lambda_4d6e63e22afb2d37e36510106c6a6393>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1414811f0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db61b8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_4d6e63e22afb2d37e36510106c6a6393>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_4d6e63e2_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db61b8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1414811f0

// @f4 0x141481260
// std::_Func_impl<std::_Callable_obj<<lambda_4c3a9600039c37368088ffe3a15909dc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141481270 {
// src: reasoned name

extern unsigned char DAT_143827210[];

void* std_Func_impl_Target_type()
{
    return DAT_143827210;
}
}   // namespace f4m_141481270

// @f4 0x141481270
// std::_Func_impl<std::_Callable_obj<<lambda_4d6e63e22afb2d37e36510106c6a6393>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141481280 {
// src: reasoned name

extern unsigned char DAT_1438271d0[];

void* std_Func_impl_Target_type_2()
{
    return DAT_1438271d0;
}
}   // namespace f4m_141481280

// @f4 0x141481280
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_4c3a9600039c37368088ffe3a15909dc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_141481290 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_141481290

// @f4 0x1414812d0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_4d6e63e22afb2d37e36510106c6a6393>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_1414812e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_2(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_1414812e0

// @f4 0x141481320
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_4c3a9600039c37368088ffe3a15909dc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_141481330 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141481330

// @f4 0x141481370
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_4d6e63e22afb2d37e36510106c6a6393>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_141481380 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_2(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141481380

// @f4 0x142adf260
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142adf270 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142adf270

// @f4 0x142adf270
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142adf280 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142adf280

// @f4 0x142adf290
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142adf2a0 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor_2(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142adf2a0

// @f4 0x142adf2c0
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142adf2d0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor_2(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142adf2d0

// @f4 0x142adf2f0
// `anonymous namespace'::`dynamic initializer for 'sOnPlayerWaitStartEventC''   bgsgamescriptwaiteventhandler.cpp:27
namespace f4m_142adf300 {
class BSFixedString;
extern BSFixedString sOnPlayerWaitStartEventC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void destroy_sOnPlayerWaitStartEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnPlayerWaitStart" event literal.
void InitializeOnPlayerWaitStartFixedString()
{
    BSFixedString_ctor_2(&sOnPlayerWaitStartEventC_f, "OnPlayerWaitStart");
    atexit_f(destroy_sOnPlayerWaitStartEventC);
}
}   // namespace f4m_142adf300

// @f4 0x142adf320
// `anonymous namespace'::`dynamic initializer for 'sOnPlayerWaitStopEventC''   bgsgamescriptwaiteventhandler.cpp:28
namespace f4m_142adf330 {
class BSFixedString;
extern BSFixedString sOnPlayerWaitStopEventC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void destroy_sOnPlayerWaitStopEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnPlayerWaitStop" event literal.
void InitializeOnPlayerWaitStopFixedString()
{
    BSFixedString_ctor_2(&sOnPlayerWaitStopEventC_f, "OnPlayerWaitStop");
    atexit_f(destroy_sOnPlayerWaitStopEventC);
}
}   // namespace f4m_142adf330

// @f4 0x142adf350
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142adf360 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor_2(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142adf360

// @f4 0x142adf380
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142adf390 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor_2(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142adf390

// @f4 0x142adf3b0
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142adf3c0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor_2(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142adf3c0

// @f4 0x142adf3e0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142adf3f0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adf7a4;
extern float DAT_145adf7a8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adf7a4 = fBS2HkScaleSC_f;
	DAT_145adf7a8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142adf3f0

// @f4 0x142adf410
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142adf420 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adf794;
extern float DAT_145adf798;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adf794 = fHk2BSScaleSC;
	DAT_145adf798 = fHk2BSScaleSC;
}
}   // namespace f4m_142adf420

// @f4 0x142bfbd60
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bfbd70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bfbd70

// @f4 0x142bfbd70
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bfbd80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bfbd80

// @f4 0x142bfbd80
// `anonymous namespace'::`dynamic atexit destructor for 'sOnPlayerWaitStartEventC''
namespace f4m_142bfbd90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPlayerWaitStartEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnPlayerWaitStartEventC() { BSFixedString_dtor(&sOnPlayerWaitStartEventC_f); }
}   // namespace f4m_142bfbd90

// @f4 0x142bfbd90
// `anonymous namespace'::`dynamic atexit destructor for 'sOnPlayerWaitStopEventC''
namespace f4m_142bfbda0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPlayerWaitStopEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnPlayerWaitStopEventC() { BSFixedString_dtor(&sOnPlayerWaitStopEventC_f); }
}   // namespace f4m_142bfbda0

// @f4 0x142bfbda0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bfbdb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bfbdb0

// @f4 0x142bfbdb0
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bfbdc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bfbdc0

// @f4 0x142bfbdc0
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bfbdd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bfbdd0
