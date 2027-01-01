#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <atomic>
#include <xmmintrin.h>
#include <DirectXMath.h>
#include <emmintrin.h>

// @f4 0x141ca8960
// BSQueuedResourceCollectionBase::GetDescription   bsqueuedresourcecollection.cpp:31
namespace f4m_141ca8970 {
extern int (__cdecl* imp_strncpy_s)(char* destination, unsigned long long size, const char* source, unsigned long long count);  // the strncpy_s import slot

extern const char DAT_142e2e6b0[];  // "Queued resource collection"

// src: string in the image (the fixed name "Queued resource collection"); copies it into the buffer and returns false. Name unknown.
bool BSQueuedResourceCollectionBase_GetDescription(void* object, char* buffer, unsigned int size)
{
    imp_strncpy_s(buffer, (unsigned long long)size + 1, DAT_142e2e6b0, size);
    return false;
}
}   // namespace f4m_141ca8970

// @f4 0x141ca89f0
// BSQueuedResourceCollectionBase::DoOnChildrenFinished   bsqueuedresourcecollection.cpp:124
namespace f4m_141ca8a00 {
uint64_t IOManager_RemoveTask(uint64_t, uint64_t, uint32_t);

extern uint64_t pIOManager;

void BSQueuedResourceCollectionBase_DoOnChildrenFinished(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x34);
    if (!(value1 > 1)) {
        uint32_t atomicValue2 = value1;
        const bool atomicSuccess3 = reinterpret_cast<std::atomic<uint32_t>*>(arg1 + 0x34)->compare_exchange_strong(atomicValue2, 3);
        if (!(!atomicSuccess3)) {
            _mm_mfence();
            const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0x78);
            if (!(value5 != 0)) {
                *reinterpret_cast<uint32_t*>(arg1 + 0x34) = 5;
                if (!(value1 != 1)) {
                    const uint64_t value7 = pIOManager;
                    IOManager_RemoveTask(value7, arg1, 3);
                    return;
                }
                return;
            }
            *reinterpret_cast<uint32_t*>(arg1 + 0x34) = value1;
            return;
        }
        return;
    }
    return;
}
}   // namespace f4m_141ca8a00

// @f4 0x141ca8a40
// BSQueuedResourceCollectionBase::DoOnNotify   bsqueuedresourcecollection.cpp:148
namespace f4m_141ca8a50 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

class IOTask;

// InterlockedCompareExchange requires volatile long*; the state field itself is plain BS_TASK_STATE.
typedef volatile long VolatileLong;

enum IO_TASK_PRIORITY
{
};

enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_LOCKED = 3,
    BS_TASK_STATE_FINISHING = 4,
    BS_TASK_STATE_FINISHED = 5,
};

class IOManager
{
public:
    unsigned int GetThreadID() const;
    bool RemoveTask(IOTask* apTask);

    uint8_t unk0000[0x1420];
    unsigned int uiThreadID;
    uint8_t unk1424[0x1438 - 0x1424];
    bool bPaused;
};

// IOManager singleton pointer
extern IOManager* pIOManager;

class IOTask
{
public:
    virtual ~IOTask();
    virtual bool GetName(char* apBuffer, unsigned int auiBufferSize);
    virtual void Vf10();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE aeState, void* apArg);
    virtual void Vf28();
    virtual void Vf30();
    virtual void Requeue(IO_TASK_PRIORITY aePriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    uint64_t uiKey;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    unsigned int uiRefCount;
    BS_TASK_STATE eTaskState;
    bool bRequiresMainThread;
};

class QueuedFile : public IOTask
{
public:
    virtual ~QueuedFile();
    virtual void Cancel(BS_TASK_STATE aeState, void* apArg);
    virtual void Requeue(IO_TASK_PRIORITY aePriority);
    virtual void Vf50();
    virtual void DoOnChildrenFinished();
    virtual void DoOnTaskFinished();
    virtual void Vf68();
    virtual void Vf70();
    virtual void Vf78();

    bool QQueueing() const;
    void CheckFinished();

    uint8_t unk40[0x48 - 0x40];
    QueuedFile* pParent;
    void* pChildren;
    long eQueueState;
    uint8_t unk5C[0x60 - 0x5C];
};

namespace BSResource {
    class IEntryDB
    {
    public:
        class PostFlushNotify
        {
        public:
            virtual ~PostFlushNotify();
            virtual bool DoOnNotify() = 0;
            virtual void DecRef() = 0;

            long eNotifyState;
            void* pNextNotify;
        };
    };
}

class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify
{
public:
    virtual void Vf80() = 0;
    virtual void Vf88() = 0;
    virtual unsigned int Vf90(IO_TASK_PRIORITY aePrevPriority, IO_TASK_PRIORITY aeNewPriority) = 0;
    virtual unsigned int DoGetBusyHandleCount() = 0;
    virtual void VfA0() = 0;

protected:
    virtual bool DoOnNotify();

    unsigned int uiBusyCount;
    IO_TASK_PRIORITY ePreviousPriority;
    bool bWarnOnError;
};

// src: PC_PDB_2019 0x141ca8a50
bool BSQueuedResourceCollectionBase::DoOnNotify()
{
    auto CanCompleteOnCurrentThread = [this]() -> bool {
        if (bRequiresMainThread) {
            unsigned long uiThreadID = GetCurrentThreadId();
            if (uiThreadID == pIOManager->GetThreadID() && pIOManager->bPaused)
                return false;
        }
        return true;
    };

    BS_TASK_STATE ePrevState = eTaskState;
    bool bKeepNotifying = QQueueing();
    if (!bKeepNotifying &&
        (ePrevState == BS_TASK_STATE_PENDING || ePrevState == BS_TASK_STATE_QUEUED) &&
        _InterlockedCompareExchange((VolatileLong*)&eTaskState, BS_TASK_STATE_LOCKED, ePrevState) == ePrevState) {
        _mm_mfence();
        if (DoGetBusyHandleCount() == 0 && CanCompleteOnCurrentThread()) {
            uiBusyCount = 0;
            eTaskState = BS_TASK_STATE_FINISHING;
            CheckFinished();
            eTaskState = BS_TASK_STATE_FINISHED;
            if (ePrevState == BS_TASK_STATE_QUEUED)
                pIOManager->RemoveTask(this);
        } else {
            eTaskState = ePrevState;
            bKeepNotifying = true;
        }
    }
    return bKeepNotifying;
}
}   // namespace f4m_141ca8a50

// @f4 0x141ca8b40
// BSQueuedResourceCollectionBase::DoOnFinalize   bsqueuedresourcecollection.cpp:185
namespace f4m_141ca8b50 {
struct RefCounted_141ca8b50 {
    void** vtable;
    uint8_t unk08[0x28];
    long refCount;
};

extern "C" void FUN_141ca8b50_Destructor(RefCounted_141ca8b50* self);

extern "C" void BSQueuedResourceCollectionBase_DoOnFinalize(void* rcx)
{
    RefCounted_141ca8b50* self = (RefCounted_141ca8b50*)rcx;
    RefCounted_141ca8b50* obj = (RefCounted_141ca8b50*)((uintptr_t)self - 0x60);

    if (_InterlockedDecrement(&obj->refCount) == 0)
    {
        if (obj != nullptr)
        {
            void** vtable = obj->vtable;
            void (*dtor)(RefCounted_141ca8b50*, int) = (void (*)(RefCounted_141ca8b50*, int))vtable[0];
            dtor(obj, 1);
        }
    }
}
}   // namespace f4m_141ca8b50

// @f4 0x141ca8ba0
// BSQueuedResourceCollectionBase::RunRequeueOrPoll   bsqueuedresourcecollection.cpp:57
namespace f4m_141ca8bb0 {
class LODController {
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
    virtual int32_t Decrease(int32_t from, int32_t to);
    virtual int32_t Refresh(int32_t level);

    bool BSQueuedResourceCollectionBase_RunRequeueOrPoll();

    uint8_t unk08[7];
    uint8_t targetLevel;
    uint8_t unk10[0x68];
    int32_t result;
    int32_t currentLevel;
};

// Moves toward the target level; returns whether it succeeded.
bool LODController::BSQueuedResourceCollectionBase_RunRequeueOrPoll() {
    int32_t target = targetLevel;
    int32_t current = currentLevel;
    if (target < current) {
        result = Decrease(current, target);
        currentLevel = target;
    } else {
        result = Refresh(current);
    }
    return result == 0;
}
}   // namespace f4m_141ca8bb0

// @f4 0x141ca8cc0
// <lambda_4ac561ea438f97e7fbbd30c85fd94134>::operator()   bsqueuedresourcecollection.cpp:152
namespace f4m_141ca8cd0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// src: reasoned (the renderer: a busy flag at 0x1438)
struct Renderer_141ca8cd0
{
    uint8_t unk0000[0x1438];
    bool    busy; // 0x1438
};

extern Renderer_141ca8cd0* pIOManager;

unsigned long IOManager_GetThreadID(Renderer_141ca8cd0* renderer); // the render thread's id

// src: reasoned
struct Settings_141ca8cd0
{
    uint8_t unk00[0x38];
    bool    deferred; // 0x38
};

// src: reasoned
struct Owner_141ca8cd0
{
    bool lambda_4ac561ea_op_call() const;

    Settings_141ca8cd0* settings; // 0x00
};

// Whether the work may run now: not when deferring on the render thread while the renderer is busy.
bool Owner_141ca8cd0::lambda_4ac561ea_op_call() const
{
    if (settings->deferred)
    {
        unsigned long thread = GetCurrentThreadId();
        if (thread == IOManager_GetThreadID(pIOManager) && pIOManager->busy)
            return false;
    }
    return true;
}
}   // namespace f4m_141ca8cd0
