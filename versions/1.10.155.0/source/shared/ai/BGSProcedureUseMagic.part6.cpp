#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <math.h>
#include <new>
#include "Actor.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSSpinLock.h"

// @f4 0x14070d730
// BGSProcedureUseMagicExecState::InitLoadGame   bgsprocedureusemagic.cpp:1151
namespace f4m_14070d740 {
struct Cls_14070d740 {
    uint8_t unk00[0x20];
    void* ptr20;
    void* ptr28;
};

extern "C" void BGSProcedureUseMagicExecState_InitLoadGame(Cls_14070d740* self, void* arg)
{
    void* p = self->ptr20;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, void*)>(vt[0x1a])(p, arg);
    }
    void* q = self->ptr28;
    if (q != nullptr) {
        void** vt = *reinterpret_cast<void***>(q);
        reinterpret_cast<void(*)(void*, void*)>(vt[0x1a])(q, arg);
    }
}
}   // namespace f4m_14070d740
