#include "f4_common.h"
#include "BSSpinLock.h"
#include <cstdint>

// @f4 0x140ba90b0
// PromptMenu::AdvanceMovie   promptmenu.cpp:160
namespace f4m_140ba90c0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Sub {
    virtual void v0();
    virtual void v8();
    virtual bool v10();
};

extern "C" {
    void __fastcall PromptMenu_UpdateVisibility(void* self);
    void __fastcall IMenu_AdvanceMovie(void* self, float dt, uint64_t flags);
    void* __fastcall InterfaceStrings_QPromptMenu();
    void __fastcall UIMessageQueue_AddMessage(void* q, void* msg, uint32_t type);
    extern float DAT_145b5b6d4;
    extern void* DAT_1458d0ac8;
}

struct PromptMenu_140ba90c0 {
    uint8_t unk0[0x61];
    uint8_t m_61;
    uint8_t unk1[0x9e];
    Sub* m_100;
    float m_108;
    uint8_t unk2[4];
    uint8_t m_110;
    uint8_t unk3[0x27];
    uint8_t m_138;
    uint8_t unk4[7];
    BSSpinLock m_140;

    void AdvanceMovie(float dt, uint64_t flags);
};

// src: PC_PDB_2019 0x140ba90c0
void PromptMenu_140ba90c0::AdvanceMovie(float dt, uint64_t flags) {
    uint8_t changed;
    {
        LockGuard guard(&m_140);
        changed = m_138;
        m_138 = 0;
    }
    if (changed) {
        PromptMenu_UpdateVisibility(this);
    }
    IMenu_AdvanceMovie(this, dt, flags);
    if (m_61) {
        m_108 -= DAT_145b5b6d4;
        if (m_108 < 0.0f) {
            m_108 = 0.0f;
        }
        if (!m_100->v10() || (m_110 && m_108 == 0.0f)) {
            m_110 = 0;
            void* q = DAT_1458d0ac8;
            UIMessageQueue_AddMessage(q, InterfaceStrings_QPromptMenu(), 3);
        }
    }
}
}   // namespace f4m_140ba90c0
