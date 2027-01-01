#include "f4_common.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include <emmintrin.h>

// @f4 0x141b6ccb0
// BSWin32TaskletGroupData::BSWin32TaskletGroupData   bswin32taskletgroupdata.cpp:30
namespace f4m_141b6ccc0 {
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

extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void* attributes, long initialCount, long maximumCount,
    const char* name);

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

// The tasklets of one group, and their semaphore.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSWin32TaskletGroupData {
public:
    BSWin32TaskletGroupData();

    virtual ~BSWin32TaskletGroupData();
    bool enabled;
    void* semaphore;
    BSCriticalSection section;
    bool running;
    bool paused;
    bool done;
    uint8_t unknown43;
    uint32_t count;
    uint32_t started;
    uint32_t finished;
};

// src: modding community (Buffout 4 PDB)
BSWin32TaskletGroupData::BSWin32TaskletGroupData() : enabled(true), semaphore(CreateSemaphoreA(0, 0, 1, 0)), running(false), paused(false), done(false), count(0), started(0), finished(0)
{
}
}   // namespace f4m_141b6ccc0

// @f4 0x141b6cd10
// BSWin32TaskletGroupData::~BSWin32TaskletGroupData   bswin32taskletgroupdata.cpp:37
namespace f4m_141b6cd20 {
extern "C" void* DAT_142e13430;
extern "C" void* DAT_142e13438;
extern "C" void* imp_DeleteCriticalSection;
extern "C" void* imp_CloseHandle;
extern "C" void BSTaskletGroupData_dtor(void* self);

extern "C" void BSWin32TaskletGroupData_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t flag = p[8];
    *reinterpret_cast<void**>(p) = &DAT_142e13430;
    if (flag == 0) {
        reinterpret_cast<void(*)(void*, void*)>(DAT_142e13438)(p, nullptr);
    }
    reinterpret_cast<void(*)(void*)>(imp_DeleteCriticalSection)(p + 0x18);
    reinterpret_cast<void(*)(void*)>(imp_CloseHandle)(*reinterpret_cast<void**>(p + 0x10));
    BSTaskletGroupData_dtor(self);
}
}   // namespace f4m_141b6cd20

// @f4 0x141b6cd60
// BSWin32TaskletGroupData::WaitForCompletion   bswin32taskletgroupdata.cpp:47
namespace f4m_141b6cd70 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);

class BSWin32TaskletManager;

// src: RTTI (.?AVBSWin32TaskletGroupData@@); fields from this function
struct BSWin32TaskletGroupDataView {
    uint8_t unk00[8];
    bool finished;           // 08
    uint8_t unk09[7];
    void* doneEvent;         // 10
    uint8_t unk18[0x28];
    bool running;            // 40
    uint8_t unk41[7];
    uint32_t submitted;      // 48
    uint32_t completed;      // 4C
};

BSWin32TaskletManager* BSWin32TaskletManager_QWin32Instance();                                                       // the tasklet manager
void BSWin32TaskletManager_ProcessTasklet(BSWin32TaskletManager* manager, BSWin32TaskletGroupDataView* group, void* x);  // runs one queued tasklet

// src: RTTI (slot 1 of BSWin32TaskletGroupData's vtable); the function's name is not known. Waits for the group's
// tasklets (helping to run them, or blocking on the done event), then marks the group finished and idle.
void BSWin32TaskletGroupData_WaitForCompletion(BSWin32TaskletGroupDataView* group, bool help)
{
    if (group->completed != group->submitted) {
        if (help) {
            do {
                BSWin32TaskletManager_ProcessTasklet(BSWin32TaskletManager_QWin32Instance(), group, 0);
            } while (group->completed != group->submitted);
        } else {
            WaitForSingleObject(group->doneEvent, 0xFFFFFFFF);
        }
    }
    group->finished = true;
    group->running = false;
}
}   // namespace f4m_141b6cd70

// @f4 0x141b6cdd0
// BSWin32TaskletGroupData::ForceProcess   bswin32taskletgroupdata.cpp:77
namespace f4m_141b6cde0 {
extern "C" void* BSPrecisionTimer_GetTimer();
extern "C" void* BSWin32TaskletManager_QWin32Instance();
extern "C" void BSWin32TaskletManager_ProcessTasklet(void* a, void* b, uint32_t c);
extern "C" float BSPrecisionTimer_fFrequencyMS;

struct Cls_141b6cde0 {
    uint8_t unk00[0x48];
    uint32_t unk48;
    uint32_t unk4c;
};

extern "C" void BSWin32TaskletGroupData_ForceProcess(Cls_141b6cde0* self, float arg)
{
    uint32_t eax = self->unk48;
    if (self->unk4c == eax) {
        return;
    }
    void* rdi = BSPrecisionTimer_GetTimer();
    float f = BSPrecisionTimer_fFrequencyMS * arg;
    int64_t rsi = static_cast<int64_t>(f);
    uint32_t edx = self->unk48;
    while (self->unk4c != edx) {
        void* rax = BSPrecisionTimer_GetTimer();
        int64_t diff = static_cast<int64_t>(reinterpret_cast<uint8_t*>(rax) - reinterpret_cast<uint8_t*>(rdi));
        if (diff > rsi) {
            break;
        }
        void* r = BSWin32TaskletManager_QWin32Instance();
        BSWin32TaskletManager_ProcessTasklet(r, self, 0);
        edx = self->unk48;
    }
}
}   // namespace f4m_141b6cde0

// @f4 0x141b6cea0
// BSWin32TaskletGroupData::`scalar deleting destructor'
namespace f4m_141b6ceb0 {
struct Object2_141b6ceb0;

extern "C" uint8_t DAT_1438cc980;
extern "C" int DAT_1438cce00;
extern "C" void* DAT_142e13430[];
extern "C" void (*DAT_142e13438)(Object2_141b6ceb0*, int);
extern "C" void (*imp_DeleteCriticalSection)(CRITICAL_SECTION*);
extern "C" BOOL (*imp_CloseHandle)(HANDLE);

extern "C" void MemoryManager_UpdateInitState(void* allocator, int* lockState);
extern "C" void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);
extern "C" void BSTaskletGroupData_dtor(void* object);

struct Object2_141b6ceb0
{
    void* vftable;                     
    uint8_t flag;                      
    uint8_t unk09;                     
    uint16_t unk0a;                    
    uint32_t unk0c;                    
    HANDLE handle;                     
    CRITICAL_SECTION criticalSection;  
};

Object2_141b6ceb0* BSWin32TaskletGroupData_scalar_deleting_destructor(Object2_141b6ceb0* object, int flags)
{
    const bool initialized = object->flag != 0;
    object->vftable = DAT_142e13430;

    if (!initialized)
        DAT_142e13438(object, 0);

    imp_DeleteCriticalSection(&object->criticalSection);
    imp_CloseHandle(object->handle);
    BSTaskletGroupData_dtor(object);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }

    return object;
}
}   // namespace f4m_141b6ceb0

// @f4 0x141b6cf30
// BSWin32TaskletGroupData::Cancel   bswin32taskletgroupdata.h:81
namespace f4m_141b6cf40 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

struct Tasklet_141b6cf40 {
    char unk00[0x18];
    char section[0x28];  // 18
    char unk40;          // 40
    bool flagA;          // 41
    bool flagB;          // 42
};

// src: Windows import (Enter/LeaveCriticalSection); under the lock, clears the first flag and sets the second. Name unknown.
void BSWin32TaskletGroupData_Cancel(Tasklet_141b6cf40* tasklet)
{
    EnterCriticalSection(tasklet->section);
    tasklet->flagA = false;
    tasklet->flagB = true;
    LeaveCriticalSection(tasklet->section);
}
}   // namespace f4m_141b6cf40
