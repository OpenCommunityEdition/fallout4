#include "f4_common.h"
#include "BSSpinLock.h"
#include <cstdint>

// @f4 0x141372140
// GameVM::Update   bgsgamevm.cpp:1083
namespace f4m_141372150 {
// src: PC_PDB_2019

struct BSPrecisionTimer {
    static int64_t GetTimer();
};

struct IVirtualMachine {
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void Update(float rem); // +0x18
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct StatsEvent {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
    uint32_t e;
};

extern "C" float DAT_143815050;
extern "C" float DAT_142c4b1a8;
extern "C" float BSPrecisionTimer_fFrequencyMS;
extern "C" float BSPrecisionTimer_fFrequencyMSRecip;
extern "C" float DAT_142c5442c;

extern "C" void* DAT_1459da230;
extern "C" void* DAT_1459da228;
extern "C" void* DAT_1459da220;

extern "C" void GameScript_TimerEventHandler_Update(void* mgr, uint32_t& out);
extern "C" void GameScript_LOSEventHandler_Update(void* mgr, uint32_t& out);
extern "C" void GameScript_DistanceEventHandler_Update(void* mgr, uint32_t& out);
extern "C" void BSTEventSource_Notify(void* src, const StatsEvent& ev);
extern "C" void GameScript_HandlePolicy_UpdatePersistence(void* policy);
extern "C" void GameVM_HandleOverflows(void* vm);

struct GameVM {
    uint8_t unk00[0x58];
    uint8_t statsSource[0x58];           // +0x58
    IVirtualMachine* pImpl;              // +0xb0
    uint8_t unkB8[0x29];
    bool kLoggerFlag_e1;                 // +0xe1
    uint8_t unkE2[0x0a];
    uint32_t kLoggerCount_ec;            // +0xec
    uint8_t unkF0[0xf0];
    uint8_t kHandlePolicy[0x08];         // +0x1e0
    BSSpinLock kHandleLock;              // +0x1e8
    uint8_t unk1f0[0x0c];
    uint32_t handleCountA;               // +0x1fc
    uint32_t handleCountB;               // +0x200
    uint8_t unk204[0x3f4];
    BSSpinLock kFreezeLock;              // +0x5f8
    bool bFrozen;                        // +0x600
    uint8_t unk601[0x17];
    bool bUpdateHasBeenRun;              // +0x618
    uint8_t unk619[0x816f];
    BSSpinLock unk8788Lock;              // +0x8788
    uint8_t unk8790[0x10];
    uint32_t unk87a0Flags;               // +0x87a0

    void HandleOverflows();
    void Update(float dt);
};

void GameVM::Update(float dt) {
    bUpdateHasBeenRun = true;
    if (dt <= 0.0f) {
        dt = DAT_142c4b1a8 * DAT_143815050;
    }
    int64_t startTime = BSPrecisionTimer::GetTimer();
    int64_t maxCycles = static_cast<int64_t>(BSPrecisionTimer_fFrequencyMS * dt);
    bool frozen;
    {
        LockGuard guard(&kFreezeLock);
        frozen = bFrozen;
    }
    if (!frozen) {
        uint32_t c0 = 0;
        uint32_t c1 = 0;
        uint32_t c2 = 0;
        GameScript_TimerEventHandler_Update(DAT_1459da230, c0);
        GameScript_LOSEventHandler_Update(DAT_1459da228, c1);
        GameScript_DistanceEventHandler_Update(DAT_1459da220, c2);
        uint32_t e = kLoggerCount_ec;
        uint32_t d;
        {
            LockGuard guard(&kHandleLock);
            d = handleCountA - handleCountB;
        }
        StatsEvent ev;
        ev.a = c0;
        ev.b = c1;
        ev.c = c2;
        ev.d = d;
        ev.e = e;
        BSTEventSource_Notify(statsSource, ev);
        {
            LockGuard guard(&unk8788Lock);
            if (kLoggerFlag_e1) {
                unk87a0Flags |= 8u;
            } else {
                unk87a0Flags &= ~8u;
            }
        }
    }
    if (pImpl) {
        int64_t remCycles = (maxCycles + startTime) - BSPrecisionTimer::GetTimer();
        float rem = static_cast<float>(remCycles) * BSPrecisionTimer_fFrequencyMSRecip * DAT_142c4b1a8;
        if (rem <= DAT_142c5442c) {
            rem = DAT_142c5442c;
        }
        pImpl->Update(rem);
    }
    if (!frozen) {
        GameScript_HandlePolicy_UpdatePersistence(kHandlePolicy);
        GameVM_HandleOverflows(this);
    }
}
}   // namespace f4m_141372150
