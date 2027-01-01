#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x142743060
// BSScript::Internal::VirtualMachine::AllStacksFrozen   bsscriptinternalvirtualmachine.cpp:6163
namespace f4m_142743070 {
// src: PC_PDB_2019 0x142743070

struct RingQueue {
    uint8_t u00[0x1000];
    volatile uint32_t head;
    uint8_t u1004[0xfc];
    volatile uint32_t tail;

    int size() const {
        uint32_t t = tail;
        uint32_t h = head;
        int32_t hb = static_cast<uint8_t>(h);
        int32_t tb = static_cast<uint8_t>(t);
        if (tb >= hb) {
            return static_cast<uint32_t>(tb - hb);
        }
        return static_cast<uint32_t>(tb - hb + 0x100);
    }
};

struct QueueHolder {
    uint8_t u00[0x1c80];
    RingQueue* q;
};

struct CountHolder {
    uint8_t u00[0x10];
    uint32_t count;
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

namespace BSScript {
namespace Internal {
struct VirtualMachine {
    uint8_t u00[0x240];
    BSSpinLock lock4;
    uint8_t u248[0x82b8 - 0x248];
    uint32_t dw82b8;
    uint8_t u82bc[0xbd30 - 0x82bc];
    BSSpinLock lock3;
    QueueHolder* pbd38;
    CountHolder* pbd40;
    QueueHolder* pbd48;
    CountHolder* pbd50;
    BSSpinLock lock2;
    uint8_t ubd60[0xc];
    uint32_t dwbd6c;
    uint32_t dwbd70;
    uint8_t ubd74[0x28];
    uint32_t dwbd9c;
    uint32_t dwbda0;
    uint8_t ubda4[0x20];
    BSSpinLock lock1;
    uint8_t ubdcc[0x24];
    uint32_t dwbdf0;

    bool AllStacksFrozen() const;
};

bool VirtualMachine::AllStacksFrozen() const {
    LockGuard g1(const_cast<BSSpinLock*>(&lock1));
    LockGuard g2(const_cast<BSSpinLock*>(&lock2));
    LockGuard g3(const_cast<BSSpinLock*>(&lock3));
    LockGuard g4(const_cast<BSSpinLock*>(&lock4));

    uint32_t c1 = pbd38->q->size();
    uint32_t c2 = pbd40->count;
    uint32_t c3 = pbd48->q->size();
    uint32_t frozen = pbd50->count - dwbda0 + dwbdf0 + dwbd9c + dw82b8 + c3;
    return (frozen + c1 + c2) >= (dwbd6c - dwbd70);
}
}
}
}   // namespace f4m_142743070
