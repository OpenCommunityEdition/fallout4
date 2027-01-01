// The inline functions and templates of headers that the original's compiler wrote out for BGSGameScriptSleepEventHandler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/bstscrapstlallocator.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
#include "game/script/eventhandlers/bgsgamescriptsleepeventhandler.h"

template BSTSingletonSDM<GameScript::SleepEventHandler, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<GameScript::SleepEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::SleepEventHandler>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<GameScript::SleepEventHandler>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<GameScript::SleepEventHandler, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<GameScript::SleepEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::SleepEventHandler>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<GameScript::SleepEventHandler>::~BSTSingletonSDMOpStaticBuffer();
template GameScript::SleepEventHandler *& BSTSingletonSDMBase<BSTSDMTraits<GameScript::SleepEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::SleepEventHandler>>>::QInstancePtr();
