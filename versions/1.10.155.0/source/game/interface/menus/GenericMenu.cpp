#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140b331d0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b331e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b331e0

// @f4 0x140b33220
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b33230 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b33230 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b33230 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b33230* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140b33230* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140b33230** item)
{
    EntryManager140b33230* manager = DAT_1458cd0a0;
    Entry140b33230* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b33230

// @f4 0x140b33410
// GenericMenu::~GenericMenu   genericmenu.cpp:92
namespace f4m_140b33420 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

char* HUDMode_QPipboy();
void SendHUDMessage_PopHudMode(char*);
void ScriptCompiler_dtor(char*);
void GameMenuBase_dtor(char*);
extern char DAT_142d1d0d8[];
extern char DAT_142d1d188[];
extern uint8_t GenericMenu_bSkipPipboyDefaultClose_S;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GenericMenu_dtor(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d1d0d8;
    *reinterpret_cast<char**>((arg0 + 0x10)) = DAT_142d1d188;
    uint8_t value1 = GenericMenu_bSkipPipboyDefaultClose_S;
    if (value1 == 0) {
        char* result2 = HUDMode_QPipboy();
        SendHUDMessage_PopHudMode(result2);
    }
    char* value5 = *reinterpret_cast<char**>((arg0 + 0xE0));
    if (value5 != 0) {
        ScriptCompiler_dtor(value5);
        int value7 = DAT_1438cce00;
        if (value7 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value5, false);
    }
    GameMenuBase_dtor(arg0);
}
}   // namespace f4m_140b33420

// @f4 0x140b335e0
// GenericMenu::MapCodeObjectFunctions   genericmenu.cpp:143
namespace f4m_140b335f0 {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void GenericMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "HideMenu", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "ExecuteCommand", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "PlaySound", 3);
}
}   // namespace f4m_140b335f0

// @f4 0x140b33700
// GenericMenu::PreDisplay   genericmenu.cpp:175
namespace f4m_140b33710 {
extern uint8_t GenericMenu_bRendersOnGeometry;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GenericMenu_PreDisplay(char* arg0)
{
    uint8_t value1 = GenericMenu_bRendersOnGeometry;
    if (value1 != 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((arg0 + 0xE8));
        if (value2 == 0) {
            *reinterpret_cast<uint8_t*>((arg0 + 0xE8)) = 1;
        }
    }
}
}   // namespace f4m_140b33710

// @f4 0x140b33730
// GenericMenu::HideGenericMenu   genericmenu.cpp:199
namespace f4m_140b33740 {
extern __declspec(thread) uint32_t etMemContextS;

struct Scope140b33740
{
    explicit Scope140b33740(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    void Leave() { etMemContextS = saved; }
    uint32_t saved;
};

class UIMessageQueue;

extern "C" BSFixedString* InterfaceStrings_QGenericMenu();
extern "C" void UIMessageQueue_AddMessage(UIMessageQueue* queue, const BSFixedString& message, int type);
extern "C" void BSFixedString_ctor(void* str, const char* text);
extern "C" int atexit(void (*func)());

class UIMessageQueue
{
public:
    virtual void Unk00();
    virtual void Push(const BSFixedString& message);
};

class Base48
{
public:
    virtual void Unk00();
    virtual void Push(const BSFixedString& message);
};

class FullObject
{
public:
    uint8_t pad0[0x48];
    Base48 base; // +0x48
};

extern UIMessageQueue* DAT_1458d0ac8;
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern BSFixedString GenericMenu_strAnimClose;
extern FullObject* pPlayer;
extern char DAT_142c4bb83[];
void QEmptyString_2_destroy_empty();

void GenericMenu_HideGenericMenu()
{
    Scope140b33740 scope(0x42);

    UIMessageQueue* queue = DAT_1458d0ac8;
    UIMessageQueue_AddMessage(queue, *InterfaceStrings_QGenericMenu(), 3);

    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
        atexit(QEmptyString_2_destroy_empty);
    }

    if (GenericMenu_strAnimClose.pData != DAT_1458d4170.pData)
        pPlayer->base.Push(GenericMenu_strAnimClose);

    scope.Leave();
}
}   // namespace f4m_140b33740

// @f4 0x140b33a80
// GenericMenu::ShowGenericMenu   genericmenu.cpp:214
namespace f4m_140b33a90 {
uint64_t GenericMenu_ShowGenericMenu(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint64_t, uint64_t, uint8_t, uint8_t);

extern unsigned char DAT_142c4bb83[];

uint64_t GenericMenu_ShowGenericMenu_2(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = GenericMenu_ShowGenericMenu(arg1, arg2, reinterpret_cast<uintptr_t>(DAT_142c4bb83), static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x1), 0, static_cast<uint64_t>(0), static_cast<uint64_t>(0), 0, 0);
    return callResult1;
}
}   // namespace f4m_140b33a90

// @f4 0x140b33ac0
// GenericMenu::ShowPipboyPlugin   genericmenu.cpp:256
namespace f4m_140b33ad0 {
extern uint32_t GenericMenu_uiOverrideFlags;

void GenericMenu_ShowGenericMenu(const char*, int, int, uint32_t, int, int64_t, int64_t, bool, uint8_t);

void GenericMenu_ShowPipboyPlugin()
{
    GenericMenu_ShowGenericMenu("remoteaccess", 0, 0, 1, 0, 0, 0, true, 0);
    GenericMenu_uiOverrideFlags = 0x1300;
}
}   // namespace f4m_140b33ad0

// @f4 0x140b33b10
// GenericMenu::ShowPipboyBootSequence   genericmenu.cpp:262
namespace f4m_140b33b20 {
extern const char DAT_142c4bb83[];

void GenericMenu_ShowGenericMenu(const char*, void*, const char*, uint32_t, int, int64_t, const char*, bool, bool);
void* BSFixedString_QString();

void GenericMenu_ShowPipboyBootSequence()
{
    GenericMenu_ShowGenericMenu("pipboybootsequence", BSFixedString_QString(), DAT_142c4bb83, 1, 0, 0, "PipboyOpeningSequenceMenu", true, true);
}
}   // namespace f4m_140b33b20

// @f4 0x140b33b60
// GenericMenu::ProcessConsoleLog   genericmenu.cpp:270
namespace f4m_140b33b70 {
extern void* DAT_1458d0ac8;

void* InterfaceStrings_QGenericMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

void GenericMenu_ProcessConsoleLog()
{
    void* value = DAT_1458d0ac8;
    UIMessageQueue_AddMessage(value, InterfaceStrings_QGenericMenu(), 0);
}
}   // namespace f4m_140b33b70

// @f4 0x140b33b90
// GenericMenu::ExecuteCommand   genericmenu.cpp:186
namespace f4m_140b33ba0 {
extern "C" void Script_ctor(void* self);
extern "C" void TESForm_SetTemporary(void* self);
extern "C" void Script_SetText(void* self, void* arg);
extern "C" void Script_CompileAndRun(void* self, void* a, uint32_t b, void* c);
extern "C" void Script_dtor(void* self);
extern "C" void* GenericMenu_pScopeQuest;
extern "C" void* GenericMenu_spPickRef;

struct Cls_140b33ba0 {
    uint8_t unk00[0xe0];
    void* unk_e0;
};

extern "C" void GenericMenu_ExecuteCommand(Cls_140b33ba0* self, void* arg)
{
    uint8_t buf[0x78];
    Script_ctor(buf);
    TESForm_SetTemporary(buf);
    Script_SetText(buf, arg);
    void* rax = GenericMenu_pScopeQuest;
    void* r9 = GenericMenu_spPickRef;
    void* rdx = self->unk_e0;
    *reinterpret_cast<void**>(buf + 0x58) = rax;
    Script_CompileAndRun(buf, rdx, 1, r9);
    Script_dtor(buf);
}
}   // namespace f4m_140b33ba0

// @f4 0x140b33c10
// PipboyOpeningSequenceMenu::~PipboyOpeningSequenceMenu   genericmenu.cpp:281
namespace f4m_140b33c20 {
extern "C" void* DAT_142d1d1d8;
extern "C" void* DAT_142d1d288;
extern "C" char TES_bLoadingMenuOpen;
extern "C" void* DAT_1458d0ac8;
extern "C" void* InterfaceStrings_QPipboyMenu();
extern "C" void UIMessageQueue_AddMessage(void* a, void* b, int c);
extern "C" void GenericMenu_dtor(void* self);

struct PipboyOpeningSequenceMenu_140b33c20 {
    void* vtable;
    uint64_t unk08;
    void* vtable10;
};

extern "C" void PipboyOpeningSequenceMenu_dtor(PipboyOpeningSequenceMenu_140b33c20* self)
{
    self->vtable = &DAT_142d1d1d8;
    self->vtable10 = &DAT_142d1d288;
    if (TES_bLoadingMenuOpen == 0) {
        void* rbx = DAT_1458d0ac8;
        void* rax = InterfaceStrings_QPipboyMenu();
        UIMessageQueue_AddMessage(rbx, rax, 1);
    }
    GenericMenu_dtor(self);
}
}   // namespace f4m_140b33c20

// @f4 0x140b33d00
// <lambda_57425a1d79b79913162aff57eaf93f4f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b33d10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_57425a1d_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b33d10

// @f4 0x140b33d80
// <lambda_2dbc8b53b32e114d09120d838a1dab16>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b33d90 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_2dbc8b53_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1458d0800->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b33d90

// @f4 0x140b33e00
// <lambda_30b4cc8072e6d698c995999039d92a15>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b33e10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_30b4cc80_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1458cf070->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b33e10

// @f4 0x140b33e80
// <lambda_7485ae99b5a5a9a453fc4136f4e53f6d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b33e90 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_4(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_7485ae99_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_4(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b33e90

// @f4 0x140b33f00
// <lambda_0ed49d34cb9618046018796d6cf10036>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b33f10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_5(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_0ed49d34_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_5(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b33f10

// @f4 0x140b33f70
// <lambda_656d89e106561daedfc8a7efa3d05c10>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b33f80 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b33f80 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b33f80 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b33f80* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140b33f80* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_656d89e1_op_call(void* context, Entry140b33f80** item)
{
    EntryManager140b33f80* manager = DAT_1458cd0a0;
    Entry140b33f80* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b33f80

// @f4 0x140b33fc0
// <lambda_656d89e106561daedfc8a7efa3d05c10>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b33fd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_656d89e1(ManagedObject* const& object)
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
}   // namespace f4m_140b33fd0

// @f4 0x140b34020
// <lambda_f831fef25b64df7febbc752e23998a72>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b34030 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_f831fef2_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140b34030

// @f4 0x140b34040
// <lambda_f831fef25b64df7febbc752e23998a72>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b34050 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_f831fef2(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140b34050

// @f4 0x140b34070
// <lambda_afc4d2495423f4f730213126a1fe0e11>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b34080 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_afc4d249_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140b34080

// @f4 0x140b34090
// <lambda_afc4d2495423f4f730213126a1fe0e11>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b340a0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void BSResource_EntryDB_Force_2(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_afc4d249(EventSink* sink)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140b340a0

// @f4 0x140b340e0
// <lambda_ab8470f83ad79b4411ae8c2c8b75aadf>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b340f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ab8470f8_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b340f0

// @f4 0x140b34130
// <lambda_ab8470f83ad79b4411ae8c2c8b75aadf>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b34140 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ab8470f8(ManagedObject* const& object)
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
}   // namespace f4m_140b34140

// @f4 0x140b341b0
// <lambda_1f5b64dd72ecdfe74bd0421ec82854a9>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b341c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_1f5b64dd_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b341c0

// @f4 0x140b341d0
// <lambda_1f5b64dd72ecdfe74bd0421ec82854a9>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b341e0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force_3(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_1f5b64dd(EventSink* sink)
{
    BSResource_EntryDB_Force_3(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b341e0

// @f4 0x140b34200
// TMenuFactory<GenericMenu,&g_pGenericMenuNameA>::TMenuFactory<GenericMenu,&g_pGenericMenuNameA>   tmenufactory.h:39
namespace f4m_140b34210 {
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

// Registers the GenericMenu creator with the UI, creating the UI on first use.  src: STRING "GenericMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "GenericMenu", TMenuFactory_CreateMenu, argument);
    return registration;
}
}   // namespace f4m_140b34210

// @f4 0x140b34260
// TMenuFactory<PipboyOpeningSequenceMenu,&g_pPipboyOpeningSequenceMenuNameA>::TMenuFactory<PipboyOpeningSequenceMenu,&g_pPipboyOpeningSequenceMenuNameA>   tmenufactory.h:39
namespace f4m_140b34270 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_CreateMenu_2(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the PipboyOpeningSequenceMenu creator with the UI, creating the UI on first use.  src: STRING "PipboyOpeningSequenceMenu"
Registration* TMenuFactory_ctor_2(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "PipboyOpeningSequenceMenu", TMenuFactory_CreateMenu_2, argument);
    return registration;
}
}   // namespace f4m_140b34270

// @f4 0x140b342c0
// PipboyOpeningSequenceMenu::PipboyOpeningSequenceMenu   genericmenu.h:75
namespace f4m_140b342d0 {
struct PipboyOpeningSequenceMenu
{
    const void* menuDispatch;
    void* referenceState;
    const void* eventDispatch;
};

extern const char DAT_142d1d1d8;
extern const char DAT_142d1d288;
PipboyOpeningSequenceMenu* GenericMenu_ctor(PipboyOpeningSequenceMenu* menu);

PipboyOpeningSequenceMenu* PipboyOpeningSequenceMenu_ctor(PipboyOpeningSequenceMenu* menu)
{
    GenericMenu_ctor(menu);
    menu->menuDispatch = &DAT_142d1d1d8;
    menu->eventDispatch = &DAT_142d1d288;
    return menu;
}
}   // namespace f4m_140b342d0

// @f4 0x140b34320
// GenericMenu::`scalar deleting destructor'
namespace f4m_140b34330 {
extern "C" void GenericMenu_dtor(void *obj);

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
    void *GenericMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::GenericMenu_scalar_deleting_destructor(unsigned int flag)
{
    GenericMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_140b34330

// @f4 0x140b34360
// PipboyOpeningSequenceMenu::`scalar deleting destructor'
namespace f4m_140b34370 {
class BSFixedString;

const BSFixedString& InterfaceStrings_QPipboyMenu();  // static "PipboyMenu" name

class UIMessageQueue
{
public:
    void UIMessageQueue_AddMessage(const BSFixedString& menu, uint32_t type);
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* memory);
};

extern UIMessageQueue* DAT_1458d0ac8;
extern bool TES_bLoadingMenuOpen;
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern const void* DAT_142d1d1d8[];
extern const void* DAT_142d1d288[];

struct PipboyOpeningSequenceMenu;

void GenericMenu_dtor(PipboyOpeningSequenceMenu* menu);  // ~GenericMenu

struct PipboyOpeningSequenceMenu
{
    const void* const* vtable;           // 00
    uint64_t unk08;                      // 08
    const void* const* inputUserVtable;  // 10

    PipboyOpeningSequenceMenu* PipboyOpeningSequenceMenu_scalar_deleting_destructor(uint32_t flags);
};

// Scalar deleting destructor: queues a message for the Pipboy menu unless the flag is set, runs the GenericMenu
// destructor and frees the menu through the heap when asked to.
PipboyOpeningSequenceMenu* PipboyOpeningSequenceMenu::PipboyOpeningSequenceMenu_scalar_deleting_destructor(uint32_t flags)
{
    vtable = DAT_142d1d1d8;
    inputUserVtable = DAT_142d1d288;
    if (!TES_bLoadingMenuOpen) {
        UIMessageQueue* queue = DAT_1458d0ac8;
        queue->UIMessageQueue_AddMessage(InterfaceStrings_QPipboyMenu(), 1);
    }
    GenericMenu_dtor(this);
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace f4m_140b34370

// @f4 0x140b343f0
// ScriptCompiler::`scalar deleting destructor'
namespace f4m_140b34400 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void ScriptCompiler_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ScriptCompiler_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ScriptCompiler_dtor(apArg1, apArg2);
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
}   // namespace f4m_140b34400

// @f4 0x140b344f0
// TMenuFactory<PipboyOpeningSequenceMenu,&g_pPipboyOpeningSequenceMenuNameA>::CreateMenu   tmenufactory.h:49
namespace f4m_140b34500 {
extern __declspec(thread) uint32_t etMemContextS; // per-thread memory context id

// The global UI memory heap.
class UIMemoryHeap {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, size_t align);
};

extern UIMemoryHeap* Scaleform_Memory_pGlobalHeap;

// Sets the thread's current memory context for the lifetime of the scope.
struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
    uint32_t saved;
};

class UIMessage;
struct PipboyOpeningSequenceMenu {
    const void* vtable;
    uint64_t unk08;
    const void* inputVtable;
};

extern const void* const DAT_142d1d1d8; // PipboyOpeningSequenceMenu vtable
extern const void* const DAT_142d1d288; // its input-handler subobject vtable
void GenericMenu_ctor(PipboyOpeningSequenceMenu* menu, UIMessage* message);

// src: RTTI PipboyOpeningSequenceMenu (menu factory)
PipboyOpeningSequenceMenu* PipboyOpeningSequenceMenu_Create(UIMessage* message) throw()
{
    ScopedMemoryContext context(0x42);
    PipboyOpeningSequenceMenu* menu = (PipboyOpeningSequenceMenu*)Scaleform_Memory_pGlobalHeap->Alloc(0xf0, 0);
    if (menu) {
        GenericMenu_ctor(menu, message);
        menu->vtable = &DAT_142d1d1d8;
        menu->inputVtable = &DAT_142d1d288;
    }
    return menu;
}
}   // namespace f4m_140b34500

// @f4 0x142a83f70
// `dynamic initializer for 'GenericMenu::spPickRef''   genericmenu.cpp:40
namespace f4m_142a83f80 {
void atexit_f(void (*)());
void destroy_spPickRef();

void init_spPickRef()
{
    atexit_f(destroy_spPickRef);
}
}   // namespace f4m_142a83f80

// @f4 0x142a83f80
// `dynamic initializer for 'GenericMenu::strAnim''   genericmenu.cpp:43
namespace f4m_142a83f90 {
struct GlobalObject;
extern GlobalObject GenericMenu_strAnim;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_strAnim();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_strAnim()
{
    BSFixedString_ctor_2(&GenericMenu_strAnim);
    return atexit_f(destroy_strAnim);
}
}   // namespace f4m_142a83f90

// @f4 0x142a83fa0
// `dynamic initializer for 'GenericMenu::strAnimClose''   genericmenu.cpp:44
namespace f4m_142a83fb0 {
struct GlobalObject;
extern GlobalObject GenericMenu_strAnimClose;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_strAnimClose();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_strAnimClose()
{
    BSFixedString_ctor_2(&GenericMenu_strAnimClose);
    return atexit_f(destroy_strAnimClose);
}
}   // namespace f4m_142a83fb0

// @f4 0x142a83fc0
// `dynamic initializer for 'GenericMenu::strPath''   genericmenu.cpp:42
namespace f4m_142a83fd0 {
struct GlobalObject;
extern GlobalObject GenericMenu_strPath;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_strPath();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_strPath()
{
    BSFixedString_ctor_2(&GenericMenu_strPath);
    return atexit_f(destroy_strPath);
}
}   // namespace f4m_142a83fd0

// @f4 0x142a83fe0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a83ff0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a83ff0

// @f4 0x142a84000
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a84010 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a84010

// @f4 0x142a84020
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a84030 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a84030

// @f4 0x142a84030
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a84040 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a84040

// @f4 0x142a84050
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a84060 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a84060

// @f4 0x142a84070
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a84080 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a84080

// @f4 0x142a84090
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a840a0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a840a0

// @f4 0x142a840b0
// `dynamic initializer for 'g_GenericMenuFactory''   genericmenu.cpp:37
namespace f4m_142a840c0 {
extern "C" void* DAT_1458d0898;
extern "C" char DAT_145a66dd0;
extern "C" void* UI_ctor(void* p);
extern "C" void UI_RegisterMenu(void* p, const char* name, void (*fn)(), int flags);
extern "C" void TMenuFactory_CreateMenu();

void init_g_GenericMenuFactory()
{
    void* p = DAT_1458d0898;
    if (!p) {
        p = UI_ctor(&DAT_145a66dd0);
        DAT_1458d0898 = p;
    }
    UI_RegisterMenu(p, "GenericMenu", TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142a840c0

// @f4 0x142a840f0
// `dynamic initializer for 'g_PipboyOpeningSequenceMenuFactory''   genericmenu.cpp:38
namespace f4m_142a84100 {
extern "C" void* DAT_1458d0898;
extern "C" char DAT_145a66dd0;
extern "C" void* UI_ctor(void* p);
extern "C" void UI_RegisterMenu(void* p, const char* name, void (*fn)(), int flags);
extern "C" void TMenuFactory_CreateMenu_2();

void init_g_PipboyOpeningSequenceMenuFactory()
{
    void* p = DAT_1458d0898;
    if (!p) {
        p = UI_ctor(&DAT_145a66dd0);
        DAT_1458d0898 = p;
    }
    UI_RegisterMenu(p, "PipboyOpeningSequenceMenu", TMenuFactory_CreateMenu_2, 0);
}
}   // namespace f4m_142a84100

// @f4 0x142a84130
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a84140 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a67284;
extern float DAT_145a67288;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a67284 = fBS2HkScaleSC_f;
    DAT_145a67288 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a84140

// @f4 0x142a84160
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a84170 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a67274;
extern float DAT_145a67278;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a67274 = fHk2BSScaleSC;
    DAT_145a67278 = fHk2BSScaleSC;
}
}   // namespace f4m_142a84170

// @f4 0x142bcc370
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcc380 {
struct HandleObject
{
    virtual void Destroy(uint32_t flags);
    virtual void ReleaseHandle();
    long referenceState;
};

struct HandleEntry
{
    HandleObject* object;
    uint64_t handleState;
};

static const int32_t handleCount = 0x200000;
extern HandleEntry DAT_1438cd038[handleCount];

void destroy_HandleEntries()
{
    int32_t remaining = handleCount - 1;
    HandleEntry* cursor = DAT_1438cd038 + handleCount;
    do
    {
        HandleObject* object = (--cursor)->object;
        if (object && ((_InterlockedExchangeAdd(&object->referenceState, -1) - 1) & 0x3ff) == 0)
            object->ReleaseHandle();
    }
    while (--remaining >= 0);
}
}   // namespace f4m_142bcc380

// @f4 0x142bcc420
// `dynamic atexit destructor for 'GenericMenu::spPickRef''
namespace f4m_142bcc430 {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class ReferenceObject : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<ReferenceObject> GenericMenu_spPickRef;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void destroy_spPickRef()
{
    GenericMenu_spPickRef.~NiPointer<ReferenceObject>();
}
}   // namespace f4m_142bcc430

// @f4 0x142bcc450
// `dynamic atexit destructor for 'GenericMenu::strAnim''
namespace f4m_142bcc460 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GenericMenu_strAnim;
void BSFixedString_dtor(void *object);

void destroy_strAnim() { BSFixedString_dtor(&GenericMenu_strAnim); }
}   // namespace f4m_142bcc460

// @f4 0x142bcc460
// `dynamic atexit destructor for 'GenericMenu::strAnimClose''
namespace f4m_142bcc470 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GenericMenu_strAnimClose;
void BSFixedString_dtor(void *object);

void destroy_strAnimClose() { BSFixedString_dtor(&GenericMenu_strAnimClose); }
}   // namespace f4m_142bcc470

// @f4 0x142bcc470
// `dynamic atexit destructor for 'GenericMenu::strPath''
namespace f4m_142bcc480 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GenericMenu_strPath;
void BSFixedString_dtor(void *object);

void destroy_strPath() { BSFixedString_dtor(&GenericMenu_strPath); }
}   // namespace f4m_142bcc480
