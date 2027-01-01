// The inline functions and templates of headers that the original's compiler wrote out for BSStateMachineCallbackSingleton.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IStateMachineCallbackSingleton;

#include "bsanimation/bsstatemachinecallbacksingleton.h"
#include "bscore/bstsingleton.h"
#include "havok/source/behavior/behavior/statemachine/istatemachinecallbacksingleton.h"

template BSTSingletonSDM<BSStateMachineCallbackSingleton, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSStateMachineCallbackSingleton, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSStateMachineCallbackSingleton, BSTSingletonSDMOpStaticBuffer<BSStateMachineCallbackSingleton>>>::BSTSingletonSDMBase<BSTSDMTraits<BSStateMachineCallbackSingleton, BSTSingletonSDMOpStaticBuffer<BSStateMachineCallbackSingleton>>>();
template BSTSingletonSDMOpStaticBuffer<BSStateMachineCallbackSingleton>::BSTSingletonSDMOpStaticBuffer<BSStateMachineCallbackSingleton>();
template BSTSingletonSDM<BSStateMachineCallbackSingleton, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSStateMachineCallbackSingleton, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSStateMachineCallbackSingleton, BSTSingletonSDMOpStaticBuffer<BSStateMachineCallbackSingleton>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSStateMachineCallbackSingleton, BSTSingletonSDMOpStaticBuffer<BSStateMachineCallbackSingleton>>>();
template BSTSingletonSDMOpStaticBuffer<BSStateMachineCallbackSingleton>::~BSTSingletonSDMOpStaticBuffer<BSStateMachineCallbackSingleton>();
template void BSTSingletonSDMOpStaticBuffer<BSStateMachineCallbackSingleton>::Destroy(BSStateMachineCallbackSingleton *);
template void BSTSingletonSDM<BSStateMachineCallbackSingleton, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSStateMachineCallbackSingleton, BSTSingletonSDMOpStaticBuffer<BSStateMachineCallbackSingleton>>>::KillSDM();
