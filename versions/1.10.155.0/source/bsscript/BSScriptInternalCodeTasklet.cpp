#include "bscore/bsautolock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/bsbitstream.h"
#include "bsscript/bsscriptarray.h"
#include "bsscript/bsscriptbytecode.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptifunction.h"
#include "bsscript/bsscriptinternalcodetasklet.h"
#include "bsscript/bsscriptinternalcodetasklet.local.h"
#include "bsscript/bsscriptinternalifunccallquery.h"
#include "bsscript/bsscriptinternalscriptfunction.h"
#include "bsscript/bsscriptinternalvirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscriptstruct.h"
#include "bsscript/bsscriptstructtypeinfo.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscriptutilities.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsstorage.h"
#include "shared/tesforms/gameplay/genericstack.h"

#undef BS_FILE
#define BS_FILE "BSScriptInternalCodeTasklet.cpp"

namespace BSScript { namespace Internal { namespace {

ScopedVariableLock::ScopedVariableLock(Variable *apVariable, const BSTThreadScrapFunction<void __cdecl(Variable &)> &aLockFunc,
                                       const BSTThreadScrapFunction<void __cdecl(Variable &)> &aUnlockFunc)
    : pVariable(apVariable), LockFunc(aLockFunc), UnlockFunc(aUnlockFunc) {
    if (pVariable && LockFunc.Functor)
        LockFunc.Functor(*pVariable);
}

ScopedVariableLock::~ScopedVariableLock() {
    if (pVariable && UnlockFunc.Functor)
        UnlockFunc.Functor(*pVariable);
}

}}}  // namespace BSScript::Internal

namespace BSScript { namespace Internal {

CodeTasklet::CodeTasklet(Stack *apStack, VirtualMachine &arVM, ErrorLogger &arkErrorLogger)
    : pStack(apStack), rkVM(arVM), rkErrorLogger(arkErrorLogger), eResumeReason(INITIAL_START) {
    pStack->pOwningTasklet = this;
}

void CodeTasklet::Process() {
    AutoMemContext tempMemContext(MC_VM_TASKLET, true, BS_FILE, 87);

    BSBitReader instructionStream(nullptr);
    SetupFromStack(instructionStream);

    if (eResumeReason == FUNCTION_RETURN) {
        CompleteFunctionCall(instructionStream);
        eResumeReason = NOT_RESUMING;
    } else if (eResumeReason == INITIAL_START || eResumeReason == FUNCTION_CALL) {
        eResumeReason = NOT_RESUMING;
    } else if (eResumeReason == RETRY_INSTRUCTION || eResumeReason == NOT_RESUMING_NO_INCREMENT) {
        eResumeReason = NOT_RESUMING;
    }

    bool bContinueExecuting = true;
    unsigned int uiNumInstructionsRun = 0;
    do {
        const unsigned int uiCurIP = static_cast<unsigned int>(instructionStream.GetBitOffset(pInstructionDataStart, 0));
        pTopFrame->SetInstructionPointer(uiCurIP);
        if (pStack->QFreezeState() == Stack::FREEZE_FREEZING) {
            rkVM.StackIsFrozen(pStack);
            bContinueExecuting = false;
        } else if (uiCurIP < uiInstructionDataBitCount) {
            ByteCode::Opcode eOpCode = static_cast<ByteCode::Opcode>(instructionStream.Read(ByteCode::OPCODE_BITS));
            switch (eOpCode) {
            case ByteCode::Noop:
                break;
            case ByteCode::IAdd:
                HandleIAdd(instructionStream);
                break;
            case ByteCode::FAdd:
                HandleFAdd(instructionStream);
                break;
            case ByteCode::ISubtract:
                HandleISubtract(instructionStream);
                break;
            case ByteCode::FSubtract:
                HandleFSubtract(instructionStream);
                break;
            case ByteCode::IMultiply:
                HandleIMultiply(instructionStream);
                break;
            case ByteCode::FMultiply:
                HandleFMultiply(instructionStream);
                break;
            case ByteCode::IDivide:
                HandleIDivide(instructionStream);
                break;
            case ByteCode::FDivide:
                HandleFDivide(instructionStream);
                break;
            case ByteCode::IMod:
                HandleIMod(instructionStream);
                break;
            case ByteCode::Not:
                HandleNot(instructionStream);
                break;
            case ByteCode::INegate:
                HandleINegate(instructionStream);
                break;
            case ByteCode::FNegate:
                HandleFNegate(instructionStream);
                break;
            case ByteCode::Assign:
                HandleAssign(instructionStream);
                break;
            case ByteCode::Cast:
                HandleCast(instructionStream);
                break;
            case ByteCode::Is:
                HandleIs(instructionStream);
                break;
            case ByteCode::CompareEQ:
                HandleCompareEQ(instructionStream);
                break;
            case ByteCode::CompareLT:
                HandleCompareLT(instructionStream);
                break;
            case ByteCode::CompareLTE:
                HandleCompareLTE(instructionStream);
                break;
            case ByteCode::CompareGT:
                HandleCompareGT(instructionStream);
                break;
            case ByteCode::CompareGTE:
                HandleCompareGTE(instructionStream);
                break;
            case ByteCode::Jump:
                HandleJump(instructionStream);
                break;
            case ByteCode::JumpT:
                HandleJumpT(instructionStream);
                break;
            case ByteCode::JumpF:
                HandleJumpF(instructionStream);
                break;
            case ByteCode::CallMethod:
            case ByteCode::CallParent:
            case ByteCode::CallStatic:
            case ByteCode::PropGet:
            case ByteCode::PropSet:
                bContinueExecuting = HandleCall(instructionStream);
                break;
            case ByteCode::Return:
                bContinueExecuting = HandleReturn(instructionStream);
                break;
            case ByteCode::StrCat:
                HandleStrCat(instructionStream);
                break;
            case ByteCode::ArrayCreate:
                HandleArrayCreate(instructionStream);
                break;
            case ByteCode::ArrayLength:
                HandleArrayLength(instructionStream);
                break;
            case ByteCode::ArrayGetElement:
                HandleArrayGetElement(instructionStream);
                break;
            case ByteCode::ArraySetElement:
                HandleArraySetElement(instructionStream);
                break;
            case ByteCode::ArrayFindElement:
                HandleArrayFindElement(instructionStream, false);
                break;
            case ByteCode::ArrayRFindElement:
                HandleArrayFindElement(instructionStream, true);
                break;
            case ByteCode::ArrayFindStruct:
                HandleArrayFindStruct(instructionStream, false);
                break;
            case ByteCode::ArrayRFindStruct:
                HandleArrayFindStruct(instructionStream, true);
                break;
            case ByteCode::ArrayAddElements:
                HandleArrayAddElements(instructionStream);
                break;
            case ByteCode::ArrayInsertElement:
                HandleArrayInsertElement(instructionStream);
                break;
            case ByteCode::ArrayRemoveLastElement:
                HandleArrayRemoveLastElement(instructionStream);
                break;
            case ByteCode::ArrayRemoveElements:
                HandleArrayRemoveElements(instructionStream);
                break;
            case ByteCode::ArrayClearElements:
                HandleArrayClearElements(instructionStream);
                break;
            case ByteCode::StructCreate:
                HandleStructCreate(instructionStream);
                break;
            case ByteCode::StructGet:
                HandleStructGet(instructionStream);
                break;
            case ByteCode::StructSet:
                HandleStructSet(instructionStream);
                break;
            default:
                rkErrorLogger.PostError(
                    [&eOpCode, this](BSFixedString &arsError) {
                        BSStaticStringT<1024> sError;
                        sError.SPrintF("Unimplemented opcode %d - aborting function", eOpCode);
                        char sErrorWithStack[1024];
                        FormatError(pStack, sError.QString(), ErrorLogger::ERR_ERROR, sErrorWithStack, sizeof(sErrorWithStack));
                        arsError << sErrorWithStack;
                    },
                    ErrorLogger::ERR_ERROR);
                bContinueExecuting = ReturnFromFunction(Variable::QNoneValue(), instructionStream);
                break;
            }
        } else {
            // the end of a function without a return instruction
            bContinueExecuting = ReturnFromFunction(Variable::QNoneValue(), instructionStream);
        }
    } while (bContinueExecuting && ++uiNumInstructionsRun < 100);

    if (bContinueExecuting) {
        // enough for now: let the other stacks run and go on later
        pTopFrame->SetInstructionPointer(static_cast<unsigned int>(instructionStream.GetBitOffset(pInstructionDataStart, 0)));
        eResumeReason = NOT_RESUMING_NO_INCREMENT;
        rkVM.PushTask(this);
    }
}

bool CodeTasklet::SaveTasklet(BSStorage &arkStorage) {
    return arkStorage.Write(static_cast<unsigned char>(eResumeReason)) == BSStorageDefs::NONE;
}

bool CodeTasklet::LoadTasklet(const BSStorage &akStorage, IVirtualMachine &) {
    unsigned char ucResume = 0;
    bool bRetVal = akStorage.Read(ucResume) == BSStorageDefs::NONE && ucResume < REASON_MAX;
    eResumeReason = static_cast<ResumeReason>(ucResume);
    return bRetVal;
}

bool CodeTasklet::GetFunctionCallInfo(IFuncCallQuery::CallType &areCallType, BSTSmartPointer<ObjectTypeInfo> &arkObjectType,
                                      BSFixedString &arsName, Variable &arkSelf, BSScrapArray<Variable> &arkArguments) const {
    bool bSuccess = false;
    if (pTopFrame->QInstructionPointer() < uiInstructionDataBitCount) {
        BSBitReader callInstruction(pInstructionDataStart, pTopFrame->QInstructionPointer());
        ByteCode::Opcode eOpcode = static_cast<ByteCode::Opcode>(callInstruction.Read(ByteCode::OPCODE_BITS));

        unsigned int uiNumArguments = 0;
        ByteCode::Argument funcNameArg;
        bool bHasReturnVar = true;
        switch (eOpcode) {
        case ByteCode::CallMethod:
            uiNumArguments = static_cast<unsigned int>(callInstruction.Read(9));
            areCallType = METHOD;
            if (ByteCode::Argument::ReadBitStream(funcNameArg, callInstruction, ubLocalVarBitCount, ubMemberVarBitCount)) {
                ByteCode::Argument selfArg;
                if (ByteCode::Argument::ReadBitStream(selfArg, callInstruction, ubLocalVarBitCount, ubMemberVarBitCount)) {
                    // without an object the virtual machine reports the call itself
                    bSuccess = true;
                    if (ConvertArgument(selfArg, arkSelf) && TypeTraits<BSTSmartPointer<Object> >::TypeMatches(arkSelf, rkVM) &&
                        !arkSelf.IsNone()) {
                        const BSTSmartPointer<Object> &pSelf = TypeTraits<const BSTSmartPointer<Object> &>::ExtractFromVariable(arkSelf, rkVM);
                        pSelf->QObjectType(arkObjectType);
                    }
                }
            }
            break;
        case ByteCode::CallParent: {
            uiNumArguments = static_cast<unsigned int>(callInstruction.Read(9));
            areCallType = METHOD;
            bSuccess = ByteCode::Argument::ReadBitStream(funcNameArg, callInstruction, ubLocalVarBitCount, ubMemberVarBitCount);
            arkSelf = pTopFrame->QSelf();

            // the parent of the type that has the running function, which is not always the type of the object
            BSTSmartPointer<IFunction> pCurrentFunc;
            pTopFrame->QOwningFunction(pCurrentFunc);
            bSuccess = bSuccess && rkVM.GetScriptObjectType(pCurrentFunc->GetObjectTypeName(), arkObjectType) && arkObjectType;
            if (bSuccess)
                arkObjectType->QParent(arkObjectType);
        } break;
        case ByteCode::CallStatic: {
            uiNumArguments = static_cast<unsigned int>(callInstruction.Read(9));
            areCallType = STATIC;
            arkSelf = Variable::QNoneValue();

            ByteCode::Argument sObjectNameArg;
            if (ByteCode::Argument::ReadBitStream(sObjectNameArg, callInstruction, ubLocalVarBitCount, ubMemberVarBitCount)) {
                BSFixedString sObjectName;
                sObjectNameArg.GetStringLiteral(sObjectName);
                if (rkVM.GetScriptObjectType(sObjectName, arkObjectType))
                    bSuccess = ByteCode::Argument::ReadBitStream(funcNameArg, callInstruction, ubLocalVarBitCount, ubMemberVarBitCount);
            }
        } break;
        case ByteCode::PropGet:
            areCallType = PROP_GET;
            if (ByteCode::Argument::ReadBitStream(funcNameArg, callInstruction, ubLocalVarBitCount, ubMemberVarBitCount)) {
                ByteCode::Argument selfArg;
                if (ByteCode::Argument::ReadBitStream(selfArg, callInstruction, ubLocalVarBitCount, ubMemberVarBitCount)) {
                    // without an object the virtual machine reports the call itself
                    bSuccess = true;
                    if (ConvertArgument(selfArg, arkSelf) && TypeTraits<BSTSmartPointer<Object> >::TypeMatches(arkSelf, rkVM) &&
                        !arkSelf.IsNone()) {
                        const BSTSmartPointer<Object> &pSelf = TypeTraits<const BSTSmartPointer<Object> &>::ExtractFromVariable(arkSelf, rkVM);
                        pSelf->QObjectType(arkObjectType);
                    }
                }
            }
            break;
        case ByteCode::PropSet:
            areCallType = PROP_SET;
            uiNumArguments = 1;
            bHasReturnVar = false;
            if (ByteCode::Argument::ReadBitStream(funcNameArg, callInstruction, ubLocalVarBitCount, ubMemberVarBitCount)) {
                ByteCode::Argument selfArg;
                if (ByteCode::Argument::ReadBitStream(selfArg, callInstruction, ubLocalVarBitCount, ubMemberVarBitCount)) {
                    // without an object the virtual machine reports the call itself
                    bSuccess = true;
                    if (ConvertArgument(selfArg, arkSelf) && TypeTraits<BSTSmartPointer<Object> >::TypeMatches(arkSelf, rkVM) &&
                        !arkSelf.IsNone()) {
                        const BSTSmartPointer<Object> &pSelf = TypeTraits<const BSTSmartPointer<Object> &>::ExtractFromVariable(arkSelf, rkVM);
                        pSelf->QObjectType(arkObjectType);
                    }
                }
            }
            break;
        default:
            bSuccess = false;
            break;
        }

        if (bSuccess) {
            if (bHasReturnVar)
                ByteCode::Argument::SkipBitStream(callInstruction, ubLocalVarBitCount, ubMemberVarBitCount);

            AutoMemContext tempMemContext(MC_VM_TYPES, true, BS_FILE, 554);
            funcNameArg.GetStringLiteral(arsName);
            arkArguments.SetSize(uiNumArguments);
            for (unsigned int uiArg = 0; bSuccess && uiArg < uiNumArguments; ++uiArg) {
                ByteCode::Argument arg;
                bSuccess = ByteCode::Argument::ReadBitStream(arg, callInstruction, ubLocalVarBitCount, ubMemberVarBitCount) &&
                           ConvertArgument(arg, arkArguments[uiArg]);
            }
        }
    }
    return bSuccess;
}

bool CodeTasklet::ReturnFromFunction(const Variable &arReturnValue, BSBitReader &arOutNextInstruction) {
    bool bRetVal = false;
    pStack->SetReturnValue(arReturnValue);
    if (pStack->QSize() <= 1) {
        // nothing left to return to in this stack
        rkVM.QueueReturn(pStack);
    } else if (rkVM.AttemptFunctionReturn(pStack, true, true)) {
        SetupFromStack(arOutNextInstruction);
        CompleteFunctionCall(arOutNextInstruction);
        bRetVal = true;
    }
    return bRetVal;
}

void CodeTasklet::CompleteFunctionCall(BSBitReader &arCallInstruction) {
    if (static_cast<unsigned int>(arCallInstruction.GetBitOffset(pInstructionDataStart, 0)) >= uiInstructionDataBitCount) {
        char sErrorText[1024];
        FormatError(pStack, "Instruction pointer went beyond the end of the function after returning from a function call.", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
        rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
    } else {
        ByteCode::Opcode eOpcode = static_cast<ByteCode::Opcode>(arCallInstruction.Read(ByteCode::OPCODE_BITS));
        unsigned __int64 uiNumFunctionParams = 0;
        ByteCode::Argument returnArg;
        bool bHasReturnValue = true;
        switch (eOpcode) {
        case ByteCode::CallMethod:
        case ByteCode::CallParent:
        case ByteCode::CallStatic:
            uiNumFunctionParams = arCallInstruction.Read(9);
            // the name of the function, and the object or type that has it
            ByteCode::Argument::SkipBitStream(arCallInstruction, ubLocalVarBitCount, ubMemberVarBitCount);
            if (eOpcode == ByteCode::CallMethod || eOpcode == ByteCode::CallStatic)
                ByteCode::Argument::SkipBitStream(arCallInstruction, ubLocalVarBitCount, ubMemberVarBitCount);
            ByteCode::Argument::ReadBitStream(returnArg, arCallInstruction, ubLocalVarBitCount, ubMemberVarBitCount);
            break;
        case ByteCode::PropGet:
        case ByteCode::PropSet:
            ByteCode::Argument::SkipBitStream(arCallInstruction, ubLocalVarBitCount, ubMemberVarBitCount);
            ByteCode::Argument::SkipBitStream(arCallInstruction, ubLocalVarBitCount, ubMemberVarBitCount);
            if (eOpcode == ByteCode::PropGet) {
                ByteCode::Argument::ReadBitStream(returnArg, arCallInstruction, ubLocalVarBitCount, ubMemberVarBitCount);
            } else {
                uiNumFunctionParams = 1;
                bHasReturnValue = false;
            }
            break;
        default: {
            char sErrorText[1024];
            FormatError(pStack, "Instruction pointer is invalid after returning from a function call.", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
            rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
        } break;
        }

        if (bHasReturnValue)
            SetVariable(returnArg, pStack->QReturnValue(), false);

        for (unsigned int uiParam = 0; uiParam < uiNumFunctionParams; ++uiParam)
            ByteCode::Argument::SkipBitStream(arCallInstruction, ubLocalVarBitCount, ubMemberVarBitCount);
    }
}

void CodeTasklet::HandleIAdd(BSBitReader &akArgStream) {
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg1;
    ByteCode::Argument srcArg2;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg1, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg2, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    Variable kSource1;
    Variable kSource2;
    if (bArgsValid && ConvertArgument(srcArg1, kSource1) && ConvertArgument(srcArg2, kSource2)) {
        if (!TypeTraits<int>::TypeMatches(kSource1, rkVM) || !TypeTraits<int>::TypeMatches(kSource2, rkVM)) {
            char sErrorText[1024];
            FormatError(pStack, "Cannot do integer addition on non-integers", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
            rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
        } else {
            int iValue1 = TypeTraits<int>::ExtractFromVariable(kSource1, rkVM);
            int iValue2 = TypeTraits<int>::ExtractFromVariable(kSource2, rkVM);
            SetVariable(destArg, TypeTraits<int>::CreateVarFromValue(iValue1 + iValue2, rkVM), false);
        }
    }
}

void CodeTasklet::HandleFAdd(BSBitReader &akArgStream) {
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg1;
    ByteCode::Argument srcArg2;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg1, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg2, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    Variable kSource1;
    Variable kSource2;
    if (bArgsValid && ConvertArgument(srcArg1, kSource1) && ConvertArgument(srcArg2, kSource2)) {
        if (!TypeTraits<float>::TypeMatches(kSource1, rkVM) || !TypeTraits<float>::TypeMatches(kSource2, rkVM)) {
            char sErrorText[1024];
            FormatError(pStack, "Cannot do float addition on non-floats", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
            rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
        } else {
            float fValue1 = TypeTraits<float>::ExtractFromVariable(kSource1, rkVM);
            float fValue2 = TypeTraits<float>::ExtractFromVariable(kSource2, rkVM);
            SetVariable(destArg, TypeTraits<float>::CreateVarFromValue(fValue1 + fValue2, rkVM), false);
        }
    }
}

void CodeTasklet::HandleISubtract(BSBitReader &akArgStream) {
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg1;
    ByteCode::Argument srcArg2;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg1, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg2, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    Variable kSource1;
    Variable kSource2;
    if (bArgsValid && ConvertArgument(srcArg1, kSource1) && ConvertArgument(srcArg2, kSource2)) {
        if (!TypeTraits<int>::TypeMatches(kSource1, rkVM) || !TypeTraits<int>::TypeMatches(kSource2, rkVM)) {
            char sErrorText[1024];
            FormatError(pStack, "Cannot do integer subtraction on non-integers", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
            rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
        } else {
            int iValue1 = TypeTraits<int>::ExtractFromVariable(kSource1, rkVM);
            int iValue2 = TypeTraits<int>::ExtractFromVariable(kSource2, rkVM);
            SetVariable(destArg, TypeTraits<int>::CreateVarFromValue(iValue1 - iValue2, rkVM), false);
        }
    }
}

void CodeTasklet::HandleFSubtract(BSBitReader &akArgStream) {
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg1;
    ByteCode::Argument srcArg2;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg1, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg2, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    Variable kSource1;
    Variable kSource2;
    if (bArgsValid && ConvertArgument(srcArg1, kSource1) && ConvertArgument(srcArg2, kSource2)) {
        if (!TypeTraits<float>::TypeMatches(kSource1, rkVM) || !TypeTraits<float>::TypeMatches(kSource2, rkVM)) {
            char sErrorText[1024];
            FormatError(pStack, "Cannot do float subtraction on non-floats", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
            rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
        } else {
            float fValue1 = TypeTraits<float>::ExtractFromVariable(kSource1, rkVM);
            float fValue2 = TypeTraits<float>::ExtractFromVariable(kSource2, rkVM);
            SetVariable(destArg, TypeTraits<float>::CreateVarFromValue(fValue1 - fValue2, rkVM), false);
        }
    }
}

void CodeTasklet::HandleIMultiply(BSBitReader &akArgStream) {
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg1;
    ByteCode::Argument srcArg2;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg1, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg2, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    Variable kSource1;
    Variable kSource2;
    if (bArgsValid && ConvertArgument(srcArg1, kSource1) && ConvertArgument(srcArg2, kSource2)) {
        if (!TypeTraits<int>::TypeMatches(kSource1, rkVM) || !TypeTraits<int>::TypeMatches(kSource2, rkVM)) {
            char sErrorText[1024];
            FormatError(pStack, "Cannot do integer multiplication on non-integers", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
            rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
        } else {
            int iValue1 = TypeTraits<int>::ExtractFromVariable(kSource1, rkVM);
            int iValue2 = TypeTraits<int>::ExtractFromVariable(kSource2, rkVM);
            SetVariable(destArg, TypeTraits<int>::CreateVarFromValue(iValue1 * iValue2, rkVM), false);
        }
    }
}

void CodeTasklet::HandleFMultiply(BSBitReader &akArgStream) {
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg1;
    ByteCode::Argument srcArg2;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg1, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg2, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    Variable kSource1;
    Variable kSource2;
    if (bArgsValid && ConvertArgument(srcArg1, kSource1) && ConvertArgument(srcArg2, kSource2)) {
        if (!TypeTraits<float>::TypeMatches(kSource1, rkVM) || !TypeTraits<float>::TypeMatches(kSource2, rkVM)) {
            char sErrorText[1024];
            FormatError(pStack, "Cannot do float multiplication on non-floats", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
            rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
        } else {
            float fValue1 = TypeTraits<float>::ExtractFromVariable(kSource1, rkVM);
            float fValue2 = TypeTraits<float>::ExtractFromVariable(kSource2, rkVM);
            SetVariable(destArg, TypeTraits<float>::CreateVarFromValue(fValue1 * fValue2, rkVM), false);
        }
    }
}

void CodeTasklet::HandleIDivide(BSBitReader &akArgStream) {
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg1;
    ByteCode::Argument srcArg2;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg1, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg2, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    Variable kSource1;
    Variable kSource2;
    if (bArgsValid && ConvertArgument(srcArg1, kSource1) && ConvertArgument(srcArg2, kSource2)) {
        if (!TypeTraits<int>::TypeMatches(kSource1, rkVM) || !TypeTraits<int>::TypeMatches(kSource2, rkVM)) {
            char sErrorText[1024];
            FormatError(pStack, "Cannot do integer division on non-integers", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
            rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
        } else {
            int iValue1 = TypeTraits<int>::ExtractFromVariable(kSource1, rkVM);
            int iValue2 = TypeTraits<int>::ExtractFromVariable(kSource2, rkVM);
            if (iValue2 == 0) {
                char sErrorText[1024];
                FormatError(pStack, "Cannot divide by zero", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
            } else {
                SetVariable(destArg, TypeTraits<int>::CreateVarFromValue(iValue1 / iValue2, rkVM), false);
            }
        }
    }
}

void CodeTasklet::HandleFDivide(BSBitReader &akArgStream) {
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg1;
    ByteCode::Argument srcArg2;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg1, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg2, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    Variable kSource1;
    Variable kSource2;
    if (bArgsValid && ConvertArgument(srcArg1, kSource1) && ConvertArgument(srcArg2, kSource2)) {
        if (!TypeTraits<float>::TypeMatches(kSource1, rkVM) || !TypeTraits<float>::TypeMatches(kSource2, rkVM)) {
            char sErrorText[1024];
            FormatError(pStack, "Cannot do float division on non-floats", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
            rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
        } else {
            float fValue1 = TypeTraits<float>::ExtractFromVariable(kSource1, rkVM);
            float fValue2 = TypeTraits<float>::ExtractFromVariable(kSource2, rkVM);
            if (fabsf(fValue2) < 0.0001f) {
                char sErrorText[1024];
                FormatError(pStack, "Cannot divide by zero", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
            } else {
                SetVariable(destArg, TypeTraits<float>::CreateVarFromValue(fValue1 / fValue2, rkVM), false);
            }
        }
    }
}

void CodeTasklet::HandleIMod(BSBitReader &akArgStream) {
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg1;
    ByteCode::Argument srcArg2;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg1, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg2, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    Variable kSource1;
    Variable kSource2;
    if (bArgsValid && ConvertArgument(srcArg1, kSource1) && ConvertArgument(srcArg2, kSource2)) {
        if (!TypeTraits<int>::TypeMatches(kSource1, rkVM) || !TypeTraits<int>::TypeMatches(kSource2, rkVM)) {
            char sErrorText[1024];
            FormatError(pStack, "Cannot do integer division on non-integers", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
            rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
        } else {
            int iValue1 = TypeTraits<int>::ExtractFromVariable(kSource1, rkVM);
            int iValue2 = TypeTraits<int>::ExtractFromVariable(kSource2, rkVM);
            if (iValue2 == 0) {
                char sErrorText[1024];
                FormatError(pStack, "Cannot divide by zero", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
            } else {
                SetVariable(destArg, TypeTraits<int>::CreateVarFromValue(iValue1 % iValue2, rkVM), false);
            }
        }
    }
}

void CodeTasklet::HandleNot(BSBitReader &akArgStream) {
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    Variable kSource;
    if (bArgsValid && ConvertArgument(srcArg, kSource))
        SetVariable(destArg, TypeTraits<bool>::CreateVarFromValue(!IsTrue(kSource), rkVM), false);
}

void CodeTasklet::HandleINegate(BSBitReader &akArgStream) {
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    Variable kSource;
    if (bArgsValid && ConvertArgument(srcArg, kSource)) {
        if (!TypeTraits<int>::TypeMatches(kSource, rkVM)) {
            char sErrorText[1024];
            FormatError(pStack, "Cannot do integer negation on a non-integer", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
            rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
        } else {
            int iValue = TypeTraits<int>::ExtractFromVariable(kSource, rkVM);
            SetVariable(destArg, TypeTraits<int>::CreateVarFromValue(-iValue, rkVM), false);
        }
    }
}

void CodeTasklet::HandleFNegate(BSBitReader &akArgStream) {
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    Variable kSource;
    if (bArgsValid && ConvertArgument(srcArg, kSource)) {
        if (!TypeTraits<float>::TypeMatches(kSource, rkVM)) {
            char sErrorText[1024];
            FormatError(pStack, "Cannot do float negation on a non-float", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
            rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
        } else {
            float fValue = TypeTraits<float>::ExtractFromVariable(kSource, rkVM);
            SetVariable(destArg, TypeTraits<float>::CreateVarFromValue(-fValue, rkVM), false);
        }
    }
}

void CodeTasklet::HandleAssign(BSBitReader &akArgStream) {
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    if (bArgsValid) {
        Variable kSource;
        if (ConvertArgument(srcArg, kSource))
            SetVariable(destArg, kSource, true);
        else
            SetVariable(destArg, Variable::QNoneValue(), false);
    }
}

void CodeTasklet::HandleCast(BSBitReader &akArgStream) {
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    if (bArgsValid) {
        Variable kSource;
        if (ConvertArgument(srcArg, kSource))
            CastAndSetVariable(destArg, kSource);
        else
            SetVariable(destArg, Variable::QNoneValue(), false);
    }
}

void CodeTasklet::HandleIs(BSBitReader &akArgStream) {
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg;
    ByteCode::Argument typeArg;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(typeArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    if (bArgsValid) {
        bool bIs = false;
        Variable kSource;
        if (ConvertArgument(srcArg, kSource)) {
            BSFixedString sTypeName;
            typeArg.GetTypeName(sTypeName);
            TypeInfo kDestType;
            if (StringAsType(sTypeName, rkVM, kDestType)) {
                bIs = VarIsType(kDestType, kSource);
            } else {
                char sErrorText[1024];
                FormatError(pStack, "Type %s unknown, cannot do an is-check, returning false", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
            }
        }
        SetVariable(destArg, TypeTraits<bool>::CreateVarFromValue(bIs, rkVM), false);
    }
}

void CodeTasklet::HandleCompareEQ(BSBitReader &akArgStream) {
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg1;
    ByteCode::Argument srcArg2;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg1, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg2, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    Variable kSource1;
    Variable kSource2;
    if (bArgsValid && ConvertArgument(srcArg1, kSource1) && ConvertArgument(srcArg2, kSource2)) {
        if (kSource1.QType() != kSource2.QType()) {
            if (TypeTraits<void>::TypeMatches(kSource1, rkVM) || TypeTraits<void>::TypeMatches(kSource2, rkVM)) {
                // only another value of None is equal to None
                SetVariable(destArg, TypeTraits<bool>::CreateVarFromValue(kSource1.IsNone() && kSource2.IsNone(), rkVM), false);
            } else {
                char sErrorText[1024];
                FormatError(pStack, "Cannot compare non-identical types", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
            }
        } else {
            int iResult = CompareVariables(kSource1, kSource2);
            SetVariable(destArg, TypeTraits<bool>::CreateVarFromValue(iResult == 0, rkVM), false);
        }
    }
}

void CodeTasklet::HandleCompareLT(BSBitReader &akArgStream) {
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg1;
    ByteCode::Argument srcArg2;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg1, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg2, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    Variable kSource1;
    Variable kSource2;
    if (bArgsValid && ConvertArgument(srcArg1, kSource1) && ConvertArgument(srcArg2, kSource2)) {
        if (kSource1.QType() != kSource2.QType()) {
            if (TypeTraits<void>::TypeMatches(kSource1, rkVM) || TypeTraits<void>::TypeMatches(kSource2, rkVM)) {
                // None is neither less nor greater than anything
                SetVariable(destArg, TypeTraits<bool>::CreateVarFromValue(false, rkVM), false);
            } else {
                rkErrorLogger.PostError(
                    [this](BSFixedString &arsError) {
                        char sErrorText[1024];
                        FormatError(pStack, "Cannot compare non-identical types", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                        arsError << sErrorText;
                    },
                    ErrorLogger::ERR_ERROR);
            }
        } else if (kSource1.QType().QIsArrayType()) {
            rkErrorLogger.PostError(
                [this](BSFixedString &arsError) {
                    char sErrorText[1024];
                    FormatError(pStack, "Arrays cannot be less than another", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                    arsError << sErrorText;
                },
                ErrorLogger::ERR_ERROR);
        } else if (kSource1.QType().GetRawType() == TypeInfo::BOOL) {
            rkErrorLogger.PostError(
                [this](BSFixedString &arsError) {
                    char sErrorText[1024];
                    FormatError(pStack, "Boolean values cannot be less than another", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                    arsError << sErrorText;
                },
                ErrorLogger::ERR_ERROR);
        } else if (kSource1.QType().GetRawType() == TypeInfo::OBJECT) {
            rkErrorLogger.PostError(
                [this](BSFixedString &arsError) {
                    char sErrorText[1024];
                    FormatError(pStack, "Object values cannot be less than another", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                    arsError << sErrorText;
                },
                ErrorLogger::ERR_ERROR);
        } else if (kSource1.QType().GetRawType() == TypeInfo::STRUCT) {
            rkErrorLogger.PostError(
                [this](BSFixedString &arsError) {
                    char sErrorText[1024];
                    FormatError(pStack, "Struct values cannot be less than another", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                    arsError << sErrorText;
                },
                ErrorLogger::ERR_ERROR);
        } else {
            int iResult = CompareVariables(kSource1, kSource2);
            SetVariable(destArg, TypeTraits<bool>::CreateVarFromValue(iResult < 0, rkVM), false);
        }
    }
}

void CodeTasklet::HandleCompareLTE(BSBitReader &akArgStream) {
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg1;
    ByteCode::Argument srcArg2;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg1, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg2, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    Variable kSource1;
    Variable kSource2;
    if (bArgsValid && ConvertArgument(srcArg1, kSource1) && ConvertArgument(srcArg2, kSource2)) {
        if (kSource1.QType() != kSource2.QType()) {
            if (TypeTraits<void>::TypeMatches(kSource1, rkVM) || TypeTraits<void>::TypeMatches(kSource2, rkVM)) {
                // None is neither less nor greater than anything
                SetVariable(destArg, TypeTraits<bool>::CreateVarFromValue(false, rkVM), false);
            } else {
                rkErrorLogger.PostError(
                    [this](BSFixedString &arsError) {
                        char sErrorText[1024];
                        FormatError(pStack, "Cannot compare non-identical types", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                        arsError << sErrorText;
                    },
                    ErrorLogger::ERR_ERROR);
            }
        } else if (kSource1.QType().QIsArrayType()) {
            rkErrorLogger.PostError(
                [this](BSFixedString &arsError) {
                    char sErrorText[1024];
                    FormatError(pStack, "Arrays cannot be less than another", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                    arsError << sErrorText;
                },
                ErrorLogger::ERR_ERROR);
        } else if (kSource1.QType().GetRawType() == TypeInfo::BOOL) {
            rkErrorLogger.PostError(
                [this](BSFixedString &arsError) {
                    char sErrorText[1024];
                    FormatError(pStack, "Boolean values cannot be less than another", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                    arsError << sErrorText;
                },
                ErrorLogger::ERR_ERROR);
        } else if (kSource1.QType().GetRawType() == TypeInfo::OBJECT) {
            rkErrorLogger.PostError(
                [this](BSFixedString &arsError) {
                    char sErrorText[1024];
                    FormatError(pStack, "Object values cannot be less than another", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                    arsError << sErrorText;
                },
                ErrorLogger::ERR_ERROR);
        } else if (kSource1.QType().GetRawType() == TypeInfo::STRUCT) {
            rkErrorLogger.PostError(
                [this](BSFixedString &arsError) {
                    char sErrorText[1024];
                    FormatError(pStack, "Struct values cannot be less than another", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                    arsError << sErrorText;
                },
                ErrorLogger::ERR_ERROR);
        } else {
            int iResult = CompareVariables(kSource1, kSource2);
            SetVariable(destArg, TypeTraits<bool>::CreateVarFromValue(iResult <= 0, rkVM), false);
        }
    }
}

void CodeTasklet::HandleCompareGT(BSBitReader &akArgStream) {
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg1;
    ByteCode::Argument srcArg2;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg1, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg2, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    Variable kSource1;
    Variable kSource2;
    if (bArgsValid && ConvertArgument(srcArg1, kSource1) && ConvertArgument(srcArg2, kSource2)) {
        if (kSource1.QType() != kSource2.QType()) {
            if (TypeTraits<void>::TypeMatches(kSource1, rkVM) || TypeTraits<void>::TypeMatches(kSource2, rkVM)) {
                // None is neither less nor greater than anything
                SetVariable(destArg, TypeTraits<bool>::CreateVarFromValue(false, rkVM), false);
            } else {
                rkErrorLogger.PostError(
                    [this](BSFixedString &arsError) {
                        char sErrorText[1024];
                        FormatError(pStack, "Cannot compare non-identical types", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                        arsError << sErrorText;
                    },
                    ErrorLogger::ERR_ERROR);
            }
        } else if (kSource1.QType().QIsArrayType()) {
            rkErrorLogger.PostError(
                [this](BSFixedString &arsError) {
                    char sErrorText[1024];
                    FormatError(pStack, "Arrays cannot be greater than another", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                    arsError << sErrorText;
                },
                ErrorLogger::ERR_ERROR);
        } else if (kSource1.QType().GetRawType() == TypeInfo::BOOL) {
            rkErrorLogger.PostError(
                [this](BSFixedString &arsError) {
                    char sErrorText[1024];
                    FormatError(pStack, "Boolean values cannot be greater than another", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                    arsError << sErrorText;
                },
                ErrorLogger::ERR_ERROR);
        } else if (kSource1.QType().GetRawType() == TypeInfo::OBJECT) {
            rkErrorLogger.PostError(
                [this](BSFixedString &arsError) {
                    char sErrorText[1024];
                    FormatError(pStack, "Object values cannot be greater than another", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                    arsError << sErrorText;
                },
                ErrorLogger::ERR_ERROR);
        } else if (kSource1.QType().GetRawType() == TypeInfo::STRUCT) {
            rkErrorLogger.PostError(
                [this](BSFixedString &arsError) {
                    char sErrorText[1024];
                    FormatError(pStack, "Struct values cannot be greater than another", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                    arsError << sErrorText;
                },
                ErrorLogger::ERR_ERROR);
        } else {
            int iResult = CompareVariables(kSource1, kSource2);
            SetVariable(destArg, TypeTraits<bool>::CreateVarFromValue(iResult > 0, rkVM), false);
        }
    }
}

void CodeTasklet::HandleCompareGTE(BSBitReader &akArgStream) {
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg1;
    ByteCode::Argument srcArg2;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg1, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg2, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    Variable kSource1;
    Variable kSource2;
    if (bArgsValid && ConvertArgument(srcArg1, kSource1) && ConvertArgument(srcArg2, kSource2)) {
        if (kSource1.QType() != kSource2.QType()) {
            if (TypeTraits<void>::TypeMatches(kSource1, rkVM) || TypeTraits<void>::TypeMatches(kSource2, rkVM)) {
                // None is neither less nor greater than anything
                SetVariable(destArg, TypeTraits<bool>::CreateVarFromValue(false, rkVM), false);
            } else {
                rkErrorLogger.PostError(
                    [this](BSFixedString &arsError) {
                        char sErrorText[1024];
                        FormatError(pStack, "Cannot compare non-identical types", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                        arsError << sErrorText;
                    },
                    ErrorLogger::ERR_ERROR);
            }
        } else if (kSource1.QType().QIsArrayType()) {
            rkErrorLogger.PostError(
                [this](BSFixedString &arsError) {
                    char sErrorText[1024];
                    FormatError(pStack, "Arrays cannot be greater than another", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                    arsError << sErrorText;
                },
                ErrorLogger::ERR_ERROR);
        } else if (kSource1.QType().GetRawType() == TypeInfo::BOOL) {
            rkErrorLogger.PostError(
                [this](BSFixedString &arsError) {
                    char sErrorText[1024];
                    FormatError(pStack, "Boolean values cannot be greater than another", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                    arsError << sErrorText;
                },
                ErrorLogger::ERR_ERROR);
        } else if (kSource1.QType().GetRawType() == TypeInfo::OBJECT) {
            rkErrorLogger.PostError(
                [this](BSFixedString &arsError) {
                    char sErrorText[1024];
                    FormatError(pStack, "Object values cannot be greater than another", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                    arsError << sErrorText;
                },
                ErrorLogger::ERR_ERROR);
        } else if (kSource1.QType().GetRawType() == TypeInfo::STRUCT) {
            rkErrorLogger.PostError(
                [this](BSFixedString &arsError) {
                    char sErrorText[1024];
                    FormatError(pStack, "Struct values cannot be greater than another", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                    arsError << sErrorText;
                },
                ErrorLogger::ERR_ERROR);
        } else {
            int iResult = CompareVariables(kSource1, kSource2);
            SetVariable(destArg, TypeTraits<bool>::CreateVarFromValue(iResult >= 0, rkVM), false);
        }
    }
}

void CodeTasklet::HandleJump(BSBitReader &akArgStream) {
    unsigned __int64 uiJumpTarget = akArgStream.Read(ubJumpBitCount);
    akArgStream = BSBitReader(pInstructionDataStart, uiJumpTarget);
}

void CodeTasklet::HandleJumpT(BSBitReader &akArgStream) {
    ByteCode::Argument srcArg;

    bool bArgsValid = ByteCode::Argument::ReadBitStream(srcArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount);
    unsigned __int64 uiJumpTarget = akArgStream.Read(ubJumpBitCount);

    Variable kSource;
    if (bArgsValid && ConvertArgument(srcArg, kSource) && IsTrue(kSource))
        akArgStream = BSBitReader(pInstructionDataStart, uiJumpTarget);
}

void CodeTasklet::HandleJumpF(BSBitReader &akArgStream) {
    ByteCode::Argument srcArg;

    bool bArgsValid = ByteCode::Argument::ReadBitStream(srcArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount);
    unsigned __int64 uiJumpTarget = akArgStream.Read(ubJumpBitCount);

    Variable kSource;
    if (bArgsValid && ConvertArgument(srcArg, kSource) && !IsTrue(kSource))
        akArgStream = BSBitReader(pInstructionDataStart, uiJumpTarget);
}

bool CodeTasklet::HandleReturn(BSBitReader &akArgStream) {
    ByteCode::Argument returnArg;
    Variable returnVar;
    bool bHasValue = ByteCode::Argument::ReadBitStream(returnArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) &&
                     ConvertArgument(returnArg, returnVar);
    return ReturnFromFunction(bHasValue ? returnVar : Variable::QNoneValue(), akArgStream);
}

void CodeTasklet::HandleStrCat(BSBitReader &akArgStream) {
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg1;
    ByteCode::Argument srcArg2;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg1, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(srcArg2, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    Variable kSource1;
    Variable kSource2;
    if (bArgsValid && ConvertArgument(srcArg1, kSource1) && ConvertArgument(srcArg2, kSource2)) {
        if (!TypeTraits<const BSFixedString &>::TypeMatches(kSource1, rkVM) ||
            !TypeTraits<const BSFixedString &>::TypeMatches(kSource2, rkVM)) {
            char sErrorText[1024];
            FormatError(pStack, "Cannot concatenate non-strings", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
            rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
        } else {
            const BSFixedString &sValue1 = TypeTraits<const BSFixedString &>::ExtractFromVariable(kSource1, rkVM);
            const BSFixedString &sValue2 = TypeTraits<const BSFixedString &>::ExtractFromVariable(kSource2, rkVM);

            unsigned int uiLength1 = sValue1.QLength();
            unsigned int uiLength2 = sValue2.QLength();
            MemoryManager::AutoScrapBuffer tempString(uiLength1 + uiLength2 + 1, 8);
            char *pBuffer = static_cast<char *>(tempString.QPtr());
            BSstrcpy(pBuffer, uiLength1 + 1, sValue1.QString());
            BSstrcpy(pBuffer + uiLength1, uiLength2 + 1, sValue2.QString());
            BSFixedString sResult(pBuffer);
            SetVariable(destArg, TypeTraits<const BSFixedString &>::CreateVarFromValue(sResult, rkVM), false);
        }
    }
}

void CodeTasklet::HandleArrayCreate(BSBitReader &arArgStream) {
    ByteCode::Argument destArg;
    ByteCode::Argument arraySizeArg;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(destArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(arraySizeArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    Variable arraySizeVar;
    if (bArgsValid && ConvertArgument(arraySizeArg, arraySizeVar)) {
        if (arraySizeVar.QType() != TypeInfo::INT) {
            rkErrorLogger.PostError(
                [this](BSFixedString &arsError) {
                    char sErrorText[1024];
                    FormatError(pStack, "Array size must be an integer", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                    arsError << sErrorText;
                },
                ErrorLogger::ERR_ERROR);
            return;
        }

        const int iArrayLength = TypeTraits<int>::ExtractFromVariable(arraySizeVar, rkVM);
        if (iArrayLength < 0) {
            rkErrorLogger.PostError(
                [this, iArrayLength](BSFixedString &arsError) {
                    char sError[1024];
                    BSsprintf(sError, sizeof(sError), "Array size of %d must be greater then or equal to 0", iArrayLength);
                    char sErrorWithStack[1024];
                    FormatError(pStack, sError, ErrorLogger::ERR_ERROR, sErrorWithStack, sizeof(sErrorWithStack));
                    arsError << sErrorWithStack;
                },
                ErrorLogger::ERR_ERROR);
            return;
        } else if (static_cast<unsigned int>(iArrayLength) > Array::uiMaxArraySizeC) {
            rkErrorLogger.PostError(
                [this, iArrayLength](BSFixedString &arsError) {
                    char sError[1024];
                    BSsprintf(sError, sizeof(sError), "Array size of %d is too large, must be %u or smaller", iArrayLength,
                              Array::uiMaxArraySizeC);
                    char sErrorWithStack[1024];
                    FormatError(pStack, sError, ErrorLogger::ERR_ERROR, sErrorWithStack, sizeof(sErrorWithStack));
                    arsError << sErrorWithStack;
                },
                ErrorLogger::ERR_ERROR);
            return;
        }

        bool bIsSelf, bIsState;
        Variable *pTargetVar = nullptr;
        bool bSuccess = GetVarForArgument(destArg, bIsSelf, bIsState, pTargetVar);

        Variable newArrayVar;
        if (bSuccess && pTargetVar) {
            TypeInfo arrayType = pTargetVar->QType();
            if (arrayType.QIsArrayType()) {
                BSTSmartPointer<Array> pNewArray;
                bSuccess = rkVM.CreateArray(arrayType, iArrayLength, pNewArray) && pNewArray;
                if (bSuccess) {
                    newArrayVar = Variable(arrayType);
                    newArrayVar.FromArray(pNewArray);
                }
            } else {
                rkErrorLogger.PostError(
                    [this](BSFixedString &arsError) {
                        char sErrorText[1024];
                        FormatError(pStack, "Cannot create an array into a non-array variable", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                        arsError << sErrorText;
                    },
                    ErrorLogger::ERR_ERROR);
                bSuccess = false;
            }
        }
        if (bSuccess)
            SetVariable(destArg, newArrayVar, false);
    }
}

void CodeTasklet::HandleArrayLength(BSBitReader &arArgStream) {
    ByteCode::Argument destArg;
    ByteCode::Argument arrayArg;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(destArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(arrayArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    Variable arrayVar;
    if (bArgsValid && ConvertArgument(arrayArg, arrayVar)) {
        if (!arrayVar.QType().QIsArrayType()) {
            rkErrorLogger.PostError(
                [this](BSFixedString &arsError) {
                    char sErrorText[1024];
                    FormatError(pStack, "Cannot get the length of of a non-array variable", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                    arsError << sErrorText;
                },
                ErrorLogger::ERR_ERROR);
            return;
        }

        BSTSmartPointer<Array> pArray = arrayVar.AsArrayReference();
        unsigned int uiElementCount = 0;
        if (pArray) {
            BSAutoLock<Array> autoLock(*pArray);
            uiElementCount = pArray->QElementCount();
        }
        SetVariable(destArg, TypeTraits<int>::CreateVarFromValue(uiElementCount, rkVM), false);
    }
}

void CodeTasklet::HandleArrayGetElement(BSBitReader &arArgStream) {
    ByteCode::Argument destArg;
    ByteCode::Argument arrayArg;
    ByteCode::Argument indexArg;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(destArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(arrayArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(indexArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    Variable indexVar;
    if (bArgsValid && ConvertArgument(indexArg, indexVar)) {
        if (indexVar.QType() != TypeInfo::INT) {
            rkErrorLogger.PostError(
                [this](BSFixedString &arsError) {
                    char sErrorText[1024];
                    FormatError(pStack, "Array element index must be an integer", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                    arsError << sErrorText;
                },
                ErrorLogger::ERR_ERROR);
            return;
        }

        const int iElementIndex = TypeTraits<int>::ExtractFromVariable(indexVar, rkVM);

        bool bIsSelf, bIsState;
        Variable *pArrayVar = nullptr;
        if (GetVarForArgument(arrayArg, bIsSelf, bIsState, pArrayVar)) {
            if (!pArrayVar || !pArrayVar->QType().QIsArrayType()) {
                rkErrorLogger.PostError(
                    [this](BSFixedString &arsError) {
                        char sErrorText[1024];
                        FormatError(pStack, "Variable isn't an array and cannot be indexed", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                        arsError << sErrorText;
                    },
                    ErrorLogger::ERR_ERROR);
            } else {
                BSTSmartPointer<Array> pArray = pArrayVar->AsArrayReference();
                if (pArray) {
                    BSAutoLock<Array> autoLock(*pArray);

                    Variable *pElementVar = nullptr;
                    if (GetArrayElement(*pArrayVar, iElementIndex, pElementVar) && pElementVar)
                        CastAndSetVariable(destArg, *pElementVar);
                } else {
                    char sErrorText[1024];
                    FormatError(pStack, "Cannot access an element of a None array", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                    rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
                }
            }
        }
    }
}

void CodeTasklet::HandleArraySetElement(BSBitReader &arArgStream) {
    ByteCode::Argument destArrayArg;
    ByteCode::Argument destIndexArg;
    ByteCode::Argument sourceArg;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(destArrayArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(destIndexArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(sourceArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    Variable destIndexVar;
    Variable sourceVar;
    if (bArgsValid && ConvertArgument(destIndexArg, destIndexVar) && ConvertArgument(sourceArg, sourceVar)) {
        if (destIndexVar.QType() != TypeInfo::INT) {
            rkErrorLogger.PostError(
                [this](BSFixedString &arsError) {
                    char sErrorText[1024];
                    FormatError(pStack, "Array element index must be an integer", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                    arsError << sErrorText;
                },
                ErrorLogger::ERR_ERROR);
            return;
        }

        SetVariable(
            destArrayArg, sourceVar, false,
            [&destIndexVar, this](Variable &arTarget) -> Variable * {
                const int iIndex = TypeTraits<int>::ExtractFromVariable(destIndexVar, rkVM);

                Variable *pTargetElement = nullptr;
                GetArrayElement(arTarget, iIndex, pTargetElement);
                return pTargetElement;
            },
            [](Variable &arLockVar) {
                BSTSmartPointer<Array> spLockVar = arLockVar.AsArrayReference();
                if (spLockVar)
                    spLockVar->Lock();
            },
            [](Variable &arLockVar) {
                BSTSmartPointer<Array> spLockVar = arLockVar.AsArrayReference();
                if (spLockVar)
                    spLockVar->Unlock();
            });
    }
}

void CodeTasklet::HandleArrayFindElement(BSBitReader &arArgStream, bool abReverseFind) {
    ByteCode::Argument destArg;
    ByteCode::Argument arrayArg;
    ByteCode::Argument elementToFindArg;
    ByteCode::Argument startIndexArg;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(arrayArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(destArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(elementToFindArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(startIndexArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    Variable elementToFindVar;
    Variable startIndexVar;
    if (bArgsValid && ConvertArgument(elementToFindArg, elementToFindVar) && ConvertArgument(startIndexArg, startIndexVar)) {
        if (startIndexVar.QType() != TypeInfo::INT) {
            rkErrorLogger.PostError(
                [this](BSFixedString &arsError) {
                    char sErrorText[1024];
                    FormatError(pStack, "Array start index must be an integer", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                    arsError << sErrorText;
                },
                ErrorLogger::ERR_ERROR);
        } else {
            bool bIsSelf, bIsState;
            Variable *pArrayVar = nullptr;
            if (GetVarForArgument(arrayArg, bIsSelf, bIsState, pArrayVar)) {
                if (!pArrayVar || !pArrayVar->QType().QIsArrayType()) {
                    rkErrorLogger.PostError(
                        [this](BSFixedString &arsError) {
                            char sErrorText[1024];
                            FormatError(pStack, "Variable isn't an array and cannot be searched", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                            arsError << sErrorText;
                        },
                        ErrorLogger::ERR_ERROR);
                } else {
                    const bool bSearchForNone = elementToFindVar.QType() == TypeInfo::NONE;
                    TypeInfo desiredElementType(pArrayVar->QType(), false);
                    if (!bSearchForNone && elementToFindVar.QType() != desiredElementType) {
                        rkErrorLogger.PostError(
                            [this](BSFixedString &arsError) {
                                char sErrorText[1024];
                                FormatError(pStack, "Type of element to find doesn't match array element type", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                                arsError << sErrorText;
                            },
                            ErrorLogger::ERR_ERROR);
                    } else {
                        int iFoundIndex = FindArrayElementImpl(
                            pArrayVar->AsArrayReference(), TypeTraits<int>::ExtractFromVariable(startIndexVar, rkVM), abReverseFind,
                            [&bSearchForNone, this, &elementToFindVar](const Variable &arVar) -> bool {
                                return (bSearchForNone && arVar.IsNone()) || CompareVariables(arVar, elementToFindVar) == 0;
                            });
                        SetVariable(destArg, TypeTraits<int>::CreateVarFromValue(iFoundIndex, rkVM), false);
                    }
                }
            }
        }
    }
}

void CodeTasklet::HandleArrayFindStruct(BSBitReader &arArgStream, bool abReverseFind) {
    ByteCode::Argument arrayArg;
    ByteCode::Argument destArg;
    ByteCode::Argument structVarNameArg;
    ByteCode::Argument elementToFindArg;
    ByteCode::Argument startIndexArg;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(arrayArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(destArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(structVarNameArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(elementToFindArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(startIndexArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    Variable structVarNameVar;
    Variable elementToFindVar;
    Variable startIndexVar;
    if (bArgsValid && ConvertArgument(structVarNameArg, structVarNameVar) && ConvertArgument(elementToFindArg, elementToFindVar) &&
        ConvertArgument(startIndexArg, startIndexVar)) {
        if (!TypeTraits<BSFixedString>::TypeMatches(structVarNameVar, rkVM)) {
            rkErrorLogger.PostError(
                [this](BSFixedString &arsError) {
                    char sErrorText[1024];
                    FormatError(pStack, "Struct variable name must be a string", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                    arsError << sErrorText;
                },
                ErrorLogger::ERR_ERROR);
        } else if (startIndexVar.QType() != TypeInfo::INT) {
            rkErrorLogger.PostError(
                [this](BSFixedString &arsError) {
                    char sErrorText[1024];
                    FormatError(pStack, "Array start index must be an integer", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                    arsError << sErrorText;
                },
                ErrorLogger::ERR_ERROR);
        } else {
            bool bIsSelf, bIsState;
            Variable *pArrayVar = nullptr;
            if (GetVarForArgument(arrayArg, bIsSelf, bIsState, pArrayVar)) {
                if (!pArrayVar || pArrayVar->QType().GetRawType() != TypeInfo::ARRAY_STRUCT) {
                    rkErrorLogger.PostError(
                        [this](BSFixedString &arsError) {
                            char sErrorText[1024];
                            FormatError(pStack, "Variable isn't an array of structs and cannot be searched", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                            arsError << sErrorText;
                        },
                        ErrorLogger::ERR_ERROR);
                } else {
                    BSFixedString sVarName = TypeTraits<const BSFixedString &>::ExtractFromVariable(structVarNameVar, rkVM);
                    const StructTypeInfo *pStructTypeInfo = pArrayVar->QType().GetArrayStructTypeInfo();
                    if (!pStructTypeInfo || !pStructTypeInfo->HasVariable(sVarName, true)) {
                        rkErrorLogger.PostError(
                            [this, sVarName](BSFixedString &arsError) {
                                char sError[1024];
                                BSsprintf(sError, sizeof(sError), "Struct does not have a variable with the name %s and so it cannot be searched for",
                                          static_cast<const char *>(sVarName));
                                char sErrorWithStack[1024];
                                FormatError(pStack, sError, ErrorLogger::ERR_ERROR, sErrorWithStack, sizeof(sErrorWithStack));
                                arsError << sErrorWithStack;
                            },
                            ErrorLogger::ERR_ERROR);
                    } else {
                        TypeInfo targetVarType = pStructTypeInfo->GetVariable(sVarName, true);
                        const bool bSearchForNone = elementToFindVar.QType() == TypeInfo::NONE;
                        if (!bSearchForNone && elementToFindVar.QType() != targetVarType) {
                            rkErrorLogger.PostError(
                                [this](BSFixedString &arsError) {
                                    char sErrorText[1024];
                                    FormatError(pStack, "Type of variable to find doesn't match struct variable type", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                                    arsError << sErrorText;
                                },
                                ErrorLogger::ERR_ERROR);
                        } else {
                            const unsigned int iVarIndex = pStructTypeInfo->GetVariableIndex(sVarName);
                            int iFoundIndex = FindArrayElementImpl(
                                pArrayVar->AsArrayReference(), TypeTraits<int>::ExtractFromVariable(startIndexVar, rkVM), abReverseFind,
                                [&iVarIndex, &bSearchForNone, this, &elementToFindVar](const Variable &arVar) -> bool {
                                    bool bRetVal = false;
                                    BSTSmartPointer<Struct> pStruct = arVar.AsStructReference();
                                    if (pStruct) {
                                        BSAutoLock<Struct> autoLock(*pStruct);
                                        const Variable &structVar = pStruct->GetVariableViaIndex(iVarIndex);
                                        bRetVal = (bSearchForNone && structVar.IsNone()) || CompareVariables(structVar, elementToFindVar) == 0;
                                    }
                                    return bRetVal;
                                });
                            SetVariable(destArg, TypeTraits<int>::CreateVarFromValue(iFoundIndex, rkVM), false);
                        }
                    }
                }
            }
        }
    }
}

void CodeTasklet::HandleArrayAddElements(BSBitReader &arArgStream) {
    ByteCode::Argument arrayArg;
    ByteCode::Argument newItemArg;
    ByteCode::Argument countArg;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(arrayArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(newItemArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(countArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    Variable newItemVar;
    Variable countVar;
    if (bArgsValid && ConvertArgument(newItemArg, newItemVar) && ConvertArgument(countArg, countVar)) {
        if (countVar.QType() != TypeInfo::INT) {
            rkErrorLogger.PostError(
                [this](BSFixedString &arsError) {
                    char sErrorText[1024];
                    FormatError(pStack, "Array add count must be an integer", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                    arsError << sErrorText;
                },
                ErrorLogger::ERR_ERROR);
            return;
        }

        bool bIsSelf, bIsState;
        Variable *pArrayVar = nullptr;
        if (GetVarForArgument(arrayArg, bIsSelf, bIsState, pArrayVar)) {
            if (!pArrayVar || !pArrayVar->QType().QIsArrayType()) {
                rkErrorLogger.PostError(
                    [this](BSFixedString &arsError) {
                        char sErrorText[1024];
                        FormatError(pStack, "Variable isn't an array and cannot be added to", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                        arsError << sErrorText;
                    },
                    ErrorLogger::ERR_ERROR);
                return;
            }

            const int iAddCount = TypeTraits<int>::ExtractFromVariable(countVar, rkVM);
            if (iAddCount <= 0) {
                rkErrorLogger.PostError(
                    [this](BSFixedString &arsError) {
                        char sErrorText[1024];
                        FormatError(pStack, "Cannot add values to an array with a negative or zero count", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                        arsError << sErrorText;
                    },
                    ErrorLogger::ERR_ERROR);
                return;
            }

            const BSTSmartPointer<Array> pArray = pArrayVar->AsArrayReference();
            if (pArray) {
                BSAutoLock<Array> autoLock(*pArray);
                const unsigned int uiAddCount = iAddCount;
                if (pArray->QElementCount() + uiAddCount > Array::uiMaxArraySizeC) {
                    rkErrorLogger.PostError(
                        [&pArray, &uiAddCount, this](BSFixedString &arsError) {
                            char sError[1024];
                            BSsprintf(sError, sizeof(sError),
                                      "Array has %u elements out of a maximum of %u and cannot be expanded to add %u more items",
                                      pArray->QElementCount(), Array::uiMaxArraySizeC, uiAddCount);
                            char sErrorWithStack[1024];
                            FormatError(pStack, sError, ErrorLogger::ERR_ERROR, sErrorWithStack, sizeof(sErrorWithStack));
                            arsError << sErrorWithStack;
                        },
                        ErrorLogger::ERR_ERROR);
                } else {
                    bool bForceNone = false;
                    if (ValidateType(arrayArg, pArray->QType(), newItemVar.QType(), true, bForceNone)) {
                        if (bForceNone)
                            newItemVar = Variable(pArray->QType());

                        if (uiAddCount == 1)
                            pArray->AddElement(std::move(newItemVar));
                        else
                            pArray->AddElements(newItemVar, uiAddCount);
                    }
                }
            } else {
                char sErrorText[1024];
                FormatError(pStack, "Cannot add elements to a None array", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
            }
        }
    }
}

void CodeTasklet::HandleArrayInsertElement(BSBitReader &arArgStream) {
    ByteCode::Argument arrayArg;
    ByteCode::Argument indexArg;
    ByteCode::Argument newItemArg;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(arrayArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(newItemArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(indexArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    Variable indexVar;
    Variable newItemVar;
    if (bArgsValid && ConvertArgument(indexArg, indexVar) && ConvertArgument(newItemArg, newItemVar)) {
        if (indexVar.QType() != TypeInfo::INT) {
            rkErrorLogger.PostError(
                [this](BSFixedString &arsError) {
                    char sErrorText[1024];
                    FormatError(pStack, "Array insert position must be an integer", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                    arsError << sErrorText;
                },
                ErrorLogger::ERR_ERROR);
            return;
        }

        bool bIsSelf, bIsState;
        Variable *pArrayVar = nullptr;
        if (GetVarForArgument(arrayArg, bIsSelf, bIsState, pArrayVar)) {
            if (!pArrayVar || !pArrayVar->QType().QIsArrayType()) {
                rkErrorLogger.PostError(
                    [this](BSFixedString &arsError) {
                        char sErrorText[1024];
                        FormatError(pStack, "Variable isn't an array and cannot be inserted into", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                        arsError << sErrorText;
                    },
                    ErrorLogger::ERR_ERROR);
                return;
            }

            const int iInsertIndex = TypeTraits<int>::ExtractFromVariable(indexVar, rkVM);
            if (iInsertIndex < 0) {
                rkErrorLogger.PostError(
                    [this](BSFixedString &arsError) {
                        char sErrorText[1024];
                        FormatError(pStack, "Cannot insert a value into an array with a negative index", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                        arsError << sErrorText;
                    },
                    ErrorLogger::ERR_ERROR);
                return;
            }

            BSTSmartPointer<Array> pArray = pArrayVar->AsArrayReference();
            if (pArray) {
                BSAutoLock<Array> autoLock(*pArray);
                const unsigned int uiArrayElementCount = pArray->QElementCount();
                const unsigned int uiInsertIndex = iInsertIndex;
                if (uiArrayElementCount >= Array::uiMaxArraySizeC) {
                    rkErrorLogger.PostError(
                        [this](BSFixedString &arsError) {
                            char sError[1024];
                            BSsprintf(sError, sizeof(sError), "Array is full with %u elements and cannot be expanded to add more items",
                                      Array::uiMaxArraySizeC);
                            char sErrorWithStack[1024];
                            FormatError(pStack, sError, ErrorLogger::ERR_ERROR, sErrorWithStack, sizeof(sErrorWithStack));
                            arsError << sErrorWithStack;
                        },
                        ErrorLogger::ERR_ERROR);
                } else if (uiInsertIndex > uiArrayElementCount) {
                    rkErrorLogger.PostError(
                        [&uiInsertIndex, &uiArrayElementCount, this](BSFixedString &arsError) {
                            char sError[1024];
                            BSsprintf(sError, sizeof(sError), "Cannot insert new item into index %u, as it is out of range (0-%u)",
                                      uiInsertIndex, uiArrayElementCount > 0 ? uiArrayElementCount - 1 : 0);
                            char sErrorWithStack[1024];
                            FormatError(pStack, sError, ErrorLogger::ERR_ERROR, sErrorWithStack, sizeof(sErrorWithStack));
                            arsError << sErrorWithStack;
                        },
                        ErrorLogger::ERR_ERROR);
                } else {
                    bool bForceNone = false;
                    if (ValidateType(arrayArg, pArray->QType(), newItemVar.QType(), true, bForceNone)) {
                        if (bForceNone)
                            newItemVar = Variable(pArray->QType());

                        if (uiInsertIndex == uiArrayElementCount)
                            pArray->AddElement(std::move(newItemVar));
                        else
                            pArray->InsertElement(uiInsertIndex, std::move(newItemVar));
                    }
                }
            } else {
                char sErrorText[1024];
                FormatError(pStack, "Cannot insert elements into a None array", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
            }
        }
    }
}

void CodeTasklet::HandleArrayRemoveLastElement(BSBitReader &arArgStream) {
    ByteCode::Argument arrayArg;
    if (ByteCode::Argument::ReadBitStream(arrayArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount)) {
        bool bIsSelf, bIsState;
        Variable *pArrayVar = nullptr;
        if (GetVarForArgument(arrayArg, bIsSelf, bIsState, pArrayVar)) {
            if (!pArrayVar || !pArrayVar->QType().QIsArrayType()) {
                rkErrorLogger.PostError(
                    [this](BSFixedString &arsError) {
                        char sErrorText[1024];
                        FormatError(pStack, "Variable isn't an array and cannot be removed from", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                        arsError << sErrorText;
                    },
                    ErrorLogger::ERR_ERROR);
                return;
            }

            BSTSmartPointer<Array> pArray = pArrayVar->AsArrayReference();
            if (pArray) {
                BSAutoLock<Array> autoLock(*pArray);
                if (pArray->QElementCount() > 0)
                    pArray->RemoveLastElement();
            } else {
                char sErrorText[1024];
                FormatError(pStack, "Cannot remove elements from a None array", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
            }
        }
    }
}

void CodeTasklet::HandleArrayRemoveElements(BSBitReader &arArgStream) {
    ByteCode::Argument arrayArg;
    ByteCode::Argument indexArg;
    ByteCode::Argument countArg;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(arrayArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(indexArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(countArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    Variable indexVar;
    Variable countVar;
    if (bArgsValid && ConvertArgument(indexArg, indexVar) && ConvertArgument(countArg, countVar)) {
        if (indexVar.QType() != TypeInfo::INT) {
            rkErrorLogger.PostError(
                [this](BSFixedString &arsError) {
                    char sErrorText[1024];
                    FormatError(pStack, "Array remove position must be an integer", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                    arsError << sErrorText;
                },
                ErrorLogger::ERR_ERROR);
            return;
        } else if (countVar.QType() != TypeInfo::INT) {
            rkErrorLogger.PostError(
                [this](BSFixedString &arsError) {
                    char sErrorText[1024];
                    FormatError(pStack, "Array remove count must be an integer", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                    arsError << sErrorText;
                },
                ErrorLogger::ERR_ERROR);
            return;
        }

        bool bIsSelf, bIsState;
        Variable *pArrayVar = nullptr;
        if (GetVarForArgument(arrayArg, bIsSelf, bIsState, pArrayVar)) {
            if (!pArrayVar || !pArrayVar->QType().QIsArrayType()) {
                rkErrorLogger.PostError(
                    [this](BSFixedString &arsError) {
                        char sErrorText[1024];
                        FormatError(pStack, "Variable isn't an array and cannot be removed from", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                        arsError << sErrorText;
                    },
                    ErrorLogger::ERR_ERROR);
                return;
            }

            const int iRemoveIndex = TypeTraits<int>::ExtractFromVariable(indexVar, rkVM);
            const int iRemoveCount = TypeTraits<int>::ExtractFromVariable(countVar, rkVM);
            if (iRemoveIndex < 0) {
                rkErrorLogger.PostError(
                    [this](BSFixedString &arsError) {
                        char sErrorText[1024];
                        FormatError(pStack, "Cannot remove values from an array with a negative index", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                        arsError << sErrorText;
                    },
                    ErrorLogger::ERR_ERROR);
                return;
            } else if (iRemoveCount <= 0) {
                rkErrorLogger.PostError(
                    [this](BSFixedString &arsError) {
                        char sErrorText[1024];
                        FormatError(pStack, "Cannot remove values from an array with a negative or zero count", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                        arsError << sErrorText;
                    },
                    ErrorLogger::ERR_ERROR);
                return;
            }

            BSTSmartPointer<Array> pArray = pArrayVar->AsArrayReference();
            if (pArray) {
                BSAutoLock<Array> autoLock(*pArray);
                const unsigned int uiArrayElementCount = pArray->QElementCount();
                const unsigned int uiRemoveIndex = iRemoveIndex;
                unsigned int uiRemoveCount = iRemoveCount;
                if (uiRemoveIndex >= uiArrayElementCount) {
                    rkErrorLogger.PostError(
                        [&uiRemoveIndex, &uiArrayElementCount, this](BSFixedString &arsError) {
                            char sError[1024];
                            BSsprintf(sError, sizeof(sError), "Cannot remove item from index %u, as it is out of range (0-%u)",
                                      uiRemoveIndex, uiArrayElementCount > 0 ? uiArrayElementCount - 1 : 0);
                            char sErrorWithStack[1024];
                            FormatError(pStack, sError, ErrorLogger::ERR_ERROR, sErrorWithStack, sizeof(sErrorWithStack));
                            arsError << sErrorWithStack;
                        },
                        ErrorLogger::ERR_ERROR);
                } else {
                    if (uiRemoveIndex + uiRemoveCount > uiArrayElementCount)
                        uiRemoveCount = uiArrayElementCount - uiRemoveIndex;

                    if (uiRemoveCount > 0) {
                        if (uiRemoveIndex == uiArrayElementCount - 1)
                            pArray->RemoveLastElement();
                        else
                            pArray->RemoveElements(uiRemoveIndex, uiRemoveCount);
                    }
                }
            } else {
                char sErrorText[1024];
                FormatError(pStack, "Cannot remove elements from a None array", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
            }
        }
    }
}

void CodeTasklet::HandleArrayClearElements(BSBitReader &arArgStream) {
    ByteCode::Argument arrayArg;
    if (ByteCode::Argument::ReadBitStream(arrayArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount)) {
        bool bIsSelf, bIsState;
        Variable *pArrayVar = nullptr;
        if (GetVarForArgument(arrayArg, bIsSelf, bIsState, pArrayVar)) {
            if (!pArrayVar || !pArrayVar->QType().QIsArrayType()) {
                rkErrorLogger.PostError(
                    [this](BSFixedString &arsError) {
                        char sErrorText[1024];
                        FormatError(pStack, "Variable isn't an array and cannot cleared", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                        arsError << sErrorText;
                    },
                    ErrorLogger::ERR_ERROR);
                return;
            }

            BSTSmartPointer<Array> pArray = pArrayVar->AsArrayReference();
            if (pArray) {
                BSAutoLock<Array> autoLock(*pArray);
                if (pArray->QElementCount() > 0)
                    pArray->ClearElements();
            } else {
                char sErrorText[1024];
                FormatError(pStack, "Cannot clear a None array", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
            }
        }
    }
}

void CodeTasklet::HandleStructCreate(BSBitReader &arArgStream) {
    ByteCode::Argument destStructArg;
    bool bArgsValid = ByteCode::Argument::ReadBitStream(destStructArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount);
    if (bArgsValid) {
        bool bIsSelf, bIsState;
        Variable *pTarget = nullptr;
        bool bSuccess = GetVarForArgument(destStructArg, bIsSelf, bIsState, pTarget);

        Variable newStructVar;
        if (bSuccess && pTarget) {
            TypeInfo structType = pTarget->QType();
            const StructTypeInfo *pStructTypeInfo = structType.GetStructTypeInfo();
            if (pStructTypeInfo) {
                BSTSmartPointer<Struct> pNewStruct;
                bSuccess = rkVM.CreateStruct(pStructTypeInfo->QName(), pNewStruct) && pNewStruct;
                if (bSuccess) {
                    newStructVar = Variable(structType);
                    newStructVar.FromStruct(pNewStruct);
                }
            } else {
                rkErrorLogger.PostError(
                    [this](BSFixedString &arsError) {
                        char sErrorText[1024];
                        FormatError(pStack, "Cannot create a struct into a non-struct variable", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                        arsError << sErrorText;
                    },
                    ErrorLogger::ERR_ERROR);
                bSuccess = false;
            }
        }
        if (bSuccess)
            SetVariable(destStructArg, newStructVar, false);
    }
}

void CodeTasklet::HandleStructGet(BSBitReader &arArgStream) {
    ByteCode::Argument destVarArg;
    ByteCode::Argument structVarArg;
    ByteCode::Argument memberArg;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(destVarArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(structVarArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(memberArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    if (bArgsValid) {
        bool bIsSelf, bIsState;
        Variable *pStructVar = nullptr;
        if (GetVarForArgument(structVarArg, bIsSelf, bIsState, pStructVar)) {
            if (!pStructVar || pStructVar->QType().GetRawType() != TypeInfo::STRUCT) {
                rkErrorLogger.PostError(
                    [this](BSFixedString &arsError) {
                        char sErrorText[1024];
                        FormatError(pStack, "Variable isn't a struct and therefore has no member variables", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                        arsError << sErrorText;
                    },
                    ErrorLogger::ERR_ERROR);
            } else {
                BSFixedString sVarName;
                memberArg.GetStringLiteral(sVarName);
                Variable *pMemberVar = nullptr;
                if (GetStructVariable(*pStructVar, sVarName, pMemberVar) && pMemberVar) {
                    BSTSmartPointer<Struct> pStruct = pStructVar->AsStructReference();
                    BSAutoLock<Struct> autoLock(*pStruct);
                    CastAndSetVariable(destVarArg, *pMemberVar);
                }
            }
        }
    }
}

void CodeTasklet::HandleStructSet(BSBitReader &arArgStream) {
    ByteCode::Argument structVarArg;
    ByteCode::Argument memberArg;
    ByteCode::Argument sourceArg;

    bool bArgsValid = true;
    bArgsValid = ByteCode::Argument::ReadBitStream(structVarArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(memberArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;
    bArgsValid = ByteCode::Argument::ReadBitStream(sourceArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bArgsValid;

    Variable source;
    if (bArgsValid && ConvertArgument(sourceArg, source)) {
        SetVariable(
            structVarArg, source, false,
            [&memberArg, this](Variable &arTarget) -> Variable * {
                BSFixedString varName;
                memberArg.GetStringLiteral(varName);

                Variable *pTargetVariable = nullptr;
                GetStructVariable(arTarget, varName, pTargetVariable);
                return pTargetVariable;
            },
            [](Variable &arLockVar) {
                BSTSmartPointer<Struct> spLockVar = arLockVar.AsStructReference();
                if (spLockVar)
                    spLockVar->Lock();
            },
            [](Variable &arLockVar) {
                BSTSmartPointer<Struct> spLockVar = arLockVar.AsStructReference();
                if (spLockVar)
                    spLockVar->Unlock();
            });
    }
}

bool CodeTasklet::ValidateType(const ByteCode::Argument &aDestArgument, const TypeInfo &aDestType, const TypeInfo &aSourceType,
                               bool abAssignNoneOnMismatch, bool &arbForceNone) {
    bool bSuccess = true;
    arbForceNone = false;
    if (aDestType != aSourceType) {
        BSFixedString sVarName;
        TypeInfo::RawType eDestRawType = aDestType.GetRawType();
        TypeInfo::RawType eSourceRawType = aSourceType.GetRawType();
        if (eSourceRawType != TypeInfo::NONE ||
            !(aDestType.QIsArrayType() || eDestRawType == TypeInfo::OBJECT || eDestRawType == TypeInfo::STRUCT)) {
            // the name is only for the messages
            if (aDestArgument.QType() == ByteCode::Argument::LocalVar) {
                unsigned int uiVarIndex = 0;
                aDestArgument.GetLocalVarIndex(uiVarIndex);
                BSTSmartPointer<IFunction> spFunction;
                pTopFrame->QOwningFunction(spFunction);
                spFunction->GetVarNameForStackIndex(uiVarIndex, sVarName);
            } else if (aDestArgument.QType() == ByteCode::Argument::MemberVar) {
                unsigned int uiVarIndex = 0;
                aDestArgument.GetMemberVarIndex(uiVarIndex);
                switch (uiVarIndex) {
                case ByteCode::Argument::SelfIndex:
                    sVarName = Constants::sSelfVarNameC;
                    break;
                case ByteCode::Argument::StateIndex:
                    sVarName = Constants::sStateVarNameC;
                    break;
                default: {
                    Variable &kSelf = pTopFrame->QSelf();
                    if (TypeTraits<BSTSmartPointer<Object> >::TypeMatches(kSelf, rkVM) && !kSelf.IsNone()) {
                        const BSTSmartPointer<Object> &pSelf = TypeTraits<const BSTSmartPointer<Object> &>::ExtractFromVariable(kSelf, rkVM);
                        pSelf->pType->GetNameForVariable(sVarName, uiVarIndex - ByteCode::Argument::NUM_RESERVED_MEMBER_VARS);
                    }
                } break;
                }
            }
        }

        if (eSourceRawType == TypeInfo::NONE) {
            if (!(aDestType.QIsArrayType() || eDestRawType == TypeInfo::OBJECT || eDestRawType == TypeInfo::STRUCT)) {
                rkErrorLogger.PostError(
                    [this, sVarName](BSFixedString &arsError) {
                        char sError[1024];
                        BSsprintf(sError, sizeof(sError), "Assigning None to a non-object variable named \"%s\"",
                                  static_cast<const char *>(sVarName));
                        char sErrorWithStack[1024];
                        FormatError(pStack, sError, ErrorLogger::ERR_WARNING, sErrorWithStack, sizeof(sErrorWithStack));
                        arsError << sErrorWithStack;
                    },
                    ErrorLogger::ERR_WARNING);
            }
        } else if (!abAssignNoneOnMismatch) {
            rkErrorLogger.PostError(
                [this, sVarName](BSFixedString &arsError) {
                    char sError[1024];
                    BSsprintf(sError, sizeof(sError), "Mismatched types assigning to variable named \"%s\"",
                              static_cast<const char *>(sVarName));
                    char sErrorWithStack[1024];
                    FormatError(pStack, sError, ErrorLogger::ERR_ERROR, sErrorWithStack, sizeof(sErrorWithStack));
                    arsError << sErrorWithStack;
                },
                ErrorLogger::ERR_ERROR);
            bSuccess = false;
        } else {
            rkErrorLogger.PostError(
                [this, sVarName](BSFixedString &arsError) {
                    char sError[1024];
                    BSsprintf(sError, sizeof(sError), "Mismatched types assigning to variable named \"%s\" - assigning None",
                              static_cast<const char *>(sVarName));
                    char sErrorWithStack[1024];
                    FormatError(pStack, sError, ErrorLogger::ERR_WARNING, sErrorWithStack, sizeof(sErrorWithStack));
                    arsError << sErrorWithStack;
                },
                ErrorLogger::ERR_WARNING);
            arbForceNone = true;
        }
    }
    return bSuccess;
}

bool CodeTasklet::SetVariable(const ByteCode::Argument &aDestArgument, const Variable &aNewValue, bool aAssignNoneOnMismatch,
                              const BSTThreadScrapFunction<Variable *__cdecl(Variable &)> &aGetDestVar,
                              const BSTThreadScrapFunction<void __cdecl(Variable &)> &aLockFunc,
                              const BSTThreadScrapFunction<void __cdecl(Variable &)> &aUnlockFunc) {
    Variable *pTarget = nullptr;
    bool bIsSelf = false;
    bool bIsState = false;
    bool bSuccess = GetVarForArgument(aDestArgument, bIsSelf, bIsState, pTarget);

    ScopedVariableLock autoLock(pTarget, aLockFunc, aUnlockFunc);

    if (bSuccess && pTarget && aGetDestVar.Functor) {
        pTarget = aGetDestVar.Functor(*pTarget);
        bSuccess = pTarget != nullptr;
    }

    if (bIsSelf) {
        rkErrorLogger.PostError(
            [this](BSFixedString &arsError) {
                char sErrorText[1024];
                FormatError(pStack, "Self variable is read-only, cannot assign a value to it", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                arsError << sErrorText;
            },
            ErrorLogger::ERR_ERROR);
        bSuccess = false;
    } else if (bIsState) {
        Variable &kSelf = pTopFrame->QSelf();
        const BSTSmartPointer<Object> &pSelf = TypeTraits<const BSTSmartPointer<Object> &>::ExtractFromVariable(kSelf, rkVM);
        if (pSelf) {
            if (aNewValue.QType().GetRawType() == TypeInfo::STRING) {
                pSelf->sCurrentState = TypeTraits<const BSFixedString &>::ExtractFromVariable(aNewValue, rkVM);
            } else {
                rkErrorLogger.PostError(
                    [this](BSFixedString &arsError) {
                        char sErrorText[1024];
                        FormatError(pStack, "Cannot set an object to a non-string state", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                        arsError << sErrorText;
                    },
                    ErrorLogger::ERR_ERROR);
                bSuccess = false;
            }
        }
    }

    if (bSuccess && pTarget) {
        bool bForceNone = false;
        bSuccess = ValidateType(aDestArgument, pTarget->QType(), aNewValue.QType(), aAssignNoneOnMismatch, bForceNone);
        if (bSuccess) {
            // None keeps the type of the variable
            if (bForceNone || aNewValue.IsNone())
                pTarget->SetToNone();
            else
                *pTarget = aNewValue;
        }
    }
    return bSuccess;
}

bool CodeTasklet::SetVariable(const ByteCode::Argument &aDestArgument, const ByteCode::Argument &aNewValue, bool aAssignNoneOnMismatch,
                              const BSTThreadScrapFunction<Variable *__cdecl(Variable &)> &aGetDestVar,
                              const BSTThreadScrapFunction<void __cdecl(Variable &)> &aLockFunc,
                              const BSTThreadScrapFunction<void __cdecl(Variable &)> &aUnlockFunc) {
    Variable dummy;
    bool success = ConvertArgument(aNewValue, dummy);
    if (success)
        success = SetVariable(aDestArgument, dummy, aAssignNoneOnMismatch, aGetDestVar, aLockFunc, aUnlockFunc);
    return success;
}

bool CodeTasklet::CastAndSetVariable(const ByteCode::Argument &arDestArgument, const Variable &akNewValue) {
    Variable *kTarget = nullptr;
    bool bIsSelf = false;
    bool bIsState = false;
    bool bSuccess = GetVarForArgument(arDestArgument, bIsSelf, bIsState, kTarget);

    if (bIsSelf) {
        char sErrorText[1024];
        FormatError(pStack, "Self variable is read-only, cannot assign a value to it", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
        rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
        bSuccess = false;
    } else {
        if (bIsState) {
            Variable &kSelf = pTopFrame->QSelf();
            const BSTSmartPointer<Object> &pSelf = TypeTraits<const BSTSmartPointer<Object> &>::ExtractFromVariable(kSelf, rkVM);
            if (pSelf) {
                Variable kCastedValue = CastVariable(TypeInfo(TypeInfo::STRING), akNewValue, false);
                if (kCastedValue.QType().GetRawType() == TypeInfo::STRING)
                    pSelf->sCurrentState = TypeTraits<const BSFixedString &>::ExtractFromVariable(kCastedValue, rkVM);
            }
        }

        if (bSuccess && kTarget)
            *kTarget = CastVariable(kTarget->QType(), akNewValue, false);
    }
    return bSuccess;
}

Variable CodeTasklet::CastVariable(const TypeInfo &aTargetType, const Variable &aSource, bool abSilent) const {
    Variable kRetVal;
    if (aTargetType != aSource.QType()) {
        bool bCastSuccess = false;
        if (aSource.QType().GetRawType() == TypeInfo::VAR) {
            // cast what is in it
            kRetVal = CastVariable(aTargetType, aSource.AsVar(), true);
            bCastSuccess = true;
        } else {
            switch (aTargetType.GetRawType()) {
            case TypeInfo::NONE:
                bCastSuccess = true;
                break;
            case TypeInfo::OBJECT:
                if (aSource.QType().GetRawType() == TypeInfo::NONE) {
                    kRetVal = Variable(aTargetType);
                    bCastSuccess = true;
                } else if (aSource.QType().GetRawType() != TypeInfo::OBJECT) {
                    kRetVal = Variable(aTargetType);
                } else {
                    BSTSmartPointer<ObjectTypeInfo> pTargetType(aTargetType.GetObjectTypeInfo());
                    const BSTSmartPointer<Object> &pObj = TypeTraits<const BSTSmartPointer<Object> &>::ExtractFromVariable(aSource, rkVM);
                    if (pObj) {
                        BSTSmartPointer<Object> pCastedObj;
                        if (rkVM.CastObject(pObj, pTargetType, pCastedObj) && pCastedObj)
                            kRetVal.FromObject(pCastedObj, pTargetType);
                        else
                            kRetVal = Variable(aTargetType);
                    } else {
                        kRetVal = Variable(aTargetType);
                    }
                    bCastSuccess = true;
                }
                break;
            case TypeInfo::STRUCT:
                if (aSource.QType().GetRawType() == TypeInfo::NONE) {
                    kRetVal = Variable(aTargetType);
                    bCastSuccess = true;
                } else {
                    kRetVal = Variable(aTargetType);
                }
                break;
            case TypeInfo::STRING: {
                char sVarAsString[1024];
                aSource.CastToString(sVarAsString, sizeof(sVarAsString), false, false);
                kRetVal = TypeTraits<BSFixedString>::CreateVarFromValue(BSFixedString(sVarAsString), rkVM);
                bCastSuccess = true;
            } break;
            case TypeInfo::INT:
                switch (aSource.QType().GetRawType()) {
                case TypeInfo::STRING: {
                    const BSFixedString &sVal = TypeTraits<const BSFixedString &>::ExtractFromVariable(aSource, rkVM);
                    char *pEndPtr = nullptr;
                    const __int64 lValue = BSstrtol(sVal.QString(), &pEndPtr, 10);
                    kRetVal = TypeTraits<int>::CreateVarFromValue(static_cast<int>(lValue), rkVM);
                    bCastSuccess = true;
                } break;
                case TypeInfo::FLOAT: {
                    const float fVal = TypeTraits<float>::ExtractFromVariable(aSource, rkVM);
                    kRetVal = TypeTraits<int>::CreateVarFromValue(static_cast<int>(fVal), rkVM);
                    bCastSuccess = true;
                } break;
                case TypeInfo::BOOL: {
                    const bool bVal = TypeTraits<bool>::ExtractFromVariable(aSource, rkVM);
                    kRetVal = TypeTraits<int>::CreateVarFromValue(bVal ? 1 : 0, rkVM);
                    bCastSuccess = true;
                } break;
                }
                break;
            case TypeInfo::FLOAT:
                switch (aSource.QType().GetRawType()) {
                case TypeInfo::STRING: {
                    const BSFixedString &sVal = TypeTraits<const BSFixedString &>::ExtractFromVariable(aSource, rkVM);
                    char *pEndPtr = nullptr;
                    const double dValue = strtod(sVal.QString(), &pEndPtr);
                    kRetVal = TypeTraits<float>::CreateVarFromValue(static_cast<float>(dValue), rkVM);
                    bCastSuccess = true;
                } break;
                case TypeInfo::INT: {
                    const int iVal = TypeTraits<int>::ExtractFromVariable(aSource, rkVM);
                    kRetVal = TypeTraits<float>::CreateVarFromValue(static_cast<float>(iVal), rkVM);
                    bCastSuccess = true;
                } break;
                case TypeInfo::BOOL: {
                    const bool bVal = TypeTraits<bool>::ExtractFromVariable(aSource, rkVM);
                    kRetVal = TypeTraits<float>::CreateVarFromValue(bVal ? 1.0f : 0.0f, rkVM);
                    bCastSuccess = true;
                } break;
                }
                break;
            case TypeInfo::BOOL:
                kRetVal = TypeTraits<bool>::CreateVarFromValue(IsTrue(aSource), rkVM);
                bCastSuccess = true;
                break;
            case TypeInfo::VAR:
                bCastSuccess = !aSource.QType().QIsArrayType();
                if (bCastSuccess)
                    kRetVal = TypeTraits<Variable>::CreateVarFromValue(aSource, rkVM);
                break;
            }

            if (!bCastSuccess && aTargetType.QIsArrayType()) {
                TypeInfo sourceType = aSource.QType();
                if (sourceType.GetRawType() == TypeInfo::NONE) {
                    kRetVal = Variable(aTargetType);
                    bCastSuccess = true;
                } else if (sourceType.QIsArrayType()) {
                    BSTSmartPointer<Array> pArray = aSource.AsArrayReference();
                    bool bCreateNoneArray = true;
                    if (pArray) {
                        BSAutoLock<Array> autoLock(*pArray);
                        if (pArray->QElementCount() > 0) {
                            bCreateNoneArray = false;
                            BSTSmartPointer<Array> pNewArray;
                            if (rkVM.CreateArray(aTargetType, pArray->QElementCount(), pNewArray)) {
                                bCastSuccess = true;
                                TypeInfo elementType(aTargetType, false);
                                for (unsigned int uiCurElement = 0; uiCurElement < pArray->QElementCount(); ++uiCurElement)
                                    pNewArray->GetElementViaIndex(uiCurElement) =
                                        CastVariable(elementType, pArray->GetElementViaIndex(uiCurElement), false);
                                kRetVal = Variable(aTargetType);
                                kRetVal.FromArray(pNewArray);
                            }
                        }
                    }
                    if (bCreateNoneArray) {
                        bCastSuccess = true;
                        kRetVal = Variable(aTargetType);
                    }
                }
            }
        }

        if (!bCastSuccess && !abSilent) {
            rkErrorLogger.PostError(
                [this, aSource, aTargetType](BSFixedString &arsError) {
                    BSFixedString sSourceType, sTargetType;
                    TypeAsString(aSource.QType(), sSourceType);
                    TypeAsString(aTargetType, sTargetType);

                    char sError[1024];
                    BSsprintf(sError, sizeof(sError), "Cannot cast from %s to %s", static_cast<const char *>(sSourceType),
                              static_cast<const char *>(sTargetType));
                    char sErrorWithStack[1024];
                    FormatError(pStack, sError, ErrorLogger::ERR_ERROR, sErrorWithStack, sizeof(sErrorWithStack));
                    arsError << sErrorWithStack;
                },
                ErrorLogger::ERR_ERROR);
        }
    } else {
        kRetVal = aSource;
    }
    return kRetVal;
}

bool CodeTasklet::VarIsType(const TypeInfo &aTargetType, const Variable &aSource) const {
    bool bRetVal = aTargetType == aSource.QType();
    if (!bRetVal) {
        TypeInfo::RawType eSourceRawType = aSource.QType().GetRawType();
        if (eSourceRawType == TypeInfo::VAR) {
            bRetVal = VarIsType(aTargetType, aSource.AsVar());
        } else if (aSource.QType().QIsArrayType() && aTargetType.QIsArrayType()) {
            BSTSmartPointer<Array> pArray = aSource.AsArrayReference();
            if (pArray) {
                BSAutoLock<Array> autoLock(*pArray);
                if (pArray->QElementCount() > 0) {
                    bRetVal = true;
                    TypeInfo elementType(aTargetType, false);
                    for (unsigned int uiCurElement = 0; bRetVal && uiCurElement < pArray->QElementCount(); ++uiCurElement)
                        bRetVal = VarIsType(elementType, pArray->GetElementViaIndex(uiCurElement));
                }
            }
        } else if (aTargetType.GetRawType() == TypeInfo::OBJECT) {
            bRetVal = eSourceRawType == TypeInfo::NONE;
            if (!bRetVal && eSourceRawType == TypeInfo::OBJECT) {
                BSTSmartPointer<ObjectTypeInfo> pTargetObjType(aTargetType.GetObjectTypeInfo());
                const BSTSmartPointer<Object> &pObj = TypeTraits<const BSTSmartPointer<Object> &>::ExtractFromVariable(aSource, rkVM);
                if (pObj) {
                    bRetVal = rkVM.CanCastObject(pTargetObjType, pObj);
                } else {
                    // without an object only the types of the variables can tell: one has to be a parent of the other
                    BSTSmartPointer<ObjectTypeInfo> pSourceObjType(aSource.QType().GetObjectTypeInfo());
                    BSTSmartPointer<ObjectTypeInfo> pCurrentType = pSourceObjType;
                    while (!bRetVal && pCurrentType) {
                        bRetVal = pCurrentType == pTargetObjType;
                        pCurrentType->QParent(pCurrentType);
                    }
                    pCurrentType = pTargetObjType;
                    while (!bRetVal && pCurrentType) {
                        bRetVal = pCurrentType == pSourceObjType;
                        pCurrentType->QParent(pCurrentType);
                    }
                }
            }
        } else if (aTargetType.GetRawType() == TypeInfo::STRUCT) {
            bRetVal = eSourceRawType == TypeInfo::NONE;
        }
    }
    return bRetVal;
}

bool CodeTasklet::ConvertArgument(const ByteCode::Argument &akArg, Variable &akVariable) const {
    bool bSuccess = true;
    switch (akArg.QType()) {
    case ByteCode::Argument::None:
        akVariable = Variable::QNoneValue();
        break;
    case ByteCode::Argument::Var: {
        BSFixedString sVarName;
        akArg.GetVarName(sVarName);
        char sError[1024];
        BSsprintf(sError, sizeof(sError), "Argument variable \"%s\" was not successfully looked up", static_cast<const char *>(sVarName));
        char sErrorText[1024];
        FormatError(pStack, sError, ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
        rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
        bSuccess = false;
    } break;
    case ByteCode::Argument::StringLit: {
        BSFixedString sValue;
        akArg.GetStringLiteral(sValue);
        akVariable = TypeTraits<BSFixedString>::CreateVarFromValue(sValue, rkVM);
    } break;
    case ByteCode::Argument::IntLit: {
        int iValue;
        akArg.GetIntLiteral(iValue);
        akVariable = TypeTraits<int>::CreateVarFromValue(iValue, rkVM);
    } break;
    case ByteCode::Argument::FloatLit: {
        float fValue;
        akArg.GetFloatLiteral(fValue);
        akVariable = TypeTraits<float>::CreateVarFromValue(fValue, rkVM);
    } break;
    case ByteCode::Argument::BoolLit: {
        bool bValue;
        akArg.GetBoolLiteral(bValue);
        akVariable = TypeTraits<bool>::CreateVarFromValue(bValue, rkVM);
    } break;
    case ByteCode::Argument::LocalVar: {
        unsigned int uiVarIndex = 0;
        akArg.GetLocalVarIndex(uiVarIndex);
        akVariable = pTopFrame->GetVariable(uiVarIndex, uiFrameMemoryPage);
    } break;
    case ByteCode::Argument::MemberVar: {
        unsigned int uiVarIndex = 0;
        akArg.GetMemberVarIndex(uiVarIndex);
        switch (uiVarIndex) {
        case ByteCode::Argument::SelfIndex:
            akVariable = pTopFrame->QSelf();
            break;
        case ByteCode::Argument::StateIndex: {
            Variable &kSelf = pTopFrame->QSelf();
            const BSTSmartPointer<Object> &pSelf = TypeTraits<const BSTSmartPointer<Object> &>::ExtractFromVariable(kSelf, rkVM);
            if (pSelf) {
                akVariable = TypeTraits<BSFixedString>::CreateVarFromValue(pSelf->QState(), rkVM);
            } else {
                char sErrorText[1024];
                FormatError(pStack, "Static functions cannot retrieve object state", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
                bSuccess = false;
            }
        } break;
        default: {
            Variable &kSelf = pTopFrame->QSelf();
            if (TypeTraits<BSTSmartPointer<Object> >::TypeMatches(kSelf, rkVM) && !kSelf.IsNone()) {
                const BSTSmartPointer<Object> &pSelfObj = TypeTraits<const BSTSmartPointer<Object> &>::ExtractFromVariable(kSelf, rkVM);
                akVariable = pSelfObj->GetVariableViaIndex(uiVarIndex - ByteCode::Argument::NUM_RESERVED_MEMBER_VARS);
            } else {
                bSuccess = false;
            }
        } break;
        }
    } break;
    }
    return bSuccess;
}

bool CodeTasklet::GetVarForArgument(const ByteCode::Argument &akArg, bool &arbIsSelfVar, bool &arbIsStateVar, Variable *&arpVariable) const {
    bool bSuccess = false;
    arbIsSelfVar = false;
    arbIsStateVar = false;
    if (akArg.QType() == ByteCode::Argument::LocalVar) {
        unsigned int uiVarIndex = 0;
        akArg.GetLocalVarIndex(uiVarIndex);
        arpVariable = &pTopFrame->GetVariable(uiVarIndex, uiFrameMemoryPage);
        bSuccess = true;
    } else if (akArg.QType() == ByteCode::Argument::MemberVar) {
        unsigned int uiVarIndex = 0;
        akArg.GetMemberVarIndex(uiVarIndex);
        switch (uiVarIndex) {
        case ByteCode::Argument::SelfIndex:
            arpVariable = &pTopFrame->QSelf();
            arbIsSelfVar = true;
            bSuccess = true;
            break;
        case ByteCode::Argument::StateIndex: {
            Variable &kSelf = pTopFrame->QSelf();
            const BSTSmartPointer<Object> &pSelf = TypeTraits<const BSTSmartPointer<Object> &>::ExtractFromVariable(kSelf, rkVM);
            if (pSelf) {
                // the state is not a variable: the caller sets it
                arpVariable = nullptr;
                arbIsStateVar = true;
                bSuccess = true;
            } else {
                char sErrorText[1024];
                FormatError(pStack, "Static functions cannot set state", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
            }
        } break;
        default: {
            Variable &kSelf = pTopFrame->QSelf();
            if (TypeTraits<BSTSmartPointer<Object> >::TypeMatches(kSelf, rkVM) && !kSelf.IsNone()) {
                const BSTSmartPointer<Object> &pSelfObj = TypeTraits<const BSTSmartPointer<Object> &>::ExtractFromVariable(kSelf, rkVM);
                arpVariable = &pSelfObj->GetVariableViaIndex(uiVarIndex - ByteCode::Argument::NUM_RESERVED_MEMBER_VARS);
                bSuccess = true;
            } else {
                char sErrorText[1024];
                FormatError(pStack, "Static functions cannot set member variables", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
            }
        } break;
        }
    } else if (akArg.QType() == ByteCode::Argument::Var) {
        BSFixedString sVarName;
        akArg.GetVarName(sVarName);
        char sError[1024];
        BSsprintf(sError, sizeof(sError), "Attempting to manipulate variable \"%s\" was not successfully looked up",
                  static_cast<const char *>(sVarName));
        char sErrorText[1024];
        FormatError(pStack, sError, ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
        rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
    }
    return bSuccess;
}

bool CodeTasklet::GetArrayElement(Variable &arkArrayVar, int aiElementIndex, Variable *&arpVariable) const {
    bool bRetVal = false;
    arpVariable = nullptr;
    if (arkArrayVar.QType().QIsArrayType()) {
        BSTSmartPointer<Array> pArray = arkArrayVar.AsArrayReference();
        if (pArray) {
            const unsigned int uiElementCount = pArray->QElementCount();
            if (aiElementIndex < 0 || static_cast<unsigned int>(aiElementIndex) >= uiElementCount) {
                char sError[1024];
                BSsprintf(sError, sizeof(sError), "Array index %d is out of range (0-%u)", aiElementIndex,
                          uiElementCount > 0 ? uiElementCount - 1 : 0);
                char sErrorText[1024];
                FormatError(pStack, sError, ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
            } else {
                arpVariable = &pArray->GetElementViaIndex(aiElementIndex);
                bRetVal = true;
            }
        } else {
            char sErrorText[1024];
            FormatError(pStack, "Cannot access an element of a None array", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
            rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
        }
    } else {
        char sErrorText[1024];
        FormatError(pStack, "Cannot access an element of a non-array variable", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
        rkErrorLogger.PostError(sErrorText, ErrorLogger::ERR_ERROR);
        bRetVal = false;
    }
    return bRetVal;
}

bool CodeTasklet::GetStructVariable(Variable &arStructVar, const BSFixedString &asVarName, Variable *&arpVariable) const {
    bool bRetVal = false;
    arpVariable = nullptr;
    if (arStructVar.QType().GetRawType() == TypeInfo::STRUCT) {
        const StructTypeInfo *pStructTypeInfo = arStructVar.QType().GetStructTypeInfo();
        unsigned int uiVarIndex = pStructTypeInfo->GetVariableIndex(asVarName);
        if (uiVarIndex != StructTypeInfo::uiInvalidMemberVarIndexC) {
            BSTSmartPointer<Struct> pStruct = TypeTraits<const BSTSmartPointer<Struct> &>::ExtractFromVariable(arStructVar, rkVM);
            if (pStruct) {
                arpVariable = &pStruct->GetVariableViaIndex(uiVarIndex);
                bRetVal = true;
            } else {
                rkErrorLogger.PostError(
                    [this](BSFixedString &arsError) {
                        char sErrorText[1024];
                        FormatError(pStack, "Cannot access a variable of a None struct", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                        arsError << sErrorText;
                    },
                    ErrorLogger::ERR_ERROR);
            }
        } else {
            rkErrorLogger.PostError(
                [&pStructTypeInfo, &asVarName, this](BSFixedString &arsError) {
                    char sError[1024];
                    BSsprintf(sError, sizeof(sError), "Struct type %s does not contain a variable named %s",
                              static_cast<const char *>(pStructTypeInfo->QName()), static_cast<const char *>(asVarName));
                    char sErrorWithStack[1024];
                    FormatError(pStack, sError, ErrorLogger::ERR_ERROR, sErrorWithStack, sizeof(sErrorWithStack));
                    arsError << sErrorWithStack;
                },
                ErrorLogger::ERR_ERROR);
        }
    } else {
        rkErrorLogger.PostError(
            [this](BSFixedString &arsError) {
                char sErrorText[1024];
                FormatError(pStack, "Cannot access a member variable of a non-struct variable", ErrorLogger::ERR_ERROR, sErrorText, sizeof(sErrorText));
                arsError << sErrorText;
            },
            ErrorLogger::ERR_ERROR);
    }
    return bRetVal;
}

bool CodeTasklet::IsTrue(const Variable &aVariable) const {
    bool bValue = false;
    if (aVariable.QType().QIsArrayType()) {
        // an array is true when it has elements
        BSTSmartPointer<Array> pArray = aVariable.AsArrayReference();
        bValue = pArray;
        if (bValue) {
            BSAutoLock<Array> autoLock(*pArray);
            bValue = pArray->QElementCount() > 0;
        }
    } else {
        switch (aVariable.QType().GetRawType()) {
        case TypeInfo::OBJECT: {
            const BSTSmartPointer<Object> &pTemp = TypeTraits<const BSTSmartPointer<Object> &>::ExtractFromVariable(aVariable, rkVM);
            bValue = pTemp;
        } break;
        case TypeInfo::STRUCT: {
            const BSTSmartPointer<Struct> &pTemp = TypeTraits<const BSTSmartPointer<Struct> &>::ExtractFromVariable(aVariable, rkVM);
            bValue = pTemp;
        } break;
        case TypeInfo::STRING: {
            const BSFixedString &sTemp = TypeTraits<const BSFixedString &>::ExtractFromVariable(aVariable, rkVM);
            bValue = sTemp != BSFixedString::QEmptyString();
        } break;
        case TypeInfo::INT: {
            const int iTemp = TypeTraits<int>::ExtractFromVariable(aVariable, rkVM);
            bValue = iTemp != 0;
        } break;
        case TypeInfo::FLOAT: {
            const float fTemp = TypeTraits<float>::ExtractFromVariable(aVariable, rkVM);
            bValue = fabsf(fTemp) >= 0.0001f;
        } break;
        case TypeInfo::BOOL:
            bValue = TypeTraits<bool>::ExtractFromVariable(aVariable, rkVM);
            break;
        case TypeInfo::VAR: {
            Variable internalVar = TypeTraits<Variable>::ExtractFromVariable(aVariable, rkVM);
            bValue = IsTrue(internalVar);
        } break;
        }
    }
    return bValue;
}

int CodeTasklet::CompareVariables(const Variable &akVar1, const Variable &akVar2) const {
    int iRetVal = 0;
    if (akVar1.QType().QIsArrayType()) {
        BSTSmartPointer<Array> pArray1 = akVar1.AsArrayReference();
        BSTSmartPointer<Array> pArray2 = akVar2.AsArrayReference();
        if (pArray1 && pArray2) {
            BSAutoLock<Array> arrayLock1(*pArray1);
            BSAutoLock<Array> arrayLock2(*pArray2);
            if (pArray1->QElementCount() == pArray2->QElementCount()) {
                for (unsigned int uiCurElement = 0; uiCurElement < pArray1->QElementCount() && iRetVal == 0; ++uiCurElement)
                    iRetVal = CompareVariables(pArray1->GetElementViaIndex(uiCurElement), pArray2->GetElementViaIndex(uiCurElement));
            } else {
                iRetVal = -1;
            }
        } else if (pArray1) {
            // None is equal to an empty array
            BSAutoLock<Array> arrayLock1(*pArray1);
            iRetVal = pArray1->QElementCount() > 0 ? -1 : 0;
        } else if (pArray2) {
            BSAutoLock<Array> arrayLock2(*pArray2);
            iRetVal = pArray2->QElementCount() > 0 ? -1 : 0;
        }
    } else {
        switch (akVar1.QType().GetRawType()) {
        case TypeInfo::OBJECT: {
            const BSTSmartPointer<Object> &pObj1 = TypeTraits<const BSTSmartPointer<Object> &>::ExtractFromVariable(akVar1, rkVM);
            const BSTSmartPointer<Object> &pObj2 = TypeTraits<const BSTSmartPointer<Object> &>::ExtractFromVariable(akVar2, rkVM);
            if (pObj1 != pObj2) {
                if (!pObj1 || !pObj2)
                    iRetVal = -1;
                else
                    iRetVal = pObj1->GetBoundToSameCObject(*pObj2) ? 0 : -1;
            }
        } break;
        case TypeInfo::STRUCT: {
            const BSTSmartPointer<Struct> &pStruct1 = TypeTraits<const BSTSmartPointer<Struct> &>::ExtractFromVariable(akVar1, rkVM);
            const BSTSmartPointer<Struct> &pStruct2 = TypeTraits<const BSTSmartPointer<Struct> &>::ExtractFromVariable(akVar2, rkVM);
            if (pStruct1 == pStruct2) {
                iRetVal = 0;
            } else if (pStruct1 || pStruct2) {
                iRetVal = -1;
            } else {
                BSTSmartPointer<StructTypeInfo> pType1;
                BSTSmartPointer<StructTypeInfo> pType2;
                pStruct1->QStructType(pType1);
                pStruct2->QStructType(pType2);
                if (pType1 == pType2) {
                    BSAutoLock<Struct> structLock1(*pStruct1);
                    BSAutoLock<Struct> structLock2(*pStruct2);
                    for (unsigned int uiCurVar = 0; uiCurVar < pType1->QVariableCount() && iRetVal == 0; ++uiCurVar)
                        iRetVal = CompareVariables(pStruct1->GetVariableViaIndex(uiCurVar), pStruct2->GetVariableViaIndex(uiCurVar));
                } else {
                    iRetVal = -1;
                }
            }
        } break;
        case TypeInfo::STRING: {
            const BSFixedString &sVal1 = TypeTraits<const BSFixedString &>::ExtractFromVariable(akVar1, rkVM);
            const BSFixedString &sVal2 = TypeTraits<const BSFixedString &>::ExtractFromVariable(akVar2, rkVM);
            iRetVal = BSstricmp(sVal1.QString(), sVal2.QString());
        } break;
        case TypeInfo::INT: {
            const int iVal1 = TypeTraits<int>::ExtractFromVariable(akVar1, rkVM);
            const int iVal2 = TypeTraits<int>::ExtractFromVariable(akVar2, rkVM);
            iRetVal = iVal1 - iVal2;
        } break;
        case TypeInfo::FLOAT: {
            const float fVal1 = TypeTraits<float>::ExtractFromVariable(akVar1, rkVM);
            const float fVal2 = TypeTraits<float>::ExtractFromVariable(akVar2, rkVM);
            const float fDiff = fVal1 - fVal2;
            if (fabsf(fDiff) > 0.0001f)
                iRetVal = fDiff < 0.0f ? -1 : 1;
        } break;
        case TypeInfo::BOOL: {
            const bool bVal1 = TypeTraits<bool>::ExtractFromVariable(akVar1, rkVM);
            const bool bVal2 = TypeTraits<bool>::ExtractFromVariable(akVar2, rkVM);
            iRetVal = bVal1 == bVal2 ? 0 : -1;
        } break;
        case TypeInfo::VAR:
            // a variable holds the value itself, never a var
            iRetVal = -1;
            break;
        }
    }
    return iRetVal;
}

int CodeTasklet::FindArrayElementImpl(const BSTSmartPointer<Array> &aspArray, int aStartIndex, bool aReverseFind,
                                      const BSTThreadScrapFunction<bool __cdecl(const Variable &)> aIsTarget) {
    int foundIndex = -1;
    if (aspArray) {
        BSAutoLock<Array> autoLock(*aspArray);
        if (aspArray->QElementCount() > 0) {
            // -1 is the last element for a search from the end
            if (aReverseFind && aStartIndex == -1)
                aStartIndex = aspArray->QElementCount() - 1;

            if (aStartIndex >= 0 && static_cast<unsigned int>(aStartIndex) < aspArray->QElementCount()) {
                for (int curElement = aStartIndex;
                     foundIndex < 0 && (aReverseFind ? curElement >= 0 : static_cast<unsigned int>(curElement) < aspArray->QElementCount());
                     aReverseFind ? --curElement : ++curElement) {
                    if (aIsTarget.Functor(aspArray->GetElementViaIndex(curElement)))
                        foundIndex = curElement;
                }
            } else {
                rkErrorLogger.PostError(
                    [&aStartIndex, &aReverseFind, &aspArray, this](BSFixedString &arsError) {
                        char sError[1024];
                        BSsprintf(sError, sizeof(sError), "Array start index %d is out of range (%d-%u)", aStartIndex, aReverseFind ? -1 : 0,
                                  aspArray->QElementCount() - 1);
                        char sErrorWithStack[1024];
                        FormatError(pStack, sError, ErrorLogger::ERR_ERROR, sErrorWithStack, sizeof(sErrorWithStack));
                        arsError << sErrorWithStack;
                    },
                    ErrorLogger::ERR_ERROR);
            }
        }
    }
    return foundIndex;
}

void CodeTasklet::SetupFromStack(BSBitReader &arOutInstructionStream) {
    pInstructionDataStart = nullptr;
    ubJumpBitCount = 0;
    ubLocalVarBitCount = 0;
    ubMemberVarBitCount = 0;
    uiInstructionDataBitCount = 0;
    uiFrameMemoryPage = 0;
    pTopFrame = pStack->QTopFrame();

    if (pTopFrame && pTopFrame->QInstructionsValid()) {
        BSTSmartPointer<IFunction> pFunc;
        pTopFrame->QOwningFunction(pFunc);
        if (pFunc) {
            // only script functions have frames with valid instructions
            const ByteCode::PackedInstructionStream *pInstructions = &static_cast<ScriptFunction *>(pFunc.GetPtr())->QInstructions();
            if (pInstructions) {
                pInstructionDataStart = pInstructions->QInstructionData();
                if (pInstructionDataStart) {
                    ubJumpBitCount = pInstructions->QJumpTargetBitCount();
                    ubLocalVarBitCount = pInstructions->QLocalVariableBitCount();
                    ubMemberVarBitCount = pInstructions->QMemberVariableBitCount();
                    uiInstructionDataBitCount = pInstructions->QInstructionDataBitCount();
                    arOutInstructionStream = BSBitReader(pInstructionDataStart, pTopFrame->QInstructionPointer());
                }
            }
        }
        uiFrameMemoryPage = pStack->GetPageForFrame(pTopFrame);
    }
}

}}  // namespace BSScript::Internal
