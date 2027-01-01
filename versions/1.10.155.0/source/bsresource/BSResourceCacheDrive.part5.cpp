#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BSFixedString.h"
#include <string.h>
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"

// @f4 0x141b88670
// BSResource::ICacheDriveOp::~ICacheDriveOp   bsresourcecachedrive.cpp:37
namespace f4m_141b88680 {
// The destructor of BSResource::ICacheDriveOp: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSResource {
// src: RTTI
class ICacheDriveOp {
public:
    virtual ~ICacheDriveOp();
};
}

BSResource::ICacheDriveOp::~ICacheDriveOp()
{
}
}   // namespace f4m_141b88680

// @f4 0x141b88690
// BSResource::QCacheEventSource   bsresourcecachedrive.cpp:33
namespace f4m_141b886a0 {
extern char BSResource_CacheEventSource;

class BGSProcedureRangeExecState
{
public:
    const void* BSResource_QCacheEventSource() const;
};

const void* BGSProcedureRangeExecState::BSResource_QCacheEventSource() const
{
    return &BSResource_CacheEventSource;
}
}   // namespace f4m_141b886a0

// @f4 0x141b886a0
// BSResource::CacheDrive::Message   bsresourcecachedrive.cpp:973
namespace f4m_141b886b0 {
// Does nothing (an empty override or callback).
void BSResource_CacheDrive_Message()
{
}
}   // namespace f4m_141b886b0

// @f4 0x141b886d0
// BSResource::CacheDrive::CacheDrive   bsresourcecachedrive.cpp:662
namespace f4m_141b886e0 {
bool BSResource_CacheDrive_SetupDrive(uint8_t driveIndex);

namespace BSResource
{
// src: RTTI
class CacheDrive
{
public:
    explicit CacheDrive(uint8_t driveIndex);
    virtual ~CacheDrive();

private:
    class Impl; // src: RTTI

    struct ImplHandle // src: reasoned name, handle for the cache implementation
    {
        Impl* impl;

        ImplHandle() : impl(nullptr) {}
    };

    bool mounted; // src: reasoned name, initially clear location state
    ImplHandle impl;
    uint32_t blockSize; // src: reasoned name, default cache block size
    uint64_t cacheSize; // src: reasoned name, initially empty cache
    uint32_t entryCount; // src: reasoned name, initially empty cache
    bool active; // src: reasoned name, initially clear cache state
    bool available; // src: reasoned name, state queried for the drive
};

// src: RTTI class name and constructor initialization
CacheDrive::CacheDrive(uint8_t driveIndex)
    : mounted(false), blockSize(64 * 1024), cacheSize(0), entryCount(0), active(false),
      available(BSResource_CacheDrive_SetupDrive(driveIndex))
{
}
}
}   // namespace f4m_141b886e0

// @f4 0x141b88720
// BSResource::CacheDrive::CacheDrive   bsresourcecachedrive.cpp:672
namespace f4m_141b88730 {
bool BSResource_CacheDrive_SetupDrive(bool enable);

namespace BSResource
{
    class Location
    {
    public:
        Location() : unk08(false) {}

        virtual void* DeleteThis(uint32_t flags);

        bool unk08;  // 08
    };

    class CacheDrive : public Location
    {
    public:
        CacheDrive(uint32_t maxSize, bool readOnly, bool enable);

        virtual void* DeleteThis(uint32_t flags);

        struct Pointer
        {
            Pointer() : object(0) {}

            void* object;
        };

        Pointer unk10;    // 10
        uint32_t unk18;   // 18

        void* unk20;      // 20
        uint32_t unk28;   // 28

        bool unk2C;       // 2C
        bool unk2D;       // 2D
    };

    CacheDrive::CacheDrive(uint32_t maxSize, bool readOnly, bool enable)  // src: RTTI
        : unk18(maxSize), unk20(0), unk28(0), unk2C(readOnly), unk2D(BSResource_CacheDrive_SetupDrive(enable))
    {
    }
}
}   // namespace f4m_141b88730

// @f4 0x141b88770
// BSResource::CacheDrive::~CacheDrive   bsresourcecachedrive.cpp:675
namespace f4m_141b88780 {
extern "C" void* DAT_142e13d48;
extern "C" void* DAT_142c5bb68;
extern "C" void* DAT_142c5bb78;

struct RefCounted_141b88780 {
    void* vtable;
    uint8_t unk08[0x48];
    volatile long refCount;
};

struct Cls_141b88780 {
    void* vtable;
    uint8_t unk08;
    uint8_t unk09[7];
    RefCounted_141b88780* unk10;
};

extern "C" void BSResource_CacheDrive_dtor(Cls_141b88780* self)
{
    self->vtable = &DAT_142e13d48;
    RefCounted_141b88780* p = self->unk10;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(__fastcall*)(void*, int)>(vt[0])(p, 1);
        }
    }
    bool flag = self->unk08 != 0;
    self->vtable = &DAT_142c5bb68;
    if (flag) {
        reinterpret_cast<void(__fastcall*)(void*)>(DAT_142c5bb78)(self);
    }
}
}   // namespace f4m_141b88780

// @f4 0x141b88b80
// BSResource::CacheDrive::Task::Task   bsresourcecachedrive.cpp:1182
namespace f4m_141b88b90 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);

struct BSIntrusiveRefCounted {
    unsigned int uiRefCount;

    BSIntrusiveRefCounted() : uiRefCount(0) {}
};

template <class T, class RefCountPolicy = void>
class BSTSmartPointer {
public:
    T* m_ptr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
struct BSTArray {
    Allocator allocator;
    BSTArrayBase base;

    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

namespace BSResource {
    namespace CacheDrive {
        class Op;

        class Task : public BSIntrusiveRefCounted {
        public:
            virtual ~Task();
            Task(char const* apCleanFilesList);

            BSTArray<BSTSmartPointer<Op, void>, BSTArrayHeapAllocator> Ops;
            const char* pCleanFilesList;
            unsigned int uiMaximumPacketAlign;
            unsigned int uiMaximumBufferSize;
            bool bCancel;
            bool bInitialCachingCompleted;
        };

        // src: PC_PDB_2019 0x141b88b90
        Task::Task(char const* apCleanFilesList)
            : BSIntrusiveRefCounted()
            , Ops()
            , pCleanFilesList(apCleanFilesList)
            , uiMaximumPacketAlign(0)
            , uiMaximumBufferSize(0)
            , bCancel(false)
            , bInitialCachingCompleted(false)
        {
        }
    }
}
}   // namespace f4m_141b88b90

// @f4 0x141b89af0
// BSResource::CacheDrive::Task::InitialCachingComplete   bsresourcecachedrive.cpp:1826
namespace f4m_141b89b00 {
class Object_141b89b00 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    char unk08[0x31];
    bool started;  // 39
};

// src: reasoned; runs vtable slot 7 once and marks the object started. Name unknown.
void CacheDrive_Task_InitialCachingComplete(Object_141b89b00* object)
{
    if (!object->started) {
        object->Slot07();
        object->started = true;
    }
}
}   // namespace f4m_141b89b00

// @f4 0x141b89b60
// BSResource::CacheDrive::Task::OnAccumulateTotalsComplete   bsresourcecachedrive.cpp:1802
namespace f4m_141b89b70 {
// Does nothing (an empty override or callback).
void CacheDrive_Task_OnAccumulateTotalsComplete()
{
}
}   // namespace f4m_141b89b70

// @f4 0x141b89b70
// BSResource::CacheDrive::Task::OnValidateFilesComplete   bsresourcecachedrive.cpp:1806
namespace f4m_141b89b80 {
// Does nothing (an empty override or callback).
void CacheDrive_Task_OnValidateFilesComplete()
{
}
}   // namespace f4m_141b89b80

// @f4 0x141b89b80
// BSResource::CacheDrive::Task::OnValidateSpaceComplete   bsresourcecachedrive.cpp:1810
namespace f4m_141b89b90 {
// Does nothing (an empty override or callback).
void CacheDrive_Task_OnValidateSpaceComplete()
{
}
}   // namespace f4m_141b89b90

// @f4 0x141b89b90
// BSResource::CacheDrive::Task::OnUpdateTotalProcessed   bsresourcecachedrive.cpp:1814
namespace f4m_141b89ba0 {
// Does nothing (an empty override or callback).
void CacheDrive_Task_OnUpdateTotalProcessed()
{
}
}   // namespace f4m_141b89ba0

// @f4 0x141b89ba0
// BSResource::CacheDrive::Task::OnBeginCaching   bsresourcecachedrive.cpp:1818
namespace f4m_141b89bb0 {
// Does nothing (an empty override or callback).
void CacheDrive_Task_OnBeginCaching()
{
}
}   // namespace f4m_141b89bb0

// @f4 0x141b89bb0
// BSResource::CacheDrive::Task::OnInitialCachingComplete   bsresourcecachedrive.cpp:1822
namespace f4m_141b89bc0 {
// Does nothing (an empty override or callback).
void CacheDrive_Task_OnInitialCachingComplete()
{
}
}   // namespace f4m_141b89bc0

// @f4 0x141b8a660
// BSResource::CacheDrive::DoGetMinimumAsyncPacketSize   bsresourcecachedrive.cpp:955
namespace f4m_141b8a670 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
};
int BSResource_CacheDrive_DoGetMinimumAsyncPacketSize(const UnknownRecord* record)
{
    return record->unk18;
}
}   // namespace f4m_141b8a670

// @f4 0x141b8b610
// BSResource::CacheDrive::ValidateContext::ValidateContext   bsresourcecachedrive.cpp:49
namespace f4m_141b8b620 {
uint64_t CacheDrive_Task_AccumulateTotals(uint64_t, uint64_t);

uint64_t CacheDrive_ValidateContext_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = static_cast<uint64_t>(static_cast<uint32_t>(arg4));
    *reinterpret_cast<uint8_t*>(arg1 + 0x38) = static_cast<uint8_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = 0;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg3);
    CacheDrive_Task_AccumulateTotals(value6, arg1 + 0x28);
    return arg1;
}
}   // namespace f4m_141b8b620

// @f4 0x141b8b960
// BSResource::CacheDrive::Impl::~Impl   bsresourcecachedrive.cpp:538
namespace f4m_141b8b970 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

struct CacheDriveDispatch;
extern const CacheDriveDispatch DAT_142e13de0;
extern uint32_t BSResource_CachePauseEvent_uiCount;
extern uint32_t BSResource_PauseBlockMutex_uiCount;

struct CacheResource
{
    virtual ~CacheResource();
    volatile long references;
};

struct CacheDrive
{
    const CacheDriveDispatch* dispatch;
    uint8_t threadState[0x58];
    void* threadHandle;
    CacheResource* resource;
    uintptr_t queueState;
    uintptr_t ioState;
    void* readyEvent;
    void* completionEvent;
};

void BSThread_dtor(CacheDrive* drive);

void CacheDrive_Impl_dtor(CacheDrive* drive)
{
    drive->dispatch = &DAT_142e13de0;
    --BSResource_PauseBlockMutex_uiCount;
    CloseHandle(drive->completionEvent);
    --BSResource_CachePauseEvent_uiCount;
    CloseHandle(drive->readyEvent);

    CacheResource* resource = drive->resource;
    if (resource && !_InterlockedDecrement(&resource->references))
        delete resource;

    CloseHandle(drive->threadHandle);
    BSThread_dtor(drive);
}
}   // namespace f4m_141b8b970

// @f4 0x141b8bc90
// BSResource::CacheDrive::`scalar deleting destructor'
namespace f4m_141b8bca0 {
struct CacheDriveState_141b8bca0;

extern "C" {
extern const void* const DAT_142e13d48[];
extern const void* const DAT_142c5bb68[];
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern void (*DAT_142c5bb78)(CacheDriveState_141b8bca0* object);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, CacheDriveState_141b8bca0* object, int mode);
}

struct DeletingHandle_141b8bca0
{
    virtual ~DeletingHandle_141b8bca0();

    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint64_t unk20;             
    uint64_t unk28;             
    uint64_t unk30;             
    uint64_t unk38;             
    uint64_t unk40;             
    uint64_t unk48;             
    long refCount;              
};

struct CacheDriveState_141b8bca0
{
    const void* const* vtable;                   
    bool flag;                                   
    DeletingHandle_141b8bca0* handle;            
};

void* BSResource_CacheDrive_scalar_deleting_destructor(CacheDriveState_141b8bca0* object, uint32_t flags)
{
    object->vtable = DAT_142e13d48;

    DeletingHandle_141b8bca0* handle = object->handle;
    if (handle && _InterlockedDecrement(&handle->refCount) == 0)
        delete handle;

    bool flag = object->flag;
    object->vtable = DAT_142c5bb68;
    if (flag)
        DAT_142c5bb78(object);

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141b8bca0

// @f4 0x141b8bd20
// BSResource::ICacheDriveOp::`scalar deleting destructor'
namespace f4m_141b8bd30 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVICacheDriveOp@BSResource@@)
namespace BSResource {
    class ICacheDriveOp : public BSIntrusiveRefCounted {
    public:
        virtual ~ICacheDriveOp() {}
    };
}

// src: RTTI (slot 0 of BSResource::ICacheDriveOp's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::ICacheDriveOp* object, unsigned int flags)
{
    object->BSResource::ICacheDriveOp::~ICacheDriveOp();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b8bd30

// @f4 0x141b8bd70
// BSResource::CacheDrive::Impl::`scalar deleting destructor'
namespace f4m_141b8bd80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void CacheDrive_Impl_dtor(void*, int);

void* CacheDrive_Impl_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CacheDrive_Impl_dtor(apArg1, apArg2);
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
}   // namespace f4m_141b8bd80
