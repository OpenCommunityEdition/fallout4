#pragma once
#include "bssystem/bstsmartpointer.h"
#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bsscript/bsscriptbytecode.h"
#include "bsscript/bsscriptifunction.h"
#include "bsscript/bsscriptpropertytypeinfo.h"
#include "bssystem/bsfixedstring.h"

class BSStorage;
class ScrapHeap;
template <class T> class BSTThreadScrapFunction;

namespace BSScript {
class ErrorLogger;
}

namespace BSScript {
namespace ByteCode {
class Argument;
}}

namespace BSScript {
namespace Internal {
class ReadableStringTable;
class StackIndexMap;
class VDescTable;
class WritableStringTable;
}}

namespace BSScript {
namespace UnlinkedTypes {
class Function;
class InstructionBuilder;
class InstructionStream;
struct DebugInfo;
struct FunctionDebugInfo;
struct ObjStruct;
struct ObjVariable;
struct Object;
struct Property;
struct PropertyGroupInfo;
struct StructOrderInfo;
}}

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bsscript\\BSScriptUnlinkedTypes.h"

namespace BSScript {

namespace UnlinkedTypes {

class InstructionStream {
public:
    class InstructionFunctor {
    public:
        virtual ~InstructionFunctor() {}
        virtual BSContainer::ForEachResult operator()(ByteCode::Opcode, unsigned int) = 0;
        virtual BSContainer::ForEachResult operator()(const ByteCode::Argument &) = 0;
    private:
        InstructionFunctor(const InstructionFunctor &);
    public:
        InstructionFunctor() {}
    private:
        InstructionFunctor &operator=(const InstructionFunctor &);
    };
    struct ArgumentSeqElem {
        ArgumentSeqElem *pPrev;
        ArgumentSeqElem *pNext;
        unsigned int uiNumUsed;
        ByteCode::Argument *pArgumentsA;
    };
private:
    InstructionStream(const InstructionStream &auiNumInstructions);
public:
    InstructionStream(const BSTArray<ByteCode::PackedInstructionStream::InstructionInfo> &akInstructions,
                      const BSTArray<ByteCode::Argument> &akArguments);
    InstructionStream(unsigned int auiNumInstructions);
    ~InstructionStream();
    unsigned int QInstructionCount() const { return uiNumInstructions; }
    void Swap(InstructionStream &arOther);
    void Clear();
    void LookupVariables(const Internal::VDescTable &arLocalDesc, const Internal::StackIndexMap &arLocalMap,
                         const BSTScrapHashMap<BSFixedString, unsigned int> *apMemberVariableLookup, ErrorLogger &arErrorLogger,
                         const BSFixedString &asTypeName, const BSFixedString &asFunctionName);
    void UnpackVariableIndices(const Internal::VDescTable &arLocalDesc, const BSScrapArray<BSFixedString> *apReverseMemberVariableLookup,
                               ErrorLogger &arErrorLogger, const BSFixedString &asTypeName, const BSFixedString &asFunctionName);
    void BuildLinkedStreamAndClearSelf(ByteCode::PackedInstructionStream &arDestStream);
    void UnpackStream(const ByteCode::PackedInstructionStream &arSource);
    void ForEachInstruction(InstructionFunctor &apFunctor) const;
    void AddToStringTable(Internal::WritableStringTable &arStringTable) const;
    bool WriteToStorage(const Internal::WritableStringTable &aStringTable, BSStorage &arOutput) const;
    bool ReadFromStorage(const Internal::ReadableStringTable &aStringTable, const BSStorage &aInput, unsigned char ucByteCodeMajorVersion,
                         unsigned char ucByteCodeMinorVersion, const char *asFilename, ErrorLogger &arErrorLogger);
private:
    InstructionStream &operator=(const InstructionStream &);
    void AddArgument(const ByteCode::Argument &arArgument);
    static const unsigned int uiArgumentSeqElemReserve;
    ScrapHeap *pScrapHeap;
    unsigned int uiNumInstructions;
    unsigned int uiNumArguments;
    unsigned int uiLocalVarBitCount;
    unsigned int uiMemberVarBitCount;
    MemoryManager::AutoScrapBuffer ScrapBuffer;
    ByteCode::PackedInstructionStream::InstructionInfo *pBaseIntruction;
    ByteCode::PackedInstructionStream::InstructionInfo *pCurrentInstruction;
    ArgumentSeqElem *pHead;
    ArgumentSeqElem *pCurrent;
    ArgumentSeqElem **ppTail;
};

class InstructionBuilder {
    InstructionBuilder(const InstructionBuilder &);
public:
    InstructionBuilder(InstructionStream &arBuilder, ByteCode::Opcode aeOpcode);
    ~InstructionBuilder();
    void SetArgumentsInvalid() { bAllArgsValid = false; }
    void AddArgument(const ByteCode::Argument &arArgument);
private:
    InstructionBuilder &operator=(const InstructionBuilder &);
    void RevertAllArguments();
    InstructionStream &rBuilder;
    ByteCode::Opcode eOpcode;
    unsigned int uiNumArguments;
    ByteCode::PackedInstructionStream::InstructionInfo *pInstruction;
    bool bAllArgsValid;
    BSTArray<ByteCode::Argument> AllArgumentsA;
};

class Function {
public:
    static void *operator new(unsigned __int64, void *);

    // in the scrap heap of the thread, which is kept in front of the object
    static void *operator new(unsigned __int64 auiBytes) {
        ScrapHeap *pHeap = MemoryManager::Instance().GetThreadScrapHeap();
        ScrapHeap **ppMem = static_cast<ScrapHeap **>(pHeap->Allocate(auiBytes + sizeof(ScrapHeap *), sizeof(ScrapHeap *)));
        if (ppMem)
            *ppMem++ = pHeap;
        return ppMem;
    }

    static void operator delete(void *, void *);

    static void operator delete(void *apMem) {
        if (apMem) {
            ScrapHeap **ppMem = static_cast<ScrapHeap **>(apMem) - 1;
            (*ppMem)->Deallocate(ppMem);
        }
    }

private:
    Function(const Function &);
public:
    Function()
        : sDocString(BSFixedString::QEmptyString()), bNative(false), bStatic(false), eFunctionType(IFunction::FT_NORMAL), FunctionCode(0) {}

    void Swap(Function &arOther) {
        BSSwap(sReturnType, arOther.sReturnType);
        BSSwap(sDocString, arOther.sDocString);
        BSSwap(bNative, arOther.bNative);
        BSSwap(bStatic, arOther.bStatic);
        BSSwap(eFunctionType, arOther.eFunctionType);
        BSSwap(uiUserFlags, arOther.uiUserFlags);
        ArgumentNamesA.Swap(arOther.ArgumentNamesA);
        ArgumentTypesA.Swap(arOther.ArgumentTypesA);
        LocalNamesA.Swap(arOther.LocalNamesA);
        LocalTypesA.Swap(arOther.LocalTypesA);
        FunctionCode.Swap(arOther.FunctionCode);
    }

    void Clear();
    const BSFixedString &QReturnType() const { return sReturnType; }
    void SetReturnType(const BSFixedString &arRetType) { sReturnType = arRetType; }
    const BSFixedString &QDocString() const { return sDocString; }
    void SetDocString(const BSFixedString &asNewStr) { sDocString = asNewStr; }
    bool QNative() const { return bNative; }
    void SetNative(bool abNative) { bNative = abNative; }
    bool QStatic() const { return bStatic; }
    void SetStatic(bool abStatic) { bStatic = abStatic; }
    IFunction::FunctionType QFunctionType() const { return eFunctionType; }
    void SetFunctionType(IFunction::FunctionType aeFunctionType) { eFunctionType = aeFunctionType; }
    unsigned int QUserFlags() const { return uiUserFlags; }
    void SetUserFlags(unsigned int auiFlags) { uiUserFlags = auiFlags; }
    unsigned int QArgumentCount() const { return ArgumentNamesA.QSize(); }

    void SetArgumentCount(unsigned int auiCount) {
        AutoMemContext tempMemContext(MC_VM_TYPES, true, BS_FILE, 241);
        ArgumentNamesA.SetSize(auiCount);
        ArgumentTypesA.SetSize(auiCount);
    }

    void GetArgument(unsigned int auiIndex, BSFixedString &arsName, BSFixedString &arsType) const;
    void SetArgument(unsigned int auiIndex, const BSFixedString &arsName, const BSFixedString &arsType);
    void SwapArguments(BSScrapArray<BSFixedString> &, BSScrapArray<BSFixedString> &);
    unsigned int QLocalCount() const { return LocalNamesA.QSize(); }

    void SetLocalCount(unsigned int auiCount) {
        AutoMemContext tempMemContext(MC_VM_TYPES, true, BS_FILE, 265);
        LocalNamesA.SetSize(auiCount);
        LocalTypesA.SetSize(auiCount);
    }

    void GetLocal(unsigned int auiIndex, BSFixedString &arsName, BSFixedString &arsType) const;
    void SetLocal(unsigned int auiIndex, const BSFixedString &arsName, const BSFixedString &arsType);
    void SwapLocals(BSScrapArray<BSFixedString> &, BSScrapArray<BSFixedString> &);
    unsigned int QInstructionCount() const { return FunctionCode.QInstructionCount(); }

    void SwapInstructions(InstructionStream &arInstructionsA) {
        BSASSERT(289, !bNative, "Native functions cannot have instructions");
        FunctionCode.Swap(arInstructionsA);
    }

    const InstructionStream &QInstructions() const { return FunctionCode; }
    InstructionStream &QInstructions() { return FunctionCode; }
    bool SignatureMatches(const Function &arOther) const;
    bool ConvertFunction(const BSFixedString &aSourceFilename, const BSFixedString &aObjectName, const BSFixedString &aStateName,
                         const BSFixedString &aFunctionName, const BSTScrapHashMap<BSFixedString, unsigned int> *apMemberVariableLookup,
                         const BSTThreadScrapFunction<bool __cdecl(BSFixedString const &,TypeInfo &)> &aConvertTypeFunctor,
                         BSScrapArray<unsigned int> *apLineNumbers, ErrorLogger &arErrorLogger, BSTSmartPointer<IFunction> &aspFuncOut);
    void SetFromFunction(const BSTSmartPointer<IFunction> &apFunction, const BSScrapArray<BSFixedString> *apReverseMemberVariableLookupA,
                         ErrorLogger &aErrorLogger);
    void AddToStringTable(Internal::WritableStringTable &arStringTable) const;
    bool WriteToStorage(const Internal::WritableStringTable &aStringTable, BSStorage &arOutput) const;
    bool ReadFromStorage(const Internal::ReadableStringTable &aStringTable, const BSStorage &aInput, unsigned char aucByteCodeMajorVersion,
                         unsigned char aucByteCodeMinorVersion, bool abReadDocString, const char *asFilename, ErrorLogger &arErrorLogger);
private:
    Function &operator=(const Function &);
    BSFixedString sReturnType;
    BSFixedString sDocString;
    bool bNative;
    bool bStatic;
    IFunction::FunctionType eFunctionType;
    unsigned int uiUserFlags;
    BSScrapArray<BSFixedString> ArgumentNamesA;
    BSScrapArray<BSFixedString> ArgumentTypesA;
    BSScrapArray<BSFixedString> LocalNamesA;
    BSScrapArray<BSFixedString> LocalTypesA;
    InstructionStream FunctionCode;
};

struct Property {
    static void *operator new(unsigned __int64, void *);

    // in the scrap heap of the thread, which is kept in front of the object
    static void *operator new(unsigned __int64 auiBytes) {
        ScrapHeap *pHeap = MemoryManager::Instance().GetThreadScrapHeap();
        ScrapHeap **ppMem = static_cast<ScrapHeap **>(pHeap->Allocate(auiBytes + sizeof(ScrapHeap *), sizeof(ScrapHeap *)));
        if (ppMem)
            *ppMem++ = pHeap;
        return ppMem;
    }

    static void operator delete(void *, void *);

    static void operator delete(void *apMem) {
        if (apMem) {
            ScrapHeap **ppMem = static_cast<ScrapHeap **>(apMem) - 1;
            (*ppMem)->Deallocate(ppMem);
        }
    }

private:
    Property(const Property &);
public:
    Property()
        : ePermissions(PropertyTypeInfo::READ_WRITE), pGetFunction(0), pSetFunction(0), sDocString(BSFixedString::QEmptyString()),
          uiUserFlags(0) {}
    ~Property() { Clear(); }
    void Clear();
    void Swap(Property &arOther);
private:
    Property &operator=(const Property &);
public:
    PropertyTypeInfo::Permissions ePermissions;
    BSFixedString sType;
    Function *pGetFunction;
    Function *pSetFunction;
    BSFixedString sAutoVar;
    BSFixedString sDocString;
    unsigned int uiUserFlags;
};

struct ObjVariable {
    ObjVariable(const BSFixedString &, unsigned int, bool);
    ObjVariable() : uiUserFlags(0), bIsConst(false) {}
    BSFixedString sType;
    unsigned int uiUserFlags;
    bool bIsConst;
};

struct ObjStruct {
    void Clear(bool);
    void Swap(ObjStruct &);
    BSTScrapHashMap<BSFixedString, ObjVariable> Variables;
    BSTScrapHashMap<BSFixedString, ByteCode::Argument> InitialValues;
    BSTScrapHashMap<BSFixedString, BSFixedString> DocStrings;
};

struct FunctionDebugInfo {
private:
    FunctionDebugInfo(const FunctionDebugInfo &);
public:
    FunctionDebugInfo() : eFunctionType(IFunction::FT_NORMAL) {}
    void Clear(bool);

    void Swap(FunctionDebugInfo &arOther) {
        BSSwap(eFunctionType, arOther.eFunctionType);
        BSSwap(sObjectName, arOther.sObjectName);
        BSSwap(sStateName, arOther.sStateName);
        BSSwap(sFunctionName, arOther.sFunctionName);
        InstructionLineNumberA.Swap(arOther.InstructionLineNumberA);
    }

private:
    FunctionDebugInfo &operator=(const FunctionDebugInfo &);
public:
    IFunction::FunctionType eFunctionType;
    BSFixedString sObjectName;
    BSFixedString sStateName;
    BSFixedString sFunctionName;
    BSScrapArray<unsigned int> InstructionLineNumberA;
};

struct PropertyGroupInfo {
private:
    PropertyGroupInfo(const PropertyGroupInfo &);
public:
    PropertyGroupInfo() : uiUserFlags(0) {}
    void Clear(bool);

    void Swap(PropertyGroupInfo &arOther) {
        BSSwap(sObjName, arOther.sObjName);
        BSSwap(sGroupName, arOther.sGroupName);
        BSSwap(sDocString, arOther.sDocString);
        BSSwap(uiUserFlags, arOther.uiUserFlags);
        PropertyNamesA.Swap(arOther.PropertyNamesA);
    }

private:
    PropertyGroupInfo &operator=(const PropertyGroupInfo &);
public:
    BSFixedString sObjName;
    BSFixedString sGroupName;
    BSFixedString sDocString;
    unsigned int uiUserFlags;
    BSScrapArray<BSFixedString> PropertyNamesA;
};

struct StructOrderInfo {
private:
    StructOrderInfo(const StructOrderInfo &);
public:
    StructOrderInfo() {}
    void Clear(bool);

    void Swap(StructOrderInfo &arOther) {
        BSSwap(sObjName, arOther.sObjName);
        BSSwap(sStructName, arOther.sStructName);
        VarNamesA.Swap(arOther.VarNamesA);
    }

private:
    StructOrderInfo &operator=(const StructOrderInfo &);
public:
    BSFixedString sObjName;
    BSFixedString sStructName;
    BSScrapArray<BSFixedString> VarNamesA;
};

struct DebugInfo {
private:
    DebugInfo(const DebugInfo &);
public:
    DebugInfo() : SourceModificationTime(0) {}

    ~DebugInfo() {
        ClearArray(FunctionDebugInfoA, true);
        ClearArray(PropertyGroupInfoA, true);
        ClearArray(StructOrderInfoA, true);
    }

private:
    DebugInfo &operator=(const DebugInfo &);
public:
    __int64 SourceModificationTime;
    BSScrapArray<FunctionDebugInfo *> FunctionDebugInfoA;
    BSScrapArray<PropertyGroupInfo *> PropertyGroupInfoA;
    BSScrapArray<StructOrderInfo *> StructOrderInfoA;
};

struct Object {
    typedef BSTScrapHashMap<BSFixedString, Function *> State;
private:
    Object(const Object &);
public:
    Object()
        : CompilationTime(0), bHasDebugInfo(false), sDocString(BSFixedString::QEmptyString()), bConst(false), uiUserFlags(0),
          uiTotalStateFunctions(0) {}
    ~Object();
    void ClearClassInfo();
private:
    Object &operator=(const Object &);
public:
    BSFixedString sSourceFilename;
    __int64 CompilationTime;
    BSFixedString sUsername;
    BSFixedString sComputerName;
    bool bHasDebugInfo;
    DebugInfo ObjDebugInfo;
    BSTScrapHashMap<BSFixedString, unsigned char> UserFlagInfo;
    BSFixedString sName;
    BSFixedString sParentClass;
    BSFixedString sDocString;
    bool bConst;
    unsigned int uiUserFlags;
    BSTScrapHashMap<BSFixedString, ObjVariable> Variables;
    BSTScrapHashMap<BSFixedString, Property *> Properties;
    BSTScrapHashMap<BSFixedString, Function *> StaticFunctions;
    BSTScrapHashMap<BSFixedString, ObjStruct *> ChildStructs;
    BSTScrapHashMap<BSFixedString, Function *> EmptyState;
    BSTScrapHashMap<BSFixedString, BSTScrapHashMap<BSFixedString, Function *> *> States;
    unsigned int uiTotalStateFunctions;
    BSTScrapHashMap<BSFixedString, ByteCode::Argument> InitialValues;
    BSFixedString sAutoState;
};

}  // namespace UnlinkedTypes

}  // namespace BSScript
