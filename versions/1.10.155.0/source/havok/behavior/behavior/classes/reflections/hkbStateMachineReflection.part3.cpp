#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141de73a0
// getVtablehkbStateMachineStateInfo   hkbstatemachinereflection.cpp:631
namespace f4m_141de73b0 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
    hkFinishLoadedObjectFlag() : m_finishing(0) {}
};

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
    hkStringPtr(hkFinishLoadedObjectFlag flag);
};

class hkbStateMachine
{
public:
    class StateInfo
    {
    public:
        virtual void v0();
        char unk08[0x10];
        void* m_data;
        int m_size;
        int m_capacityAndFlags;
        char unk28[0x38];
        hkStringPtr m_name;
        char unk68[0x10];
        StateInfo(hkFinishLoadedObjectFlag flag) : m_data(0), m_size(0), m_capacityAndFlags(0x80000000), m_name(flag) {}
    };
};

// src: PC_PDB_2019 0x141de73b0
void* getVtablehkbStateMachineStateInfo()
{
    hkbStateMachine::StateInfo u((hkFinishLoadedObjectFlag()));
    return *(void**)&u;
}
}   // namespace f4m_141de73b0

// @f4 0x141de7510
// hkbStateMachine::StateInfo::StateInfo   hkbstatemachine.h:599
namespace f4m_141de7520 {
extern uint8_t DAT_142dcd8c8[];
extern void hkStringPtr_ctor(uint64_t);

uint64_t * hkbStateMachine_StateInfo_ctor(uint64_t *argument1)
{
  *(uint32_t *)((int64_t)argument1 + 0x24) = 0x80000000;
  argument1[3] = 0;
  *(uint32_t *)(argument1 + 4) = 0;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142dcd8c8);
  hkStringPtr_ctor((uint64_t)(argument1 + 0xc));
  return argument1;
}
}   // namespace f4m_141de7520

// @f4 0x142affb30
// `dynamic initializer for 'hkbStateMachine_TransitionInfoClass_Members''   hkbstatemachinereflection.cpp:217
namespace f4m_142affb40 {
extern uint64_t hkbStateMachineTransitionInfoTransitionFlagsEnum;
extern uint64_t DAT_1438599d8;

void init_hkbStateMachine_TransitionInfoClass_Members() { DAT_1438599d8 = hkbStateMachineTransitionInfoTransitionFlagsEnum; }
}   // namespace f4m_142affb40
