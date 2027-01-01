// The inline functions and templates of headers that the original's compiler wrote out for ActorMediator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSActionData;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/actormediator.h"
#include "game/ai/animation/animationgraph.h"
#include "shared/misc/bgsactiondata.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template BSTSingletonSDM<ActorMediator, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<ActorMediator, BSTSingletonSDMOpStaticBuffer<ActorMediator>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<ActorMediator>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<ActorMediator, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<ActorMediator, BSTSingletonSDMOpStaticBuffer<ActorMediator>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<ActorMediator>::~BSTSingletonSDMOpStaticBuffer();
template AnimationGraph & BSTSingletonSDM<AnimationGraph, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template AnimationGraph & BSTSingletonSDMBase<BSTSDMTraits<AnimationGraph, BSTSingletonSDMOpStaticBuffer<AnimationGraph>>>::QInstance();
template AnimationGraph *& BSTSingletonSDMBase<BSTSDMTraits<AnimationGraph, BSTSingletonSDMOpStaticBuffer<AnimationGraph>>>::QInstancePtr();
