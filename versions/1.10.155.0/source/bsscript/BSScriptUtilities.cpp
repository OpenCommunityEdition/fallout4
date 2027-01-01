#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscraphashmap.h"
#include "bsscript/bsscriptenums.h"
#include "bsscript/bsscriptifunction.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscriptutilities.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"

extern BSFixedString sNativeFileNameC;
namespace BSScript { bool TypeAsString(const TypeInfo &, BSFixedString &); }

namespace BSScript { namespace Internal { namespace {

void AddVarToStringTable(WritableStringTable &arStringTable, const BSFixedString &asName, const TypeInfo &akType) {
    arStringTable.AddToStringTable(asName);
    BSFixedString kFixedString;
    TypeAsString(akType, kFixedString);
    arStringTable.AddToStringTable(kFixedString);
}

bool WriteVarType(BSStorage &arOutput, const BSFixedString &asName, const TypeInfo &aType, const WritableStringTable &aStringTable) {
    bool bWriteString = aStringTable.WriteString(arOutput, asName);
    BSFixedString kFixedString;
    TypeAsString(aType, kFixedString);
    return bWriteString && aStringTable.WriteString(arOutput, kFixedString);
}

}}}  // namespace BSScript::Internal

namespace BSScript { namespace Internal {

ReadableStringTable::StringEntry::StringEntry() : pOriginalData(0) {}

ReadableStringTable::ReadableStringTable() : IndexSize(Small) {}

WritableStringTable::WritableStringTable(StringIndexSize aIndexSize) : IndexSize(aIndexSize) {}

ReadableTypeTable::SaveTypeInfo::SaveTypeInfo() {}

ReadableTypeTable::ReadableTypeTable() : pSaveTypeInfo(0) {}

WritableTypeTable::WritableTypeTable() : pObjTypeMap(0), pStructTypeMap(0) {}

const BSFixedString &NativeFunctionStub::GetName() const {
    return sName;
}

const BSFixedString &NativeFunctionStub::GetObjectTypeName() const {
    return sObjName;
}

const BSFixedString &NativeFunctionStub::GetStateName() const {
    return sStateName;
}

TypeInfo NativeFunctionStub::GetReturnType() const {
    return kRetType;
}

void NativeFunctionStub::GetParam(unsigned int auiParam, BSFixedString &arsParamName, TypeInfo &arkParamType) const {
    kDescTable.GetParam(auiParam, arsParamName, arkParamType);
}

bool NativeFunctionStub::GetIsNative() const {
    return true;
}

bool NativeFunctionStub::GetIsStatic() const {
    return bStatic;
}

bool NativeFunctionStub::GetIsEmpty() const {
    return false;
}

IFunction::FunctionType NativeFunctionStub::GetFunctionType() const {
    return IFunction::FT_NORMAL;
}

unsigned int NativeFunctionStub::GetUserFlags() const {
    return uiUserFlags;
}

const BSFixedString &NativeFunctionStub::GetDocString() const {
    return sDocString;
}

void NativeFunctionStub::InsertLocals(StackFrame &arStackFrame) const {}

const BSFixedString &NativeFunctionStub::GetSourceFilename() const {
    return sNativeFileNameC;
}

bool NativeFunctionStub::TranslateIPToLineNumber(unsigned int auiValue, unsigned int &arValue) const {
    arValue = 0;
    return false;
}

bool NativeFunctionStub::CanBeCalledFromTasklets() const {
    return bCallableFromTasklets;
}

void NativeFunctionStub::SetCallableFromTasklets(bool abTaskletCallable) {
    bCallableFromTasklets = abTaskletCallable;
}

}}  // namespace BSScript::Internal
