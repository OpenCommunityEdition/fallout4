#include <string.h>
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsscript/bsscriptenums.h"
#include "bsscript/bsscriptifunction.h"
#include "bsscript/bsscriptinternalvdesctable.h"
#include "bsscript/bsscriptstructtypeinfo.h"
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

}}  // namespace BSScript::Internal

void BSScript::Internal::ReadableStringTable::StringEntry::SetStringData(const char *pData) {
    pOriginalData = pData;
    ConvertedString = BSFixedString::QEmptyString();
}

namespace BSScript { namespace Internal {

ReadableStringTable::ReadableStringTable() : IndexSize(Small) {}

WritableStringTable::WritableStringTable(StringIndexSize aIndexSize) : IndexSize(aIndexSize) {}

ReadableTypeTable::SaveTypeInfo::SaveTypeInfo() {}

ReadableTypeTable::ReadableTypeTable() : pSaveTypeInfo(0) {}

WritableTypeTable::WritableTypeTable() : pObjTypeMap(0), pStructTypeMap(0) {}

}}  // namespace BSScript::Internal

BSTScrapHashMap<BSFixedString, BSTSmartPointer<BSScript::StructTypeInfo> > &BSScript::Internal::WritableTypeTable::GetStructMap() {
    if (!pStructTypeMap)
        pStructTypeMap = new BSTScrapHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo> >;
    return *pStructTypeMap;
}

namespace BSScript { namespace Internal {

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

}}  // namespace BSScript::Internal

unsigned int BSScript::Internal::NativeFunctionStub::GetParamCount() const {
    return kDescTable.QParamCount();
}

namespace BSScript { namespace Internal {

void NativeFunctionStub::GetParam(unsigned int auiParam, BSFixedString &arsParamName, TypeInfo &arkParamType) const {
    kDescTable.GetParam(auiParam, arsParamName, arkParamType);
}

}}  // namespace BSScript::Internal

unsigned int BSScript::Internal::NativeFunctionStub::GetStackFrameSize() const {
    return kDescTable.QParamCount();
}

namespace BSScript { namespace Internal {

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

}}  // namespace BSScript::Internal

namespace BSScript { namespace Internal { namespace {

BSFixedString sNativeFileNameC("native");

}}}  // namespace BSScript::Internal

namespace BSScript { namespace Internal {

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

namespace BSScript { namespace {

BSFixedString sBadTypeC("<bad type>");
BSFixedString sNoneTypeC("None");
BSFixedString sStringTypeC("String");
BSFixedString sStringArrayTypeC("String[]");
BSFixedString sIntTypeC("Int");
BSFixedString sIntArrayTypeC("Int[]");
BSFixedString sFloatTypeC("Float");
BSFixedString sFloatArrayTypeC("Float[]");
BSFixedString sBoolTypeC("Bool");
BSFixedString sBoolArrayTypeC("Bool[]");
BSFixedString sVarTypeC("Var");
BSFixedString sVarArrayTypeC("Var[]");

}}  // namespace BSScript

namespace BSScript {

bool StringIsStructType(const char *asType, BSFixedString &arsClassName) {
    const char *ssplitterPos = static_cast<const char *>(strchr(asType, 35));
    if (ssplitterPos && ssplitterPos != asType) {
        char sbuffer[1024];
        BSstrncpy(sbuffer, asType, ssplitterPos - asType);
        arsClassName << sbuffer;
        return true;
    }
    return false;
}

BSFixedString MakeFullyQualifiedStructName(const char *asParentObjType, const char *asStructName) {
    const char *sfullNameBuffer = asParentObjType;
    const char *s = asStructName;
    BSFixedString kFixedString(BSFixedString::QEmptyString());
    if (sfullNameBuffer && *sfullNameBuffer && s && *s) {
        unsigned __int64 uistrLen = BSstrlen(sfullNameBuffer);
        unsigned __int64 n = BSstrlen(s);
        __int64 sumMinus = uistrLen + n - 2;
        __int64 size = sumMinus + 4;
        MemoryManager::AutoScrapBuffer pbuffer(size, 8);
        char *pcString = static_cast<char *>(pbuffer.QPtr());
        BSsprintf(pcString, size, "%s#%s", asParentObjType, asStructName);
        kFixedString << pcString;
    }
    return kFixedString;
}

}  // namespace BSScript
