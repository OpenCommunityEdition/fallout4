// The inline functions and templates of headers that the original's compiler wrote out for BGSTESQuestBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESQuest;
namespace GameScript { class __declspec(dllexport) QuestCallbackMgr; }

#include <limits>
#include "bscore/bstsingleton.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsscript/bsscripttypetraits.h"
#include "game/script/eventhandlers/bgsgamescriptquestcallbackmgr.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/tesquest.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template GameScript::QuestCallbackMgr * BSTSingletonSDMOpStaticBuffer<GameScript::QuestCallbackMgr>::Create();
template void BSTSingletonSDMOpStaticBuffer<GameScript::QuestCallbackMgr>::Destroy(GameScript::QuestCallbackMgr *);
template void BSTSingletonSDM<GameScript::QuestCallbackMgr, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::QuestCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::QuestCallbackMgr>>>::InitSDM();
template bool BSScript::SelfTraits<TESQuest>::IsValid(TESQuest *&);
template void BSTSingletonSDM<GameScript::QuestCallbackMgr, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::QuestCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::QuestCallbackMgr>>>::KillSDM();
template void * BSTSingletonSDMOpStaticBuffer<GameScript::QuestCallbackMgr>::QBuffer();
template TESQuest * BSScript::SelfTraits<TESQuest>::TypeToPointer(TESQuest *&);
template struct Emit<unsigned short (*)(), &std::numeric_limits<unsigned short>::max>;
template struct Emit<unsigned short (*)(), &std::numeric_limits<unsigned short>::min>;
