#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x140c05000
// PipboyDataGroup::PipboyDataGroup   pipboydatagroup.cpp:26
namespace f4m_140c05010 {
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

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// Sends events of one type to the sinks registered for them.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class Event>
class BSTEventSource {
public:
    BSTEventSource() : notifying(false) {}

    BSReadWriteLock lock;
    BSTArray sinks;
    BSTArray pendingRegisters;
    BSTArray pendingUnregisters;
    bool notifying;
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

class PipboyThrottleManager;
class PipboyValue;
// A change to a Pipboy value.  src: modding community (Buffout 4 PDB, name)
struct PipboyValueChangedEvent;

// A group of Pipboy values that sends their changes together.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class PipboyDataGroup : public BSTEventSource<PipboyValueChangedEvent> {
public:
    PipboyDataGroup(PipboyThrottleManager& throttleManager, PipboyValue& value);
    virtual ~PipboyDataGroup();

    BSCriticalSection section;
    PipboyThrottleManager* throttleManager;
    PipboyValue* value;
};

// src: modding community (Buffout 4 PDB)
PipboyDataGroup::PipboyDataGroup(PipboyThrottleManager& throttleManager, PipboyValue& value)
    : throttleManager(&throttleManager), value(&value)
{
}
}   // namespace f4m_140c05010

// @f4 0x140c050b0
// PipboyDataGroup::Clear   pipboydatagroup.cpp:44
namespace f4m_140c050c0 {
extern void* imp_LeaveCriticalSection;
extern void* imp_EnterCriticalSection;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyDataGroup_Clear(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    (*reinterpret_cast<void (***)(char*)>(arg0))[3](arg0);
    reinterpret_cast<void (*)(char*)>(imp_EnterCriticalSection)((arg0 + 0x60));
    char* value4 = *reinterpret_cast<char**>(arg0);
    (*reinterpret_cast<void (***)(char*)>(arg0))[2](arg0);
    reinterpret_cast<void (*)(char*)>(imp_LeaveCriticalSection)((arg0 + 0x60));
}
}   // namespace f4m_140c050c0

// @f4 0x140c05100
// PipboyDataGroup::LockDataGroup   pipboydatagroup.cpp:31
namespace f4m_140c05110 {
struct Object;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);

void PipboyDataGroup_LockDataGroup(Object* apArg1)
{
    EnterCriticalSection(&apArg1->m60);
}
}   // namespace f4m_140c05110

// @f4 0x140c05120
// PipboyDataGroup::UnlockDataGroup   pipboydatagroup.cpp:36
namespace f4m_140c05130 {
struct Object;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

void PipboyDataGroup_UnlockDataGroup(Object* apArg1)
{
    LeaveCriticalSection(&apArg1->m60);
}
}   // namespace f4m_140c05130

// @f4 0x140c05140
// PipboyDataGroup::DispatchChanges   pipboydatagroup.cpp:55
namespace f4m_140c05150 {
// src: reasoned name
struct Settings {
    char unknown000[0xc];
    bool enabled;
};

struct Part {
    char unknown000[1];
};

struct Tag {};

struct Object {
    void* unknown000;
    Part part;
    char unknown009[0x87];
    Settings* settings;

    void PipboyDataGroup_DispatchChanges();
};

void BSTEventSource_Notify(Part* part, const Tag* tag);

// Updates the part when enabled.
void Object::PipboyDataGroup_DispatchChanges()
{
    if (settings->enabled)
        BSTEventSource_Notify(&part, &Tag());
}
}   // namespace f4m_140c05150
