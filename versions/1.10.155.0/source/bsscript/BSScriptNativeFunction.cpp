#include "bsscript/bsscriptifunction.h"
#include "bsscript/bsscriptinternalvdesctable.h"
#include "bsscript/bsscriptnativefunction.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

extern BSFixedString sNativeFilenameC;

namespace BSScript { namespace NF_util {

const BSFixedString &NativeFunctionBase::GetName() const {
    return sName;
}

const BSFixedString &NativeFunctionBase::GetObjectTypeName() const {
    return sObjName;
}

const BSFixedString &NativeFunctionBase::GetStateName() const {
    return sStateName;
}

TypeInfo NativeFunctionBase::GetReturnType() const {
    return kRetType;
}

}}  // namespace BSScript::NF_util

unsigned int BSScript::NF_util::NativeFunctionBase::GetParamCount() const {
    return kDescTable.QEntryCount();
}

namespace BSScript { namespace NF_util {

void NativeFunctionBase::GetParam(unsigned int auiParam, BSFixedString &arsParamName, TypeInfo &arkParamType) const {
    kDescTable.GetParam(auiParam, arsParamName, arkParamType);
}

}}  // namespace BSScript::NF_util

unsigned int BSScript::NF_util::NativeFunctionBase::GetStackFrameSize() const {
    return kDescTable.QEntryCount();
}

namespace BSScript { namespace NF_util {

bool NativeFunctionBase::GetIsNative() const {
    return true;
}

bool NativeFunctionBase::GetIsStatic() const {
    return bStatic;
}

bool NativeFunctionBase::GetIsEmpty() const {
    return false;
}

IFunction::FunctionType NativeFunctionBase::GetFunctionType() const {
    return IFunction::FT_NORMAL;
}

unsigned int NativeFunctionBase::GetUserFlags() const {
    return uiUserFlags;
}

const BSFixedString &NativeFunctionBase::GetDocString() const {
    return sDocString;
}

void NativeFunctionBase::InsertLocals(StackFrame &arStackFrame) const {}

const BSFixedString &NativeFunctionBase::GetSourceFilename() const {
    return sNativeFilenameC;
}

bool NativeFunctionBase::TranslateIPToLineNumber(unsigned int auiValue, unsigned int &arValue) const {
    arValue = 0;
    return false;
}

bool NativeFunctionBase::CanBeCalledFromTasklets() const {
    return bCallableFromTasklet;
}

void NativeFunctionBase::SetCallableFromTasklets(bool abTaskletCallable) {
    bCallableFromTasklet = abTaskletCallable;
}

}}  // namespace BSScript::NF_util

BSScript::NF_util::NativeFunctionBase::NativeFunctionBase(const char *asName, const char *asObjName, const char *asStateName,
    bool abStatic, unsigned int auiParamCount) : sName(asName), sObjName(asObjName), sStateName(asStateName), kDescTable(auiParamCount,
    0), bStatic(abStatic), bCallableFromTasklet(false), bLatent(false), uiUserFlags(0), sDocString(BSFixedString::QEmptyString()) {
    InitParamNames(auiParamCount);
}

namespace BSScript { namespace NF_util {

NativeFunctionBase::~NativeFunctionBase() {}

}}  // namespace BSScript::NF_util
