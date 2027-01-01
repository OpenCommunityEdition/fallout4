#include "bscore/bsassert.h"
#include "bsscript/bsscriptifunction.h"
#include "bsscript/bsscriptpropertytypeinfo.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bssystem/bsfixedstring.h"

static BSFixedString sDefaultAutoSetParamNameC;
extern BSFixedString sEmptyStateNameC;
extern BSFixedString sNativeC;
#undef BS_FILE
#define BS_FILE "BSScriptPropertyTypeInfo.cpp"

namespace BSScript { namespace {

BSFixedString sNativeC("native");
BSFixedString sDefaultAutoSetParamNameC("value");

}}  // namespace BSScript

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

}}  // namespace BSScript::Internal

const BSFixedString &BSScript::Internal::AutoPropGetFunction::GetDocString() const {
    return BSFixedString::QEmptyString();
}

namespace BSScript { namespace Internal {

void AutoPropGetFunction::InsertLocals(StackFrame &arStackFrame) const {}

const BSFixedString &AutoPropGetFunction::GetSourceFilename() const {
    return sNativeC;
}

bool AutoPropGetFunction::TranslateIPToLineNumber(unsigned int auiValue, unsigned int &arValue) const {
    arValue = 0;
    return false;
}

}}  // namespace BSScript::Internal

bool BSScript::Internal::AutoPropGetFunction::GetVarNameForStackIndex(unsigned int, BSFixedString &arsVariableName) const {
    arsVariableName = BSFixedString::QEmptyString();
    return false;
}

namespace BSScript { namespace Internal {

bool AutoPropGetFunction::CanBeCalledFromTasklets() const {
    return true;
}

void AutoPropGetFunction::SetCallableFromTasklets(bool abTaskletCallable) {
    BSASSERT(211, abTaskletCallable, "Auto-prop functions are always callable from tasklets.");
}

const BSFixedString &AutoPropSetFunction::GetName() const {
    return sPropName;
}

const BSFixedString &AutoPropSetFunction::GetObjectTypeName() const {
    return sObjName;
}

const BSFixedString &AutoPropSetFunction::GetStateName() const {
    return sEmptyStateNameC;
}

}}  // namespace BSScript::Internal

BSScript::TypeInfo BSScript::Internal::AutoPropSetFunction::GetReturnType() const {
    TypeInfo kTypeInfo;
    kTypeInfo.MakeNone();
    return kTypeInfo;
}

namespace BSScript { namespace Internal {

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

}}  // namespace BSScript::Internal

const BSFixedString &BSScript::Internal::AutoPropSetFunction::GetDocString() const {
    return BSFixedString::QEmptyString();
}

namespace BSScript { namespace Internal {

void AutoPropSetFunction::InsertLocals(StackFrame &arStackFrame) const {}

const BSFixedString &AutoPropSetFunction::GetSourceFilename() const {
    return sNativeC;
}

bool AutoPropSetFunction::TranslateIPToLineNumber(unsigned int auiValue, unsigned int &arValue) const {
    arValue = 0;
    return false;
}

}}  // namespace BSScript::Internal

bool BSScript::Internal::AutoPropSetFunction::GetVarNameForStackIndex(unsigned int auiIndex, BSFixedString &arsVariableName) const {
    bool bretVal = auiIndex ? true : false;
    if (bretVal)
        arsVariableName = sDefaultAutoSetParamNameC;
    else
        arsVariableName = BSFixedString::QEmptyString();
    return bretVal;
}

namespace BSScript { namespace Internal {

bool AutoPropSetFunction::CanBeCalledFromTasklets() const {
    return true;
}

void AutoPropSetFunction::SetCallableFromTasklets(bool abTaskletCallable) {
    BSASSERT(408, abTaskletCallable, "Auto-prop functions are always callable from tasklets.");
}

}}  // namespace BSScript::Internal
