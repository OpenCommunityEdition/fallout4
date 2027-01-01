#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <atomic>

// @f4 0x140a34b70
// HUDFatigueWarning::UpdateDisplayObject   hudfatiguewarning.cpp:45
namespace f4m_140a34b80 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t unused);
extern "C" void HUDComponentBase_UpdateDisplayObject(void* self);
extern "C" void HUDComponentBase_EnableWidgetDisplayMS(void* self, uint32_t time);
extern "C" uint32_t DAT_143762e78;

// Releases the lock, taking the owning-thread field with the last count.
// src: reasoned name (the layout matches BSSpinLock.h)
static __forceinline void Unlock(BSSpinLock* lock)
{
    uint32_t oldCount = lock->lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds the lock for the length of the enclosing scope.  src: reasoned name
struct ScopedLock {
    explicit ScopedLock(BSSpinLock* lock) : m_pLock(lock) { BSSpinLock_Lock(lock, 0); }
    ~ScopedLock() throw() { if (m_pLock) Unlock(m_pLock); }
    BSSpinLock* m_pLock;
};

// The three state bytes: the value, the enable flag and the pending change.
// src: reasoned name
struct FlagSet {
    uint8_t m_bValue;    // 0x00
    uint8_t m_bEnabled;  // 0x01
    uint8_t m_bPending;  // 0x02
    uint8_t m_pad;       // 0x03
};

// The animation state block the flags and the lock live in.  src: reasoned name
struct AnimationState {
    uint8_t m_pad000[0x260];
    FlagSet m_flags;        // 0x260
    BSSpinLock m_lock;      // 0x264
};

// Applies the pending state change under the lock and restarts the timer.
// src: reasoned name
void HUDFatigueWarning_UpdateDisplayObject(AnimationState* self)
{
    uint8_t saved[3];
    {
        ScopedLock guard(&self->m_lock);
        // The flag block is also written and read as plain bytes.
        uint8_t* flags = (uint8_t*)&self->m_flags;
        if (self->m_flags.m_bEnabled)
            saved[0] = self->m_flags.m_bValue;
        saved[2] = flags[2];
        flags[2] = 0;
        if (self->m_flags.m_bEnabled)
            self->m_flags.m_bEnabled = 0;
    }

    if (saved[2] != 0 && saved[0] != 0)
        HUDComponentBase_EnableWidgetDisplayMS(self, DAT_143762e78);

    HUDComponentBase_UpdateDisplayObject(self);
}
}   // namespace f4m_140a34b80

// @f4 0x140a34c20
// HUDFatigueWarning::CanBeVisible   hudfatiguewarning.cpp:62
namespace f4m_140a34c30 {
// Holds a spin lock for the lifetime of a scope.
struct BSAutoLock {
    BSAutoLock(BSSpinLock& arLock) : pLock(&arLock) { arLock.Lock(); }
    ~BSAutoLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }

    BSSpinLock* pLock;
};

class HUDComponentBase {
public:
    virtual bool CanBeVisible() const;

    bool Impl_IsVisible();
};

class HUDFatigueWarning : public HUDComponentBase {
private:
    virtual bool CanBeVisible() const;
    __forceinline bool IsWarningShown() const {
        BSAutoLock lock(kLock);
        bool bShown = false;
        if (bWarningActive) {
            bShown = eWarningState == 1;
        }
        return bShown;
    }

    uint8_t ucPad08[0x270];
    uint8_t eWarningState;      // +0x278
    bool bWarningActive;        // +0x279
    mutable BSSpinLock kLock;   // +0x27c
};

// src: PC_PDB_2019 0x140a34c30
bool HUDFatigueWarning::CanBeVisible() const {
    return const_cast<HUDFatigueWarning*>(this)->Impl_IsVisible() && !IsWarningShown();
}
}   // namespace f4m_140a34c30

// @f4 0x142a7a310
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a7a320 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a7a320

// @f4 0x142a7a340
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a7a350 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a7a350

// @f4 0x142a7a350
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a7a360 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a7a360()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a7a360

// @f4 0x142bc8c40
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc8c50 {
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
}   // namespace f4m_142bc8c50
