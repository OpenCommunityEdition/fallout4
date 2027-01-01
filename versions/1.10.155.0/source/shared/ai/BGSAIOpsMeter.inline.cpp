// The inline functions and templates of headers that the original's compiler wrote out for BGSAIOpsMeter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/ai/bgsaiopsmeter.h"

template BSTSingletonSDM<BGSAIOperationsMeter, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BGSAIOperationsMeter, BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<BGSAIOperationsMeter, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BGSAIOperationsMeter, BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>::~BSTSingletonSDMOpStaticBuffer();
template BGSAIOperationsMeter *& BSTSingletonSDMBase<BSTSDMTraits<BGSAIOperationsMeter, BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>>>::QInstancePtr();
