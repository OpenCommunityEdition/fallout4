#include "bscore/bsassert.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptifunction.h"
#include "bsscript/bsscriptinternalscriptfunction.h"
#include "bsscript/bsscriptinternalvdesctable.h"
#include "bsscript/bsscriptinternalvirtualmachine.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/tesforms/gameplay/genericstack.h"

#undef BS_FILE
#define BS_FILE "BSScriptInternalScriptFunction.cpp"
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

}}  // namespace BSScript::Internal

unsigned int BSScript::Internal::ScriptFunction::GetParamCount() const {
    return kDescTable.QParamCount();
}

unsigned int BSScript::Internal::ScriptFunction::GetStackFrameSize() const {
    int span = QLocalCount();
    return const_cast<ScriptFunction *>(this)->GetParamCount() + span;
}

namespace BSScript { namespace Internal {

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

}}  // namespace BSScript::Internal

BSScript::IFunction::CallResult BSScript::Internal::ScriptFunction::Call(const BSTSmartPointer<BSScript::Stack> &apStack,
    BSScript::ErrorLogger &, BSScript::Internal::VirtualMachine &arkVM, bool abInScriptTasklet) const {
    Stack *inner = apStack.GetPtr();
    if (inner && inner->QSize() > 0) {
        if (abInScriptTasklet)
            return CR_SETUPFORVM;
        return static_cast<IFunction::CallResult>(arkVM.StartScriptExecution(inner) ? 2 : 3);
    }
    return CR_FAILED_ABORT;
}

namespace BSScript { namespace Internal {

bool ScriptFunction::CanBeCalledFromTasklets() const {
    return true;
}

void ScriptFunction::SetCallableFromTasklets(bool abTaskletCallable) {
    BSASSERT(261, abTaskletCallable, "Script functions are always callable from tasklets.");
}

}}  // namespace BSScript::Internal
