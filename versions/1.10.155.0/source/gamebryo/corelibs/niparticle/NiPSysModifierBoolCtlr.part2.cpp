#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141c80930
// NiPSysModifierBoolCtlr::Update   nipsysmodifierboolctlr.cpp:73
namespace f4m_141c80940 {
// src: RTTI (NiPSysModifierActiveCtlr, virtual function slot 42)
extern float NiInterpController_INVALID_TIME;

struct NiPSysModifierActiveCtlr {
    void* vtable;          // 0x00
    uint32_t unk08;        // 0x08
    uint32_t unk0C;        // 0x0c
    uint16_t flags;        // 0x10
    uint8_t pad12[0x1e];   // 0x12..0x2f
    float value30;         // 0x30
    void* ptr38;           // 0x38
    uint8_t pad40[0x8];    // 0x40..0x47
    void* ptr48;           // 0x48
};

bool NiTimeController_DontDoUpdate(void* self, float value);

void NiPSysModifierBoolCtlr_Update(NiPSysModifierActiveCtlr* self, void* arg)
{
    unsigned char active = (self->flags >> 5) & 1;
    if (active) {
        self->value30 = NiInterpController_INVALID_TIME;
    } else {
        if (NiTimeController_DontDoUpdate(self, *reinterpret_cast<float*>(arg))) {
            void* obj = self->ptr48;
            if (!obj) return;
            void** vt = *reinterpret_cast<void***>(obj);
            if (!reinterpret_cast<unsigned char(*)(void*)>(vt[0x1c8 / 8])(obj)) return;
        }
    }

    void* obj = self->ptr48;
    if (!obj) return;
    void** vt = *reinterpret_cast<void***>(obj);
    unsigned char local;
    if (reinterpret_cast<unsigned char(*)(void*, float, void*, void*)>(vt[0x168 / 8])(obj, self->value30, self->ptr38, &local)) {
        void** vt2 = *reinterpret_cast<void***>(self);
        reinterpret_cast<void(*)(void*, unsigned int)>(vt2[0x210 / 8])(self, local);
    }
}
}   // namespace f4m_141c80940

// @f4 0x141c80a30
// NiPSysModifierBoolCtlr::SynchronizePoseInterpolator   nipsysmodifierboolctlr.cpp:47
namespace f4m_141c80a40 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
extern uint8_t NiBoolInterpolator_ms_RTTI[];
void NiBoolInterpolator_SetPoseValue(uint64_t, uint64_t);

void NiPSysModifierBoolCtlr_SynchronizePoseInterpolator(int64_t *argument1,int64_t *argument2)

{
  bool value1;
  int64_t value2;
  int64_t *value3;
  uint8_t auStackX_8 [8];
  
  if (argument2 == (int64_t *)0x0) {
    value3 = (int64_t *)0x0;
  }
  else {
    for (value2 = (*reinterpret_cast<const StoredCallback1*>((*argument2 + 0x10)))((uint64_t)(argument2)); value2 != 0;
        value2 = *(int64_t *)(value2 + 8)) {
      if (value2 == reinterpret_cast<uintptr_t>(NiBoolInterpolator_ms_RTTI)) {
        value1 = true;
        goto finish;
      }
    }
    value1 = false;
finish:
    value3 = (int64_t *)0x0;
    if (value1) {
      value3 = argument2;
    }
  }
  (*reinterpret_cast<const StoredCallback2*>((*argument1 + 0x208)))((uint64_t)(argument1), (uint64_t)(auStackX_8));
  NiBoolInterpolator_SetPoseValue((uint64_t)(value3),(uint64_t)(auStackX_8[0]));
  return;
}
}   // namespace f4m_141c80a40
