#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <string.h>
#include <type_traits>
#include "TESObjectREFR.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include <new>
#include <stdarg.h>
#include <xmmintrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x14125a670
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14125a680 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14125a680

// @f4 0x14125a6c0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14125a6d0 {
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
}   // namespace f4m_14125a6d0

// @f4 0x14125b360
// Console::MapCodeObjectFunctions   console.cpp:744
namespace f4m_14125b370 {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void Console_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "executeCommand", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "onHideComplete", 1);
}
}   // namespace f4m_14125b370

// @f4 0x14125bb20
// Console::SetTargetREFR   console.cpp:1694
namespace f4m_14125bb30 {
struct MemoryManager;
struct MessageQueue;
struct FixedString;

struct ConsoleMessage
{
    typedef void (*Delete)(ConsoleMessage*, uint32_t);

    const void* dispatch;
    const char* menuName;
    uint32_t messageType;
    uint32_t messageFlags;
    uint32_t action;
    const char* commandText;
    uint32_t commandId;
    void* commandContext;

    ConsoleMessage* Initialize();
    void Destroy();
};

extern const void* const DAT_142c9c148[];
extern MessageQueue* DAT_1458d0ac8;
extern bool Console_bCreated;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern __declspec(thread) int32_t etMemContextS;

const FixedString* InterfaceStrings_QConsole();
void UIMessageQueue_AddMessage(MessageQueue* queue, const FixedString* menu, uint32_t type);
void UIMessageQueue_AddMessage_2(MessageQueue* queue, const FixedString* menu, uint32_t type,
                   ConsoleMessage** message);
void UIMessage_ctor(ConsoleMessage* message);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline ConsoleMessage* ConsoleMessage::Initialize()
{
    UIMessage_ctor(this);
    action = 5;
    dispatch = DAT_142c9c148;
    commandText = 0;
    commandId = 0;
    commandContext = 0;
    return this;
}

inline void ConsoleMessage::Destroy()
{
    static_cast<const Delete*>(dispatch)[0](this, 1);
}

inline void* AllocateMessage(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t replacement)
    {
        previous = etMemContextS;
        etMemContextS = replacement;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

void Console_SetTargetREFR(const uint32_t* commandId)
{
    AllocationContextScope scope;
    const bool initialized = Console_bCreated;
    scope.Enter(0x42);

    if (!initialized)
    {
        MessageQueue* queue = DAT_1458d0ac8;
        UIMessageQueue_AddMessage(queue, InterfaceStrings_QConsole(), 1);
        queue = DAT_1458d0ac8;
        UIMessageQueue_AddMessage(queue, InterfaceStrings_QConsole(), 3);
        Console_bCreated = true;
    }

    ConsoleMessage* storage = static_cast<ConsoleMessage*>(AllocateMessage(sizeof(ConsoleMessage)));
    ConsoleMessage* command = storage ? storage->Initialize() : 0;
    command->action = 1;
    const uint32_t id = *commandId;
    ConsoleMessage* message = command;
    command->commandId = id;
    MessageQueue* queue = DAT_1458d0ac8;
    UIMessageQueue_AddMessage_2(queue, InterfaceStrings_QConsole(), 0, &message);
    if (message)
        message->Destroy();

    scope.Leave();
}
}   // namespace f4m_14125bb30

// @f4 0x14125bc70
// Console::SetScopeQuest   console.cpp:1708
namespace f4m_14125bc80 {
extern void* Console_pScopeQuest;

void Console_SetScopeQuest(void* rcx)
{
    Console_pScopeQuest = rcx;
}
}   // namespace f4m_14125bc80

// @f4 0x14125bc80
// Console::PickNextRef   console.cpp:1716
namespace f4m_14125bc90 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

// src: PC_PDB_2019 (BSPointerHandle<T, Handle>: the untyped handle as its base)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        this->uiBits = arHandle.uiBits;
        return *this;
    }
};

class TESObjectREFR;

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// The test the pick list's clean-up applies to each handle (a lambda in the game; it holds no state).
struct PickRefNotActorTest
{
    PickRefNotActorTest() {}
};

// RemoveAllEqual<BSPointerHandle<TESObjectREFR>, lambda, BSTArrayHeapAllocator, int>: removes the handles whose test result equals the value
void RemoveAllEqual_f(BSTArray<BSPointerHandle<TESObjectREFR> >& arArray, const int& aiValue, const PickRefNotActorTest& arTest) throw();

extern BSTArray<BSPointerHandle<TESObjectREFR> > Console_ConsolePickRefs;   // the references the console can pick
extern BSPointerHandle<TESObjectREFR> Console_hPickRef;               // the currently picked reference

// src: PC_PDB_2019 (Console)
class Console
{
public:
    static void CalculateConsolePickRefs() throw();
    static void SetTargetREFR(BSPointerHandle<TESObjectREFR> ahRef) throw();
    static BSPointerHandle<TESObjectREFR> PickNextRef(bool abActorsOnly);
};

// Picks the console reference after the current one (wrapping to the first; actors only when asked) and makes it the
// target.
// src: PC_PDB_2019 0x14125bc90
BSPointerHandle<TESObjectREFR> Console::PickNextRef(bool abActorsOnly)
{
    CalculateConsolePickRefs();
    unsigned int uiNext = 0;
    if (abActorsOnly)
        RemoveAllEqual_f(Console_ConsolePickRefs, 0, PickRefNotActorTest());
    const unsigned int uiSize = Console_ConsolePickRefs.size;
    BSPointerHandle<TESObjectREFR> hPicked;
    if (uiSize)
    {
        const BSPointerHandle<TESObjectREFR>* pHandles = static_cast<const BSPointerHandle<TESObjectREFR>*>(Console_ConsolePickRefs.data);
        unsigned int uiCurrent = (unsigned int)-1;
        for (unsigned int i = 0; i < uiSize && uiCurrent == (unsigned int)-1; ++i)
        {
            if (pHandles[i].uiBits == Console_hPickRef.uiBits)
                uiCurrent = i;
        }
        if (uiCurrent < uiSize - 1)
            uiNext = uiCurrent + 1;
        hPicked = pHandles[uiNext];
        SetTargetREFR(hPicked);
    }
    return hPicked;
}
}   // namespace f4m_14125bc90

// @f4 0x14125bdd0
// Console::CreateConsoleMenu   console.cpp:1750
namespace f4m_14125bde0 {
extern "C" void* DAT_1458d0ac8;
extern "C" uint8_t Console_bCreated;
extern "C" void* InterfaceStrings_QConsole();
extern "C" void UIMessageQueue_AddMessage(void* a, void* b, uint32_t c);

extern "C" void Console_CreateConsoleMenu()
{
    if (Console_bCreated != 0) {
        return;
    }
    void* rbx = DAT_1458d0ac8;
    void* rax = InterfaceStrings_QConsole();
    UIMessageQueue_AddMessage(rbx, rax, 1);
    rbx = DAT_1458d0ac8;
    rax = InterfaceStrings_QConsole();
    UIMessageQueue_AddMessage(rbx, rax, 3);
    Console_bCreated = 1;
}
}   // namespace f4m_14125bde0

// @f4 0x14125be40
// Console::ToggleOpenConsoleToggles   console.cpp:1766
namespace f4m_14125be50 {
// Does nothing (an empty override or callback).
void Console_ToggleOpenConsoleToggles()
{
}
}   // namespace f4m_14125be50

// @f4 0x14125be50
// Console::InitSDM   console.cpp:698
namespace f4m_14125be60 {
// src: PC_PDB_2019 0x14125be60
extern "C" void ReadConsoleFiles_f(uint32_t unused);
extern "C" void MemoryManager_UpdateInitState(void* buffer, void* fence);
extern "C" void* MemoryManager_Allocate(void* buffer, uint64_t size, uint32_t align, bool zero);
extern "C" void* ScriptCompiler_ctor(void* self);
extern void* DAT_145adb510;
extern void* DAT_145adb520;
extern uint32_t DAT_145adb528;
extern uint32_t DAT_1438cce00;
extern void* DAT_1438cc980;
extern void* Console_pCompiler;
extern uint8_t DAT_142d85bf8[];

void Console_InitSDM()
{
    ReadConsoleFiles_f(0);
    if (!DAT_145adb510) {
        DAT_145adb528 = 0xffffffff;
        DAT_145adb520 = (void*)DAT_142d85bf8;
        DAT_145adb510 = &DAT_145adb520;
    }
    if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* p = MemoryManager_Allocate(&DAT_1438cc980, 1, 0, false);
    Console_pCompiler = p ? ScriptCompiler_ctor(p) : nullptr;
}
}   // namespace f4m_14125be60

// @f4 0x14125bef0
// Console::KillSDM   console.cpp:708
namespace f4m_14125bf00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void ScriptCompiler_dtor(char*);
extern char DAT_142d85bf8[];
extern char* Console_pVMBridge;
extern char* Console_pCompiler;
extern char* DAT_145adb510;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Console_KillSDM()
{
    char* value1 = Console_pVMBridge;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*)>(value1))[3](value1);
    }
    char* value4 = DAT_145adb510;
    if (value4 != 0) {
        *reinterpret_cast<char**>(value4) = DAT_142d85bf8;
        DAT_145adb510 = 0;
    }
    char* value5 = Console_pCompiler;
    if (value5 != 0) {
        ScriptCompiler_dtor(value5);
        int value7 = DAT_1438cce00;
        if (value7 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value5, false);
    }
}
}   // namespace f4m_14125bf00

// @f4 0x14125bf80
// Console::ProcessHotkeyManagerInput   console.cpp:721
namespace f4m_14125bf90 {
extern void* DAT_145a5fa60;
extern void* DAT_145adb510;
void BSInputEventQueue_StartInputProcessing(void*, void*);

void Console_ProcessHotkeyManagerInput()
{
    BSInputEventQueue_StartInputProcessing(DAT_145a5fa60, DAT_145adb510);
}
}   // namespace f4m_14125bf90

// @f4 0x14125bfa0
// Console::GetVMBridge   console.cpp:1812
namespace f4m_14125bfb0 {
extern void* Console_pVMBridge;

void* Console_GetVMBridge()
{
    return Console_pVMBridge;
}
}   // namespace f4m_14125bfb0

// @f4 0x14125d6b0
// <lambda_60711d3ddaca04554e79b2a71cf97846>::operator()   aiprocess.h:1380
namespace f4m_14125d6c0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_60711d3d_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_14125d6c0

// @f4 0x14125d6e0
// <lambda_0b2bd252714c9911be9bb14e82019b7a>::operator()   aiprocess.h:1395
namespace f4m_14125d6f0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_0b2bd252_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_14125d6f0

// @f4 0x14125d700
// `anonymous namespace'::GetNextWord   console.cpp:111
namespace f4m_14125d710 {
bool BSStringUtilities_IsWhitespace(char c);

bool GetNextWord_f(const char** cursor, char* out, const char* delimiters, const char* limit, bool skipSpaces)
{
    while (skipSpaces && BSStringUtilities_IsWhitespace(**cursor))
        ++*cursor;
    const char* found = strpbrk(*cursor, delimiters);
    if (limit && (limit < found || !found))
        found = limit;
    int length;
    if (found)
        length = (int)(found - *cursor);
    else
        length = (int)strlen(*cursor);
    int count = length > 0x3ff ? 0x3ff : (length < 0 ? 0 : length);
    int64_t n = count;
    strncpy_s(out, n + 1, *cursor, n);
    out[n] = 0;
    *cursor = found ? found + 1 : *cursor + n;
    return found || count > 0;
}
}   // namespace f4m_14125d710

// @f4 0x14125d840
// `anonymous namespace'::FindMacro   console.cpp:280
namespace f4m_14125d850 {
struct NamedEntry
{
    const char* name;
    std::aligned_storage<0x28, 8>::type entryData;

    const char* Name() const
    {
        return name ? name : "";
    }
};

extern NamedEntry* DAT_145adb450;
extern uint32_t DAT_145adb460;

uint32_t FindMacro_f(const char* name)
{
    uint32_t found = UINT32_MAX;
    const uint32_t count = DAT_145adb460;
    for (uint32_t index = 0; index < count && found == UINT32_MAX; ++index)
    {
        if (_stricmp(DAT_145adb450[index].Name(), name) == 0)
            found = index;
    }
    return found;
}
}   // namespace f4m_14125d850

// @f4 0x14125d8d0
// <lambda_bdaf523cbeead491b829427be252589c>::operator()   console.cpp:281
namespace f4m_14125d8e0 {
// Default comparison name when the record does not supply one.
extern char DAT_142c4bb83[];

bool lambda_bdaf523c_op_call(void* owner, const char** name, const char* compare)
{
    const char* actual = *name ? *name : DAT_142c4bb83;
    return _stricmp(actual, compare) == 0;
}
}   // namespace f4m_14125d8e0

// @f4 0x14125d900
// <lambda_bdaf523cbeead491b829427be252589c>::<helper_func_cdecl>   console.cpp:281
namespace f4m_14125d910 {
extern char DAT_142c4bb83[];
extern void* imp_stricmp;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool lambda_bdaf523c(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = value1 != 0 ? value1 : DAT_142c4bb83;
    uint32_t result3 = reinterpret_cast<uint32_t (*)(char*)>(imp_stricmp)(value2);
    bool value4 = result3 == 0;
    return value4;
}
}   // namespace f4m_14125d910

// @f4 0x14125da10
// <lambda_da4e898fb076995a04a297ea3dc0168f>::operator()   console.cpp:290
namespace f4m_14125da20 {
// src: PC_PDB_2019 0x14125da20
extern const char DAT_142c4bb83[];

// One console command entry: the command name, then a flag at +0x28 that says the
// stored name carries a one-character prefix.
struct ConsoleCommand {
    const char* pName;     // +0x00
    uint8_t unk_08[0x20];  // +0x08
    bool bPrefixed;        // +0x28
};

bool lambda_da4e898f_op_call(const bool* const* usePrefixPtr, const ConsoleCommand* command, const char* name) {
    return (!**usePrefixPtr && command->bPrefixed)
        ? false
        : (command->bPrefixed
            ? _stricmp((command->pName ? command->pName : DAT_142c4bb83) + 1, name) == 0
            : _stricmp(command->pName ? command->pName : DAT_142c4bb83, name) == 0);
}
}   // namespace f4m_14125da20

// @f4 0x14125da90
// `anonymous namespace'::FindHotkey   console.cpp:297
namespace f4m_14125daa0 {
// Finds a console hotkey by its name, ignoring case, and answers its index in the hotkey array (-1 when there is none).
// Names from the PDB (src: PDB 1.10.155): FindHotkey, the ConsoleHotkey class and its members; the hotkey array is
// the global DAT_145adb468 (ConsoleHotkeyArray, src: PDB 1.10.155). The types are private stand-ins until include/
// has them; the string's empty fallback after CommonLibF4 BSString.h (BSStringT::c_str).

// BSStringT<char, -1, DynamicMemoryManagementPol> (src: PDB 1.10.155)
class BSString
{
public:
    const char* c_str() const { return data ? data : ""; }

    char*    data;
    uint16_t size;
    uint16_t capacity;
    uint8_t  unknown00C[0x4];
};

enum INPUT_DEVICE {};   // src: PDB 1.10.155

namespace {

// src: PDB 1.10.155 (class, member and method names)
class ConsoleHotkey
{
public:
    const char* QHotkey() const { return Hotkey.c_str(); }

    BSString     Hotkey;
    BSString     Command;
    INPUT_DEVICE eDevice;
    uint32_t     uiKey;
    uint32_t     uiFlags;
    bool         bDefault;
};

// BSTArray<ConsoleHotkey> (src: PDB 1.10.155); only what this function reads.
struct ConsoleHotkeyArray
{
    ConsoleHotkey& operator[](uint32_t index) { return static_cast<ConsoleHotkey*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

}

extern ConsoleHotkeyArray DAT_145adb468;   // ConsoleHotkeyArray (src: PDB 1.10.155)

namespace {

uint32_t FindHotkey(const char* hotkey)
{
    uint32_t index = static_cast<uint32_t>(-1);
    uint32_t count = DAT_145adb468.base.size;
    for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i)
    {
        if (_stricmp(DAT_145adb468[i].QHotkey(), hotkey) == 0)
            index = i;
    }
    return index;
}

}
}   // namespace f4m_14125daa0

// @f4 0x14125db20
// <lambda_e1b042e3ba0ed9e5c590b18f7ecf3bae>::operator()   console.cpp:298
namespace f4m_14125db30 {
struct Name_14125db30
{
    const char* data;
};

// Case-insensitive comparison of a name (empty string when unset) against a C string.
bool lambda_e1b042e3_op_call(void* self, const Name_14125db30* name, const char* other)
{
    const char* text = name->data ? name->data : "";
    return _stricmp(text, other) == 0;
}
}   // namespace f4m_14125db30

// @f4 0x14125db50
// <lambda_e1b042e3ba0ed9e5c590b18f7ecf3bae>::<helper_func_cdecl>   console.cpp:298
namespace f4m_14125db60 {
extern char DAT_142c4bb83[];
extern void* imp_stricmp;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool lambda_e1b042e3(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = value1 != 0 ? value1 : DAT_142c4bb83;
    uint32_t result3 = reinterpret_cast<uint32_t (*)(char*)>(imp_stricmp)(value2);
    bool value4 = result3 == 0;
    return value4;
}
}   // namespace f4m_14125db60

// @f4 0x14125e000
// `anonymous namespace'::ReadConsoleFile   console.cpp:357
namespace f4m_14125e010 {
extern uint8_t DAT_1438058e0;        // console INI files are read at startup
extern const char* DAT_1438058c8;    // folder the user INI files live in
extern void* DAT_1458e0ae0;          // log the read result goes to
extern char DAT_142d85c18;           // message written when the file was read

int BSResource_GetModulePath(char* path, uint32_t size);
int BSsprintf(char* buffer, uint32_t size, const char* format, ...);
int ReadConsoleFile_f(const char* path, bool flag);
void ConsoleLog_PrintLine(void* log, const char* format, ...);

inline bool IsNullOrEmpty(const char* text)
{
    return !text || !*text;
}

// Reads one console INI file: "<folder>/<name>" under the game folder, or the given path as it is.
void ReadConsoleFile_2(const char* fileName, const char* extra, bool flag)
{
    if (!DAT_1438058e0)
        return;
    if (!fileName || !*fileName)
        return;

    char fullPath[0x104];
    char defaultPath[0x104];
    BSResource_GetModulePath(defaultPath, 0x104);
    const char* folder = extra && *extra ? DAT_1438058c8 : "";
    const char* relative = IsNullOrEmpty(extra) ? defaultPath : extra;
    BSsprintf(fullPath, 0x104, "%s%s/%s", folder, relative, fileName);

    int count = ReadConsoleFile_f(fullPath, flag);
    if (!DAT_1458e0ae0)
        return;
    if (count)
        ConsoleLog_PrintLine(DAT_1458e0ae0, &DAT_142d85c18, count, fullPath);
    else
        ConsoleLog_PrintLine(DAT_1458e0ae0, "Failed to read console INI file: %s", fullPath);
}
}   // namespace f4m_14125e010

// @f4 0x14125e110
// `anonymous namespace'::ReadConsoleFiles   console.cpp:378
namespace f4m_14125e120 {
extern uint64_t DAT_143805898;
extern uint64_t DAT_1438058b0;
extern uint64_t DAT_145adb450;
extern uint32_t DAT_145adb460;
extern uint64_t DAT_145adb468;
extern uint32_t DAT_145adb478;
extern void ReadConsoleFile_2(uint64_t, uint64_t, uint8_t);
extern void ConsoleHotkey_dtor(uint64_t);
extern void ConsoleMacro_dtor(uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern uint64_t BSStringUtilities_IsWhitespace(uint64_t);

void ReadConsoleFiles_f(uint8_t *argument1)
{
  char value1;
  uint64_t value2;
  int64_t value3;

  if (DAT_145adb450 != 0) {
    if (DAT_145adb460 != 0) {
      value2 = (uint64_t)DAT_145adb460;
      value3 = DAT_145adb450;
      do {
        ConsoleMacro_dtor((uint64_t)(value3));
        value3 = value3 + 0x30;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(&DAT_145adb450));
    DAT_145adb460 = 0;
  }
  if (DAT_145adb468 != 0) {
    if (DAT_145adb478 != 0) {
      value2 = (uint64_t)DAT_145adb478;
      value3 = DAT_145adb468;
      do {
        ConsoleHotkey_dtor((uint64_t)(value3));
        value3 = value3 + 0x30;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(&DAT_145adb468));
    DAT_145adb478 = 0;
  }
  while ((argument1 != (uint8_t *)0x0 && (value1 = (char)BSStringUtilities_IsWhitespace((uint64_t)(*argument1)), value1 != '\0'))) {
    argument1 = argument1 + 1;
  }
  ReadConsoleFile_2((uint64_t)(DAT_1438058b0), (uint64_t)(argument1), (uint8_t)(1));
  ReadConsoleFile_2((uint64_t)(DAT_143805898), (uint64_t)(argument1), (uint8_t)(0));
  return;
}
}   // namespace f4m_14125e120

// @f4 0x14125e200
// `anonymous namespace'::WriteConsoleFile   console.cpp:393
namespace f4m_14125e210 {
struct BSFile;
struct FileMethods {
  void (*destroy)(BSFile *);
  bool (*good)(BSFile *);
  void (*streamMethods[4])();
  size_t (*write)(BSFile *, const void *, size_t);
};
struct BSFile {
  FileMethods *methods;
  size_t position;
  char streamState[0x1a0];
  void write(const char *data, size_t len) {
    position += methods->write(this, data, len);
  }
  void print(const char *text) { write(text, strlen(text)); }
};
extern int FormatTextBuffer(char *, size_t, const char *, ...);
extern void BSFile_ctor(BSFile *, const char *, unsigned, size_t, bool);
extern bool BSFile_Open(BSFile *, size_t, unsigned);
extern void BSFile_dtor(BSFile *);
template <class T> struct ConsoleList : BSTArrayHeapAllocator, BSTArrayBase {
  const T &operator[](unsigned i) const {
    return static_cast<const T *>(data)[i];
  }
};
struct ConsoleString {
  const char *text;
  unsigned short length, capacity;
  const char *c_str() const { return text ? text : ""; }
};
struct ConsoleMacro {
  ConsoleString name;
  ConsoleString value;
  char inputState[9];
  bool hidden;
};
struct ConsoleHotkey {
  ConsoleString name;
  ConsoleString value;
  char inputState[12];
  bool hidden;
};
extern ConsoleList<ConsoleMacro> DAT_145adb450;
extern ConsoleList<ConsoleHotkey> DAT_145adb468;
extern const char DAT_142d85c78[sizeof("[Macros]\r\n")];
extern const char DAT_142d85c90[sizeof("[Hotkeys]\r\n")];
// src: console macro and hotkey INI section names
void WriteConsoleFile_f(const char *filename) {
  char path[260];
  FormatTextBuffer(path, sizeof(path), "%s", filename);
  BSFile file;
  BSFile_ctor(&file, path, 1, 10240, false);
  if (file.methods->good(&file) && BSFile_Open(&file, 0, 0)) {
    if (DAT_145adb450.size) {
      char header[sizeof(DAT_142d85c78)];
      memcpy(header, DAT_142d85c78, sizeof(header));
      file.print(header);
      for (unsigned i = 0; i < DAT_145adb450.size; ++i) {

        if (!DAT_145adb450[i].hidden) {
          char line[1024];
          FormatTextBuffer(line, sizeof(line), "%s=%s\r\n",
                           DAT_145adb450[i].name.c_str(),
                           DAT_145adb450[i].value.c_str());
          file.print(line);
        }
      }
      file.write("\r\n", 2);
    }
    if (DAT_145adb468.size) {
      char header[sizeof(DAT_142d85c90)];
      memcpy(header, DAT_142d85c90, sizeof(header));
      file.print(header);
      for (unsigned i = 0; i < DAT_145adb468.size; ++i) {

        if (!DAT_145adb468[i].hidden) {
          char line[1024];
          FormatTextBuffer(line, sizeof(line), "%s=%s\r\n",
                           DAT_145adb468[i].name.c_str(),
                           DAT_145adb468[i].value.c_str());
          file.print(line);
        }
      }
      file.write("\r\n", 2);
    }
  }
  BSFile_dtor(&file);
}
}   // namespace f4m_14125e210

// @f4 0x14125f550
// <lambda_059ee31355b11eccdb860613ab8860e8>::operator()   console.cpp:855
namespace f4m_14125f560 {
enum COMPILER_NAME
{
    kDefaultCompiler = 0,
    kSystemWindowCompiler = 1
};

class ScriptCompiler;

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

struct ScriptVariableData
{
    unsigned int uiID;      // meaning reasoned
    float fValue;           // +0x04
};

struct ScriptVariable
{
    ScriptVariableData* pData;
};

class ScriptLocals
{
public:
    unsigned char pad00[0x18];
    ScriptVariable* pFirstVariable;   // +0x18
};

class Script
{
public:
    bool RunPartialScript(COMPILER_NAME aeCompiler, TESObjectREFR* apThisObj, ScriptLocals* apLocals);
    bool CompileAndRun(ScriptCompiler* apCompiler, COMPILER_NAME aeCompiler, TESObjectREFR* apThisObj);

    unsigned char pad00[0x38];
    const char* pText;      // +0x38
    unsigned char pad40[0x40];
};

struct ConsoleScripts
{
    Script kRunScript;          // +0x00
    Script kConditionScript;    // +0x80
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;    // PlayerCharacter singleton reference
extern ConsoleLog* DAT_1458e0ae0;       // BSTSingletonSDM<ConsoleLog>::pinstanceS
extern ScriptCompiler* Console_pCompiler;   // the console's script compiler
extern const char DAT_142d85e80[];      // "%s (%08X): %s"

// <lambda_059ee31355b11eccdb860613ab8860e8>
struct RunOnReferenceLambda
{
    BSContainer::ForEachResult lambda_059ee313_op_call(TESObjectREFR* apRef) const;

    ConsoleScripts& kScripts;
    ScriptLocals*& pLocals;
    const char* pCommandText;
};

// <lambda_059ee31355b11eccdb860613ab8860e8>::operator()
BSContainer::ForEachResult RunOnReferenceLambda::lambda_059ee313_op_call(TESObjectREFR* apRef) const
{
    if (apRef != TESObjectREFR_pPlayerRefr)
    {
        Script& kCondition = kScripts.kConditionScript;
        if (kCondition.pText && (unsigned int)strlen(kCondition.pText))
        {
            if (!kCondition.RunPartialScript(kDefaultCompiler, apRef, pLocals))
                return BSContainer::kContinue;
            ScriptVariable* pVariable = pLocals->pFirstVariable;
            if (!pVariable || !pVariable->pData || pVariable->pData->fValue <= 0.0f)
                return BSContainer::kContinue;
        }
        unsigned int uiFormID = apRef->iFormID;
        ConsoleLog* pLog = DAT_1458e0ae0;
        pLog->PrintLine(DAT_142d85e80, apRef->GetFormEditorID(), uiFormID, pCommandText);
        kScripts.kRunScript.CompileAndRun(Console_pCompiler, kSystemWindowCompiler, apRef);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_14125f560

// @f4 0x14125f670
// <lambda_02321fea5e61fad44176552d20df7f82>::operator()   console.cpp:1591
namespace f4m_14125f680 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

extern const char DAT_142c4bb83[];
extern const char DAT_142ca0300[];

class TESForm {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual const char* GetFullName();

    uint8_t unk08[0xc];
    uint32_t formID;
};

struct NameList;
void BSStringT_op_add(NameList* list, const char* text);

struct FormNameCollector {
    uint32_t lambda_02321fea_op_call(TESForm* form);

    bool* first;
    NameList* names;
};

// Appends "name (id)" to the list, separating entries after the first.
uint32_t FormNameCollector::lambda_02321fea_op_call(TESForm* form) {
    if (form) {
        uint32_t formID = form->formID;
        const char* name = form->GetFullName();
        char buffer[0x104];
        FormatTextBuffer(buffer, sizeof(buffer), "%s%s (%08X)", *first ? DAT_142c4bb83 : DAT_142ca0300, name, formID);
        BSStringT_op_add(names, buffer);
        *first = false;
    }
    return 1;
}
}   // namespace f4m_14125f680

// @f4 0x14125f700
// <lambda_8a87c8c06f9df626e98bd32010bc40cb>::operator()   console.cpp:1722
namespace f4m_14125f710 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1a];
    unsigned char m1a;
    uint8_t pad1b[0x5];
    unsigned char m20;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);

unsigned char lambda_8a87c8c0_op_call(void* apArg1, void* apArg2, void* apArg3)
{
    Object* tmp;
    Object2* sub;
    long result2;
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(apArg2, &tmp);
    unsigned char value3;
    if (tmp != 0)
    {
        if ((tmp->m1a == 0x41 ? tmp : 0) == 0)
        {
            goto L_35;
        }
        value3 = 0;
    }
    else
    {
        L_35: ;
        value3 = 1;
    }
    if (tmp != 0)
    {
        sub = (Object2*)&tmp->m20;
        result2 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result2 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
    return value3;
}
}   // namespace f4m_14125f710

// @f4 0x14125f770
// <lambda_8a87c8c06f9df626e98bd32010bc40cb>::<helper_func_cdecl>   console.cpp:1722
namespace f4m_14125f780 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1a];
    unsigned char m1a;
    uint8_t pad1b[0x5];
    unsigned char m20;
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

void BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);

unsigned char lambda_8a87c8c0(void* apArg1, void* apArg2)
{
    Object* tmp;
    Object2* sub;
    long result2;
    void* result3;
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(apArg1, &tmp);
    unsigned char value3;
    if (tmp != 0)
    {
        if ((tmp->m1a == 0x41 ? tmp : 0) == 0)
        {
            goto L_32;
        }
        value3 = 0;
    }
    else
    {
        L_32: ;
        value3 = 1;
    }
    if (tmp != 0)
    {
        sub = (Object2*)&tmp->m20;
        result2 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result2 - 1) & 0x3ff) == 0)
        {
            result3 = sub->vf1();
        }
    }
    return value3;
}
}   // namespace f4m_14125f780

// @f4 0x14125f800
// <lambda_3a4036d559b6646fe34877bcd8edbd18>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14125f810 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3a4036d5_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14125f810

// @f4 0x14125f880
// <lambda_ae3901e2b8407a4348f17c4a56b9d346>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14125f890 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_ae3901e2_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14125f890

// @f4 0x14125f910
// <lambda_89f8948f8b22da0e5f302e57c9d88f9b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14125f920 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_89f8948f_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14125f920

// @f4 0x14125f960
// <lambda_89f8948f8b22da0e5f302e57c9d88f9b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14125f970 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_89f8948f(ManagedObject* const& object)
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
}   // namespace f4m_14125f970

// @f4 0x14125f9e0
// <lambda_f21365fe47fdce42af7d4bf4812ea203>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14125f9f0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_f21365fe_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14125f9f0

// @f4 0x14125fa00
// <lambda_f21365fe47fdce42af7d4bf4812ea203>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14125fa10 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_f21365fe(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14125fa10

// @f4 0x14125fab0
// <lambda_94d05c44d1019182c8a4610739eb014b>::operator()   aiprocess.h:1441
namespace f4m_14125fac0 {
struct EntryFilter14125fac0 { const uint8_t* acceptedType; void** receiver; };
void BSTArray_Add(void* receiver, const void* const* entry);

int lambda_94d05c44_op_call(const EntryFilter14125fac0* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_Add(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_14125fac0

// @f4 0x14125faf0
// <lambda_31c0e77e7b9d9583d1a4c3d93d46431b>::operator()   aiprocess.h:1453
namespace f4m_14125fb00 {
void BSTArray_Add_2(void* apArg1);

int lambda_31c0e77e_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_14125fb00

// @f4 0x14125fb30
// <lambda_be43f16e067ecf300ea724ee283f1caa>::operator()   aiprocess.h:1441
namespace f4m_14125fb40 {
struct Form_14125fb40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_14125fb40
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_14125fb40** form);

struct Functor_14125fb40
{
    const uint8_t* formType;
    Collector_14125fb40** collector;

    uint32_t operator()(Form_14125fb40** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_be43f16e_op_call(Functor_14125fb40* self, Form_14125fb40** form)
{
    return (*self)(form);
}
}   // namespace f4m_14125fb40

// @f4 0x14125fb70
// ArrayPartitionRecursive<`anonymous namespace'::ConsoleHotkey,<lambda_18d7ce68704a0c0c67912ab68e3b5c97>,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_14125fb80 {
// src: PC_PDB_2019 0x14125fe00

namespace {
	struct ConsoleMacro {
		const char* pcName;
		void* unk08;
		void* unk10;
		void* unk18;
		void* unk20;
		void* unk28;
	};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

struct MacroNameFunctor {
	static const char* GetName(const ConsoleMacro& arMacro)
	{
		const char* pcName = arMacro.pcName;
		if (!pcName)
			pcName = "";
		return pcName;
	}

	int operator()(const ConsoleMacro& arLeft, const ConsoleMacro& arRight) const
	{
		return _stricmp(GetName(arLeft), GetName(arRight));
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<ConsoleMacro, MacroNameFunctor, BSTArrayHeapAllocator>(BSTArray<ConsoleMacro, BSTArrayHeapAllocator>&, const MacroNameFunctor&, unsigned int, unsigned int);
}   // namespace f4m_14125fb80

// @f4 0x14125fcb0
// ArrayPartitionRecursive<`anonymous namespace'::ConsoleHotkey,<lambda_56de112c0f2b8899963f6631f29c7f23>,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_14125fcc0 {
// src: PC_PDB_2019 0x14125fe00

namespace {
	struct ConsoleMacro {
		const char* pcName;
		void* unk08;
		void* unk10;
		void* unk18;
		void* unk20;
		void* unk28;
	};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

struct MacroNameFunctor {
	static const char* GetName(const ConsoleMacro& arMacro)
	{
		const char* pcName = arMacro.pcName;
		if (!pcName)
			pcName = "";
		return pcName;
	}

	int operator()(const ConsoleMacro& arLeft, const ConsoleMacro& arRight) const
	{
		return _stricmp(GetName(arLeft), GetName(arRight));
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<ConsoleMacro, MacroNameFunctor, BSTArrayHeapAllocator>(BSTArray<ConsoleMacro, BSTArrayHeapAllocator>&, const MacroNameFunctor&, unsigned int, unsigned int);
}   // namespace f4m_14125fcc0

// @f4 0x14125fdf0
// ArrayPartitionRecursive<`anonymous namespace'::ConsoleMacro,<lambda_6eb8d34415857f5079bd5827ee92403f>,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_14125fe00 {
// src: PC_PDB_2019 0x14125fe00

namespace {
	struct ConsoleMacro {
		const char* pcName;
		void* unk08;
		void* unk10;
		void* unk18;
		void* unk20;
		void* unk28;
	};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

struct MacroNameFunctor {
	static const char* GetName(const ConsoleMacro& arMacro)
	{
		const char* pcName = arMacro.pcName;
		if (!pcName)
			pcName = "";
		return pcName;
	}

	int operator()(const ConsoleMacro& arLeft, const ConsoleMacro& arRight) const
	{
		return _stricmp(GetName(arLeft), GetName(arRight));
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<ConsoleMacro, MacroNameFunctor, BSTArrayHeapAllocator>(BSTArray<ConsoleMacro, BSTArrayHeapAllocator>&, const MacroNameFunctor&, unsigned int, unsigned int);
}   // namespace f4m_14125fe00

// @f4 0x14125ff30
// ArrayPartitionRecursive<`anonymous namespace'::ConsoleMacro,<lambda_d8c8190514f3781772220c634c45fc2f>,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_14125ff40 {
// src: PC_PDB_2019 0x14125ff40

namespace {
	struct ConsoleMacro {
		const char* pcName;
		void* unk08;
		void* unk10;
		void* unk18;
		void* unk20;
		void* unk28;
	};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

struct MacroNameFunctor {
	static const char* GetName(const ConsoleMacro& arMacro)
	{
		const char* pcName = arMacro.pcName;
		if (!pcName)
			pcName = "";
		return pcName;
	}

	int operator()(const ConsoleMacro& arLeft, const ConsoleMacro& arRight) const
	{
		return _stricmp(GetName(arLeft), GetName(arRight));
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<ConsoleMacro, MacroNameFunctor, BSTArrayHeapAllocator>(BSTArray<ConsoleMacro, BSTArrayHeapAllocator>&, const MacroNameFunctor&, unsigned int, unsigned int);
}   // namespace f4m_14125ff40

// @f4 0x141260070
// ArrayQuickSortRecursive<`anonymous namespace'::ConsoleHotkey,<lambda_18d7ce68704a0c0c67912ab68e3b5c97>,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_141260080 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_f(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_f(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_141260080

// @f4 0x141260100
// ArrayQuickSortRecursive<`anonymous namespace'::ConsoleHotkey,<lambda_56de112c0f2b8899963f6631f29c7f23>,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_141260110 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_2(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_2(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_2(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_2(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_141260110

// @f4 0x141260190
// ArrayQuickSortRecursive<`anonymous namespace'::ConsoleMacro,<lambda_6eb8d34415857f5079bd5827ee92403f>,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_1412601a0 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_3(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_3(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_3(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_3(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_1412601a0

// @f4 0x141260220
// ArrayQuickSortRecursive<`anonymous namespace'::ConsoleMacro,<lambda_d8c8190514f3781772220c634c45fc2f>,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_141260230 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_4(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_4(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_4(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_4(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_141260230

// @f4 0x1412602b0
// Find<`anonymous namespace'::ConsoleHotkey,<lambda_678e532889fc733be1e788074e4edfbb>,BSTArrayHeapAllocator,int>   bstarrayalg.h:197
namespace f4m_141260350 {
struct Item_141260350
{
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    uint32_t unk20;              
    uint32_t unk24;              
    uint32_t unk28;              
    uint32_t unk2c;              
};

struct Object_141260350
{
    Item_141260350* items;       
    uint64_t unk08;              
    uint32_t size;               
};

struct Key_141260350
{
    uint32_t value;              
};

struct First_141260350
{
    uint32_t value;              
};

struct Deep_141260350
{
    uint64_t unk00;              
    uint32_t value;              
};

struct Mid_141260350
{
    Deep_141260350* deep;        
};

struct Outer_141260350
{
    First_141260350* first;      
    Mid_141260350* mid;          
};

uint32_t Find_f(Object_141260350* array, const Key_141260350* key, uint32_t start, const Outer_141260350* outer)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t size = array->size;
    uint32_t index = start;

    while (index < size && found == 0xFFFFFFFF)
    {
        const Item_141260350* item = &array->items[index];
        if (item->unk24 == key->value &&
            item->unk28 == outer->first->value &&
            item->unk20 == outer->mid->deep->value)
        {
            found = index;
        }
        ++index;
    }

    return found;
}
}   // namespace f4m_141260350

// @f4 0x141260330
// Find<`anonymous namespace'::ConsoleHotkey,<lambda_e1b042e3ba0ed9e5c590b18f7ecf3bae>,BSTArrayHeapAllocator,char const *>   bstarrayalg.h:197
namespace f4m_1412602c0 {
// BSTArray<ConsoleHotkey,BSTArrayHeapAllocator>::Find  // src: PC_PDB_2019 0x1412602c0

// A heap string: the character buffer and its two lengths.  src: PDB 1.10.155
struct BSString {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// One bindable console key.  src: PDB 1.10.155
struct ConsoleHotkey {
    BSString Hotkey;   // 0x00
    BSString Command;  // 0x10
    int32_t eDevice;   // 0x20
    uint32_t uiKey;    // 0x24
    uint32_t uiFlags;  // 0x28
    bool bDefault;     // 0x2c
};

// The typed dynamic array over the shared allocator and size bookkeeping.
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const {
        return static_cast<const T*>(data)[index];
    }
};

extern "C" const char DAT_142c4bb83[];

unsigned int Find_2(const BSTArray<ConsoleHotkey>& arArray, const char* const& arValue, uint32_t aiStartIndex)
{
    uint32_t iSize = arArray.size;
    int index = -1;
    uint32_t i = aiStartIndex;

    if (i >= iSize)
        goto done;
    const ConsoleHotkey* pBuffer;
scan:
    if (index != -1)
        goto done;
    pBuffer = static_cast<const ConsoleHotkey*>(arArray.data);
    const char* pValue = arValue;
    if (_stricmp(pBuffer[i].Hotkey.pString ? pBuffer[i].Hotkey.pString : "", pValue) == 0)
        index = (int)i;
    ++i;
    if (i < iSize)
        goto scan;
done:
    return index;
}
}   // namespace f4m_1412602c0

// @f4 0x1412603c0
// Find<`anonymous namespace'::ConsoleMacro,<lambda_bdaf523cbeead491b829427be252589c>,BSTArrayHeapAllocator,char const *>   bstarrayalg.h:197
namespace f4m_1412604a0 {
// src: PC_PDB_2019 0x1412604a0

namespace {

struct ConsoleMacro {
    char const* name;
    unsigned char pad[0x28];
};

struct FindFunctor {
    bool operator()(ConsoleMacro const& macro, char const* const& value) const {
        char const* const v = value;
        char const* n = macro.name;
        return !_stricmp(n ? n : "", v);
    }
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
};

} // namespace

unsigned int Find_3(BSTArray<ConsoleMacro, BSTArrayHeapAllocator> const& arArray,
                           char const* const& arValue,
                           unsigned int aiStartIndex,
                           FindFunctor const& arFunctor)
{
    unsigned int count = arArray.size;
    unsigned int result = -1;
    unsigned int i = aiStartIndex;
    if (i < count)
    {
        do
        {
            if (result != -1)
                break;
            ConsoleMacro const& m = ((ConsoleMacro const*)arArray.data)[i];
            if (arFunctor(m, arValue))
                result = i;
            ++i;
        } while (i < count);
    }
    return result;
}
}   // namespace f4m_1412604a0

// @f4 0x141260450
// Find<`anonymous namespace'::ConsoleMacro,<lambda_da4e898fb076995a04a297ea3dc0168f>,BSTArrayHeapAllocator,char const *>   bstarrayalg.h:197
namespace f4m_1412603d0 {
struct BSFixedString {
    const char* data;
    const char* c_str() const { return data ? data : ""; }
};

struct ConsoleMacro {
    BSFixedString name;
    uint8_t pad08[0x20];
    bool bPrefixed;
    uint8_t pad29[7];
};

struct MacroCompare {
    const bool& bIncludePrefixed;
    bool operator()(const ConsoleMacro& m, const char* v) const
    {
        return (bIncludePrefixed || !m.bPrefixed) ? _stricmp(m.bPrefixed ? m.name.c_str() + 1 : m.name.c_str(), v) == 0 : false;
    }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t i) const { return ((const T*)data)[i]; }
};

// src: PC_PDB_2019 0x1412603d0
unsigned int Find_4(const BSTArray<ConsoleMacro>& arArray, const char* const& arValue, unsigned int aiStartIndex, const MacroCompare& arFunctor)
{
    unsigned int uiIndex = (unsigned int)-1;
    const unsigned int uiSize = arArray.GetSize();
    for (unsigned int i = aiStartIndex; i < uiSize && uiIndex == (unsigned int)-1; ++i) {
        if (arFunctor(arArray[i], arValue))
            uiIndex = i;
    }
    return uiIndex;
}
}   // namespace f4m_1412603d0

// @f4 0x141260520
// FindFirstGreaterEqualSorted<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,ArrayQuickSortFunctor<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >,BSTArrayHeapAllocator,BSPo   bstarrayalg.inl:262
namespace f4m_141260530 {
class TESObjectREFR;

template <uint32_t Bits, uint32_t Index>
struct BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Base>
struct BSPointerHandle : public Base {
    bool operator>(const BSPointerHandle& o) const { return this->handle > o.handle; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

template <class T, class Allocator>
class BSTArray;

template <>
class BSTArray<RefHandle, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Orders two items for a sort or a sorted search: 1 when a comes after b, -1 when before, else 0.
// src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayQuickSortFunctor {
    int32_t operator()(const T& a, const T& b) const
    {
        if (a > b) {
            return 1;
        }
        if (b > a) {
            return -1;
        }
        return 0;
    }
};

// src: PC_PDB_2019 0x141260530
template <class T, class Functor, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& arValue, const Functor& arFunctor);

template <>
uint32_t FindFirstGreaterEqualSorted<RefHandle, ArrayQuickSortFunctor<RefHandle>, BSTArrayHeapAllocator, RefHandle>(const BSTArray<RefHandle, BSTArrayHeapAllocator>& arArray, const RefHandle& arValue, const ArrayQuickSortFunctor<RefHandle>& arFunctor)
{
    int32_t found = -1;
    int32_t low = 0;
    if (arArray.size) {
        int32_t high = arArray.size - 1;
        while (low <= high && found == -1) {
            uint32_t mid = low + ((high - low) >> 1);
            const RefHandle& item = static_cast<const RefHandle*>(arArray.data)[mid];
            int32_t order = arFunctor(arValue, item);
            if (order < 0) {
                high = mid - 1;
            } else if (order > 0) {
                low = mid + 1;
            } else {
                found = mid;
            }
        }
    }
    if (found == -1) {
        found = low;
    }
    return found;
}
}   // namespace f4m_141260530

// @f4 0x1412605a0
// FindFirstGreaterEqualSorted<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,ArrayQuickSortFunctor<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >,BSTArrayHeapAllocator,BSPo   bstarrayalg.inl:210
namespace f4m_1412605b0 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

template<class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& left, const T& right) const { return right > left; }
};
// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x1412605b0
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


struct TESObjectREFR;
template <int IndexBits, int GenerationBits>
struct BSUntypedPointerHandle {
    uint32_t handle;
};
template <class T, class Handle>
struct BSPointerHandle : Handle {
    bool operator>(const BSPointerHandle& other) const { return handle > other.handle; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > SearchKey;
typedef ArrayQuickSortFunctor<SearchKey> CompareKeys;
template unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareKeys, BSTArrayHeapAllocator, SearchKey>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>&, const SearchKey&, const CompareKeys&, bool&);
}   // namespace f4m_1412605b0

// @f4 0x141260640
// BSTArray<TESForm *,BSTArrayHeapAllocator>::ForEach<<lambda_02321fea5e61fad44176552d20df7f82> >   bstarray.h:700
namespace f4m_141260650 {
// src: PC_PDB_2019 0x141260650
// BSTArray<TESForm*, BSTArrayHeapAllocator>::ForEach<lambda> (Game/Interface/Menus/Console.cpp): appends
// "<name> (<form id>)" for every form of the array to a console string, comma separated.


int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (TESForm vtable slot 58 is GetFormEditorID). Only the slot this function calls is named;
// the earlier slots keep the layout.
class TESForm
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual const char* GetFormEditorID() const;

    char pad08[0x14 - 0x08];
    unsigned int iFormID;   // 14
};

class DynamicMemoryManagementPol
{
};

// src: PC_PDB_2019 (BSStringT<char, -1, DynamicMemoryManagementPol>)
template <class T, int N, class Pol>
class BSStringT : public Pol
{
public:
    BSStringT& operator+=(const T* apString);
};

// The lambda's captures: the "first entry" flag and the string being built, both by reference.
struct ConsoleFormListAppender
{
    bool& bFirst;                                                  // 00
    BSStringT<char, -1, DynamicMemoryManagementPol>& sResult;      // 08

    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        if (apForm)
        {
            unsigned int iFormID = apForm->iFormID;
            char buffer[260];
            FormatTextBuffer(buffer, sizeof(buffer), "%s%s (%08X)", bFirst ? "" : ", ",
                apForm->GetFormEditorID(), iFormID);
            sResult += buffer;
            bFirst = false;
        }
        return BSContainer::kContinue;
    }

private:
    ConsoleFormListAppender& operator=(const ConsoleFormListAppender&);
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() const
    {
        T* p = 0;
        if (this->size)
            p = (T*)this->data;
        return p;
    }

    T* end() const
    {
        T* p = 0;
        if (this->size)
            p = (T*)this->data + this->size;
        return p;
    }

    // ForEach<lambda> for the console's form list
    BSContainer::ForEachResult BSTArray_ForEach(const ConsoleFormListAppender& aFunctor) const
    {
        T* it = begin();
        T* last = end();
        for (; it != last; ++it)
        {
            if (aFunctor(*it) != BSContainer::kContinue)
                return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
};

template BSContainer::ForEachResult BSTArray<TESForm*, BSTArrayHeapAllocator>::BSTArray_ForEach(
    const ConsoleFormListAppender& aFunctor) const;
}   // namespace f4m_141260650

// @f4 0x141260720
// GridCellArray::ForEachAttachedCell<ForEachReferenceFunc<<lambda_059ee31355b11eccdb860613ab8860e8> > >   gridcell.h:118
namespace f4m_141260730 {
struct GridEntry_141260730
{
    void* vtable_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;
    void* field_38;
    unsigned int field_40;
    unsigned char kind_44;
};

struct Grid
{
    void* field_00;
    void* field_08;
    unsigned int size_10;
};

GridEntry_141260730** GridCellArray_Get(Grid* grid, unsigned int x, unsigned int y);
int TESObjectCELL_ForEachReference(GridEntry_141260730* entry, void* target);

int GridCellArray_ForEachAttachedCell(Grid* grid, void** target, GridEntry_141260730* only)
{
    int ok = 1;
    for (unsigned int x = 0; x < grid->size_10 && ok == 1; ++x)
    {
        for (unsigned int y = 0; y < grid->size_10 && ok == 1; ++y)
        {
            GridEntry_141260730* entry = *GridCellArray_Get(grid, x, y);
            if (entry && entry->kind_44 == 8)
            {
                if (only)
                {
                    if (only != entry)
                        continue;
                    only = 0;
                }
                ok = TESObjectCELL_ForEachReference(entry, *target);
            }
        }
    }
    return ok;
}
}   // namespace f4m_141260730

// @f4 0x1412607d0
// TES::ForEachLoadedCell<ForEachReferenceFunc<<lambda_059ee31355b11eccdb860613ab8860e8> > >   tes.h:522
namespace f4m_1412607e0 {
// addr: 0x14053fd70
// src: Fallout4 PC_PDB_2019 0x14053fd70 TES::ForEachLoadedCell

struct TESObjectCELL_14053fd70 {
    char pad[0x44];
    unsigned char cCellState;
};

struct ForEachReferenceFunc_14053fd70 {
    void* pLambda;
};

struct TES_14053fd70 {
    char pad[0x18];
    void* pGridCells;
};

extern "C" void* tes_f;
extern "C" int GridCellArray_ForEachAttachedCell(void* apGrid, ForEachReferenceFunc_14053fd70& arFunc);
extern "C" TESObjectCELL_14053fd70* TES_GetSkyCell(const TES_14053fd70* apTES);
extern "C" int TESObjectCELL_ForEachReference(TESObjectCELL_14053fd70* apCell, ForEachReferenceFunc_14053fd70 aFunc);

int TES_ForEachLoadedCell(TES_14053fd70* self, ForEachReferenceFunc_14053fd70& arFunc) {
    int iResult;
    TESObjectCELL_14053fd70* pInterior = *(TESObjectCELL_14053fd70**)((char*)tes_f + 0x58);
    if (pInterior) {
        iResult = TESObjectCELL_ForEachReference(pInterior, arFunc);
    } else {
        iResult = GridCellArray_ForEachAttachedCell(self->pGridCells, arFunc);
        if (iResult == 1) {
            TESObjectCELL_14053fd70* pSky = TES_GetSkyCell(self);
            if (pSky && pSky->cCellState == 8)
                iResult = TESObjectCELL_ForEachReference(pSky, arFunc);
        }
    }
    return iResult;
}
}   // namespace f4m_1412607e0

// @f4 0x141260860
// TES::ForEachLoadedReference<<lambda_059ee31355b11eccdb860613ab8860e8> >   tes.h:728
namespace f4m_141260870 {
struct GridDistantArray;
struct NiNode;
struct NiDirectionalLight;
struct NiFogProperty;
class lambda_059ee31355b11eccdb860613ab8860e8;
typedef lambda_059ee31355b11eccdb860613ab8860e8 LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
template<class F> struct ForEachReferenceFunc {
    const F& arFunc;
    ForEachReferenceFunc(const F& f) : arFunc(f) {}
};
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult GridCellArray_ForEachAttachedCell(const ForEachReferenceFunc<LoadedRefFunc>& func);
};

struct TESFullName {
    virtual ~TESFullName();
    const char* cFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    ForEachResult TESObjectCELL_ForEachReference(const lambda_059ee31355b11eccdb860613ab8860e8& func);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }
class PositionPlayerEvent;
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* tes_f;

// src: PC_PDB_2019 0x141260870
template<> ForEachResult TES::ForEachLoadedReference(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = tes_f->pInteriorCell;
    {
        ForEachReferenceFunc<LoadedRefFunc> func(arFunc);
        if (interior)
            goto visitInterior;
        result = pGridCellA->GridCellArray_ForEachAttachedCell(func);
    }
    if (result == BSContainer::kContinue) {
        TESObjectCELL* sky = GetSkyCell();
        if (sky && sky->cCellState == 8)
            result = sky->TESObjectCELL_ForEachReference(arFunc);
    }
    goto done;

visitInterior:
    result = interior->TESObjectCELL_ForEachReference(arFunc);
done:
    return result;
}
}   // namespace f4m_141260870

// @f4 0x1412608f0
// ExtraPromotedRef::ForEachOwner<<lambda_02321fea5e61fad44176552d20df7f82> >   extradataobjects.h:2650
namespace f4m_141260900 {
extern "C" {
extern BSSpinLock ExtraPromotedRef_Lock;
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
void BSTArray_ForEach(void* sub, void* arg);
}

struct _141260900_AutoLock {
    BSSpinLock* lock;
    _141260900_AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(l, 0); }
    ~_141260900_AutoLock() {
        uint32_t old = lock->lockCount;
        uint32_t next = old - 1;
        if (next == 0) {
            lock->owningThread = next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
};

struct _LockedUpdater_141260900 {
    uint8_t pad00[0x18];
    uint8_t sub[8];

    void UpdateLocked_141260900(void* arg);
};

// Acquires global spin-lock and updates member subobject via BSTArray_ForEach.
// src: reasoned name
void _LockedUpdater_141260900::UpdateLocked_141260900(void* arg) {
    _141260900_AutoLock guard(&ExtraPromotedRef_Lock);
    BSTArray_ForEach(sub, arg);
}
}   // namespace f4m_141260900

// @f4 0x141260960
// TESObjectCELL::ForEachReference<<lambda_059ee31355b11eccdb860613ab8860e8> >   tesobjectcell.h:780
namespace f4m_141260970 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock
int lambda_059ee313_op_call(void* context, void* item) throw();

// Holds the spin lock for its scope.
struct BSAutoLock_141260970
{
    explicit BSAutoLock_141260970(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_141260970() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Visitor_141260970
{
    char pad0[0x70];
    void** items;               // 0x70
    char pad78[8];
    int count;                  // 0x80
    char pad84[0xc0 - 0x84];
    BSSpinLock lock;            // 0xc0

    int TESObjectCELL_ForEachReference(void* context);
};

int Visitor_141260970::TESObjectCELL_ForEachReference(void* context)
{
    BSAutoLock_141260970 guard(&lock);
    int result = 1;
    for (int i = count - 1; i >= 0; --i)
    {
        if (result != 1) break;
        void* item = items[i];
        result = lambda_059ee313_op_call(context, item);
    }
    return result;
}
}   // namespace f4m_141260970

// @f4 0x141260a00
// QuickSort<`anonymous namespace'::ConsoleHotkey,<lambda_18d7ce68704a0c0c67912ab68e3b5c97>,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_141260a10 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_f(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_f(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_f(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_f(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_141260a10

// @f4 0x141260a80
// QuickSort<`anonymous namespace'::ConsoleHotkey,<lambda_56de112c0f2b8899963f6631f29c7f23>,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_141260a90 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_2(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_2(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_2(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_2(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_2(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_2(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_141260a90

// @f4 0x141260b00
// QuickSort<`anonymous namespace'::ConsoleMacro,<lambda_6eb8d34415857f5079bd5827ee92403f>,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_141260b10 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_3(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_3(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_3(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_3(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_3(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_3(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_141260b10

// @f4 0x141260b80
// QuickSort<`anonymous namespace'::ConsoleMacro,<lambda_d8c8190514f3781772220c634c45fc2f>,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_141260b90 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_4(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_4(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_4(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_4(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_4(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_4(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_141260b90

// @f4 0x141260d50
// SortedFind<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,ArrayQuickSortFunctor<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >,BSTArrayHeapAllocator,BSPointerHandle<TESOb   bstarrayalg.inl:372
namespace f4m_141260d60 {
struct RefHandle
{
    uint32_t handle;
};

struct RefArray : BSTArrayHeapAllocator, BSTArrayBase
{
    const RefHandle& operator[](uint32_t index) const { return ((const RefHandle*)data)[index]; }
};

static inline int CompareHandle(const RefHandle& a, const RefHandle& b)
{
    if (a.handle > b.handle)
        return 1;
    if (b.handle > a.handle)
        return -1;
    return 0;
}

// src: PC_PDB_2019 0x141260d60
unsigned int SortedFind_f(const RefArray& arArray, const RefHandle& arValue)
{
    int high = (int)arArray.size;
    unsigned int foundIndex = 0xFFFFFFFFu;
    bool found = false;
    int low = 0;

    if (high == 0)
    {
        foundIndex = (unsigned int)low;
    }
    else
    {
        --high;
        while (low <= high && foundIndex == 0xFFFFFFFFu)
        {
            int mid = low + ((high - low) >> 1);
            int cmp = CompareHandle(arValue, arArray[(unsigned int)mid]);
            if (cmp < 0)
            {
                high = mid - 1;
            }
            else if (cmp > 0)
            {
                low = mid + 1;
            }
            else
            {
                foundIndex = (unsigned int)mid;
                found = true;
            }
        }
        if (foundIndex == 0xFFFFFFFFu)
        {
            foundIndex = (unsigned int)low;
        }
    }

    return found ? foundIndex : 0xFFFFFFFFu;
}
}   // namespace f4m_141260d60

// @f4 0x141260de0
// SortedFind<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>   bstarrayalg.inl:381
namespace f4m_141260df0 {
struct RefHandle
{
    uint32_t handle;
};

struct RefArray : BSTArrayHeapAllocator, BSTArrayBase
{
    const RefHandle& operator[](uint32_t index) const { return ((const RefHandle*)data)[index]; }
};

static inline int CompareHandle(const RefHandle& a, const RefHandle& b)
{
    if (a.handle > b.handle)
        return 1;
    if (b.handle > a.handle)
        return -1;
    return 0;
}

// src: PC_PDB_2019 0x141260df0
unsigned int SortedFind_2(const RefArray& arArray, const RefHandle& arValue)
{
    int high = (int)arArray.size;
    unsigned int foundIndex = 0xFFFFFFFFu;
    bool found = false;
    int low = 0;

    if (high == 0)
    {
        foundIndex = (unsigned int)low;
    }
    else
    {
        --high;
        while (low <= high && foundIndex == 0xFFFFFFFFu)
        {
            int mid = low + ((high - low) >> 1);
            int cmp = CompareHandle(arValue, arArray[(unsigned int)mid]);
            if (cmp < 0)
            {
                high = mid - 1;
            }
            else if (cmp > 0)
            {
                low = mid + 1;
            }
            else
            {
                foundIndex = (unsigned int)mid;
                found = true;
            }
        }
        if (foundIndex == 0xFFFFFFFFu)
        {
            foundIndex = (unsigned int)low;
        }
    }

    return found ? foundIndex : 0xFFFFFFFFu;
}
}   // namespace f4m_141260df0

// @f4 0x141260e70
// SortedInsert<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,ArrayQuickSortFunctor<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >,BSTArrayHeapAllocator>   bstarrayalg.inl:336
namespace f4m_141260e80 {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FindFirstGreaterEqualSorted_f(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void BSTArray_Insert(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t SortedInsert_f(SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare)
{
    const int32_t index = FindFirstGreaterEqualSorted_f(entries, entry, compare);
    if (index != -1)
        BSTArray_Insert(entries, index, entry);
    return index;
}
}   // namespace f4m_141260e80

// @f4 0x141260eb0
// SortedInsert<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>   bstarrayalg.inl:346
namespace f4m_141260ec0 {
class TESObjectREFR;
template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Handle> class BSPointerHandle : public Handle {
public:
    bool operator>(const BSPointerHandle& other) const { return this->value > other.value; }
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    void BSTArray_Insert(unsigned index, const T& value);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x141260ec0
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned index = ~0u;
    int low = 0;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.BSTArray_Insert(index, arValue);
    return index;
}

template unsigned SortedInsert(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> >, BSTArrayHeapAllocator>&, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> >&);
}   // namespace f4m_141260ec0

// @f4 0x141261200
// BSTArray<ConsoleCommand,BSTArrayHeapAllocator>::BSTArray<ConsoleCommand,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141261210 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141261210

// @f4 0x141261220
// BSTArray<`anonymous namespace'::ConsoleHotkey,BSTArrayHeapAllocator>::BSTArray<`anonymous namespace'::ConsoleHotkey,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141261230 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141261230

// @f4 0x141261240
// BSTArray<`anonymous namespace'::ConsoleMacro,BSTArrayHeapAllocator>::BSTArray<`anonymous namespace'::ConsoleMacro,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141261250 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_3(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141261250

// @f4 0x141261300
// TMenuFactory<Console,&g_pConsoleNameA>::TMenuFactory<Console,&g_pConsoleNameA>   tmenufactory.h:39
namespace f4m_141261310 {
extern unsigned char g_pConsoleNameA_f[];
extern void* DAT_1458d0898;
extern unsigned char DAT_145a66dd0[];

void TMenuFactory_CreateMenu();
void* UI_ctor(void*);
void UI_RegisterMenu(void*, void*, void (*)(), void*);

void* TMenuFactory_ctor(void* object, void* object2)
{
    if (DAT_1458d0898 == 0) {
        DAT_1458d0898 = UI_ctor(DAT_145a66dd0);
    }
    UI_RegisterMenu(DAT_1458d0898, g_pConsoleNameA_f, TMenuFactory_CreateMenu, object2);
    return object;
}
}   // namespace f4m_141261310

// @f4 0x141261360
// ConsoleCommand::ConsoleCommand   console.cpp:671
namespace f4m_141261370 {
void TESForm_SetTemporary(char*);
void Script_ctor(char*);
extern char* Console_pScopeQuest;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* ConsoleCommand_ctor(char* p0)
{
    Script_ctor(p0);
    Script_ctor((p0 + 0x80));
    TESForm_SetTemporary(p0);
    TESForm_SetTemporary((p0 + 0x80));
    char* v5 = Console_pScopeQuest;
    *reinterpret_cast<char**>((p0 + 0x58)) = v5;
    char* v6 = Console_pScopeQuest;
    *reinterpret_cast<char**>((p0 + 0xD8)) = v6;
    return p0;
}
}   // namespace f4m_141261370

// @f4 0x141261550
// `anonymous namespace'::ConsoleMacro::ConsoleMacro   console.cpp:134
namespace f4m_141261560 {
// Engine string with its own buffer (BSString): the text and its length/capacity word.
struct OwnedString;
void BSStringT_Set(OwnedString* string, const char* text, uint32_t length);

struct OwnedString
{
    char* data;
    uint32_t sizes;  // 0x08

    // Starts empty, then takes a copy of text.
    void Construct(const char* text)
    {
        data = 0;
        sizes = 0;
        BSStringT_Set(this, text, 0);
    }
};

// A text command: its name and format, with the highest %N argument and the number of ';' separated parts.
struct TextCommand
{
    OwnedString name;    // 0x00
    OwnedString format;  // 0x10
    int highestArgument; // 0x20
    int partCount;       // 0x24
    bool hidden;         // 0x28
    bool enabled;        // 0x29

    TextCommand* ConsoleMacro_ctor(const char* nameText, const char* formatText, bool isEnabled);
};

// Constructor body: copies the strings and scans the format for %N arguments (at most 9) and ';' parts.
TextCommand* TextCommand::ConsoleMacro_ctor(const char* nameText, const char* formatText, bool isEnabled)
{
    name.Construct(nameText);
    format.Construct(formatText);
    highestArgument = 0;
    partCount = 1;
    enabled = isEnabled;

    for (const char* percent = strchr(formatText, '%'); percent; percent = strchr(percent + 1, '%'))
    {
        int argument = percent[1] - '0';
        highestArgument = highestArgument > argument ? highestArgument : argument;
    }
    highestArgument = highestArgument < 9 ? highestArgument : 9;

    for (const char* separator = strchr(formatText + 1, ';'); separator; separator = strchr(separator + 1, ';'))
        ++partCount;

    hidden = *nameText == '!';
    return this;
}
}   // namespace f4m_141261560

// @f4 0x141261680
// BSTArray<ConsoleCommand,BSTArrayHeapAllocator>::~BSTArray<ConsoleCommand,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141261690 {
void Script_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_dtor(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        Script_dtor((uint64_t)(value1 + 0x80));
        Script_dtor((uint64_t)(value1));
        value1 = value1 + 0x100;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_141261690

// @f4 0x141261700
// BSTArray<`anonymous namespace'::ConsoleHotkey,BSTArrayHeapAllocator>::~BSTArray<`anonymous namespace'::ConsoleHotkey,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141261710 {
void ConsoleHotkey_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_dtor_2(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        ConsoleHotkey_dtor((uint64_t)(value1));
        value1 = value1 + 0x30;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_141261710

// @f4 0x141261770
// BSTArray<`anonymous namespace'::ConsoleMacro,BSTArrayHeapAllocator>::~BSTArray<`anonymous namespace'::ConsoleMacro,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141261780 {
void ConsoleMacro_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_dtor_3(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        ConsoleMacro_dtor((uint64_t)(value1));
        value1 = value1 + 0x30;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_141261780

// @f4 0x141261830
// ConsoleCommand::~ConsoleCommand
namespace f4m_141261840 {
struct Object141261840 {
    char pad00[0x80];
    char member[8];  // 80

    void ConsoleCommand_dtor();
};
// Destructor of the member at +0x80.
void Script_dtor(void* member);
// Base class destructor.
void Script_dtor(Object141261840* object);

// Destructor: destroy the member at +0x80, then the base.
void Object141261840::ConsoleCommand_dtor()
{
    Script_dtor(member);
    Script_dtor(this);
}
}   // namespace f4m_141261840

// @f4 0x141261850
// `anonymous namespace'::ConsoleHotkey::~ConsoleHotkey
namespace f4m_141261860 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ConsoleHotkey_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
    if (value1 != 0) {
        int value2 = DAT_1438cce00;
        if (value2 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value1, false);
        *reinterpret_cast<char**>((arg0 + 0x10)) = 0;
    }
    char* value5 = *reinterpret_cast<char**>(arg0);
    if (value5 != 0) {
        int value6 = DAT_1438cce00;
        if (value6 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value5, false);
        *reinterpret_cast<char**>(arg0) = 0;
    }
}
}   // namespace f4m_141261860

// @f4 0x141261920
// `anonymous namespace'::ConsoleMacro::~ConsoleMacro
namespace f4m_141261930 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ConsoleMacro_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
    if (value1 != 0) {
        int value2 = DAT_1438cce00;
        if (value2 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value1, false);
        *reinterpret_cast<char**>((arg0 + 0x10)) = 0;
    }
    char* value5 = *reinterpret_cast<char**>(arg0);
    if (value5 != 0) {
        int value6 = DAT_1438cce00;
        if (value6 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value5, false);
        *reinterpret_cast<char**>(arg0) = 0;
    }
}
}   // namespace f4m_141261930

// @f4 0x1412619d0
// `anonymous namespace'::ConsoleHotkey::operator=
namespace f4m_1412619e0 {
extern void BSStringT_Set(void*, char*, int);
extern char DAT_142c4bb83;          // default string target

// Source layout: nullable ptrs at 0/+0x10, dwords at 0x20..0x28, byte at 0x2c.
struct P2_142 {
    char* f00;              // +0x00
    char pad1[8];           // Q4 debt (0x08-0x0f)
    char* f10;              // +0x10
    char pad2[8];           // Q4 debt (0x18-0x1f)
    uint32_t f20;           // +0x20
    uint32_t f24;           // +0x24
    uint32_t f28;           // +0x28
    uint8_t f2c;            // +0x2c
};

// Stand-in (Q5 flagged until include/ has the class): two 0x10 string slots + fields.
class Cls1412619e0 {
public:
    char str1[0x10];        // +0x00 (address taken)
    char str2[0x10];        // +0x10 (address taken)
    uint32_t f20;           // +0x20
    uint32_t f24;           // +0x24
    uint32_t f28;           // +0x28
    uint8_t f2c;            // +0x2c

    Cls1412619e0* ConsoleHotkey_op_assign(P2_142* p2);
};

Cls1412619e0* Cls1412619e0::ConsoleHotkey_op_assign(P2_142* p2)
{
    char* def = &DAT_142c4bb83;
    BSStringT_Set(this, p2->f00 ? p2->f00 : def, 0);
    BSStringT_Set(str2, p2->f10 ? p2->f10 : def, 0);
    f20 = p2->f20;
    f24 = p2->f24;
    f28 = p2->f28;
    f2c = p2->f2c;
    return this;
}
}   // namespace f4m_1412619e0

// @f4 0x141261a50
// `anonymous namespace'::ConsoleMacro::operator=
namespace f4m_141261a60 {
// A counted string whose characters live on the heap while it is non-empty.  src: PDB 1.10.155
struct BSStringT
{
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// One console macro (a named group of console commands).  src: PDB 1.10.155
struct ConsoleMacro
{
    BSStringT Macro;
    BSStringT Text;
    int iArgumentCount;
    int iLineCount;
    bool bCommand;
    bool bDefault;

    ConsoleMacro& operator=(const ConsoleMacro& that);
};

extern "C" const char DAT_142c4bb83[];
void BSStringT_Set(BSStringT* dest, const char* source, bool aAppend);

// ConsoleMacro::operator=  // src: PDB 1.10.155
ConsoleMacro& ConsoleMacro::operator=(const ConsoleMacro& that)
{
    const char* macroText = that.Macro.pString != nullptr ? that.Macro.pString : DAT_142c4bb83;
    BSStringT_Set(&this->Macro, macroText, 0);

    const char* commandText = that.Text.pString != nullptr ? that.Text.pString : DAT_142c4bb83;
    BSStringT_Set(&this->Text, commandText, 0);

    this->iArgumentCount = that.iArgumentCount;
    this->iLineCount = that.iLineCount;
    this->bCommand = that.bCommand;
    this->bDefault = that.bDefault;
    return *this;
}
}   // namespace f4m_141261a60

// @f4 0x141261b80
// Rumble::AutoRumblePause::`scalar deleting destructor'
namespace f4m_141261b90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void Rumble_AutoRumblePause_dtor(void*, int);

void* Rumble_AutoRumblePause_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Rumble_AutoRumblePause_dtor(apArg1, apArg2);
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
}   // namespace f4m_141261b90

// @f4 0x141261be0
// Console::`scalar deleting destructor'
namespace f4m_141261bf0 {
// Scaleform memory heap: only its Free slot (vtable +0x60) is used here
struct ScaleformMemoryHeapVtbl {
    void* unk00[12];
    void (*Free)(void* heap, void* memory);
};
struct ScaleformMemoryHeap {
    ScaleformMemoryHeapVtbl* vtbl;
};
// Scaleform::Memory::pGlobalHeap
extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// Console: a GameMenuBase (vtable at +0) that is also a BSInputEventUser (vtable at +0x10).  src: RTTI
struct Console {
    const void* const* vtable;
    void* unk08;
    const void* const* inputEventUserVtable;
};

// vtables of Console and of its BSInputEventUser subobject (src: RTTI)
extern const void* const DAT_142d85958[];
extern const void* const DAT_142d85a08[];
// GameMenuBase destructor
void GameMenuBase_dtor(Console* menu);

// src: RTTI: scalar deleting destructor of Console (vtable slot 0)
Console* Console_ScalarDeletingDestructor(Console* menu, uint32_t flags)
{
    menu->vtable = DAT_142d85958;
    menu->inputEventUserVtable = DAT_142d85a08;
    GameMenuBase_dtor(menu);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->vtbl->Free(Scaleform_Memory_pGlobalHeap, menu);
    }
    return menu;
}
}   // namespace f4m_141261bf0

// @f4 0x141261c30
// ConsoleCommand::`scalar deleting destructor'
namespace f4m_141261c40 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);

// Stand-in for the element type; its destructor is Script_dtor.
class Element_FUN_1404e16f0
{
public:
    ~Element_FUN_1404e16f0() throw();

    char data[0x80];
};

class Pair_141261c40
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
    }

    void* ConsoleCommand_scalar_deleting_destructor(uint32_t flags);

    Element_FUN_1404e16f0 first;
    Element_FUN_1404e16f0 second;
};

void* Pair_141261c40::ConsoleCommand_scalar_deleting_destructor(uint32_t flags)
{
    this->Pair_141261c40::~Pair_141261c40();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141261c40

// @f4 0x141261ca0
// `anonymous namespace'::ConsoleHotkey::`scalar deleting destructor'
namespace f4m_141261cb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void ConsoleHotkey_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ConsoleHotkey_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ConsoleHotkey_dtor(apArg1, apArg2);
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
}   // namespace f4m_141261cb0

// @f4 0x141261d00
// `anonymous namespace'::ConsoleHotkeyManager::`scalar deleting destructor'
namespace f4m_141261d10 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

extern char DAT_142d85bf8[];
extern char* DAT_145adb510;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* ConsoleHotkeyManager_scalar_deleting_destructor(char* arg0, uint8_t arg1)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d85bf8;
    DAT_145adb510 = 0;
    if ((arg1 & 1) != 0) {
        int value1 = DAT_1438cce00;
        if (value1 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(arg0, false);
    }
    return arg0;
}
}   // namespace f4m_141261d10

// @f4 0x141261d60
// `anonymous namespace'::ConsoleLogPrinter::`scalar deleting destructor'
namespace f4m_141261d70 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Receiver of forwarded text.  src: RTTI
class IStringForwarder
{
public:
    virtual ~IStringForwarder() {}
    virtual void ForwardString(const char* text) = 0;
};

// Prints forwarded text to the console log (ConsoleLogPrinter, RTTI).
class ConsoleLogPrinter : public IStringForwarder
{
public:
    void ForwardString(const char* text);

    ConsoleLogPrinter* ConsoleLogPrinter_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor: tears down to the forwarder interface and frees the object when asked to.
ConsoleLogPrinter* ConsoleLogPrinter::ConsoleLogPrinter_scalar_deleting_destructor(uint32_t flags)
{
    this->IStringForwarder::~IStringForwarder();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_141261d70

// @f4 0x141261db0
// `anonymous namespace'::ConsoleMacro::`scalar deleting destructor'
namespace f4m_141261dc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void ConsoleMacro_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ConsoleMacro_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ConsoleMacro_dtor(apArg1, apArg2);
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
}   // namespace f4m_141261dc0

// @f4 0x141261e10
// IStringForwarder::`scalar deleting destructor'
namespace f4m_141261e20 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IStringForwarder, vtable slot 0 is its scalar deleting destructor)
class IStringForwarder
{
public:
	virtual ~IStringForwarder() {}

	void* IStringForwarder_scalar_deleting_destructor(unsigned int flags);
};

void* IStringForwarder::IStringForwarder_scalar_deleting_destructor(unsigned int flags)
{
	this->IStringForwarder::~IStringForwarder();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141261e20

// @f4 0x141261f20
// BSTArray<`anonymous namespace'::ConsoleHotkey,BSTArrayHeapAllocator>::Add   bstarray.inl:616
namespace f4m_141261f30 {
// A key binding that starts unbound.  src: reasoned (-1 means no key)
struct HotkeyBinding {
    HotkeyBinding() : value(0xFFFFFFFFFFFFFFFFull) {}

    uint64_t value;
};

// `anonymous namespace'::ConsoleHotkey  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct ConsoleHotkey {
    ConsoleHotkey() : name(0), nameLength(0), text(0), textLength(0), modifiers(0) {}

    char* name;  // src: reasoned (cleared)
    uint32_t nameLength;  // src: reasoned (0)
    char* text;  // src: reasoned (cleared)
    uint32_t textLength;  // src: reasoned (0)
    HotkeyBinding key;  // src: reasoned
    uint32_t modifiers;  // src: reasoned (0)
};

// BSTArray<`anonymous namespace'::ConsoleHotkey, BSTArrayHeapAllocator>
struct ConsoleHotkeyArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t ConsoleHotkeyArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ConsoleHotkey));
    if (index != (uint32_t)-1) {
        new (&static_cast<ConsoleHotkey*>(data)[index]) ConsoleHotkey;
    }
    return index;
}
}   // namespace f4m_141261f30

// @f4 0x141261f90
// BSTArray<`anonymous namespace'::ConsoleMacro,BSTArrayHeapAllocator>::Add   bstarray.inl:616
namespace f4m_141261fa0 {
// `anonymous namespace'::ConsoleMacro  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct ConsoleMacro {
    ConsoleMacro() : name(0), nameLength(0), text(0), textLength(0), extra(0) {}

    char* name;  // src: reasoned (cleared)
    uint32_t nameLength;  // src: reasoned (0)
    char* text;  // src: reasoned (cleared)
    uint32_t textLength;  // src: reasoned (0)
    void* extra;  // src: reasoned (cleared)
    uint8_t unknown28[8];  // src: reasoned (left alone by the constructor)
};

// BSTArray<`anonymous namespace'::ConsoleMacro, BSTArrayHeapAllocator>
struct ConsoleMacroArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t ConsoleMacroArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ConsoleMacro));
    if (index != (uint32_t)-1) {
        new (&static_cast<ConsoleMacro*>(data)[index]) ConsoleMacro;
    }
    return index;
}
}   // namespace f4m_141261fa0

// @f4 0x141261ff0
// BSTArray<ConsoleCommand,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141262000 {
uint32_t BSTArrayBase_AddUninitialized(char*, void*, uint32_t, uint32_t);
extern char DAT_142c4a948[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_AddUninitialized(char* arg0)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = DAT_142c4a948;
    uint32_t result2 = BSTArrayBase_AddUninitialized((arg0 + 0x10), &out1, value1, 0x100);
    return result2;
}
}   // namespace f4m_141262000

// @f4 0x141262030
// BSTArray<`anonymous namespace'::ConsoleHotkey,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141262040 {
struct Anonymous_namespace_ConsoleHotkey;  // `anonymous_namespace'::ConsoleHotkey

// BSTArray<`anonymous_namespace'::ConsoleHotkey, BSTArrayHeapAllocator>
struct Anonymous_namespace_ConsoleHotkeyArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_ConsoleHotkeyArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(`anonymous_namespace'::ConsoleHotkey) */);
}
}   // namespace f4m_141262040

// @f4 0x141262070
// BSTArray<`anonymous namespace'::ConsoleMacro,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141262080 {
struct Anonymous_namespace_ConsoleMacro;  // `anonymous_namespace'::ConsoleMacro

// BSTArray<`anonymous_namespace'::ConsoleMacro, BSTArrayHeapAllocator>
struct Anonymous_namespace_ConsoleMacroArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_ConsoleMacroArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(`anonymous_namespace'::ConsoleMacro) */);
}
}   // namespace f4m_141262080

// @f4 0x141262130
// BSTArray<`anonymous namespace'::ConsoleHotkey,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141262140 {
// `anonymous_namespace'::ConsoleHotkey (48 bytes)
struct Anonymous_namespace_ConsoleHotkey {
    // `anonymous_namespace'::ConsoleHotkey::~ConsoleHotkey  // src: modding community (Buffout 4 PDB)
    void ConsoleHotkey_dtor();

    uint8_t bytes[48];
};

// BSTArray<`anonymous_namespace'::ConsoleHotkey, BSTArrayHeapAllocator>
struct Anonymous_namespace_ConsoleHotkeyArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array: destroys every item; frees the block too when freeMemory is set.
void Anonymous_namespace_ConsoleHotkeyArray::Clear(bool freeMemory)
{
    if (data) {
        Anonymous_namespace_ConsoleHotkey* items = static_cast<Anonymous_namespace_ConsoleHotkey*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].ConsoleHotkey_dtor();
        }
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141262140

// @f4 0x1412621a0
// BSTArray<`anonymous namespace'::ConsoleMacro,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1412621b0 {
// `anonymous_namespace'::ConsoleMacro (48 bytes)
struct Anonymous_namespace_ConsoleMacro {
    // `anonymous_namespace'::ConsoleMacro::~ConsoleMacro  // src: modding community (Buffout 4 PDB)
    void ConsoleMacro_dtor();

    uint8_t bytes[48];
};

// BSTArray<`anonymous_namespace'::ConsoleMacro, BSTArrayHeapAllocator>
struct Anonymous_namespace_ConsoleMacroArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array: destroys every item; frees the block too when freeMemory is set.
void Anonymous_namespace_ConsoleMacroArray::Clear(bool freeMemory)
{
    if (data) {
        Anonymous_namespace_ConsoleMacro* items = static_cast<Anonymous_namespace_ConsoleMacro*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].ConsoleMacro_dtor();
        }
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1412621b0

// @f4 0x141262410
// BSTArray<ConsoleCommand,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141262420 {
void Script_dtor(void* member);

struct Entry_141262420
{
    uint8_t unk00[0x80];
    uint8_t unk80[0x80];
};

struct Owner_141262420
{
    Entry_141262420* entries;
};

void BSTArray_DestructItems(Owner_141262420* owner, uint32_t index, uint32_t count)
{
    Entry_141262420* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        Script_dtor(&entry->unk80);
        Script_dtor(&entry->unk00);
        ++entry;
    }
}
}   // namespace f4m_141262420

// @f4 0x141262460
// BSTArray<`anonymous namespace'::ConsoleHotkey,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141262470 {
// The same machine code as BSTArray<BSPathingLocation,BSTArrayHeapAllocator>::DestructItems(uint,uint) (0x140790860); the declarations below are named after that copy's types.

// BSPathingLocation (48 bytes)
struct BSPathingLocation {
    // BSPathingLocation::~BSPathingLocation  // src: modding community (Buffout 4 PDB)
    void ConsoleHotkey_dtor();

    uint8_t bytes[48];
};

// BSTArray<BSPathingLocation, BSTArrayHeapAllocator>
struct BSPathingLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_DestructItems_2(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPathingLocationArray::BSTArray_DestructItems_2(uint32_t start, uint32_t count)
{
    BSPathingLocation* item = &static_cast<BSPathingLocation*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->ConsoleHotkey_dtor();
        ++item;
    }
}
}   // namespace f4m_141262470

// @f4 0x1412624a0
// BSTArray<`anonymous namespace'::ConsoleMacro,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1412624b0 {
// The same machine code as BSTArray<BSPathingLocation,BSTArrayHeapAllocator>::DestructItems(uint,uint) (0x140790860); the declarations below are named after that copy's types.

// BSPathingLocation (48 bytes)
struct BSPathingLocation {
    // BSPathingLocation::~BSPathingLocation  // src: modding community (Buffout 4 PDB)
    void ConsoleMacro_dtor();

    uint8_t bytes[48];
};

// BSTArray<BSPathingLocation, BSTArrayHeapAllocator>
struct BSPathingLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_DestructItems_3(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPathingLocationArray::BSTArray_DestructItems_3(uint32_t start, uint32_t count)
{
    BSPathingLocation* item = &static_cast<BSPathingLocation*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->ConsoleMacro_dtor();
        ++item;
    }
}
}   // namespace f4m_1412624b0

// @f4 0x141262500
// `anonymous namespace'::ConsoleLogPrinter::Forward   console.cpp:80
namespace f4m_141262510 {
extern void* DAT_1458e0ae0;
void ConsoleLog_PrintLine(void*, const char*, void*);

void ConsoleLogPrinter_Forward(void* apArg1, void* apArg2)
{
    ConsoleLog_PrintLine(DAT_1458e0ae0, "> %s", apArg2);
}
}   // namespace f4m_141262510

// @f4 0x141262520
// BSTArray<`anonymous namespace'::ConsoleMacro,BSTArrayHeapAllocator>::GetAt   bstarray.inl:481
namespace f4m_141262530 {
struct Item
{
    uint8_t unknown000[0x30];
};

Item* BSTArray_GetAt(Item** items, uint32_t index)
{
    return &(*items)[index];
}
}   // namespace f4m_141262530

// @f4 0x141262530
// ButtonEvent::GetBSButtonCode   bsinputevent.h:142
namespace f4m_141262540 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t ButtonEvent_GetBSButtonCode(char* arg0)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
    uint32_t value2 = value1 == 2 ? 0x10000 : 0;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg0 + 0x30));
    uint32_t value4 = value2 | value3;
    return value4;
}
}   // namespace f4m_141262540

// @f4 0x141262550
// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSScrapArrayAllocator>::GetFirst   bstarray.inl:519
namespace f4m_141262560 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSTArray_GetFirst(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_141262560

// @f4 0x141262560
// NiPick::GetTarget   nipick.inl:86
namespace f4m_141262570 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* NiPick_GetTarget(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_141262570

// @f4 0x141262570
// Script::GetTextLength   tesscript.h:203
namespace f4m_141262580 {
// Reasoned: the length of the name at 0x38, 0 without one.
struct FUN_141262580_Object
{
    size_t Script_GetTextLength() const;

    uint8_t     unk00[0x38];
    const char* name; // 0x38
};

size_t FUN_141262580_Object::Script_GetTextLength() const
{
    return name ? strlen(name) : 0;
}
}   // namespace f4m_141262580

// @f4 0x141262590
// BSTSingletonSDM<`anonymous namespace'::ConsoleHotkeyManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_1412625a0 {
extern void* DAT_145adb510;
extern void* DAT_145adb520;
extern int DAT_145adb528;
extern void* DAT_142d85bf8;

void BSTSingletonSDM_InitSDM()
{
    if (DAT_145adb510 == 0)
    {
        DAT_145adb528 = -1;
        DAT_145adb520 = &DAT_142d85bf8;
        DAT_145adb510 = &DAT_145adb520;
    }
}
}   // namespace f4m_1412625a0

// @f4 0x1412625d0
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::ConsoleHotkeyManager,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::ConsoleHotkeyManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_1412625e0 {
extern void* DAT_145adb510;
extern void* DAT_145adb520;
extern int DAT_145adb528;
extern void* DAT_142d85bf8;

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_145adb510 == 0)
    {
        DAT_145adb528 = -1;
        DAT_145adb520 = &DAT_142d85bf8;
        DAT_145adb510 = &DAT_145adb520;
    }
}
}   // namespace f4m_1412625e0

// @f4 0x141262610
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_141262620 {
// Inserts one 4-byte element into a heap-allocated BSTArray at the given index.

// Opens a gap of one element at index, growing the block through the functor if needed.
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity,
                   uint32_t index, uint32_t itemSize);

// A heap-allocated array of 4-byte elements.
struct BSTArrayInt_141262620 {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    int* Items() { return static_cast<int*>(heap.data); }
};

bool BSTArray_Insert(BSTArrayInt_141262620* array, uint32_t index, const int* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->heap);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, functor, array->heap.data, array->heap.capacity, index, sizeof(int));
    if (inserted) {
        new (&array->Items()[index]) int(*value);
    }
    return inserted;
}
}   // namespace f4m_141262620

// @f4 0x141262700
// BSTArray<`anonymous namespace'::ConsoleHotkey,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141262710 {
struct Anonymous_namespace_ConsoleHotkey;  // `anonymous_namespace'::ConsoleHotkey

// BSTArray<`anonymous_namespace'::ConsoleHotkey, BSTArrayHeapAllocator>
struct Anonymous_namespace_ConsoleHotkeyArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_ConsoleHotkeyArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 48  /* sizeof(`anonymous_namespace'::ConsoleHotkey) */);
}
}   // namespace f4m_141262710

// @f4 0x141262730
// BSTArray<`anonymous namespace'::ConsoleMacro,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141262740 {
struct Anonymous_namespace_ConsoleMacro;  // `anonymous_namespace'::ConsoleMacro

// BSTArray<`anonymous_namespace'::ConsoleMacro, BSTArrayHeapAllocator>
struct Anonymous_namespace_ConsoleMacroArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_ConsoleMacroArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 48  /* sizeof(`anonymous_namespace'::ConsoleMacro) */);
}
}   // namespace f4m_141262740

// @f4 0x141262a30
// UserEvents::QPickNext   usereventdefines.h:150
namespace f4m_141262a40 {
extern uint32_t DAT_145adb4f8;
extern void* DAT_145adb4f0;
extern void QPickNext_2_destroy_PickNextStr();
void BSFixedString_ctor(void** str, const char* text);
int atexit_f(void (*func)());

// src: STRING "PickNext": returns the lazily constructed cached string.
void** GetPickNextString()
{
    if (!(DAT_145adb4f8 & 1)) {
        DAT_145adb4f8 |= 1;
        BSFixedString_ctor(&DAT_145adb4f0, "PickNext");
        atexit_f(QPickNext_2_destroy_PickNextStr);
    }
    return &DAT_145adb4f0;
}
}   // namespace f4m_141262a40

// @f4 0x141262a90
// UserEvents::QPickPrevious   usereventdefines.h:151
namespace f4m_141262aa0 {
extern int DAT_145adb508;
extern unsigned char DAT_145adb500[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QPickPrevious_2_destroy_PickPreviousStr();

void* UserEvents_QPickPrevious()
{
    if ((DAT_145adb508 & 1) == 0)
    {
        DAT_145adb508 = DAT_145adb508 | 1;
        BSFixedString_ctor(DAT_145adb500, "PickPrevious");
        atexit_f(QPickPrevious_2_destroy_PickPreviousStr);
    }
    return DAT_145adb500;
}
}   // namespace f4m_141262aa0

// @f4 0x141262b30
// BSTArray<`anonymous namespace'::ConsoleHotkey,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_141262b40 {
// BSTArray_Remove: removes a run of 0x30-byte records from an array, keeping the order. When the run is as long as the
// array, every record is destroyed (ConsoleHotkey_dtor) and the size becomes 0; otherwise the run's records are destroyed,
// the records after the run move down over it and the size drops by the run's length. The array uses include/
// BSTArray.h; the record is a private stand-in.

struct Record
{
    void ConsoleHotkey_dtor();   // destroys the record

    uint8_t unknown000[0x30];
};

struct RecordArray
{
    void BSTArray_Remove(uint32_t index, uint32_t count);

    Record* data() { return static_cast<Record*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void RecordArray::BSTArray_Remove(uint32_t index, uint32_t count)
{
    uint32_t size = base.size;
    if (count == size)
    {
        Record* records = data();
        if (records)
        {
            for (uint32_t i = 0; i < size; ++i)
                records[i].ConsoleHotkey_dtor();
            base.size = 0;
        }
    }
    else
    {
        Record* records = data() + index;
        for (uint32_t i = 0; i < count; ++i)
            records[i].ConsoleHotkey_dtor();
        base.MoveItems(allocator.data, index, index + count, base.size - index - count, sizeof(Record));
        base.size -= count;
    }
}
}   // namespace f4m_141262b40

// @f4 0x141262bf0
// BSTArray<`anonymous namespace'::ConsoleMacro,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_141262c00 {
struct ArrayRecord {
    uint64_t state[6];
};
void ConsoleMacro_dtor(ArrayRecord*);
void BSTArrayBase_MoveItems(uint32_t* count, ArrayRecord* entries, uint32_t destination,
                   uint32_t source, uint32_t moveCount, uint32_t stride);

struct RecordArray {
    ArrayRecord* records;
    uint32_t capacity;
    uint32_t allocation;
    uint32_t count;

    static void Destroy(ArrayRecord* first, uint32_t length)
    {
        if (length) {
            size_t remaining = length;
            do {
                ConsoleMacro_dtor(first++);
            } while (--remaining);
        }
    }

    void Clear()
    {
        if (records) {
            Destroy(records, count);
            count = 0;
        }
    }

    void BSTArray_Remove_2(uint32_t index, uint32_t length);
};

void RecordArray::BSTArray_Remove_2(uint32_t index, uint32_t length)
{
    if (length == count) {
        Clear();
    } else {
        Destroy(records + index, length);
        BSTArrayBase_MoveItems(&count, records, index, index + length, count - index - length,
                      sizeof(ArrayRecord));
        count -= length;
    }
}
}   // namespace f4m_141262c00

// @f4 0x141262cc0
// BSTArray<`anonymous namespace'::ConsoleHotkey,BSTArrayHeapAllocator>::Swap   bstarray.inl:1300
namespace f4m_141262cd0 {
struct Entry
{
    uint8_t unknown000[0x30];
};

struct Container
{
    Entry* entries;
};

void BSTArrayInternal_SwapElements(Entry* first, Entry* second, uint8_t* result, uint32_t size);

void BSTArray_Swap(Container* object, uint32_t firstIndex, uint32_t secondIndex)
{
    uint8_t result[0x30];
    Entry* entries = object->entries;
    Entry* secondEntry = &entries[secondIndex];
    BSTArrayInternal_SwapElements(&entries[firstIndex], secondEntry, result, 0x30);
}
}   // namespace f4m_141262cd0

// @f4 0x141262d00
// BSTArray<`anonymous namespace'::ConsoleMacro,BSTArrayHeapAllocator>::Swap   bstarray.inl:1300
namespace f4m_141262d10 {
struct Entry
{
    uint8_t unknown000[0x30];
};

struct Container
{
    Entry* entries;
};

void BSTArrayInternal_SwapElements(Entry* first, Entry* second, uint8_t* result, uint32_t size);

void BSTArray_Swap_2(Container* object, uint32_t firstIndex, uint32_t secondIndex)
{
    uint8_t result[0x30];
    Entry* entries = object->entries;
    Entry* secondEntry = &entries[secondIndex];
    BSTArrayInternal_SwapElements(&entries[firstIndex], secondEntry, result, 0x30);
}
}   // namespace f4m_141262d10

// @f4 0x141262d40
// BSTArrayInternal::SwapItems<`anonymous namespace'::ConsoleHotkey,48>::Swap   bstarray.inl:1231
namespace f4m_141262d50 {
void BSTArrayInternal_SwapElements(void* first, void* second, void* temporary, uint32_t itemSize);  // swaps two items through the temporary

// src: reasoned name (one instance of a BSTArray template). Swaps two 0x30-byte items, using a temporary on the
// stack.
void BSTArrayInternal_SwapItems_Swap(void* first, void* second)
{
    char temporary[0x30];
    BSTArrayInternal_SwapElements(first, second, temporary, 0x30);
}
}   // namespace f4m_141262d50

// @f4 0x141262d60
// BSTArrayInternal::SwapItems<`anonymous namespace'::ConsoleMacro,48>::Swap   bstarray.inl:1231
namespace f4m_141262d70 {
void BSTArrayInternal_SwapElements(void* first, void* second, void* temporary, uint32_t itemSize);  // swaps two items through the temporary

// src: reasoned name (one instance of a BSTArray template). Swaps two 0x30-byte items, using a temporary on the
// stack.
void BSTArrayInternal_SwapItems_Swap_2(void* first, void* second)
{
    char temporary[0x30];
    BSTArrayInternal_SwapElements(first, second, temporary, 0x30);
}
}   // namespace f4m_141262d70

// @f4 0x142ac6f60
// `dynamic initializer for 'Console::ConsolePickRefs''   console.cpp:681
namespace f4m_142ac6f70 {
extern unsigned char Console_ConsolePickRefs[];
extern unsigned char DAT_145adb498[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_ConsolePickRefs();

void init_ConsolePickRefs()
{
    BSTArrayHeapAllocator_ctor(Console_ConsolePickRefs);
    BSTArrayBase_ctor(DAT_145adb498);
    atexit_f(destroy_ConsolePickRefs);
}
}   // namespace f4m_142ac6f70

// @f4 0x142ac7080
// `dynamic initializer for 'Console::QueuedCommandArray''   console.cpp:694
namespace f4m_142ac7090 {
extern unsigned char Console_QueuedCommandArray[];
extern unsigned char DAT_145adb4c0[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_QueuedCommandArray();

void init_QueuedCommandArray()
{
    BSTArrayHeapAllocator_ctor(Console_QueuedCommandArray);
    BSTArrayBase_ctor(DAT_145adb4c0);
    atexit_f(destroy_QueuedCommandArray);
}
}   // namespace f4m_142ac7090

// @f4 0x142ac70b0
// `dynamic initializer for 'Console::hPickRef''   console.cpp:684
namespace f4m_142ac70c0 {
extern int BSUntypedPointerHandle_hNull;
extern int Console_hPickRef;

void init_hPickRef()
{
	Console_hPickRef = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_142ac70c0

// @f4 0x142ac70c0
// `dynamic initializer for 'Console::spNonRefPick3D''   console.cpp:682
namespace f4m_142ac70d0 {
void destroy_spNonRefPick3D();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spNonRefPick3D()
{
    atexit_f(destroy_spNonRefPick3D);
}
}   // namespace f4m_142ac70d0

// @f4 0x142ac70d0
// `anonymous namespace'::`dynamic initializer for 'ConsoleHotkeyArray''   console.cpp:212
namespace f4m_142ac70e0 {
extern unsigned char DAT_145adb468[];
extern unsigned char DAT_145adb478[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_ConsoleHotkeyArray();

void init_ConsoleHotkeyArray()
{
    BSTArrayHeapAllocator_ctor(DAT_145adb468);
    BSTArrayBase_ctor(DAT_145adb478);
    atexit_f(destroy_ConsoleHotkeyArray);
}
}   // namespace f4m_142ac70e0

// @f4 0x142ac7100
// `anonymous namespace'::`dynamic initializer for 'ConsoleMacroArray''   console.cpp:167
namespace f4m_142ac7110 {
extern unsigned char DAT_145adb450[];
extern unsigned char DAT_145adb460[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_ConsoleMacroArray();

void init_ConsoleMacroArray()
{
    BSTArrayHeapAllocator_ctor(DAT_145adb450);
    BSTArrayBase_ctor(DAT_145adb460);
    atexit_f(destroy_ConsoleMacroArray);
}
}   // namespace f4m_142ac7110

// @f4 0x142ac7130
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ac7140 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142ac7140

// @f4 0x142ac7150
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ac7160 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ac7160

// @f4 0x142ac7170
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ac7180 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ac7180

// @f4 0x142ac7180
// `anonymous namespace'::`dynamic initializer for 'bUseConsoleHotkeys''   console.cpp:88
namespace f4m_142ac7190 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_1438058d8;   // INISetting "bUseConsoleHotkeys:Menu"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bUseConsoleHotkeys();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseConsoleHotkeys:Menu": registers it with the INISettingCollection.
// src: STRING "bUseConsoleHotkeys:Menu" (the key of the setting at DAT_1438058d8)
void InitINISetting_bUseConsoleHotkeys_Menu()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1438058d8);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUseConsoleHotkeys);
}
}   // namespace f4m_142ac7190

// @f4 0x142ac71e0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ac71f0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ac71f0

// @f4 0x142ac7200
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ac7210 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ac7210

// @f4 0x142ac7220
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ac7230 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ac7230

// @f4 0x142ac7240
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ac7250 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ac7250

// @f4 0x142ac7260
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ac7270 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ac7270

// @f4 0x142ac7280
// `dynamic initializer for 'g_ConsoleFactory''   console.cpp:679
namespace f4m_142ac7290 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreateMenu();

uint64_t init_g_ConsoleFactory()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    }

    return UI_RegisterMenu(DAT_1458d0898, "Console", (void*)&TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142ac7290

// @f4 0x142ac72c0
// `anonymous namespace'::`dynamic initializer for 'iConsoleHistoryCharBufferSize''   console.cpp:71
namespace f4m_142ac72d0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_143805860;   // INISetting "iConsoleHistoryCharBufferSize:Menu"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_iConsoleHistoryCharBufferSize();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iConsoleHistoryCharBufferSize:Menu": registers it with the INISettingCollection.
// src: STRING "iConsoleHistoryCharBufferSize:Menu" (the key of the setting at DAT_143805860)
void InitINISetting_iConsoleHistoryCharBufferSize_Menu()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143805860);
    etMemContextS = uiSaved;
    atexit_f(destroy_iConsoleHistoryCharBufferSize);
}
}   // namespace f4m_142ac72d0

// @f4 0x142ac7320
// `anonymous namespace'::`dynamic initializer for 'iConsoleSelectedRefColor''   console.cpp:72
namespace f4m_142ac7330 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_143805878;   // INISetting "iConsoleSelectedRefColor:Menu"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_iConsoleSelectedRefColor();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iConsoleSelectedRefColor:Menu": registers it with the INISettingCollection.
// src: STRING "iConsoleSelectedRefColor:Menu" (the key of the setting at DAT_143805878)
void InitINISetting_iConsoleSelectedRefColor_Menu()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143805878);
    etMemContextS = uiSaved;
    atexit_f(destroy_iConsoleSelectedRefColor);
}
}   // namespace f4m_142ac7330

// @f4 0x142ac7380
// `anonymous namespace'::`dynamic initializer for 'iConsoleSizeScreenPercent''   console.cpp:67
namespace f4m_142ac7390 {
struct IniSetting;

struct SettingCollection
{
    virtual void Destroy();
    virtual void Add(IniSetting* setting);
};

extern __declspec(thread) int32_t etMemContextS;
extern SettingCollection* SettingT_pCollection;
extern IniSetting DAT_143805800;

void SettingT_InitCollection();
void destroy_iConsoleSizeScreenPercent();
int atexit_f(void (*cleanup)());

int init_iConsoleSizeScreenPercent()
{
    int32_t* context = &etMemContextS;
    int32_t previous = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143805800);
    *context = previous;

    return atexit_f(destroy_iConsoleSizeScreenPercent);
}
}   // namespace f4m_142ac7390

// @f4 0x142ac73e0
// `anonymous namespace'::`dynamic initializer for 'iConsoleTextSize''   console.cpp:69
namespace f4m_142ac73f0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_143805830;   // INISetting "iConsoleTextSize:Menu"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_iConsoleTextSize();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iConsoleTextSize:Menu": registers it with the INISettingCollection.
// src: STRING "iConsoleTextSize:Menu" (the key of the setting at DAT_143805830)
void InitINISetting_iConsoleTextSize_Menu()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143805830);
    etMemContextS = uiSaved;
    atexit_f(destroy_iConsoleTextSize);
}
}   // namespace f4m_142ac73f0

// @f4 0x142ac7440
// `anonymous namespace'::`dynamic initializer for 'rConsoleHistoryTextColor''   console.cpp:70
namespace f4m_142ac7450 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_143805848;   // INISetting "rConsoleHistoryTextColor:Menu"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_rConsoleHistoryTextColor();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "rConsoleHistoryTextColor:Menu": registers it with the INISettingCollection.
// src: STRING "rConsoleHistoryTextColor:Menu" (the key of the setting at DAT_143805848)
void InitINISetting_rConsoleHistoryTextColor_Menu()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143805848);
    etMemContextS = uiSaved;
    atexit_f(destroy_rConsoleHistoryTextColor);
}
}   // namespace f4m_142ac7450

// @f4 0x142ac74a0
// `anonymous namespace'::`dynamic initializer for 'rConsoleTextColor''   console.cpp:68
namespace f4m_142ac74b0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_143805818;   // INISetting "rConsoleTextColor:Menu"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_rConsoleTextColor();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "rConsoleTextColor:Menu": registers it with the INISettingCollection.
// src: STRING "rConsoleTextColor:Menu" (the key of the setting at DAT_143805818)
void InitINISetting_rConsoleTextColor_Menu()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143805818);
    etMemContextS = uiSaved;
    atexit_f(destroy_rConsoleTextColor);
}
}   // namespace f4m_142ac74b0

// @f4 0x142ac7500
// `anonymous namespace'::`dynamic initializer for 'sConsoleDefaultINIFile''   console.cpp:86
namespace f4m_142ac7510 {
struct IniSetting;
struct IniSettingCollection
{
    virtual void Destroy();
    virtual void Register(IniSetting* setting);
};

extern IniSetting DAT_1438058a8;
extern IniSettingCollection* SettingT_pCollection;
extern __declspec(thread) int32_t etMemContextS;

void SettingT_InitCollection();
void destroy_sConsoleDefaultINIFile();
void atexit_f(void (*cleanup)());

void init_sConsoleDefaultINIFile()
{
    int32_t* context = &etMemContextS;
    const int32_t previous = etMemContextS;
    *context = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Register(&DAT_1438058a8);
    *context = previous;
    return atexit_f(destroy_sConsoleDefaultINIFile);
}
}   // namespace f4m_142ac7510

// @f4 0x142ac7560
// `anonymous namespace'::`dynamic initializer for 'sConsoleINIFile''   console.cpp:85
namespace f4m_142ac7570 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_143805890;   // INISetting "sConsoleINI:Menu"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_sConsoleINIFile();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sConsoleINI:Menu": registers it with the INISettingCollection.
// src: STRING "sConsoleINI:Menu" (the key of the setting at DAT_143805890)
void InitINISetting_sConsoleINI_Menu()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143805890);
    etMemContextS = uiSaved;
    atexit_f(destroy_sConsoleINIFile);
}
}   // namespace f4m_142ac7570

// @f4 0x142ac75c0
// `anonymous namespace'::`dynamic initializer for 'sConsoleNetworkPath''   console.cpp:87
namespace f4m_142ac75d0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_1438058c0;   // INISetting "sConsoleNetworkPath:Menu"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_sConsoleNetworkPath();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sConsoleNetworkPath:Menu": registers it with the INISettingCollection.
// src: STRING "sConsoleNetworkPath:Menu" (the key of the setting at DAT_1438058c0)
void InitINISetting_sConsoleNetworkPath_Menu()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1438058c0);
    etMemContextS = uiSaved;
    atexit_f(destroy_sConsoleNetworkPath);
}
}   // namespace f4m_142ac75d0

// @f4 0x142ac7620
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ac7630 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adb4e4;
extern float DAT_145adb4e8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adb4e4 = fBS2HkScaleSC_f;
	DAT_145adb4e8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ac7630

// @f4 0x142ac7650
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ac7660 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adb4d4;
extern float DAT_145adb4d8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adb4d4 = fHk2BSScaleSC;
	DAT_145adb4d8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ac7660

// @f4 0x142bf0940
// `dynamic atexit destructor for 'Console::ConsolePickRefs''
namespace f4m_142bf0950 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray Console_ConsolePickRefs;
void BSTArray_DestructItems_4(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void destroy_ConsolePickRefs()
{
    if (Console_ConsolePickRefs.heap.data) {
        BSTArray_DestructItems_4(&Console_ConsolePickRefs, 0, Console_ConsolePickRefs.base.size);
        Console_ConsolePickRefs.heap.Deallocate();
        Console_ConsolePickRefs.base.size = 0;
    }
    BSTArrayBase_dtor(&Console_ConsolePickRefs.base);
    BSTArrayHeapAllocator_dtor(&Console_ConsolePickRefs.heap);
}
}   // namespace f4m_142bf0950

// @f4 0x142bf09a0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf09b0 {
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
}   // namespace f4m_142bf09b0

// @f4 0x142bf0a60
// `dynamic atexit destructor for 'Console::QueuedCommandArray''
namespace f4m_142bf0a70 {
struct Form
{
    void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t id;
    uint16_t runtimeFlags;
    uint8_t type;
};

struct ScriptHeader
{
    uint32_t variableCount;
    uint32_t referenceCount;
    uint32_t bytecodeSize;
    uint32_t lastId;
    bool questScript;
    bool magicEffectScript;
    bool compiled;
};
struct ScriptList
{
    void* value;
    ScriptList* next;
};
struct Script : Form
{
    ScriptHeader header;
    char* source;
    uint8_t* bytecode;
    float profilerTimer;
    float questDelay;
    float elapsedSeconds;
    void* quest;
    ScriptList references;
    ScriptList variables;
};

struct ScriptPair
{
    Script first;
    Script second;
};

extern ScriptPair* Console_QueuedCommandArray;
extern uint32_t DAT_145adb4c0;
void Script_dtor(Script* script);
void BSTArrayHeapAllocator_Deallocate(ScriptPair** data);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(ScriptPair** data);

void destroy_QueuedCommandArray()
{
    if (ScriptPair* pair = Console_QueuedCommandArray)
    {
        uint32_t count = DAT_145adb4c0;
        if (count)
        {
            size_t remaining = count;
            do
            {
                Script_dtor(&pair->second);
                Script_dtor(&pair->first);
                ++pair;
            } while (--remaining);
        }
        BSTArrayHeapAllocator_Deallocate(&Console_QueuedCommandArray);
        DAT_145adb4c0 = 0;
    }
    BSTArrayBase_dtor(&DAT_145adb4c0);
    return BSTArrayHeapAllocator_dtor(&Console_QueuedCommandArray);
}
}   // namespace f4m_142bf0a70

// @f4 0x142bf0ae0
// `dynamic atexit destructor for 'Console::spNonRefPick3D''
namespace f4m_142bf0af0 {
struct RefObject_142bf0af0
{
    virtual ~RefObject_142bf0af0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bf0af0* Console_spNonRefPick3D;

void destroy_spNonRefPick3D()
{
    RefObject_142bf0af0* object = Console_spNonRefPick3D;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bf0af0

// @f4 0x142bf0b00
// `anonymous namespace'::`dynamic atexit destructor for 'ConsoleHotkeyArray''
namespace f4m_142bf0b10 {
extern BSTArrayHeapAllocator DAT_145adb468;
extern BSTArrayBase DAT_145adb478;
void ConsoleHotkey_dtor(void* item);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x145adb468: its items (ConsoleHotkey_dtor), its block, then the base and allocator.
void destroy_ConsoleHotkeyArray()
{
    char* item = static_cast<char*>(DAT_145adb468.data);
    if (item) {
        uint32_t count = DAT_145adb478.size;
        if (count) {
            size_t n = count;
            do {
                ConsoleHotkey_dtor(item);
                item += 0x30;
            } while (--n);
        }
        DAT_145adb468.Deallocate();
        DAT_145adb478.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145adb478);
    BSTArrayHeapAllocator_dtor(&DAT_145adb468);
}
}   // namespace f4m_142bf0b10

// @f4 0x142bf0b70
// `anonymous namespace'::`dynamic atexit destructor for 'ConsoleMacroArray''
namespace f4m_142bf0b80 {
// `dynamic atexit destructor for 'ConsoleMacroArray'`  // src: PDB 1.10.155

extern unsigned __int64 DAT_145adb450; // ConsoleMacroArray data buffer
extern unsigned DAT_145adb460;         // ConsoleMacroArray element count

void ConsoleMacro_dtor(void* element);                    // ~ConsoleMacro
void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* allocator); // Deallocate
void BSTArrayBase_dtor(BSTArrayBase* base);               // ~BSTArrayBase
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // ~BSTArrayHeapAllocator

void destroy_ConsoleMacroArray()
{
    unsigned char (*pBuffer)[0x30] = (unsigned char (*)[0x30])DAT_145adb450; // src: PDB 1.10.155
    if (pBuffer != nullptr) {
        unsigned count = DAT_145adb460;
        if (count != 0) {
            __int64 remaining = count;
            do {
                ConsoleMacro_dtor(pBuffer++);
                --remaining;
            } while (remaining != 0);
        }
        BSTArrayHeapAllocator_Deallocate((BSTArrayHeapAllocator*)&DAT_145adb450);
        DAT_145adb460 = 0;
    }
    BSTArrayBase_dtor((BSTArrayBase*)&DAT_145adb460);
    BSTArrayHeapAllocator_dtor((BSTArrayHeapAllocator*)&DAT_145adb450);
}
}   // namespace f4m_142bf0b80

// @f4 0x142bf0be0
// `UserEvents::QPickNext'::`2'::`dynamic atexit destructor for 'PickNextStr''
namespace f4m_142bf0bf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb4f0;
void BSFixedString_dtor(void *object);

void QPickNext_2_destroy_PickNextStr_2() { BSFixedString_dtor(&DAT_145adb4f0); }
}   // namespace f4m_142bf0bf0

// @f4 0x142bf0bf0
// `UserEvents::QPickPrevious'::`2'::`dynamic atexit destructor for 'PickPreviousStr''
namespace f4m_142bf0c00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb500;
void BSFixedString_dtor(void *object);

void QPickPrevious_2_destroy_PickPreviousStr() { BSFixedString_dtor(&DAT_145adb500); }
}   // namespace f4m_142bf0c00

// @f4 0x142bf0c00
// `anonymous namespace'::`dynamic atexit destructor for 'bUseConsoleHotkeys''
namespace f4m_142bf0c10 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438058d8;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseConsoleHotkeys:Menu" (the key of the setting at DAT_1438058d8)
void DestroyINISetting_bUseConsoleHotkeys_Menu()
{
	DAT_1438058d8 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438058d8));
	Setting_dtor(&DAT_1438058d8);
}
}   // namespace f4m_142bf0c10

// @f4 0x142bf0c40
// `anonymous namespace'::`dynamic atexit destructor for 'iConsoleHistoryCharBufferSize''
namespace f4m_142bf0c50 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143805860;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iConsoleHistoryCharBufferSize:Menu" (the key of the setting at DAT_143805860)
void DestroyINISetting_iConsoleHistoryCharBufferSize_Menu()
{
	DAT_143805860 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143805860));
	Setting_dtor(&DAT_143805860);
}
}   // namespace f4m_142bf0c50

// @f4 0x142bf0c80
// `anonymous namespace'::`dynamic atexit destructor for 'iConsoleSelectedRefColor''
namespace f4m_142bf0c90 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143805878;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iConsoleSelectedRefColor:Menu" (the key of the setting at DAT_143805878)
void DestroyINISetting_iConsoleSelectedRefColor_Menu()
{
	DAT_143805878 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143805878));
	Setting_dtor(&DAT_143805878);
}
}   // namespace f4m_142bf0c90

// @f4 0x142bf0cc0
// `anonymous namespace'::`dynamic atexit destructor for 'iConsoleSizeScreenPercent''
namespace f4m_142bf0cd0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143805800;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iConsoleSizeScreenPercent:Menu" (the key of the setting at DAT_143805800)
void DestroyINISetting_iConsoleSizeScreenPercent_Menu()
{
	DAT_143805800 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143805800));
	Setting_dtor(&DAT_143805800);
}
}   // namespace f4m_142bf0cd0

// @f4 0x142bf0d00
// `anonymous namespace'::`dynamic atexit destructor for 'iConsoleTextSize''
namespace f4m_142bf0d10 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143805830;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iConsoleTextSize:Menu" (the key of the setting at DAT_143805830)
void DestroyINISetting_iConsoleTextSize_Menu()
{
	DAT_143805830 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143805830));
	Setting_dtor(&DAT_143805830);
}
}   // namespace f4m_142bf0d10

// @f4 0x142bf0d40
// `anonymous namespace'::`dynamic atexit destructor for 'rConsoleHistoryTextColor''
namespace f4m_142bf0d50 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

extern SettingT<INISettingCollection> DAT_143805848;

// Exit-time destructor of one INI setting; its name is not known yet.
void destroy_rConsoleHistoryTextColor()
{
    DAT_143805848.~SettingT();
}
}   // namespace f4m_142bf0d50

// @f4 0x142bf0d80
// `anonymous namespace'::`dynamic atexit destructor for 'rConsoleTextColor''
namespace f4m_142bf0d90 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143805818;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "rConsoleTextColor:Menu" (the key of the setting at DAT_143805818)
void DestroyINISetting_rConsoleTextColor_Menu()
{
	DAT_143805818 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143805818));
	Setting_dtor(&DAT_143805818);
}
}   // namespace f4m_142bf0d90

// @f4 0x142bf0dc0
// `anonymous namespace'::`dynamic atexit destructor for 'sConsoleDefaultINIFile''
namespace f4m_142bf0dd0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438058a8;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "sConsoleDefaultINI:Menu" (the key of the setting at DAT_1438058a8)
void DestroyINISetting_sConsoleDefaultINI_Menu()
{
	DAT_1438058a8 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438058a8));
	Setting_dtor(&DAT_1438058a8);
}
}   // namespace f4m_142bf0dd0

// @f4 0x142bf0e00
// `anonymous namespace'::`dynamic atexit destructor for 'sConsoleINIFile''
namespace f4m_142bf0e10 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143805890;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "sConsoleINI:Menu" (the key of the setting at DAT_143805890)
void DestroyINISetting_sConsoleINI_Menu()
{
	DAT_143805890 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143805890));
	Setting_dtor(&DAT_143805890);
}
}   // namespace f4m_142bf0e10

// @f4 0x142bf0e40
// `anonymous namespace'::`dynamic atexit destructor for 'sConsoleNetworkPath''
namespace f4m_142bf0e50 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438058c0;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "sConsoleNetworkPath:Menu" (the key of the setting at DAT_1438058c0)
void DestroyINISetting_sConsoleNetworkPath_Menu()
{
	DAT_1438058c0 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438058c0));
	Setting_dtor(&DAT_1438058c0);
}
}   // namespace f4m_142bf0e50
