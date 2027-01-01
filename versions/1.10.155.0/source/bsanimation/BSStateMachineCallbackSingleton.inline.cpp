// The inline functions and templates of headers that the original's compiler wrote out for BSStateMachineCallbackSingleton.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IStateMachineCallbackSingleton;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bsstatemachinecallbacksingleton.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "havok/source/behavior/behavior/statemachine/istatemachinecallbacksingleton.h"

template BSTSingletonSDM<BSStateMachineCallbackSingleton, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSStateMachineCallbackSingleton, BSTSingletonSDMOpStaticBuffer<BSStateMachineCallbackSingleton>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSStateMachineCallbackSingleton>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<BSStateMachineCallbackSingleton, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSStateMachineCallbackSingleton, BSTSingletonSDMOpStaticBuffer<BSStateMachineCallbackSingleton>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSStateMachineCallbackSingleton>::~BSTSingletonSDMOpStaticBuffer();
template void BSTSingletonSDMOpStaticBuffer<BSStateMachineCallbackSingleton>::Destroy(BSStateMachineCallbackSingleton *);
template void BSTSingletonSDM<BSStateMachineCallbackSingleton, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSStateMachineCallbackSingleton, BSTSingletonSDMOpStaticBuffer<BSStateMachineCallbackSingleton>>>::KillSDM();
