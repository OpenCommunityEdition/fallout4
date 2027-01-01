// The inline functions and templates of headers that the original's compiler wrote out for BSBehaviorGraphSwapUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BShkbUtils { class __declspec(dllexport) SearchAllStateMachineChildrenFunctor; }
struct __declspec(dllexport) SubgraphHandle;

#include "bsanimation/bsbehaviorgraphswaputils.local.h"
#include "bsanimation/bshkbgraphinspection.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template BSTSingletonSDM<StateMachineDefaultConstruction, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<StateMachineDefaultConstruction, BSTSingletonSDMOpStaticBuffer<StateMachineDefaultConstruction>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<StateMachineDefaultConstruction>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<StateMachineDefaultConstruction, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<StateMachineDefaultConstruction, BSTSingletonSDMOpStaticBuffer<StateMachineDefaultConstruction>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<StateMachineDefaultConstruction>::~BSTSingletonSDMOpStaticBuffer();
template void hkEnum<hkbStateMachine::StateMachineSelfTransitionMode, signed char>::operator=(hkbStateMachine::StateMachineSelfTransitionMode);
template void BSTSingletonSDMOpStaticBuffer<StateMachineDefaultConstruction>::Destroy(StateMachineDefaultConstruction *);
template void BSTSingletonSDM<StateMachineDefaultConstruction, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<StateMachineDefaultConstruction, BSTSingletonSDMOpStaticBuffer<StateMachineDefaultConstruction>>>::KillSDM();
template void * BSTSingletonSDMOpStaticBuffer<StateMachineDefaultConstruction>::QBuffer();
template StateMachineDefaultConstruction & BSTSingletonSDM<StateMachineDefaultConstruction, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template StateMachineDefaultConstruction & BSTSingletonSDMBase<BSTSDMTraits<StateMachineDefaultConstruction, BSTSingletonSDMOpStaticBuffer<StateMachineDefaultConstruction>>>::QInstance();
template StateMachineDefaultConstruction *& BSTSingletonSDMBase<BSTSDMTraits<StateMachineDefaultConstruction, BSTSingletonSDMOpStaticBuffer<StateMachineDefaultConstruction>>>::QInstancePtr();
