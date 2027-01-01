#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/memorymanager.h"
#include "bsscript/bsscriptbytecode.h"
#include "bsscript/bsscriptifunction.h"
#include "bsscript/bsscriptpropertytypeinfo.h"
#include "bssystem/bsfixedstring.h"

class BSFixedString;
class BSStorage;
class BSTArrayHeapAllocator;
class ScrapHeap;
template <class T, class U> class BSTArray;
template <class T, class U> class BSTScrapHashMap;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BSTThreadScrapFunction;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class ErrorLogger; }
namespace BSScript { namespace ByteCode { class Argument; }}
namespace BSScript { namespace Internal { class ReadableStringTable; class StackIndexMap; class VDescTable; class WritableStringTable; }}
namespace BSScript { namespace UnlinkedTypes { class Function; class InstructionBuilder; class InstructionStream; struct DebugInfo; struct FunctionDebugInfo; struct ObjStruct; struct ObjVariable; struct Object; struct Property; struct PropertyGroupInfo; struct StructOrderInfo; }}

namespace BSScript {

namespace UnlinkedTypes {

class InstructionStream {
public:
    class InstructionFunctor {
    public:
        virtual ~InstructionFunctor();
        virtual BSContainer::ForEachResult operator()(ByteCode::Opcode, unsigned int) = 0;
        virtual BSContainer::ForEachResult operator()(const ByteCode::Argument &) = 0;
    private:
        InstructionFunctor(const InstructionFunctor &);
    public:
        InstructionFunctor();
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
    InstructionStream(const BSTArray<ByteCode::PackedInstructionStream::InstructionInfo, BSTArrayHeapAllocator> &akInstructions, const BSTArray<ByteCode::Argument, BSTArrayHeapAllocator> &akArguments);
    InstructionStream(unsigned int auiNumInstructions);
    ~InstructionStream();
    unsigned int QInstructionCount() const { return uiNumInstructions; }
    void Swap(InstructionStream &arOther);
    void Clear();
    void LookupVariables(const Internal::VDescTable &arLocalDesc, const Internal::StackIndexMap &arLocalMap, const BSTScrapHashMap<BSFixedString, unsigned int> *apMemberVariableLookup, ErrorLogger &arErrorLogger, const BSFixedString &asTypeName, const BSFixedString &asFunctionName);
    void UnpackVariableIndices(const Internal::VDescTable &arLocalDesc, const BSScrapArray<BSFixedString> *apReverseMemberVariableLookup, ErrorLogger &arErrorLogger, const BSFixedString &asTypeName, const BSFixedString &asFunctionName);
    void BuildLinkedStreamAndClearSelf(ByteCode::PackedInstructionStream &arDestStream);
    void UnpackStream(const ByteCode::PackedInstructionStream &arSource);
    void ForEachInstruction(InstructionFunctor &apFunctor) const;
    void AddToStringTable(Internal::WritableStringTable &arStringTable) const;
    bool WriteToStorage(const Internal::WritableStringTable &aStringTable, BSStorage &arOutput) const;
    bool ReadFromStorage(const Internal::ReadableStringTable &aStringTable, const BSStorage &aInput, unsigned char ucByteCodeMajorVersion, unsigned char ucByteCodeMinorVersion, const char *asFilename, ErrorLogger &arErrorLogger);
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
    BSTArray<ByteCode::Argument, BSTArrayHeapAllocator> AllArgumentsA;
};

class Function {
public:
    static void *operator new(unsigned __int64, void *);
    static void *operator new(unsigned __int64 auiBytes);
    static void operator delete(void *, void *);
    static void operator delete(void *apMem);
private:
    Function(const Function &);
public:
    Function();
    void Swap(Function &arOther);
    void Clear();
    const BSFixedString &QReturnType() const { return sReturnType; }
    void SetReturnType(const BSFixedString &arRetType);
    const BSFixedString &QDocString() const { return sDocString; }
    void SetDocString(const BSFixedString &asNewStr);
    bool QNative() const { return bNative; }
    void SetNative(bool abNative) { bNative = abNative; }
    bool QStatic() const { return bStatic; }
    void SetStatic(bool abStatic) { bStatic = abStatic; }
    IFunction::FunctionType QFunctionType() const { return eFunctionType; }
    void SetFunctionType(IFunction::FunctionType aeFunctionType) { eFunctionType = aeFunctionType; }
    unsigned int QUserFlags() const { return uiUserFlags; }
    void SetUserFlags(unsigned int auiFlags) { uiUserFlags = auiFlags; }
    unsigned int QArgumentCount() const;
    void SetArgumentCount(unsigned int auiCount);
    void GetArgument(unsigned int auiIndex, BSFixedString &arsName, BSFixedString &arsType) const;
    void SetArgument(unsigned int auiIndex, const BSFixedString &arsName, const BSFixedString &arsType);
    void SwapArguments(BSScrapArray<BSFixedString> &, BSScrapArray<BSFixedString> &);
    unsigned int QLocalCount() const;
    void SetLocalCount(unsigned int auiCount);
    void GetLocal(unsigned int auiIndex, BSFixedString &arsName, BSFixedString &arsType) const;
    void SetLocal(unsigned int auiIndex, const BSFixedString &arsName, const BSFixedString &arsType);
    void SwapLocals(BSScrapArray<BSFixedString> &, BSScrapArray<BSFixedString> &);
    unsigned int QInstructionCount() const;
    void SwapInstructions(InstructionStream &arInstructionsA);
    const InstructionStream &QInstructions() const { return FunctionCode; }
    InstructionStream &QInstructions() { return FunctionCode; }
    bool SignatureMatches(const Function &arOther) const;
    bool ConvertFunction(const BSFixedString &aSourceFilename, const BSFixedString &aObjectName, const BSFixedString &aStateName, const BSFixedString &aFunctionName, const BSTScrapHashMap<BSFixedString, unsigned int> *apMemberVariableLookup, const BSTThreadScrapFunction<bool __cdecl(BSFixedString const &,TypeInfo &)> &aConvertTypeFunctor, BSScrapArray<unsigned int> *apLineNumbers, ErrorLogger &arErrorLogger, BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> &aspFuncOut);
    void SetFromFunction(const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> &apFunction, const BSScrapArray<BSFixedString> *apReverseMemberVariableLookupA, ErrorLogger &aErrorLogger);
    void AddToStringTable(Internal::WritableStringTable &arStringTable) const;
    bool WriteToStorage(const Internal::WritableStringTable &aStringTable, BSStorage &arOutput) const;
    bool ReadFromStorage(const Internal::ReadableStringTable &aStringTable, const BSStorage &aInput, unsigned char aucByteCodeMajorVersion, unsigned char aucByteCodeMinorVersion, bool abReadDocString, const char *asFilename, ErrorLogger &arErrorLogger);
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
    static void *operator new(unsigned __int64 auiBytes);
    static void operator delete(void *, void *);
    static void operator delete(void *apMem);
private:
    Property(const Property &);
public:
    Property();
    ~Property();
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
    ObjVariable();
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
    FunctionDebugInfo();
    void Clear(bool);
    void Swap(FunctionDebugInfo &arOther);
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
    PropertyGroupInfo();
    void Clear(bool);
    void Swap(PropertyGroupInfo &arOther);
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
    StructOrderInfo();
    void Clear(bool);
    void Swap(StructOrderInfo &arOther);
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
    DebugInfo();
    ~DebugInfo();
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
    Object();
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
