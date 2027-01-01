#include "bsscript/bsscriptifunction.h"
#include "bsscript/bsscriptpropertytypeinfo.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bssystem/bsfixedstring.h"

extern BSFixedString sEmptyStateNameC;
extern BSFixedString sNativeC;

namespace BSScript { namespace Internal {

const BSFixedString &AutoPropGetFunction::GetName() const {
    return sPropName;
}

const BSFixedString &AutoPropGetFunction::GetObjectTypeName() const {
    return sObjName;
}

const BSFixedString &AutoPropGetFunction::GetStateName() const {
    return sEmptyStateNameC;
}

TypeInfo AutoPropGetFunction::GetReturnType() const {
    return kRetType;
}

unsigned int AutoPropGetFunction::GetParamCount() const {
    return 0;
}

unsigned int AutoPropGetFunction::GetStackFrameSize() const {
    return 0;
}

bool AutoPropGetFunction::GetIsNative() const {
    return true;
}

bool AutoPropGetFunction::GetIsStatic() const {
    return false;
}

bool AutoPropGetFunction::GetIsEmpty() const {
    return false;
}

IFunction::FunctionType AutoPropGetFunction::GetFunctionType() const {
    return IFunction::FT_PROPERTY_GETTER;
}

unsigned int AutoPropGetFunction::GetUserFlags() const {
    return 0;
}

void AutoPropGetFunction::InsertLocals(StackFrame &arStackFrame) const {}

const BSFixedString &AutoPropGetFunction::GetSourceFilename() const {
    return sNativeC;
}

bool AutoPropGetFunction::TranslateIPToLineNumber(unsigned int auiValue, unsigned int &arValue) const {
    arValue = 0;
    return false;
}

bool AutoPropGetFunction::CanBeCalledFromTasklets() const {
    return true;
}

void AutoPropGetFunction::SetCallableFromTasklets(bool abTaskletCallable) {}

const BSFixedString &AutoPropSetFunction::GetName() const {
    return sPropName;
}

const BSFixedString &AutoPropSetFunction::GetObjectTypeName() const {
    return sObjName;
}

const BSFixedString &AutoPropSetFunction::GetStateName() const {
    return sEmptyStateNameC;
}

unsigned int AutoPropSetFunction::GetParamCount() const {
    return 1;
}

unsigned int AutoPropSetFunction::GetStackFrameSize() const {
    return 1;
}

bool AutoPropSetFunction::GetIsNative() const {
    return true;
}

bool AutoPropSetFunction::GetIsStatic() const {
    return false;
}

bool AutoPropSetFunction::GetIsEmpty() const {
    return false;
}

IFunction::FunctionType AutoPropSetFunction::GetFunctionType() const {
    return IFunction::FT_PROPERTY_SETTER;
}

unsigned int AutoPropSetFunction::GetUserFlags() const {
    return 0;
}

void AutoPropSetFunction::InsertLocals(StackFrame &arStackFrame) const {}

const BSFixedString &AutoPropSetFunction::GetSourceFilename() const {
    return sNativeC;
}

bool AutoPropSetFunction::TranslateIPToLineNumber(unsigned int auiValue, unsigned int &arValue) const {
    arValue = 0;
    return false;
}

bool AutoPropSetFunction::CanBeCalledFromTasklets() const {
    return true;
}

void AutoPropSetFunction::SetCallableFromTasklets(bool abTaskletCallable) {}

}}  // namespace BSScript::Internal
