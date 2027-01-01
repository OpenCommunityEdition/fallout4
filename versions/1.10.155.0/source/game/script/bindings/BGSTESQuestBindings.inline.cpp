// The inline functions and templates of headers that the original's compiler wrote out for BGSTESQuestBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace GameScript { class __declspec(dllexport) QuestCallbackMgr; }

#include "bscore/bstsingleton.h"
#include "game/script/eventhandlers/bgsgamescriptquestcallbackmgr.h"

template GameScript::QuestCallbackMgr * BSTSingletonSDMOpStaticBuffer<GameScript::QuestCallbackMgr>::Create();
template void BSTSingletonSDMOpStaticBuffer<GameScript::QuestCallbackMgr>::Destroy(GameScript::QuestCallbackMgr *);
template void BSTSingletonSDM<GameScript::QuestCallbackMgr, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::QuestCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::QuestCallbackMgr>>>::InitSDM();
template void BSTSingletonSDM<GameScript::QuestCallbackMgr, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::QuestCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::QuestCallbackMgr>>>::KillSDM();
template void * BSTSingletonSDMOpStaticBuffer<GameScript::QuestCallbackMgr>::QBuffer();
