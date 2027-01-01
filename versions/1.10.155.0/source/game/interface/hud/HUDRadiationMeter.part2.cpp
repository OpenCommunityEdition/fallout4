#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstdint>
#include "Setting.h"

// @f4 0x140aa75b0
// HUDRadiationMeter::UpdateRadsCounter   hudradiationmeter.cpp:67
namespace f4m_140aa75c0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

template <class T>
struct BSTOptional {
    T m_value;
    bool m_hasValue;

    BSTOptional() : m_hasValue(false) {}
    BSTOptional(const BSTOptional& a_rhs) : m_hasValue(false) {
        if (a_rhs.m_hasValue) {
            m_value = a_rhs.m_value;
            m_hasValue = true;
        }
    }
    void Reset() {
        if (m_hasValue) {
            m_hasValue = false;
        }
    }
};

extern uint32_t DAT_143775cd8;
extern uint32_t DAT_143775cf0;
extern float DAT_142c553b0;

struct RadState {
    BSTOptional<float> rad;
    bool flag;
};

class HUDRadiationMeter {
public:
    uint64_t unk00[0xe8 / 8];
    float m_unkE8;
    uint32_t unkEC;
    uint64_t unkF0[(0x330 - 0xf0) / 8];
    BSTOptional<float> m_rad;
    bool m_flag;
    uint8_t unk339;
    uint8_t unk33a;
    uint8_t unk33b;
    BSSpinLock m_lock;

    void HUDComponentBase_EnableWidgetDisplay();
    void HUDComponentBase_DisableWidgetDisplay();
    void Update();

private:
    void OnDamagedByRadiation(float a_rad);

    RadState ReadAndClear() {
        LockGuard guard(&m_lock);
        RadState res;
        if (m_rad.m_hasValue) {
            res.rad.m_value = m_rad.m_value;
            res.rad.m_hasValue = true;
        }
        res.flag = m_flag;
        m_flag = false;
        m_rad.Reset();
        return res;
    }
};

void HUDRadiationMeter::Update() {
    RadState s = ReadAndClear();
    if (s.flag) {
        if (s.rad.m_hasValue) {
            if (s.rad.m_value > 0.0f) {
                m_unkE8 = DAT_142c553b0 / static_cast<float>(DAT_143775cd8);
                HUDComponentBase_EnableWidgetDisplay();
                OnDamagedByRadiation(s.rad.m_value);
            }
        } else {
            m_unkE8 = DAT_142c553b0 / static_cast<float>(DAT_143775cf0);
            HUDComponentBase_DisableWidgetDisplay();
        }
    }
}
}   // namespace f4m_140aa75c0
