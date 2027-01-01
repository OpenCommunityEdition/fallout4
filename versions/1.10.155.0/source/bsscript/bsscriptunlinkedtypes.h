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
        virtual BSContainer::ForEachResult operator()(BSScript::ByteCode::Opcode, unsigned int) = 0;
        virtual BSContainer::ForEachResult operator()(const BSScript::ByteCode::Argument &) = 0;
    private:
        InstructionFunctor(const BSScript::UnlinkedTypes::InstructionStream::InstructionFunctor &);
    public:
        InstructionFunctor();
    private:
        BSScript::UnlinkedTypes::InstructionStream::InstructionFunctor & operator=(const BSScript::UnlinkedTypes::InstructionStream::InstructionFunctor &);
    };
    struct ArgumentSeqElem {
        BSScript::UnlinkedTypes::InstructionStream::ArgumentSeqElem * pPrev;  // 0x0
        BSScript::UnlinkedTypes::InstructionStream::ArgumentSeqElem * pNext;  // 0x8
        unsigned int uiNumUsed;  // 0x10
        BSScript::ByteCode::Argument * pArgumentsA;  // 0x18
    };
private:
    InstructionStream(const BSScript::UnlinkedTypes::InstructionStream & auiNumInstructions);
public:
    InstructionStream(const BSTArray<BSScript::ByteCode::PackedInstructionStream::InstructionInfo, BSTArrayHeapAllocator> & akInstructions, const BSTArray<BSScript::ByteCode::Argument, BSTArrayHeapAllocator> & akArguments);
    InstructionStream(unsigned int auiNumInstructions);
    ~InstructionStream();
    unsigned int QInstructionCount() const;
    void Swap(BSScript::UnlinkedTypes::InstructionStream & arOther);
    void Clear();
    void LookupVariables(const BSScript::Internal::VDescTable & arLocalDesc, const BSScript::Internal::StackIndexMap & arLocalMap, const BSTScrapHashMap<BSFixedString, unsigned int> * apMemberVariableLookup, BSScript::ErrorLogger & arErrorLogger, const BSFixedString & asTypeName, const BSFixedString & asFunctionName);
    void UnpackVariableIndices(const BSScript::Internal::VDescTable & arLocalDesc, const BSScrapArray<BSFixedString> * apReverseMemberVariableLookup, BSScript::ErrorLogger & arErrorLogger, const BSFixedString & asTypeName, const BSFixedString & asFunctionName);
    void BuildLinkedStreamAndClearSelf(BSScript::ByteCode::PackedInstructionStream & arDestStream);
    void UnpackStream(const BSScript::ByteCode::PackedInstructionStream & arSource);
    void ForEachInstruction(BSScript::UnlinkedTypes::InstructionStream::InstructionFunctor & apFunctor) const;
    void AddToStringTable(BSScript::Internal::WritableStringTable & arStringTable) const;
    bool WriteToStorage(const BSScript::Internal::WritableStringTable & aStringTable, BSStorage & arOutput) const;
    bool ReadFromStorage(const BSScript::Internal::ReadableStringTable & aStringTable, const BSStorage & aInput, unsigned char ucByteCodeMajorVersion, unsigned char ucByteCodeMinorVersion, const char * asFilename, BSScript::ErrorLogger & arErrorLogger);
private:
    BSScript::UnlinkedTypes::InstructionStream & operator=(const BSScript::UnlinkedTypes::InstructionStream &);
    void AddArgument(const BSScript::ByteCode::Argument & arArgument);
    static const unsigned int uiArgumentSeqElemReserve;
    ScrapHeap * pScrapHeap;  // 0x0
    unsigned int uiNumInstructions;  // 0x8
    unsigned int uiNumArguments;  // 0xc
    unsigned int uiLocalVarBitCount;  // 0x10
    unsigned int uiMemberVarBitCount;  // 0x14
    MemoryManager::AutoScrapBuffer ScrapBuffer;  // 0x18
    BSScript::ByteCode::PackedInstructionStream::InstructionInfo * pBaseIntruction;  // 0x20
    BSScript::ByteCode::PackedInstructionStream::InstructionInfo * pCurrentInstruction;  // 0x28
    BSScript::UnlinkedTypes::InstructionStream::ArgumentSeqElem * pHead;  // 0x30
    BSScript::UnlinkedTypes::InstructionStream::ArgumentSeqElem * pCurrent;  // 0x38
    BSScript::UnlinkedTypes::InstructionStream::ArgumentSeqElem ** ppTail;  // 0x40
};

class InstructionBuilder {
    InstructionBuilder(const BSScript::UnlinkedTypes::InstructionBuilder &);
public:
    InstructionBuilder(BSScript::UnlinkedTypes::InstructionStream & arBuilder, BSScript::ByteCode::Opcode aeOpcode);
    ~InstructionBuilder();
    void SetArgumentsInvalid();
    void AddArgument(const BSScript::ByteCode::Argument & arArgument);
private:
    BSScript::UnlinkedTypes::InstructionBuilder & operator=(const BSScript::UnlinkedTypes::InstructionBuilder &);
    void RevertAllArguments();
    BSScript::UnlinkedTypes::InstructionStream & rBuilder;  // 0x0
    BSScript::ByteCode::Opcode eOpcode;  // 0x8
    unsigned int uiNumArguments;  // 0xc
    BSScript::ByteCode::PackedInstructionStream::InstructionInfo * pInstruction;  // 0x10
    bool bAllArgsValid;  // 0x18
    BSTArray<BSScript::ByteCode::Argument, BSTArrayHeapAllocator> AllArgumentsA;  // 0x20
};

class Function {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 auiBytes);
    static void operator delete(void *, void *);
    static void operator delete(void * apMem);
private:
    Function(const BSScript::UnlinkedTypes::Function &);
public:
    Function();
    void Swap(BSScript::UnlinkedTypes::Function & arOther);
    void Clear();
    const BSFixedString & QReturnType() const;
    void SetReturnType(const BSFixedString & arRetType);
    const BSFixedString & QDocString() const;
    void SetDocString(const BSFixedString & asNewStr);
    bool QNative() const;
    void SetNative(bool abNative);
    bool QStatic() const;
    void SetStatic(bool abStatic);
    BSScript::IFunction::FunctionType QFunctionType() const;
    void SetFunctionType(BSScript::IFunction::FunctionType aeFunctionType);
    unsigned int QUserFlags() const;
    void SetUserFlags(unsigned int auiFlags);
    unsigned int QArgumentCount() const;
    void SetArgumentCount(unsigned int auiCount);
    void GetArgument(unsigned int auiIndex, BSFixedString & arsName, BSFixedString & arsType) const;
    void SetArgument(unsigned int auiIndex, const BSFixedString & arsName, const BSFixedString & arsType);
    void SwapArguments(BSScrapArray<BSFixedString> &, BSScrapArray<BSFixedString> &);
    unsigned int QLocalCount() const;
    void SetLocalCount(unsigned int auiCount);
    void GetLocal(unsigned int auiIndex, BSFixedString & arsName, BSFixedString & arsType) const;
    void SetLocal(unsigned int auiIndex, const BSFixedString & arsName, const BSFixedString & arsType);
    void SwapLocals(BSScrapArray<BSFixedString> &, BSScrapArray<BSFixedString> &);
    unsigned int QInstructionCount() const;
    void SwapInstructions(BSScript::UnlinkedTypes::InstructionStream & arInstructionsA);
    const BSScript::UnlinkedTypes::InstructionStream & QInstructions() const;
    BSScript::UnlinkedTypes::InstructionStream & QInstructions();
    bool SignatureMatches(const BSScript::UnlinkedTypes::Function & arOther) const;
    bool ConvertFunction(const BSFixedString & aSourceFilename, const BSFixedString & aObjectName, const BSFixedString & aStateName, const BSFixedString & aFunctionName, const BSTScrapHashMap<BSFixedString, unsigned int> * apMemberVariableLookup, const BSTThreadScrapFunction<bool __cdecl(BSFixedString const &,BSScript::TypeInfo &)> & aConvertTypeFunctor, BSScrapArray<unsigned int> * apLineNumbers, BSScript::ErrorLogger & arErrorLogger, BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> & aspFuncOut);
    void SetFromFunction(const BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> & apFunction, const BSScrapArray<BSFixedString> * apReverseMemberVariableLookupA, BSScript::ErrorLogger & aErrorLogger);
    void AddToStringTable(BSScript::Internal::WritableStringTable & arStringTable) const;
    bool WriteToStorage(const BSScript::Internal::WritableStringTable & aStringTable, BSStorage & arOutput) const;
    bool ReadFromStorage(const BSScript::Internal::ReadableStringTable & aStringTable, const BSStorage & aInput, unsigned char aucByteCodeMajorVersion, unsigned char aucByteCodeMinorVersion, bool abReadDocString, const char * asFilename, BSScript::ErrorLogger & arErrorLogger);
private:
    BSScript::UnlinkedTypes::Function & operator=(const BSScript::UnlinkedTypes::Function &);
    BSFixedString sReturnType;  // 0x0
    BSFixedString sDocString;  // 0x8
    bool bNative;  // 0x10
    bool bStatic;  // 0x11
    BSScript::IFunction::FunctionType eFunctionType;  // 0x14
    unsigned int uiUserFlags;  // 0x18
    BSScrapArray<BSFixedString> ArgumentNamesA;  // 0x20
    BSScrapArray<BSFixedString> ArgumentTypesA;  // 0x40
    BSScrapArray<BSFixedString> LocalNamesA;  // 0x60
    BSScrapArray<BSFixedString> LocalTypesA;  // 0x80
    BSScript::UnlinkedTypes::InstructionStream FunctionCode;  // 0xa0
};

struct Property {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 auiBytes);
    static void operator delete(void *, void *);
    static void operator delete(void * apMem);
private:
    Property(const BSScript::UnlinkedTypes::Property &);
public:
    Property();
    ~Property();
    void Clear();
    void Swap(BSScript::UnlinkedTypes::Property & arOther);
private:
    BSScript::UnlinkedTypes::Property & operator=(const BSScript::UnlinkedTypes::Property &);
public:
    BSScript::PropertyTypeInfo::Permissions ePermissions;  // 0x0
    BSFixedString sType;  // 0x8
    BSScript::UnlinkedTypes::Function * pGetFunction;  // 0x10
    BSScript::UnlinkedTypes::Function * pSetFunction;  // 0x18
    BSFixedString sAutoVar;  // 0x20
    BSFixedString sDocString;  // 0x28
    unsigned int uiUserFlags;  // 0x30
};

struct ObjVariable {
    ObjVariable(const BSFixedString &, unsigned int, bool);
    ObjVariable();
    BSFixedString sType;  // 0x0
    unsigned int uiUserFlags;  // 0x8
    bool bIsConst;  // 0xc
};

struct ObjStruct {
    void Clear(bool);
    void Swap(BSScript::UnlinkedTypes::ObjStruct &);
    BSTScrapHashMap<BSFixedString, BSScript::UnlinkedTypes::ObjVariable> Variables;  // 0x0
    BSTScrapHashMap<BSFixedString, BSScript::ByteCode::Argument> InitialValues;  // 0x30
    BSTScrapHashMap<BSFixedString, BSFixedString> DocStrings;  // 0x60
};

struct FunctionDebugInfo {
private:
    FunctionDebugInfo(const BSScript::UnlinkedTypes::FunctionDebugInfo &);
public:
    FunctionDebugInfo();
    void Clear(bool);
    void Swap(BSScript::UnlinkedTypes::FunctionDebugInfo & arOther);
private:
    BSScript::UnlinkedTypes::FunctionDebugInfo & operator=(const BSScript::UnlinkedTypes::FunctionDebugInfo &);
public:
    BSScript::IFunction::FunctionType eFunctionType;  // 0x0
    BSFixedString sObjectName;  // 0x8
    BSFixedString sStateName;  // 0x10
    BSFixedString sFunctionName;  // 0x18
    BSScrapArray<unsigned int> InstructionLineNumberA;  // 0x20
};

struct PropertyGroupInfo {
private:
    PropertyGroupInfo(const BSScript::UnlinkedTypes::PropertyGroupInfo &);
public:
    PropertyGroupInfo();
    void Clear(bool);
    void Swap(BSScript::UnlinkedTypes::PropertyGroupInfo & arOther);
private:
    BSScript::UnlinkedTypes::PropertyGroupInfo & operator=(const BSScript::UnlinkedTypes::PropertyGroupInfo &);
public:
    BSFixedString sObjName;  // 0x0
    BSFixedString sGroupName;  // 0x8
    BSFixedString sDocString;  // 0x10
    unsigned int uiUserFlags;  // 0x18
    BSScrapArray<BSFixedString> PropertyNamesA;  // 0x20
};

struct StructOrderInfo {
private:
    StructOrderInfo(const BSScript::UnlinkedTypes::StructOrderInfo &);
public:
    StructOrderInfo();
    void Clear(bool);
    void Swap(BSScript::UnlinkedTypes::StructOrderInfo & arOther);
private:
    BSScript::UnlinkedTypes::StructOrderInfo & operator=(const BSScript::UnlinkedTypes::StructOrderInfo &);
public:
    BSFixedString sObjName;  // 0x0
    BSFixedString sStructName;  // 0x8
    BSScrapArray<BSFixedString> VarNamesA;  // 0x10
};

struct DebugInfo {
private:
    DebugInfo(const BSScript::UnlinkedTypes::DebugInfo &);
public:
    DebugInfo();
    ~DebugInfo();
private:
    BSScript::UnlinkedTypes::DebugInfo & operator=(const BSScript::UnlinkedTypes::DebugInfo &);
public:
    __int64 SourceModificationTime;  // 0x0
    BSScrapArray<BSScript::UnlinkedTypes::FunctionDebugInfo *> FunctionDebugInfoA;  // 0x8
    BSScrapArray<BSScript::UnlinkedTypes::PropertyGroupInfo *> PropertyGroupInfoA;  // 0x28
    BSScrapArray<BSScript::UnlinkedTypes::StructOrderInfo *> StructOrderInfoA;  // 0x48
};

struct Object {
    typedef BSTScrapHashMap<BSFixedString, BSScript::UnlinkedTypes::Function *> State;
private:
    Object(const BSScript::UnlinkedTypes::Object &);
public:
    Object();
    ~Object();
    void ClearClassInfo();
private:
    BSScript::UnlinkedTypes::Object & operator=(const BSScript::UnlinkedTypes::Object &);
public:
    BSFixedString sSourceFilename;  // 0x0
    __int64 CompilationTime;  // 0x8
    BSFixedString sUsername;  // 0x10
    BSFixedString sComputerName;  // 0x18
    bool bHasDebugInfo;  // 0x20
    BSScript::UnlinkedTypes::DebugInfo ObjDebugInfo;  // 0x28
    BSTScrapHashMap<BSFixedString, unsigned char> UserFlagInfo;  // 0x90
    BSFixedString sName;  // 0xc0
    BSFixedString sParentClass;  // 0xc8
    BSFixedString sDocString;  // 0xd0
    bool bConst;  // 0xd8
    unsigned int uiUserFlags;  // 0xdc
    BSTScrapHashMap<BSFixedString, BSScript::UnlinkedTypes::ObjVariable> Variables;  // 0xe0
    BSTScrapHashMap<BSFixedString, BSScript::UnlinkedTypes::Property *> Properties;  // 0x110
    BSTScrapHashMap<BSFixedString, BSScript::UnlinkedTypes::Function *> StaticFunctions;  // 0x140
    BSTScrapHashMap<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *> ChildStructs;  // 0x170
    BSTScrapHashMap<BSFixedString, BSScript::UnlinkedTypes::Function *> EmptyState;  // 0x1a0
    BSTScrapHashMap<BSFixedString, BSTScrapHashMap<BSFixedString, BSScript::UnlinkedTypes::Function *> *> States;  // 0x1d0
    unsigned int uiTotalStateFunctions;  // 0x200
    BSTScrapHashMap<BSFixedString, BSScript::ByteCode::Argument> InitialValues;  // 0x208
    BSFixedString sAutoState;  // 0x238
};

}  // namespace UnlinkedTypes

}  // namespace BSScript
