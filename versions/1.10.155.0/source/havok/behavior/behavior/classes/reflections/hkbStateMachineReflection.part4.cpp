#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x142aff9f0
// `dynamic initializer for 'hkbStateMachineTransitionInfoClass''   hkbstatemachinereflection.cpp:233
namespace f4m_142affa00 {
extern unsigned char hkbStateMachineTransitionInfoEnums[];
extern unsigned char hkbStateMachine_TransitionInfoClass_Members_f[];
extern unsigned char hkbStateMachineTransitionInfoClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbStateMachineTransitionInfoClass()
{
    hkClass_ctor(hkbStateMachineTransitionInfoClass_f, "hkbStateMachineTransitionInfo", 0, 72, 0, 0, hkbStateMachineTransitionInfoEnums, 2, hkbStateMachine_TransitionInfoClass_Members_f, 10, 0, 0, 0, 1);
}
}   // namespace f4m_142affa00
