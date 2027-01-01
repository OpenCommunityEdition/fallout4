#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <string.h>
#include "BSScrapArray.h"
#include <new>
#include <cstdint>
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <wchar.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140bcafe0
// TerminalMenu::SwapMovies   terminalmenu.cpp:2815
namespace f4m_140bcaff0 {
extern "C" void* Interface3D_Renderer_GetByName(void* member);
extern "C" void Interface3D_Renderer_SetViewport(void* found, void* job, void* data);

// A constant two-float value passed to the callback.  src: reasoned name
extern "C" uint8_t TerminalMenuUtils_RenderArea[];

// The job object whose virtual slot 9 is toggled.  src: reasoned name
class Job {
public:
    virtual void unknown00();  // 0x00
    virtual void unknown08();  // 0x08
    virtual void unknown10();  // 0x10
    virtual void unknown18();  // 0x18
    virtual void unknown20();  // 0x20
    virtual void unknown28();  // 0x28
    virtual void unknown30();  // 0x30
    virtual void unknown38();  // 0x38
    virtual void unknown40();  // 0x40
    virtual void SetFlag(bool enabled);  // 0x48
};

// The owner carrying the lookup member at 0x48.  src: reasoned name
struct JobOwner {
    char pad00[0x48];
    char lookup[1];  // 0x48
};

// Toggles both jobs around the owner lookup, feeding the found entry to the callback.  src: reasoned name
void JobOwner_Sync(JobOwner* self, Job* job, Job* other)
{
    job->SetFlag(true);

    void* found = Interface3D_Renderer_GetByName(self->lookup);
    if (found != NULL)
        Interface3D_Renderer_SetViewport(found, job, TerminalMenuUtils_RenderArea);

    other->SetFlag(false);
}
}   // namespace f4m_140bcaff0

// @f4 0x140bcb180
// TerminalMenuButtons::MapCodeObjectFunctions   terminalmenu.cpp:2850
namespace f4m_140bcb190 {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void TerminalMenuButtons_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "BackLevel", 0xa);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "HolotapeActivate", 0xd);
}
}   // namespace f4m_140bcb190

// @f4 0x140bcb520
// TerminalMenuUtils::GetTopLevel   terminalmenu.cpp:219
namespace f4m_140bcb530 {
struct Player140bcb530 {
    char pad000[0xe0];
    void* current;   // e0
};

struct Manager140bcb530 {
    char pad000[0xa40];
    void* handler;   // a40
};

extern Player140bcb530* TerminalMenuUtils_spTerminalRef;
extern void* TerminalMenuUtils_pDefaultTerminalObj;
extern Manager140bcb530* pPlayer;
void* BGSNote_GetNoteTerminal(void* handler);

void* TerminalMenuUtils_GetTopLevel()
{
    if (TerminalMenuUtils_spTerminalRef)
        return TerminalMenuUtils_spTerminalRef->current;
    void* v = TerminalMenuUtils_pDefaultTerminalObj;
    if (v)
        return v;
    void* h = pPlayer->handler;
    if (h)
        return BGSNote_GetNoteTerminal(h);
    return 0;
}
}   // namespace f4m_140bcb530

// @f4 0x140bcb6f0
// TerminalMenuUtils::GetPasswordLength   terminalmenu.cpp:286
namespace f4m_140bcb700 {
// Returns the game setting object.  src: traced callee
extern "C" uint32_t BGSTerminal_GetHackDifficultyLockLevel(void* pFirst, void* pSecond);

// Clamps the slot index.  src: symbol (?GetClampedSlot@@YAII_N@Z)
uint32_t GetClampedSlot(uint32_t uSlot, bool bFlag);

// The first global object.  src: data in the executable
extern "C" void* TerminalMenuUtils_pTerminalObj;
// The second global object.  src: data in the executable
extern "C" void* TerminalMenuUtils_spTerminalRef;

// The object holding the flag word.  src: reasoned name
struct FlagObject {
    uint8_t m_pad00[0x14];
    volatile uint32_t m_uFlags14;   // +0x14
};

// Returns the clamped slot for the current setting.  src: reasoned name
//
// The flag word is volatile, so it keeps the game's 32-bit `mov ebx, [rdx+0x14]`
// plus byte-wide `and bl, 1` instead of cl's narrowed `movzx ebx, byte [...]`.
// Both globals are hoisted into locals first so the loads stay in the game's
// order (rdx, then rcx, then ebx).
uint32_t TerminalMenuUtils_GetPasswordLength()
{
    void* pFirst = TerminalMenuUtils_pTerminalObj;
    void* pSecond = TerminalMenuUtils_spTerminalRef;

    FlagObject* pObject = (FlagObject*)pSecond;
    bool bFlag = (pObject->m_uFlags14 & 1) != 0;

    uint32_t uSlot = BGSTerminal_GetHackDifficultyLockLevel(pFirst, pSecond);

    return GetClampedSlot(uSlot, bFlag);
}
}   // namespace f4m_140bcb700

// @f4 0x140bcb9e0
// TerminalMenuUtils::GetCurrentHolotape   terminalmenu.cpp:337
namespace f4m_140bcb9f0 {
void TerminalMenuUtils_GetCurrentHolotape(uint32_t* first, uint32_t* second, uint8_t* third);

// Calls the worker with three scratch values, the first zeroed.
void TerminalMenuUtils_GetCurrentHolotape_2()
{
    uint32_t first = 0;
    uint32_t second;
    uint8_t third;
    TerminalMenuUtils_GetCurrentHolotape(&first, &second, &third);
}
}   // namespace f4m_140bcb9f0

// @f4 0x140bcba10
// TerminalMenuUtils::HasHolotapeSlot   terminalmenu.cpp:346
namespace f4m_140bcba20 {
// src: PC_PDB_2019 0x140bcba20 (declaration types; members are read and written at byte offsets)

class TESObjectCONT;

class TESBoundObject140bcba20 {
public:
    uint8_t unk00[0x10];
};

class TESFurniture : public TESBoundObject140bcba20 {
public:
    TESObjectCONT* GetContainer() const;
};

class TESObjectREFR140bcba20 {
public:
    uint8_t unk00[0xe0];
    TESBoundObject140bcba20* objectReference;  // E0: base object

    TESBoundObject140bcba20* GetObjectReference() const { return objectReference; }
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

extern NiPointer<TESObjectREFR140bcba20> TerminalMenuUtils_spTerminalRef;  // the terminal reference

namespace TerminalMenuUtils {
    bool HasHolotapeSlot();
}

bool TerminalMenuUtils::HasHolotapeSlot()
{
    return TerminalMenuUtils_spTerminalRef && static_cast<const TESFurniture*>(TerminalMenuUtils_spTerminalRef->GetObjectReference())->GetContainer();
}
}   // namespace f4m_140bcba20

// @f4 0x140bcbab0
// TerminalMenuUtils::StopHolotapeMovie   terminalmenu.cpp:359
namespace f4m_140bcbac0 {
extern "C" void* TerminalMenuUtils_pHolotapeMovie;
extern "C" void* DAT_1458d0ac8;
extern "C" void* InterfaceStrings_QTerminalMenu();
extern "C" void UIMessageQueue_AddMessage(void* self, void* arg, int flag);

extern "C" void TerminalMenuUtils_StopHolotapeMovie(void* param)
{
    if (TerminalMenuUtils_pHolotapeMovie == param) {
        void* rbx = DAT_1458d0ac8;
        void* rax = InterfaceStrings_QTerminalMenu();
        UIMessageQueue_AddMessage(rbx, rax, 1);
    }
}
}   // namespace f4m_140bcbac0

// @f4 0x140bcdf00
// HackingGame::GetColNum   terminalmenu.cpp:1270
namespace f4m_140bcdf10 {
extern float DAT_142d27274;
extern float DAT_142c49180;

int HackingGame_GetColNum(uint32_t value)
{
    if (value < 0x180)
    {
        float scaled = static_cast<float>(value);
        scaled = scaled * DAT_142d27274;
        scaled = scaled * DAT_142c49180;
        return static_cast<int64_t>(scaled);
    }
    return -1;
}
}   // namespace f4m_140bcdf10

// @f4 0x140bd0ee0
// HolotapeMenuItemHandler::HolotapeMenuItemHandler   terminalmenu.cpp:86
namespace f4m_140bd0ef0 {
void BGSTerminal_MenuItem_ctor(void* apThis);

void* HolotapeMenuItemHandler_ctor(void* apThis)
{
	BGSTerminal_MenuItem_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140bd0ef0

// @f4 0x140bd0fc0
// HackingGame::WordBucket::WordBucket   terminalmenu.cpp:415
namespace f4m_140bd0fd0 {
struct Task
{
    uint8_t unknown000[0x10];
    uint64_t state;
};

struct Object
{
    void* unknown000;
    Task task;
};

void BSTArrayHeapAllocator_ctor(Task* task);
void BSTArrayBase_ctor(uint64_t* state);

Object* HackingGame_WordBucket_ctor(Object* object, void* source)
{
    Task* task = &object->task;
    object->unknown000 = source;
    BSTArrayHeapAllocator_ctor(task);
    BSTArrayBase_ctor(&task->state);
    return object;
}
}   // namespace f4m_140bd0fd0

// @f4 0x140bd1020
// HackingGame::WordMapping::WordMapping   terminalmenu.cpp:405
namespace f4m_140bd1030 {
struct FixedString
{
    const void* entry;
};

struct NamedEntry
{
    FixedString name;
    uint32_t index;
    bool initialized;
};

FixedString* BSFixedStringCS_ctor(FixedString* destination, const FixedString& source);

NamedEntry* HackingGame_WordMapping_ctor_2(NamedEntry* entry, const FixedString& name, uint32_t index)
{
    BSFixedStringCS_ctor(&entry->name, name);
    entry->index = index;
    entry->initialized = false;
    return entry;
}
}   // namespace f4m_140bd1030

// @f4 0x140bd1780
// TerminalMenuUtils::HolotapeSelectionCallback::operator()   terminalmenu.cpp:381
namespace f4m_140bd1790 {
// TerminalMenuUtils::HolotapeSelectionCallback is the terminal's holotape list callback.
// src: RTTI (class and vtable); the method name is reasoned from what the callback does.
namespace TerminalMenuUtils {

class HolotapeSelectionCallback {
public:
    // Reports the holotape chosen at `index` from the menu's selection table.
    void HandleHolotapeSelection(signed char index);

    uint32_t unk00[4];      // 0x00
    int32_t* selections;    // 0x10
    uint32_t unk18[2];      // 0x18
    uint32_t count;         // 0x20
};

}

// Returns the terminal menu that holotape selection messages are sent to.
void* InterfaceStrings_QTerminalMenu();

// Queues one UI message of the given type, carrying one integer value.
void BSUIMessageData_SendUIMessage(void* target, uint32_t type, int32_t value);

void TerminalMenuUtils::HolotapeSelectionCallback::HandleHolotapeSelection(signed char index)
{
    uint32_t slot = (uint32_t)index;
    if (slot >= this->count)
        return;
    int32_t* selections = this->selections;
    BSUIMessageData_SendUIMessage(InterfaceStrings_QTerminalMenu(), 6, selections[slot]);
}
}   // namespace f4m_140bd1790

// @f4 0x140bd17d0
// TerminalRunResultsCallback::operator()   terminalmenu.cpp:153
namespace f4m_140bd17e0 {
void TerminalRunResultsCallback_Run();
extern char* DAT_145b5b6d8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void TerminalRunResultsCallback_op_call(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x18));
    if (value1 != 0) {
        char* value2 = DAT_145b5b6d8;
        if (value2 < value1) {
            TerminalRunResultsCallback_Run();
        }
        return;
    }
    TerminalRunResultsCallback_Run();
}
}   // namespace f4m_140bd17e0

// @f4 0x140bd1bc0
// TerminalRunResultsCallback::`scalar deleting destructor'
namespace f4m_140bd1bd0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class TerminalRunResultsCallback;

void REFREventCallbacks_IEventCallback_dtor(TerminalRunResultsCallback* object);  // TerminalRunResultsCallback's destructor

// src: RTTI (slot 0 of TerminalRunResultsCallback's vtable, .?AVTerminalRunResultsCallback@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TerminalRunResultsCallback* object, unsigned int flags)
{
    REFREventCallbacks_IEventCallback_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140bd1bd0

// @f4 0x140bd2b40
// HackingGame::GetNumCharsPerColumn   terminalmenu.cpp:476
namespace f4m_140bd2b50 {
// src: reasoned — constant 0xc0
int HackingGame_GetNumCharsPerColumn()
{
    return 0xc0;
}
}   // namespace f4m_140bd2b50

// @f4 0x140bd2b50
// HackingGame::GetNumSelectableChars   terminalmenu.cpp:477
namespace f4m_140bd2b60 {
// Returns the fixed size 0x180.
int HackingGame_GetNumSelectableChars()
{
    return 0x180;
}
}   // namespace f4m_140bd2b60

// @f4 0x140bd2b90
// HackingGame::GetStarted   terminalmenu.cpp:469
namespace f4m_140bd2ba0 {
struct Flags_140bd2ba0
{
    uint8_t enabled : 1; // bit 0
};

extern Flags_140bd2ba0 HackingGame_ucFlags;

// Returns the global enabled bit.
uint32_t HackingGame_GetStarted()
{
    return HackingGame_ucFlags.enabled;
}
}   // namespace f4m_140bd2ba0

// @f4 0x140bd2ba0
// TerminalRunResultsCallback::GetType   terminalmenu.cpp:161
namespace f4m_140bd2bb0 {
extern char TerminalRunResultsCallback_sCallbackTypeC;

class BGSProcedureRangeExecState
{
public:
    const void* TerminalRunResultsCallback_GetType() const;
};

const void* BGSProcedureRangeExecState::TerminalRunResultsCallback_GetType() const
{
    return &TerminalRunResultsCallback_sCallbackTypeC;
}
}   // namespace f4m_140bd2bb0

// @f4 0x140bd2ce0
// TerminalRunResultsCallback::Load   terminalmenu.cpp:166
namespace f4m_140bd2cf0 {
void REFREventCallbacks_IEventCallback_Load(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void TerminalRunResultsCallback_Load(char* arg0)
{
    *reinterpret_cast<uint32_t*>((arg0 + 0x10)) = 0xFFFFFFFF;
    *reinterpret_cast<char**>((arg0 + 0x18)) = 0;
    REFREventCallbacks_IEventCallback_Load(arg0);
}
}   // namespace f4m_140bd2cf0

// @f4 0x140bd2d30
// TerminalRunResultsCallback::QActive   terminalmenu.cpp:136
namespace f4m_140bd2d40 {
// src: reasoned name
struct Slot {
    char unknown000[0x10];
    uint32_t count;
    uint32_t unknown014;
    void* data;

    bool TerminalRunResultsCallback_QActive();
};

// True when there is data and fewer than 8 entries.
bool Slot::TerminalRunResultsCallback_QActive()
{
    return data != 0 && count < 8;
}
}   // namespace f4m_140bd2d40

// @f4 0x140bd2d80
// TerminalRunResultsCallback::QExpired   terminalmenu.cpp:137
namespace f4m_140bd2d90 {
extern uint64_t DAT_145b5b6d8; // the current stamp

// Reasoned: whether the stamp at 0x18 is set and not after the current one.
struct FUN_140bd2d90_Object
{
    bool TerminalRunResultsCallback_QExpired() const;

    uint8_t  unk00[0x18];
    uint64_t stamp; // 0x18
};

bool FUN_140bd2d90_Object::TerminalRunResultsCallback_QExpired() const
{
    if (stamp && DAT_145b5b6d8 >= stamp)
        return true;
    return false;
}
}   // namespace f4m_140bd2d90

// @f4 0x140bd2da0
// HackingGame::WordBucket::QGroupID   terminalmenu.cpp:418
namespace f4m_140bd2db0 {
// Returns the pointer the object keeps in its first field.
void *HackingGame_WordBucket_QGroupID(void **object)
{
    return *object;
}
}   // namespace f4m_140bd2db0

// @f4 0x140bd2ee0
// HackingGame::WordBucket::QWord   terminalmenu.cpp:420
namespace f4m_140bd2ef0 {
struct Object_140bd2ef0
{
    uint64_t* HackingGame_WordBucket_QWord(uint32_t index) const;

    uint8_t unk00[0x8];
    uint64_t* items; // 0x08
};

// The address of the item at the index.
uint64_t* Object_140bd2ef0::HackingGame_WordBucket_QWord(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_140bd2ef0

// @f4 0x140bd2ef0
// HackingGame::WordBucket::QWordCount   terminalmenu.cpp:419
namespace f4m_140bd2f00 {
struct UnkObject_140bd2f00
{
    __int64 unk00;
    __int64 unk08;
    __int64 unk10;
    int unk18;
};

int HackingGame_WordBucket_QWordCount(UnkObject_140bd2f00* self)
{
    return self->unk18;
}
}   // namespace f4m_140bd2f00

// @f4 0x140bd3160
// TerminalRunResultsCallback::Run   terminalmenu.cpp:145
namespace f4m_140bd3170 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
};

extern char TerminalRunResultsCallback_RunCallbackCS[];
extern char TerminalRunResultsCallback_sCallbackTypeC[];
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
unsigned __int64 InterfaceStrings_QTerminalMenu();
void BSUIMessageData_SendUIStringUIntMessage(unsigned __int64, unsigned int, void*, unsigned int);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

void TerminalRunResultsCallback_Run(Object* apThis)
{
	EnterCriticalSection(TerminalRunResultsCallback_RunCallbackCS);
	if (apThis->u18)
	{
	unsigned int v0 = apThis->u10;
	if (v0 < 8)
	{
	unsigned __int64 r1 = InterfaceStrings_QTerminalMenu();
	BSUIMessageData_SendUIStringUIntMessage(r1, 6, TerminalRunResultsCallback_sCallbackTypeC, v0);
	}
	}
	apThis->u10 = 0xffffffff;
	apThis->u18 = 0;
	LeaveCriticalSection(TerminalRunResultsCallback_RunCallbackCS);
}
}   // namespace f4m_140bd3170

// @f4 0x140bd31d0
// TerminalRunResultsCallback::Save   terminalmenu.cpp:142
namespace f4m_140bd31e0 {
void REFREventCallbacks_IEventCallback_Save();

void TerminalRunResultsCallback_Save(void)
{
    REFREventCallbacks_IEventCallback_Save();
    return;
}
}   // namespace f4m_140bd31e0
