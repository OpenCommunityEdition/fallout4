#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "Setting.h"


// 1.10.163: 0x140dc5620
namespace f4m_140dc5620 {
// src: PC_PDB_2019 0x140dc5620

// Switches the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

class Actor;

struct MovementSubInterface {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void Update();
};

// src: PC_PDB_2019 (class and member names)
class MovementControllerNPC {
public:
    MovementControllerNPC(Actor* apActor);
    virtual ~MovementControllerNPC();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void InitializeController();

    void OnMoveToHigh();
    void OnMoveToNotHigh();

    bool IsHigh() const
    {
        switch (iState) {
        case 10:
        case 11:
            return false;
        default:
            return true;
        }
    }

    static void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0, false);
    }
    static void operator delete(void*) {}

    void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0) {
            delete this;
        }
    }

    volatile long m_uiRefCount;
    uint8_t unk0c[0x128 - 0x0c];
    MovementSubInterface kSubInterface;
    uint8_t unk130[0x198 - 0x130];
    int iState;
    uint8_t unk19c[0x1a8 - 0x19c];
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* apOther)
    {
        T* pOld = m_pObject;
        if (apOther != pOld) {
            if (apOther) {
                apOther->IncRef();
            }
            m_pObject = apOther;
            if (pOld) {
                pOld->DecRef();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class and member names)
class Actor {
public:
    void SetFlying(bool abFlying);

    bool IsFlying() const
    {
        uint32_t eFlyState = (uiActorState >> 14) & 7;
        return eFlyState != 0 && eFlyState != 5;
    }

protected:
    void ForceMovementControllerActive(bool abActive);

private:
    uint8_t unk00[0x130];
    uint32_t uiActorState;
    uint8_t unk134[0x318 - 0x134];
    BSTSmartPointer<MovementControllerNPC> spMovementController;
};

// Ensures the actor's movement controller exists, aligns its high/not-high state, and refreshes flight/movement state.
void Actor::ForceMovementControllerActive(bool abActive)
{
    ScopedMemoryContext context(0x4c);
    bool bCreated = (spMovementController.m_pObject == nullptr);
    if (bCreated) {
        spMovementController = new MovementControllerNPC(this);
        spMovementController->InitializeController();
    }

    bool bIsHigh = spMovementController->IsHigh();
    if (bCreated || bIsHigh != abActive) {
        if (abActive) {
            spMovementController->OnMoveToHigh();
        } else {
            spMovementController->OnMoveToNotHigh();
        }
    }

    SetFlying(IsFlying());
    spMovementController->kSubInterface.Update();
}
}   // namespace f4m_140dc5620
