// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSKeywordBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace GameScript { class __declspec(dllexport) QuestCallbackMgr; }

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripttypetraits.h"
#include "game/script/eventhandlers/bgsgamescriptquestcallbackmgr.h"
#include "shared/tesforms/character/bgskeyword.h"

template bool BSScript::SelfTraits<BGSKeyword>::IsValid(BGSKeyword *&);
template BGSKeyword * BSScript::SelfTraits<BGSKeyword>::TypeToPointer(BGSKeyword *&);
