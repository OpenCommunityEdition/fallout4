#include "bscore/bsscraparray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscrapset.h"
#include "bsscript/bsscriptinternalifunccallquery.h"
#include "bsscript/bsscriptinternalvirtualmachine.h"
#include "bsscript/bsscriptinternalvirtualmachine.local.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"

namespace BSScript { namespace Internal { namespace {

FreezeStacksFunctor::FreezeStacksFunctor() {}

ThawStacksFunctor::ThawStacksFunctor() {}

DumpEmptyWaitingCallsFunctor::DumpEmptyWaitingCallsFunctor(BSTScrapSet<unsigned int> &arkStacksAlreadyDumped, ErrorLogger &arkErrorLogger) : rkStacksAlreadyDumped(arkStacksAlreadyDumped), rkErrorLogger(arkErrorLogger) {}

DumpRunningStacksFunctor::DumpRunningStacksFunctor(const BSTScrapSet<unsigned int> &akStacksAlreadyDumped, ErrorLogger &arkErrorLogger) : kStacksAlreadyDumped(akStacksAlreadyDumped), rkErrorLogger(arkErrorLogger) {}

PreSaveFunctor::PreSaveFunctor(IVMSaveLoadInterface &arSaveLoadInterface, const IVirtualMachine &aVM) : rSaveLoadInterface(arSaveLoadInterface), TheVM(aVM), uiObjectCount(0), uiStructCount(0), uiArrayCount(0) {}

WriteObjectTableEntryFunctor::WriteObjectTableEntryFunctor(BSStorage &arkStorage, const IHandleReaderWriter &akHandleReaderWriter, const IObjectHandlePolicy &akHandlePolicy, const IVMSaveLoadInterface &akSaveLoadInterface, const IVirtualMachine &akVM, unsigned __int64 akObjHandle) : rkStorage(arkStorage), kHandleReaderWriter(akHandleReaderWriter), kHandlePolicy(akHandlePolicy), kSaveLoadInterface(akSaveLoadInterface), kVM(akVM), kObjHandle(akObjHandle), bSuccess(true) {}

WriteObjectTableFunctor::WriteObjectTableFunctor(BSStorage &arkStorage, const IHandleReaderWriter &akHandleReaderWriter, const IObjectHandlePolicy &akHandlePolicy, const IVMSaveLoadInterface &akSaveLoadInterface, const IVirtualMachine &akVM) : rkStorage(arkStorage), kHandleReaderWriter(akHandleReaderWriter), kHandlePolicy(akHandlePolicy), kSaveLoadInterface(akSaveLoadInterface), kVM(akVM), bSuccess(true) {}

WriteDetachedObjectTableFunctor::WriteDetachedObjectTableFunctor(BSStorage &arkStorage, const IVMSaveLoadInterface &akSaveLoadInterface, const IVirtualMachine &akVM) : rkStorage(arkStorage), kSaveLoadInterface(akSaveLoadInterface), kVM(akVM), bSuccess(true) {}

WriteArrayTableFunctor::WriteArrayTableFunctor(BSStorage &arStorage, const IVMSaveLoadInterface &aSaveLoadInterface, const IVirtualMachine &aVM) : rStorage(arStorage), SaveLoadInterface(aSaveLoadInterface), TheVM(aVM), bSuccess(true) {}

WriteStackTableFunctor::WriteStackTableFunctor(BSStorage &arkStorage, const IVirtualMachine &akVM) : rkStorage(arkStorage), kVM(akVM), bSuccess(true) {}

WriteSingleObjectFunctor::WriteSingleObjectFunctor(BSStorage &arkStorage, const IObjectHandlePolicy &akHandlePolicy, const IVMSaveLoadInterface &akSaveLoadInterface, const IVirtualMachine &akVM, unsigned __int64 akObjHandle) : rkStorage(arkStorage), kHandlePolicy(akHandlePolicy), kSaveLoadInterface(akSaveLoadInterface), kVM(akVM), kObjHandle(akObjHandle), bSuccess(true) {}

WriteObjectsFunctor::WriteObjectsFunctor(BSStorage &arkStorage, const IObjectHandlePolicy &akHandlePolicy, const IVirtualMachine &akVM, const IVMSaveLoadInterface &akSaveLoadInterface) : rkStorage(arkStorage), kHandlePolicy(akHandlePolicy), kVM(akVM), kSaveLoadInterface(akSaveLoadInterface), bSuccess(true) {}

WriteArraysFunctor::WriteArraysFunctor(BSStorage &arkStorage, const IVMSaveLoadInterface &akSaveLoadInterface, const IVirtualMachine &akVM) : rkStorage(arkStorage), kSaveLoadInterface(akSaveLoadInterface), kVM(akVM), bSuccess(true) {}

WriteStacksFunctor::WriteStacksFunctor(BSStorage &arkStorage, const IObjectHandlePolicy &akHandlePolicy, const IVMSaveLoadInterface &akSaveLoadInterface, const IVirtualMachine &akVM, const IStackCallbackSaveInterface &arkStackCallbackSaveInterface) : rkStorage(arkStorage), kHandlePolicy(akHandlePolicy), kSaveLoadInterface(akSaveLoadInterface), kVM(akVM), rkStackCallbackSaveInterface(arkStackCallbackSaveInterface), bSuccess(true) {}

WriteFunctionMsgFunctor::WriteFunctionMsgFunctor(BSStorage &arkStorage, const IVMSaveLoadInterface &akSaveLoadInterface) : rkStorage(arkStorage), kSaveLoadInterface(akSaveLoadInterface), bSuccess(true) {}

WriteSuspendedStackFunctor::WriteSuspendedStackFunctor(BSStorage &arkStorage, const IVMSaveLoadInterface &akSaveLoadInterface) : rkStorage(arkStorage), kSaveLoadInterface(akSaveLoadInterface), bSuccess(true) {}

WriteEventRelayFunctor::WriteEventRelayFunctor(BSStorage &arkStorage, const IHandleReaderWriter &akHandleReaderWriter, const IVMSaveLoadInterface &akSaveLoadInterface) : rkStorage(arkStorage), kHandleReaderWriter(akHandleReaderWriter), kSaveLoadInterface(akSaveLoadInterface), bSuccess(true) {}

CollectObjectTypesFunctor::CollectObjectTypesFunctor(BSScrapArray<BSFixedString> &arkTargetArray) : rkTargetArray(arkTargetArray), uiCurIndex(0) {}

const BSScrapArray<SuspendedStack> &DeadlockedStacksCollectionFunctor::QDeadlockedStacks() const {
    return kDeadlockedStacks;
}

BuildChildReferenceFunctor::BuildChildReferenceFunctor(BSTHashMap<BSFixedString, BSTSmartPointer<ScriptNode, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> &arkChildScriptReference) : rkReference(arkChildScriptReference) {}

RemoveAllEventRelaysFunctor::RemoveAllEventRelaysFunctor(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &apDestObj) : pDestObj(apDestObj) {}

}}}  // namespace BSScript::Internal

namespace BSScript { namespace Internal {

void SuspendedStack::PreSave(IVMSaveLoadInterface &arkSaveLoadInterface) const {
    if (pFuncCallQuery)
        pFuncCallQuery->PreSave(arkSaveLoadInterface);
}

}}  // namespace BSScript::Internal
