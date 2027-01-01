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
