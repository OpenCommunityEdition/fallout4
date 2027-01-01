#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsscript/bsscriptinternalscriptfunction.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bssystem/bsfixedstring.h"

extern BSFixedString sUnknownC;

namespace BSScript { namespace Internal {

ScriptFunction::CreationParameters::CreationParameters() : bStatic(false), sSourceFilename(sUnknownC) {}

const BSFixedString &ScriptFunction::GetName() const {
    return sName;
}

const BSFixedString &ScriptFunction::GetObjectTypeName() const {
    return sObjName;
}

const BSFixedString &ScriptFunction::GetStateName() const {
    return sStateName;
}

TypeInfo ScriptFunction::GetReturnType() const {
    return kRetType;
}

bool ScriptFunction::GetIsNative() const {
    return false;
}

bool ScriptFunction::GetIsStatic() const {
    return bStatic;
}

IFunction::FunctionType ScriptFunction::GetFunctionType() const {
    return static_cast<IFunction::FunctionType>(uiFunctionType);
}

unsigned int ScriptFunction::GetUserFlags() const {
    return uiUserFlags;
}

const BSFixedString &ScriptFunction::GetDocString() const {
    return sDocString;
}

const BSFixedString &ScriptFunction::GetSourceFilename() const {
    return sSourceFilename;
}

void ScriptFunction::GetParam(unsigned int auiParam, BSFixedString &arsParamName, TypeInfo &arkParamType) const {
    kDescTable.GetParam(auiParam, arsParamName, arkParamType);
}

bool ScriptFunction::CanBeCalledFromTasklets() const {
    return true;
}

void ScriptFunction::SetCallableFromTasklets(bool abTaskletCallable) {}

}}  // namespace BSScript::Internal
