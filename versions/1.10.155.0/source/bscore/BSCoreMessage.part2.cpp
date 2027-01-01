#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x141b15c90
// BSCoreMessage::RegisterSink   bscoremessage.cpp:95
namespace f4m_141b15ca0 {
struct Object;
struct Owner;
Owner* BSTSingletonImplicit_QInstance(Object* object);
void BSTEventSource_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void BSCoreMessage_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink(BSTSingletonImplicit_QInstance(object), object);
}
}   // namespace f4m_141b15ca0

// @f4 0x141b15cc0
// BSCoreMessage::UnregisterSink   bscoremessage.cpp:96
namespace f4m_141b15cd0 {
struct Object;
struct Owner;
Owner* BSTSingletonImplicit_QInstance(Object* object);
void BSTEventSource_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void BSCoreMessage_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink(BSTSingletonImplicit_QInstance(object), object);
}
}   // namespace f4m_141b15cd0

// @f4 0x141b15d60
// BSCoreMessage::DoWarning   bscoremessage.cpp:281
namespace f4m_141b15d70 {
// Does nothing (an empty override or callback).
void BSCoreMessage_DoWarning()
{
}
}   // namespace f4m_141b15d70

// @f4 0x141b15d70
// BSCoreMessage::Warning   bscoremessage.cpp:351
namespace f4m_141b15d80 {
void BSCoreMessage_Warning(const char* apFormat, ...)
{
}
}   // namespace f4m_141b15d80

// @f4 0x141b15d90
// BSCoreMessage::Warning   bscoremessage.cpp:371
namespace f4m_141b15da0 {
// BSCoreMessage_Warning_2: a variadic function that does nothing with its arguments.  src: reasoned name (placeholder kept)
void BSCoreMessage_Warning_2(void* first, void* second, ...)
{
}
}   // namespace f4m_141b15da0

// @f4 0x141b15db0
// BSCoreMessage::Assert   bscoremessage.cpp:391
namespace f4m_141b15dc0 {
void BSCoreMessage_Assert(const char* apFormat, ...)
{
}
}   // namespace f4m_141b15dc0

// @f4 0x141b15dd0
// BSCoreMessage::Assert   bscoremessage.cpp:412
namespace f4m_141b15de0 {
void BSCoreMessage_Assert_2(int a, int b, int c, ...)
{
}
}   // namespace f4m_141b15de0

// @f4 0x141b15de0
// BSCoreMessage::DoAssert   bscoremessage.cpp:321
namespace f4m_141b15df0 {
// Does nothing (an empty override or callback).
void BSCoreMessage_DoAssert()
{
}
}   // namespace f4m_141b15df0

// @f4 0x141b15df0
// BSCoreMessage::Error   bscoremessage.cpp:433
namespace f4m_141b15e00 {
void BSCoreMessage_Error(const char* apFormat, ...)
{
}
}   // namespace f4m_141b15e00

// @f4 0x141b15e10
// BSCoreMessage::MemWarning   bscoremessage.cpp:461
namespace f4m_141b15e20 {
void BSCoreMessage_MemWarning(const char* apFormat, ...)
{
}
}   // namespace f4m_141b15e20

// @f4 0x141b15e30
// BSCoreMessage::ProgramFlow   bscoremessage.cpp:480
namespace f4m_141b15e40 {
void BSCoreMessage_ProgramFlow(const char* apFormat, ...)
{
}
}   // namespace f4m_141b15e40

// @f4 0x141b15e50
// BSCoreMessage::InitializationFlow   bscoremessage.cpp:541
namespace f4m_141b15e60 {
void BSCoreMessage_InitializationFlow(const char* apFormat, ...)
{
}
}   // namespace f4m_141b15e60

// @f4 0x141b15e70
// BSCoreMessage::CrashTrace   bscoremessage.cpp:564
namespace f4m_141b15e80 {
void BSCoreMessage_CrashTrace(const char* apFormat, ...)
{
}
}   // namespace f4m_141b15e80

// @f4 0x141b15e90
// BSCoreMessage::DebugString   bscoremessage.cpp:587
namespace f4m_141b15ea0 {
void BSCoreMessage_DebugString(const char* apFormat, ...)
{
}
}   // namespace f4m_141b15ea0

// @f4 0x141b15eb0
// BSCoreMessage::Message   bscoremessage.cpp:517
namespace f4m_141b15ec0 {
// Reasoned: a logging function compiled out (its arguments are ignored).
void BSCoreMessage_Message(void* context, const char* format, ...)
{
}
}   // namespace f4m_141b15ec0

// @f4 0x141b15ed0
// BSCoreMessage::Command   bscoremessage.cpp:612
namespace f4m_141b15ee0 {
// Does nothing (an empty override or callback).
void BSCoreMessage_Command()
{
}
}   // namespace f4m_141b15ee0

// @f4 0x141b15ee0
// BSCoreMessage::SetWarningDisabled   bscoremessage.cpp:102
namespace f4m_141b15ef0 {
// A writable table of bytes, one per slot.
extern unsigned char BSCoreMessage_bWarningDisabledA[];

// Stores a_value in slot a_slot of the table.
void BSCoreMessage_SetWarningDisabled(int a_slot, unsigned char a_value)
{
	BSCoreMessage_bWarningDisabledA[a_slot] = a_value;
}
}   // namespace f4m_141b15ef0

// @f4 0x141b15f00
// BSCoreMessage::QWarningDisabled   bscoremessage.cpp:107
namespace f4m_141b15f10 {
// A writable table of bytes, one per slot.
extern unsigned char BSCoreMessage_bWarningDisabledA[];

// Returns the byte in slot a_slot of the table.
unsigned char BSCoreMessage_QWarningDisabled(int a_slot)
{
	return BSCoreMessage_bWarningDisabledA[a_slot];
}
}   // namespace f4m_141b15f10

// @f4 0x141b15f20
// BSCoreMessage::SetConvertNewlineMessages   bscoremessage.cpp:115
namespace f4m_141b15f30 {
extern uint8_t BSCoreMessage_bConvertMessageNewlines;

// Sets the global value.
void BSCoreMessage_SetConvertNewlineMessages(uint8_t value)
{
    BSCoreMessage_bConvertMessageNewlines = value;
}
}   // namespace f4m_141b15f30

// @f4 0x141b15f30
// BSCoreMessage::SetWarningContext   bscoremessage.cpp:633
namespace f4m_141b15f40 {
extern __declspec(thread) unsigned int BSCoreMessage_sCurrentWarningContext;

// src: reasoned; stores the thread-local value. Name unknown.
void BSCoreMessage_SetWarningContext(unsigned int value)
{
    BSCoreMessage_sCurrentWarningContext = value;
}
}   // namespace f4m_141b15f40

// @f4 0x141b15f60
// BSCoreMessage::QWarningContext   bscoremessage.cpp:641
namespace f4m_141b15f70 {
extern __declspec(thread) unsigned int BSCoreMessage_sCurrentWarningContext;

// src: reasoned; the thread-local value. Name unknown.
unsigned int BSCoreMessage_QWarningContext()
{
    return BSCoreMessage_sCurrentWarningContext;
}
}   // namespace f4m_141b15f70

// @f4 0x141b15f90
// BSCoreMessage::GetWarningContextName   bscoremessage.cpp:650
namespace f4m_141b15fa0 {
extern void* BSCoreMessage_WarningContextStrings[];

void* BSCoreMessage_GetWarningContextName(int32_t index)
{
    return BSCoreMessage_WarningContextStrings[index];
}
}   // namespace f4m_141b15fa0

// @f4 0x141b15fb0
// BSCoreMessage::GetWarningContextFromName   bscoremessage.cpp:249
namespace f4m_141b15fc0 {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* s1, const char* s2);
extern "C" char* BSCoreMessage_WarningContextStrings;

extern "C" uint32_t BSCoreMessage_GetWarningContextFromName(const char* name)
{
    uint32_t index = 0;
    char** table = &BSCoreMessage_WarningContextStrings;
    do {
        if (_stricmp(*table, name) == 0) {
            break;
        }
        ++index;
        ++table;
    } while (index < 0x22);
    return index;
}
}   // namespace f4m_141b15fc0

// @f4 0x141b16240
// BSCoreMessage::MessageSource::MessageSource   bscoremessage.cpp:85
namespace f4m_141b16250 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The Windows critical section, as the Windows SDK defines it.  src: public documentation
struct _RTL_CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uint64_t SpinCount;
};
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION* section);

// A critical section owned by an object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSCriticalSection {
    BSCriticalSection() { InitializeCriticalSection(&section); }

    CRITICAL_SECTION section;
};

// The message handlers and which kinds are on.  src: reasoned (.data)
extern void* BSCoreMessage_bWarningDisabledA[4];
extern bool DAT_145b5b740[2];
extern bool BSCoreMessage_bMessageEnabledA[10];

namespace BSCoreMessage {
// Sends the engine's core messages.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class MessageSource {
public:
    MessageSource();

    BSCriticalSection section;
    BSTArray handlers;
    BSTArray pending;
    BSTArray queued;
    bool sending;
};

// src: modding community (Buffout 4 PDB)
MessageSource::MessageSource() : sending(false)
{
    BSCoreMessage_bWarningDisabledA[0] = 0;
    BSCoreMessage_bWarningDisabledA[1] = 0;
    BSCoreMessage_bWarningDisabledA[2] = 0;
    BSCoreMessage_bWarningDisabledA[3] = 0;
    DAT_145b5b740[0] = false;
    DAT_145b5b740[1] = false;
    for (int i = 0; i < 10; ++i) {
        BSCoreMessage_bMessageEnabledA[i] = true;
    }
}
}
}   // namespace f4m_141b16250
