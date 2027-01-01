#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "game/ai/actor.h"
#include "havok/common/serialize/data/util/hkdataobjectutil.local.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/gameplay/tesscriptfunctions.local.h"
#include "shared/tesforms/gameplay/tesscriptshared.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace {

AddToContainerFunctor::AddToContainerFunctor(int aiCount, BSScrapArray<CALCED_OBJECT> &arTempCont) : rTempCont(arTempCont), iCount(aiCount) {}

AddToRemoveAFunctor::AddToRemoveAFunctor(BSTArray<TESForm *, BSTArrayHeapAllocator> &arRemoveA) : rRemoveA(arRemoveA) {}

}  // namespace

bool Script::CreateFullCopyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    return true;
}

bool Script::DeleteFullCopyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    return true;
}

namespace {

CheckFlagFunctor::CheckFlagFunctor(TESObjectREFR &arRef, float &arReturn, ScriptLocals &arLocals) : rRefObject(arRef), rScriptLocals(arLocals), rReturnValue(arReturn) {}

}  // namespace

GatherDataFunctor::GatherDataFunctor(TESBoundObject *apObj) : pObj(apObj), bHasObject(false), bObjectIsEquipped(false), usCount(0) {}

bool GatherDataFunctor::QHasObject() const {
    return bHasObject;
}

bool GatherDataFunctor::QObjectIsEquipped() const {
    return bObjectIsEquipped;
}

unsigned short GatherDataFunctor::QItemCount() const {
    return usCount;
}

DisplayInventoryFunctor::DisplayInventoryFunctor(Actor *apActor, int aiFlags) : pActor(apActor), iFlags(aiFlags) {}

namespace {

hkbVariableInfo::VariableType GraphVarTypeQuery::QType() const {
    return TypeInfo;
}

}  // namespace
