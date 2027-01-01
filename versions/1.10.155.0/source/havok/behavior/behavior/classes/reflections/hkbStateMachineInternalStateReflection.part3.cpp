#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141de7630
// hkArray<hkbStateMachine::DelayedTransitionInfo,hkContainerHeapAllocator>::hkArray<hkbStateMachine::DelayedTransitionInfo,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141de7640 {
struct Obj_141de7640
{
    void* hkArray_ctor();
};

void* Obj_141de7640::hkArray_ctor()
{
    return this;
}
}   // namespace f4m_141de7640

// @f4 0x141de7640
// hkArrayBase<hkbStateMachine::DelayedTransitionInfo>::hkArrayBase<hkbStateMachine::DelayedTransitionInfo>   hkarray.h:291
namespace f4m_141de7650 {
struct Obj_141de7650
{
    void* hkArrayBase_ctor();
};

void* Obj_141de7650::hkArrayBase_ctor()
{
    return this;
}
}   // namespace f4m_141de7650

// @f4 0x141de7660
// hkbStateMachineInternalState::operator new   hkbstatemachineinternalstate.h:24
namespace f4m_141de7670 {
// src: PC_PDB_2019 0x141de7670
class hkbStateMachineInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbStateMachineInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de7670
