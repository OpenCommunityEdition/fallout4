#pragma once
#include "bscore/bstscrapfunction.h"
#include "bssystem/bstsmartpointer.h"
#include "bsscript/bsscriptinternalifunccallquery.h"

class BSBitReader;
class BSFixedString;
class BSStorage;
template <class T> class BSScrapArray;

namespace BSScript {
class Array;
class ErrorLogger;
class IVirtualMachine;
class ObjectTypeInfo;
class Stack;
class StackFrame;
class TypeInfo;
class Variable;
}

namespace BSScript {
namespace ByteCode {
class Argument;
}}

namespace BSScript {
namespace Internal {
class VirtualMachine;
}}

namespace BSScript {

namespace Internal {

class CodeTasklet : public IFuncCallQuery {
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
    CodeTasklet(Stack *apStack, VirtualMachine &arVM, ErrorLogger &arkErrorLogger);
    Stack &QStack() const;
    void SetResumeReason(ResumeReason aeReason) { eResumeReason = aeReason; }
    bool SaveTasklet(BSStorage &arkStorage);
    bool LoadTasklet(const BSStorage &akStorage, IVirtualMachine &arkVM);
    virtual bool GetFunctionCallInfo(IFuncCallQuery::CallType &areCallType, BSTSmartPointer<ObjectTypeInfo> &arkObjectType,
                                     BSFixedString &arsName, Variable &arkSelf, BSScrapArray<Variable> &arkArguments) const;
    void Process();
private:
    bool ReturnFromFunction(const Variable &arReturnValue, BSBitReader &arOutNextInstruction);
    void CompleteFunctionCall(BSBitReader &arCallInstruction);
    void HandleIAdd(BSBitReader &akArgStream);
    void HandleFAdd(BSBitReader &akArgStream);
    void HandleISubtract(BSBitReader &akArgStream);
    void HandleFSubtract(BSBitReader &akArgStream);
    void HandleIMultiply(BSBitReader &akArgStream);
    void HandleFMultiply(BSBitReader &akArgStream);
    void HandleIDivide(BSBitReader &akArgStream);
    void HandleFDivide(BSBitReader &akArgStream);
    void HandleIMod(BSBitReader &akArgStream);
    void HandleNot(BSBitReader &akArgStream);
    void HandleINegate(BSBitReader &akArgStream);
    void HandleFNegate(BSBitReader &akArgStream);
    void HandleAssign(BSBitReader &akArgStream);
    void HandleCast(BSBitReader &akArgStream);
    void HandleIs(BSBitReader &akArgStream);
    void HandleCompareEQ(BSBitReader &akArgStream);
    void HandleCompareLT(BSBitReader &akArgStream);
    void HandleCompareLTE(BSBitReader &akArgStream);
    void HandleCompareGT(BSBitReader &akArgStream);
    void HandleCompareGTE(BSBitReader &akArgStream);
    void HandleJump(BSBitReader &akArgStream);
    void HandleJumpT(BSBitReader &akArgStream);
    void HandleJumpF(BSBitReader &akArgStream);
    bool HandleCall(BSBitReader &akArgStream);
    bool HandleReturn(BSBitReader &akArgStream);
    void HandleStrCat(BSBitReader &akArgStream);
    void HandleArrayCreate(BSBitReader &arArgStream);
    void HandleArrayLength(BSBitReader &arArgStream);
    void HandleArrayGetElement(BSBitReader &arArgStream);
    void HandleArraySetElement(BSBitReader &arArgStream);
    void HandleArrayFindElement(BSBitReader &arArgStream, bool abReverseFind);
    void HandleArrayFindStruct(BSBitReader &arArgStream, bool abReverseFind);
    void HandleArrayAddElements(BSBitReader &arArgStream);
    void HandleArrayInsertElement(BSBitReader &arArgStream);
    void HandleArrayRemoveLastElement(BSBitReader &arArgStream);
    void HandleArrayRemoveElements(BSBitReader &arArgStream);
    void HandleArrayClearElements(BSBitReader &arArgStream);
    void HandleStructCreate(BSBitReader &arArgStream);
    void HandleStructGet(BSBitReader &arArgStream);
    void HandleStructSet(BSBitReader &arArgStream);
    bool ValidateType(const ByteCode::Argument &aDestArgument, const TypeInfo &aDestType, const TypeInfo &aSourceType,
                      bool abAssignNoneOnMismatch, bool &arbForceNone);
    bool SetVariable(const ByteCode::Argument &aDestArgument, const ByteCode::Argument &aNewValue, bool aAssignNoneOnMismatch,
                     const BSTThreadScrapFunction<Variable *__cdecl(Variable &)> &aGetDestVar = nullptr,
                     const BSTThreadScrapFunction<void __cdecl(Variable &)> &aLockFunc = nullptr,
                     const BSTThreadScrapFunction<void __cdecl(Variable &)> &aUnlockFunc = nullptr);
    bool SetVariable(const ByteCode::Argument &aDestArgument, const Variable &aNewValue, bool aAssignNoneOnMismatch,
                     const BSTThreadScrapFunction<Variable *__cdecl(Variable &)> &aGetDestVar = nullptr,
                     const BSTThreadScrapFunction<void __cdecl(Variable &)> &aLockFunc = nullptr,
                     const BSTThreadScrapFunction<void __cdecl(Variable &)> &aUnlockFunc = nullptr);
    bool CastAndSetVariable(const ByteCode::Argument &arDestArgument, const Variable &akNewValue);
    Variable CastVariable(const TypeInfo &aTargetType, const Variable &aSource, bool abSilent) const;
    bool VarIsType(const TypeInfo &aTargetType, const Variable &aSource) const;
    bool ConvertArgument(const ByteCode::Argument &akArg, Variable &akVariable) const;
    bool GetVarForArgument(const ByteCode::Argument &akArg, bool &arbIsSelfVar, bool &arbIsStateVar, Variable *& arpVariable) const;
    bool GetArrayElement(Variable &arkArrayVar, int aiElementIndex, Variable *& arpVariable) const;
    bool GetStructVariable(Variable &arStructVar, const BSFixedString &asVarName, Variable *& arpVariable) const;
    bool IsTrue(const Variable &aVariable) const;
    int CompareVariables(const Variable &akVar1, const Variable &akVar2) const;
    int FindArrayElementImpl(const BSTSmartPointer<Array> &aspArray, int aStartIndex, bool aReverseFind,
                             const BSTThreadScrapFunction<bool __cdecl(Variable const &)> aIsTarget);
    void SetupFromStack(BSBitReader &arOutInstructionStream);
    Stack *pStack;
    VirtualMachine &rkVM;
    ErrorLogger &rkErrorLogger;
    ResumeReason eResumeReason;
    StackFrame *pTopFrame;
    unsigned int uiFrameMemoryPage;
    unsigned char ubJumpBitCount;
    unsigned char ubLocalVarBitCount;
    unsigned char ubMemberVarBitCount;
    unsigned int uiInstructionDataBitCount;
    const void *pInstructionDataStart;
};

}  // namespace Internal

}  // namespace BSScript
