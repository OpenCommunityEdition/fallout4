#pragma once
#include "bsscript/bsscriptinternalifunccallquery.h"

class BSBitReader;
class BSFixedString;
class BSStorage;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BSTThreadScrapFunction;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class Array; class ErrorLogger; class IVirtualMachine; class ObjectTypeInfo; class Stack; class StackFrame; class TypeInfo; class Variable; }
namespace BSScript { namespace ByteCode { class Argument; }}
namespace BSScript { namespace Internal { class VirtualMachine; }}

namespace BSScript {

namespace Internal {

class CodeTasklet : public BSScript::Internal::IFuncCallQuery {
public:
    enum ResumeReason {
        NOT_RESUMING,
        NOT_RESUMING_NO_INCREMENT,
        INITIAL_START,
        FUNCTION_RETURN,
        RETRY_INSTRUCTION,
        FUNCTION_CALL,
        REASON_MAX,
    };
    CodeTasklet(BSScript::Stack * apStack, BSScript::Internal::VirtualMachine & arVM, BSScript::ErrorLogger & arkErrorLogger);
    BSScript::Stack & QStack() const;
    void SetResumeReason(BSScript::Internal::CodeTasklet::ResumeReason aeReason);
    bool SaveTasklet(BSStorage & arkStorage);
    bool LoadTasklet(const BSStorage & akStorage, BSScript::IVirtualMachine & arkVM);
    virtual bool GetFunctionCallInfo(BSScript::Internal::IFuncCallQuery::CallType & areCallType, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> & arkObjectType, BSFixedString & arsName, BSScript::Variable & arkSelf, BSScrapArray<BSScript::Variable> & arkArguments) const;
    void Process();
private:
    bool ReturnFromFunction(const BSScript::Variable & arReturnValue, BSBitReader & arOutNextInstruction);
    void CompleteFunctionCall(BSBitReader & arCallInstruction);
    void HandleIAdd(BSBitReader & akArgStream);
    void HandleFAdd(BSBitReader & akArgStream);
    void HandleISubtract(BSBitReader & akArgStream);
    void HandleFSubtract(BSBitReader & akArgStream);
    void HandleIMultiply(BSBitReader & akArgStream);
    void HandleFMultiply(BSBitReader & akArgStream);
    void HandleIDivide(BSBitReader & akArgStream);
    void HandleFDivide(BSBitReader & akArgStream);
    void HandleIMod(BSBitReader & akArgStream);
    void HandleNot(BSBitReader & akArgStream);
    void HandleINegate(BSBitReader & akArgStream);
    void HandleFNegate(BSBitReader & akArgStream);
    void HandleAssign(BSBitReader & akArgStream);
    void HandleCast(BSBitReader & akArgStream);
    void HandleIs(BSBitReader & akArgStream);
    void HandleCompareEQ(BSBitReader & akArgStream);
    void HandleCompareLT(BSBitReader & akArgStream);
    void HandleCompareLTE(BSBitReader & akArgStream);
    void HandleCompareGT(BSBitReader & akArgStream);
    void HandleCompareGTE(BSBitReader & akArgStream);
    void HandleJump(BSBitReader & akArgStream);
    void HandleJumpT(BSBitReader & akArgStream);
    void HandleJumpF(BSBitReader & akArgStream);
    bool HandleCall(BSBitReader & akArgStream);
    bool HandleReturn(BSBitReader & akArgStream);
    void HandleStrCat(BSBitReader & akArgStream);
    void HandleArrayCreate(BSBitReader & arArgStream);
    void HandleArrayLength(BSBitReader & arArgStream);
    void HandleArrayGetElement(BSBitReader & arArgStream);
    void HandleArraySetElement(BSBitReader & arArgStream);
    void HandleArrayFindElement(BSBitReader & arArgStream, bool abReverseFind);
    void HandleArrayFindStruct(BSBitReader & arArgStream, bool abReverseFind);
    void HandleArrayAddElements(BSBitReader & arArgStream);
    void HandleArrayInsertElement(BSBitReader & arArgStream);
    void HandleArrayRemoveLastElement(BSBitReader & arArgStream);
    void HandleArrayRemoveElements(BSBitReader & arArgStream);
    void HandleArrayClearElements(BSBitReader & arArgStream);
    void HandleStructCreate(BSBitReader & arArgStream);
    void HandleStructGet(BSBitReader & arArgStream);
    void HandleStructSet(BSBitReader & arArgStream);
    bool ValidateType(const BSScript::ByteCode::Argument & aDestArgument, const BSScript::TypeInfo & aDestType, const BSScript::TypeInfo & aSourceType, bool abAssignNoneOnMismatch, bool & arbForceNone);
    bool SetVariable(const BSScript::ByteCode::Argument & aDestArgument, const BSScript::ByteCode::Argument & aNewValue, bool aAssignNoneOnMismatch, const BSTThreadScrapFunction<BSScript::Variable * __cdecl(BSScript::Variable &)> & aGetDestVar, const BSTThreadScrapFunction<void __cdecl(BSScript::Variable &)> & aLockFunc, const BSTThreadScrapFunction<void __cdecl(BSScript::Variable &)> & aUnlockFunc);
    bool SetVariable(const BSScript::ByteCode::Argument & aDestArgument, const BSScript::Variable & aNewValue, bool aAssignNoneOnMismatch, const BSTThreadScrapFunction<BSScript::Variable * __cdecl(BSScript::Variable &)> & aGetDestVar, const BSTThreadScrapFunction<void __cdecl(BSScript::Variable &)> & aLockFunc, const BSTThreadScrapFunction<void __cdecl(BSScript::Variable &)> & aUnlockFunc);
    bool CastAndSetVariable(const BSScript::ByteCode::Argument & arDestArgument, const BSScript::Variable & akNewValue);
    BSScript::Variable CastVariable(const BSScript::TypeInfo & aTargetType, const BSScript::Variable & aSource, bool abSilent) const;
    bool VarIsType(const BSScript::TypeInfo & aTargetType, const BSScript::Variable & aSource) const;
    bool ConvertArgument(const BSScript::ByteCode::Argument & akArg, BSScript::Variable & akVariable) const;
    bool GetVarForArgument(const BSScript::ByteCode::Argument & akArg, bool & arbIsSelfVar, bool & arbIsStateVar, BSScript::Variable *& arpVariable) const;
    bool GetArrayElement(BSScript::Variable & arkArrayVar, int aiElementIndex, BSScript::Variable *& arpVariable) const;
    bool GetStructVariable(BSScript::Variable & arStructVar, const BSFixedString & asVarName, BSScript::Variable *& arpVariable) const;
    bool IsTrue(const BSScript::Variable & aVariable) const;
    int CompareVariables(const BSScript::Variable & akVar1, const BSScript::Variable & akVar2) const;
    int FindArrayElementImpl(const BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount> & aspArray, int aStartIndex, bool aReverseFind, const BSTThreadScrapFunction<bool __cdecl(BSScript::Variable const &)> aIsTarget);
    void SetupFromStack(BSBitReader & arOutInstructionStream);
    BSScript::Stack * pStack;  // 0x10
    BSScript::Internal::VirtualMachine & rkVM;  // 0x18
    BSScript::ErrorLogger & rkErrorLogger;  // 0x20
    BSScript::Internal::CodeTasklet::ResumeReason eResumeReason;  // 0x28
    BSScript::StackFrame * pTopFrame;  // 0x30
    unsigned int uiFrameMemoryPage;  // 0x38
    unsigned char ubJumpBitCount;  // 0x3c
    unsigned char ubLocalVarBitCount;  // 0x3d
    unsigned char ubMemberVarBitCount;  // 0x3e
    unsigned int uiInstructionDataBitCount;  // 0x40
    const void * pInstructionDataStart;  // 0x48
};

}  // namespace Internal

}  // namespace BSScript
