#include "f4_common.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include <emmintrin.h>

// @f4 0x141b6c660
// BSTaskletManagerCallback::BSTaskletManagerCallback   bstaskletmanager.cpp:225
namespace f4m_141b6c670 {
// src: PDB 1.10.155
struct BSSemaphoreBase
{
    void *hSemaphore;
};

// src: PDB 1.10.155
struct BSCountedSemaphore : BSSemaphoreBase
{
    volatile int iCount;
    int iMaxCount;
};

// src: PDB 1.10.155
class BSTaskletManager
{
public:
    void *__vftable;
    bool bAvailable;
    bool bSignaled;
    BSCountedSemaphore InstanceSema;

    static BSTaskletManager &QInstance();
};

// src: PDB 1.10.155
class BSTaskletManagerCallback
{
public:
    enum Phase
    {
        TMCB_STARTUP = 0,
        TMCB_EXIT = 1
    };

    BSTaskletManagerCallback(Phase aePhase);

    void *__vftable;
};

extern const void *const DAT_142e133b0[];   // the class vftable
extern unsigned char DAT_140000000[];       // the image base the callback arrays are addressed from
extern int BSTaskletManager_siNumStartup;                   // src: PDB 1.10.155 BSTaskletManager::siNumStartup
extern int BSTaskletManager_siNumExit;                   // src: PDB 1.10.155 BSTaskletManager::siNumExit

// src: PC_PDB_2019 0x141b6c670
BSTaskletManagerCallback::BSTaskletManagerCallback(Phase aePhase)
{
    __vftable = (void *)DAT_142e133b0;

    if (aePhase != TMCB_STARTUP)
    {
        BSCountedSemaphore &rSema = BSTaskletManager::QInstance().InstanceSema;

        if (rSema.iCount == 0)
        {
            if (BSTaskletManager_siNumExit < 16)
                *(BSTaskletManagerCallback **)(DAT_140000000 + 0x5c05f60 + BSTaskletManager_siNumExit++ * 8) = this;
        }
    }
    else
    {
        BSCountedSemaphore &rSema = BSTaskletManager::QInstance().InstanceSema;

        if (rSema.iCount == 0)
        {
            if (BSTaskletManager_siNumStartup < 16)
                *(BSTaskletManagerCallback **)(DAT_140000000 + 0x5c05ee0 + BSTaskletManager_siNumStartup++ * 8) = this;
        }
    }
}
}   // namespace f4m_141b6c670

// @f4 0x141b6c720
// BSTaskletManager::~BSTaskletManager   bstaskletmanager.cpp:47
namespace f4m_141b6c730 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle); // src: kernel32 import

extern void* DAT_142e132f8[]; // ??_7BSTaskletManager@@6B@

// src: RTTI
class BSTaskletManager
{
public:
    void BSTaskletManager_dtor(); // destructor

    void**   vtable; // 0x00
    uint64_t unk08;
    void*    event;  // 0x10
};

void BSTaskletManager::BSTaskletManager_dtor()
{
    vtable = DAT_142e132f8;
    CloseHandle(event);
}
}   // namespace f4m_141b6c730

// @f4 0x141b6c740
// BSTaskletManager::CreateTaskGroup   bstaskletmanager.cpp:69
namespace f4m_141b6c750 {
struct ObjectBase
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual bool unknown020(void** value);
};

struct Object : ObjectBase
{
    uint8_t unknown008;
};

bool BSTaskletManager_CreateTaskGroup(Object* object, void** result)
{
    if (object->unknown008 != 0)
    {
        void* value;
        bool success = object->unknown020(&value);
        *result = value;
        return success;
    }
    *result = NULL;
    return false;
}
}   // namespace f4m_141b6c750

// @f4 0x141b6c7f0
// BSTaskletManager::DestroyTaskGroup   bstaskletmanager.cpp:144
namespace f4m_141b6c800 {
class DispatchInterface141b6c800_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface141b6c800_48 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141b6c800_3c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

void BSTaskletManager_DestroyTaskGroup(uint64_t arg1, uint64_t arg2, uint8_t arg3)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value181 == 0)) {
        const uint64_t value331 = *reinterpret_cast<const uint64_t*>(value181);
        reinterpret_cast<DispatchInterface141b6c800_24*>(value181)->Invoke();
        const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg2);
        if (!(value391 == 0)) {
            const uint8_t value471 = *reinterpret_cast<const uint8_t*>(value391 + 0x8);
            if (!(value471 != 0)) {
                const uint64_t value531 = *reinterpret_cast<const uint64_t*>(value391);
                reinterpret_cast<DispatchInterface141b6c800_3c*>(value391)->Invoke(static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(arg3))));
            }
        }
        const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value661 = *reinterpret_cast<const uint64_t*>(arg2);
        reinterpret_cast<DispatchInterface141b6c800_48*>(arg1)->Invoke(value661);
        *reinterpret_cast<uint64_t*>(arg2) = 0;
    }
}
}   // namespace f4m_141b6c800

// @f4 0x141b6c860
// BSTaskletManager::RegisterOnStartupCallback   bstaskletmanager.cpp:181
namespace f4m_141b6c870 {
class BSTaskletManagerCallback;

struct BSCountedSemaphore
{
    void* semaphore;
    // SignalInstanceAvailable updates this shared count with an interlocked increment.
    volatile long count;
    int maximumCount;
    long GetCount() const { return count; }
};

class BSTaskletManager
{
public:
    virtual ~BSTaskletManager();
    static BSTaskletManager& QInstance();
    static bool RegisterOnStartupCallback(BSTaskletManagerCallback* apCallback);

private:
    bool bAvailable;
    bool bSignaled;
    BSCountedSemaphore InstanceSema;
};

extern int BSTaskletManager_siNumStartup;
extern BSTaskletManagerCallback* BSTaskletManager_spOnStartup[16];

// src: PC_PDB_2019 0x141b6c870
bool BSTaskletManager::RegisterOnStartupCallback(BSTaskletManagerCallback* apCallback)
{
    if (QInstance().InstanceSema.GetCount() == 0 && BSTaskletManager_siNumStartup < 16)
    {
        BSTaskletManager_spOnStartup[BSTaskletManager_siNumStartup++] = apCallback;
        return true;
    }
    return false;
}
}   // namespace f4m_141b6c870

// @f4 0x141b6c8b0
// BSTaskletManager::RegisterOnExitCallback   bstaskletmanager.cpp:198
namespace f4m_141b6c8c0 {
class BSTaskletManagerCallback;

struct BSCountedSemaphore
{
    void* semaphore;
    // SignalInstanceAvailable updates this shared count with an interlocked increment.
    volatile long count;
    int maximumCount;
    long GetCount() const { return count; }
};

class BSTaskletManager
{
public:
    virtual ~BSTaskletManager();
    static BSTaskletManager& QInstance();
    static bool RegisterOnExitCallback(BSTaskletManagerCallback* apCallback);

private:
    bool bAvailable;
    bool bSignaled;
    BSCountedSemaphore InstanceSema;
};

extern int BSTaskletManager_siNumExit;
extern BSTaskletManagerCallback* BSTaskletManager_spOnExit[16];

// src: PC_PDB_2019 0x141b6c8c0
bool BSTaskletManager::RegisterOnExitCallback(BSTaskletManagerCallback* apCallback)
{
    if (QInstance().InstanceSema.GetCount() == 0 && BSTaskletManager_siNumExit < 16)
    {
        BSTaskletManager_spOnExit[BSTaskletManager_siNumExit++] = apCallback;
        return true;
    }
    return false;
}
}   // namespace f4m_141b6c8c0

// @f4 0x141b6c900
// BSTaskletManager::SignalInstanceAvailable   bstaskletmanager.cpp:217
namespace f4m_141b6c910 {
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(
    void* hSemaphore, long releaseCount, long* previousCount);

// src: PDB 1.10.155
struct BSSemaphoreBase
{
    void* hSemaphore;
};

struct BSCountedSemaphore : BSSemaphoreBase
{
    volatile long iCount;
    long iMaxCount;
};

struct BSTaskletGroupData;
struct BSTaskletData;

struct BSTaskletManager;
struct BSTaskletManager_vtbl
{
    void (__fastcall* dtr_BSTaskletManager)(BSTaskletManager*);
    void (__fastcall* SetTaskletThreadPriority)(BSTaskletManager*, unsigned int, int);
    void (__fastcall* ShutdownAllTasks)(BSTaskletManager*);
    bool (__fastcall* IsTaskletThread)(BSTaskletManager*, unsigned int);
    bool (__fastcall* CreateTaskGroupData)(BSTaskletManager*, BSTaskletGroupData**);
    bool (__fastcall* OpenTaskGroupData)(BSTaskletManager*, BSTaskletGroupData*);
    bool (__fastcall* AttachTaskData)(BSTaskletManager*, BSTaskletGroupData*, BSTaskletData*, bool);
    bool (__fastcall* CloseTaskGroupData)(BSTaskletManager*, BSTaskletGroupData*);
    void (__fastcall* DestroyTaskGroupData)(BSTaskletManager*, BSTaskletGroupData*);
    void (__fastcall* InstanceAvailable)(BSTaskletManager*);
};

struct BSTaskletManager
{
    BSTaskletManager_vtbl* __vftable;
    bool bAvailable;
    bool bSignaled;
    BSCountedSemaphore InstanceSema;

    void SignalInstanceAvailable();
};

// BSTaskletManager::SignalInstanceAvailable  // src: PDB 1.10.155
void BSTaskletManager::SignalInstanceAvailable()
{
    if (ReleaseSemaphore(InstanceSema.hSemaphore, 1, nullptr))
        _InterlockedIncrement(&InstanceSema.iCount);
    BSTaskletManager_vtbl* vtbl = __vftable;
    bSignaled = true;
    vtbl->InstanceAvailable(this);
}
}   // namespace f4m_141b6c910

// @f4 0x141b6c940
// BSTaskletManager::SetTaskletThreadPriority   bstaskletmanager.cpp:51
namespace f4m_141b6c950 {
class BSTaskletManager;

void BSTaskletManager_SetTaskletThreadPriority(BSTaskletManager*)
{
}
}   // namespace f4m_141b6c950

// @f4 0x141b6c950
// BSTaskletManager::OnStartup   bstaskletmanager.cpp:155
namespace f4m_141b6c960 {
// Calls virtual slot 1 on each non-null entry of a global table
struct FUN_141b6c960_Entry {
    virtual void Slot0();
    virtual void Slot1();
};

extern int BSTaskletManager_siNumStartup;
extern FUN_141b6c960_Entry* BSTaskletManager_spOnStartup[];

void BSTaskletManager_OnStartup() {
    for (int i = 0; i < BSTaskletManager_siNumStartup; ++i) {
        FUN_141b6c960_Entry* e = BSTaskletManager_spOnStartup[i];
        if (e) {
            e->Slot1();
        }
    }
}
}   // namespace f4m_141b6c960

// @f4 0x141b6c9a0
// BSTaskletManager::OnExit   bstaskletmanager.cpp:167
namespace f4m_141b6c9b0 {
extern "C" int BSTaskletManager_siNumExit;
extern "C" void* BSTaskletManager_spOnExit;

struct Cls_141b6c9b0 {
    virtual void vfunc0();
    virtual void vfunc8();
};

extern "C" void BSTaskletManager_OnExit()
{
    int count = BSTaskletManager_siNumExit;
    int i = 0;
    if (count > 0) {
        void** slot = &BSTaskletManager_spOnExit;
        do {
            Cls_141b6c9b0* obj = static_cast<Cls_141b6c9b0*>(*slot);
            if (obj != nullptr) {
                obj->vfunc8();
                count = BSTaskletManager_siNumExit;
            }
            ++i;
            ++slot;
        } while (i < count);
    }
}
}   // namespace f4m_141b6c9b0

// @f4 0x141b6c9f0
// BSTaskletManager::InstanceAvailable   bstaskletmanager.cpp:55
namespace f4m_141b6ca00 {
class BSTaskletManager;

void BSTaskletManager_InstanceAvailable(BSTaskletManager*)
{
}
}   // namespace f4m_141b6ca00

// @f4 0x141b6ca00
// BSTaskletGroupData::~BSTaskletGroupData   bstaskletmanager.cpp:40
namespace f4m_141b6ca10 {
// The destructor of BSTaskletGroupData: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class BSTaskletGroupData {
public:
    virtual ~BSTaskletGroupData();
};

BSTaskletGroupData::~BSTaskletGroupData()
{
}
}   // namespace f4m_141b6ca10

// @f4 0x141b6ca20
// BSTaskletGroupData::SetMaxConcurrent   bstaskletmanager.cpp:43
namespace f4m_141b6ca30 {
class BSTaskletGroupData;

void BSTaskletGroupData_SetMaxConcurrent(BSTaskletGroupData*)
{
}
}   // namespace f4m_141b6ca30

// @f4 0x141b6ca30
// BSTasklet::~BSTasklet   bstaskletmanager.cpp:22
namespace f4m_141b6ca40 {
// src: RTTI
class BSTasklet
{
public:
    BSTasklet() {}
    virtual ~BSTasklet();

    void BSTasklet_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSTasklet::BSTasklet_dtor()
{
    this->BSTasklet::BSTasklet();
}
}   // namespace f4m_141b6ca40

// @f4 0x141b6ca50
// BSTaskletData::~BSTaskletData   bstaskletmanager.cpp:26
namespace f4m_141b6ca60 {
// src: RTTI
class BSTaskletData
{
public:
    BSTaskletData() {}
    virtual ~BSTaskletData();

    void BSTaskletData_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSTaskletData::BSTaskletData_dtor()
{
    this->BSTaskletData::BSTaskletData();
}
}   // namespace f4m_141b6ca60

// @f4 0x141b6ca70
// BSTaskletData::OnStartup   bstaskletmanager.cpp:29
namespace f4m_141b6ca80 {
class BSTaskletData;

bool BSTaskletData_OnStartup(const BSTaskletData*)
{
    return true;
}
}   // namespace f4m_141b6ca80

// @f4 0x141b6ca80
// BSTaskletData::Process   bstaskletmanager.cpp:34
namespace f4m_141b6ca90 {
class BSTaskletData;

void BSTaskletData_Process(BSTaskletData*)
{
}
}   // namespace f4m_141b6ca90

// @f4 0x141b6ca90
// BSTaskletData::OnComplete   bstaskletmanager.cpp:37
namespace f4m_141b6caa0 {
class BSTaskletData;

// src: RTTI (slot 3 of BSTaskletData's vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTaskletData_OnComplete(BSTaskletData* object)
{
}
}   // namespace f4m_141b6caa0

// @f4 0x141b6caa0
// BSTasklet::`scalar deleting destructor'
namespace f4m_141b6cab0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSTasklet@@)
class BSTasklet {
public:
    virtual ~BSTasklet() {}
};

// src: RTTI (slot 0 of BSTasklet's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTasklet* object, unsigned int flags)
{
    object->BSTasklet::~BSTasklet();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b6cab0

// @f4 0x141b6caf0
// BSTaskletData::`scalar deleting destructor'
namespace f4m_141b6cb00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSTaskletData@@)
class BSTaskletData {
public:
    virtual ~BSTaskletData() {}
};

// src: RTTI (slot 0 of BSTaskletData's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTaskletData* object, unsigned int flags)
{
    object->BSTaskletData::~BSTaskletData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b6cb00

// @f4 0x141b6cb40
// BSTaskletGroupData::`scalar deleting destructor'
namespace f4m_141b6cb50 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSTaskletGroupData@@)
class BSTaskletGroupData {
public:
    virtual ~BSTaskletGroupData() {}
};

// src: RTTI (slot 0 of BSTaskletGroupData's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTaskletGroupData* object, unsigned int flags)
{
    object->BSTaskletGroupData::~BSTaskletGroupData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b6cb50

// @f4 0x141b6cb90
// BSTaskletManagerCallback::`scalar deleting destructor'
namespace f4m_141b6cba0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSTaskletManagerCallback@@)
class BSTaskletManagerCallback {
public:
    virtual ~BSTaskletManagerCallback() {}
};

// src: RTTI (slot 0 of BSTaskletManagerCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTaskletManagerCallback* object, unsigned int flags)
{
    object->BSTaskletManagerCallback::~BSTaskletManagerCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b6cba0

// @f4 0x141b6cc60
// BSCountedSemaphore::Signal   bssemaphore_win32.inl:84
namespace f4m_141b6cc70 {
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* semaphore, long count, long* previous);

struct Semaphore_141b6cc70 {
    void* handle;             // 00
    volatile long count;      // 08
};

// src: Windows import (ReleaseSemaphore); releases one unit of the semaphore and counts it. Name unknown.
void BSCountedSemaphore_Signal(Semaphore_141b6cc70* semaphore)
{
    if (ReleaseSemaphore(semaphore->handle, 1, 0)) {
        _InterlockedIncrement(&semaphore->count);
    }
}
}   // namespace f4m_141b6cc70
