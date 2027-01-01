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
#ifdef BETAVERSION
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#endif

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

#ifdef BETAVERSION
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_BGSBaseAlias)(const BGSBaseAlias *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<BGSBaseAlias>;
void (*pBSScript_Internal_BindCObject_BGSBaseAlias)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const BGSBaseAlias *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<BGSBaseAlias>;
#endif
