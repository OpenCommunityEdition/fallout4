#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/bstscrapset.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsscript/bsscriptarray.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptinternalcodetasklet.h"
#include "bsscript/bsscriptinternaleventrelay.h"
#include "bsscript/bsscriptinternalifunccallquery.h"
#include "bsscript/bsscriptinternalvirtualmachine.h"
#include "bsscript/bsscriptinternalvirtualmachine.local.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptlinkerprocessor.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscriptstruct.h"
#include "bsscript/bsscriptstructtypeinfo.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/tesforms/gameplay/genericstack.h"

#undef BS_FILE
#define BS_FILE "BSScriptInternalVirtualMachine.cpp"
extern MEM_CONTEXT etMemContextS;
extern __declspec(thread) MEM_CONTEXT etMemContextS;

namespace BSScript { namespace Internal { namespace {

BSFixedString sOnInitEventNameC("OnInit");

FreezeStacksFunctor::FreezeStacksFunctor() {}

BSContainer::ForEachResult FreezeStacksFunctor::operator()(unsigned int auiValue,
                                                         const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) {
    arTSmartPointer->SetFreezeState(Stack::FREEZE_FREEZING);
    return BSContainer::Continue;
}

ThawStacksFunctor::ThawStacksFunctor() {}

BSContainer::ForEachResult ThawStacksFunctor::operator()(unsigned int auiValue,
                                                       const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) {
    if (arTSmartPointer->QState() != Stack::STATE_RUNNING)
        arTSmartPointer->SetFreezeState(Stack::FREEZE_UNFROZEN);
    return BSContainer::Continue;
}

DumpEmptyWaitingCallsFunctor::DumpEmptyWaitingCallsFunctor(BSTScrapSet<unsigned int> &arkStacksAlreadyDumped,
                                                           ErrorLogger &arkErrorLogger) : rkStacksAlreadyDumped(arkStacksAlreadyDumped),
                                                           rkErrorLogger(arkErrorLogger) {}

DumpRunningStacksFunctor::DumpRunningStacksFunctor(const BSTScrapSet<unsigned int> &akStacksAlreadyDumped, ErrorLogger &arkErrorLogger) :
                                                   kStacksAlreadyDumped(akStacksAlreadyDumped), rkErrorLogger(arkErrorLogger) {}

PreSaveFunctor::PreSaveFunctor(IVMSaveLoadInterface &arSaveLoadInterface, const IVirtualMachine &aVM) :
                               rSaveLoadInterface(arSaveLoadInterface), TheVM(aVM), uiObjectCount(0), uiStructCount(0), uiArrayCount(0) {}

unsigned int PreSaveFunctor::QObjectCount() const {
    return uiObjectCount;
}

unsigned int PreSaveFunctor::QStructCount() const {
    return uiStructCount;
}

unsigned int PreSaveFunctor::QArrayCount() const {
    return uiArrayCount;
}

BSContainer::ForEachResult PreSaveFunctor::operator()(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &aMsg) {
    if (aMsg)
        aMsg->PreSave(rSaveLoadInterface);
    return BSContainer::Continue;
}

BSContainer::ForEachResult PreSaveFunctor::operator()(const BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount> &aMsg) {
    ++uiStructCount;
    if (aMsg)
        aMsg->PreSave(rSaveLoadInterface);
    return BSContainer::Continue;
}

BSContainer::ForEachResult PreSaveFunctor::operator()(const BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount> &aMsg) {
    ++uiArrayCount;
    if (aMsg)
        aMsg->PreSave(rSaveLoadInterface);
    return BSContainer::Continue;
}

BSContainer::ForEachResult PreSaveFunctor::operator()(unsigned int auiValue,
                                                    const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) {
    if (arTSmartPointer)
        arTSmartPointer->PreSave(rSaveLoadInterface, TheVM);
    return BSContainer::Continue;
}

BSContainer::ForEachResult PreSaveFunctor::operator()(const FunctionMessage &aMsg) {
    if (aMsg.pFuncQuery)
        aMsg.pFuncQuery->PreSave(rSaveLoadInterface);
    return BSContainer::Continue;
}

BSContainer::ForEachResult PreSaveFunctor::operator()(const SuspendedStack &aMsg) {
    if (aMsg.pFuncCallQuery)
        aMsg.pFuncCallQuery->PreSave(rSaveLoadInterface);
    return BSContainer::Continue;
}

BSContainer::ForEachResult PreSaveFunctor::operator()(unsigned __int64 aiValue,
                                                    const BSTSmartPointer<EventRelay, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) {
    if (arTSmartPointer)
        arTSmartPointer->PreSave(rSaveLoadInterface);
    return BSContainer::Continue;
}

WriteObjectTableEntryFunctor::WriteObjectTableEntryFunctor(BSStorage &arkStorage, const IHandleReaderWriter &akHandleReaderWriter,
                                                           const IObjectHandlePolicy &akHandlePolicy,
                                                           const IVMSaveLoadInterface &akSaveLoadInterface, const IVirtualMachine &akVM,
                                                           unsigned __int64 akObjHandle) : rkStorage(arkStorage),
                                                           kHandleReaderWriter(akHandleReaderWriter), kHandlePolicy(akHandlePolicy),
                                                           kSaveLoadInterface(akSaveLoadInterface), kVM(akVM), kObjHandle(akObjHandle),
                                                           bSuccess(true) {}

bool WriteObjectTableEntryFunctor::QSuccess() const {
    return bSuccess;
}

WriteObjectTableFunctor::WriteObjectTableFunctor(BSStorage &arkStorage, const IHandleReaderWriter &akHandleReaderWriter,
                                                 const IObjectHandlePolicy &akHandlePolicy,
                                                 const IVMSaveLoadInterface &akSaveLoadInterface, const IVirtualMachine &akVM) :
                                                 rkStorage(arkStorage), kHandleReaderWriter(akHandleReaderWriter),
                                                 kHandlePolicy(akHandlePolicy), kSaveLoadInterface(akSaveLoadInterface), kVM(akVM),
                                                 bSuccess(true) {}

bool WriteObjectTableFunctor::QSuccess() const {
    return bSuccess;
}

WriteDetachedObjectTableFunctor::WriteDetachedObjectTableFunctor(BSStorage &arkStorage, const IVMSaveLoadInterface &akSaveLoadInterface,
                                                                 const IVirtualMachine &akVM) : rkStorage(arkStorage),
                                                                 kSaveLoadInterface(akSaveLoadInterface), kVM(akVM), bSuccess(true) {}

bool WriteDetachedObjectTableFunctor::QSuccess() const {
    return bSuccess;
}

WriteArrayTableFunctor::WriteArrayTableFunctor(BSStorage &arStorage, const IVMSaveLoadInterface &aSaveLoadInterface,
                                               const IVirtualMachine &aVM) : rStorage(arStorage), SaveLoadInterface(aSaveLoadInterface),
                                               TheVM(aVM), bSuccess(true) {}

bool WriteArrayTableFunctor::QSuccess() const {
    return bSuccess;
}

WriteStackTableFunctor::WriteStackTableFunctor(BSStorage &arkStorage, const IVirtualMachine &akVM) : rkStorage(arkStorage), kVM(akVM),
                                               bSuccess(true) {}

bool WriteStackTableFunctor::QSuccess() const {
    return bSuccess;
}

WriteSingleObjectFunctor::WriteSingleObjectFunctor(BSStorage &arkStorage, const IObjectHandlePolicy &akHandlePolicy,
                                                   const IVMSaveLoadInterface &akSaveLoadInterface, const IVirtualMachine &akVM,
                                                   unsigned __int64 akObjHandle) : rkStorage(arkStorage), kHandlePolicy(akHandlePolicy),
                                                   kSaveLoadInterface(akSaveLoadInterface), kVM(akVM), kObjHandle(akObjHandle),
                                                   bSuccess(true) {}

bool WriteSingleObjectFunctor::QSuccess() const {
    return bSuccess;
}

WriteObjectsFunctor::WriteObjectsFunctor(BSStorage &arkStorage, const IObjectHandlePolicy &akHandlePolicy, const IVirtualMachine &akVM,
                                         const IVMSaveLoadInterface &akSaveLoadInterface) : rkStorage(arkStorage),
                                         kHandlePolicy(akHandlePolicy), kVM(akVM), kSaveLoadInterface(akSaveLoadInterface),
                                         bSuccess(true) {}

bool WriteObjectsFunctor::QSuccess() const {
    return bSuccess;
}

WriteArraysFunctor::WriteArraysFunctor(BSStorage &arkStorage, const IVMSaveLoadInterface &akSaveLoadInterface,
                                       const IVirtualMachine &akVM) : rkStorage(arkStorage), kSaveLoadInterface(akSaveLoadInterface),
                                       kVM(akVM), bSuccess(true) {}

bool WriteArraysFunctor::QSuccess() const {
    return bSuccess;
}

WriteStacksFunctor::WriteStacksFunctor(BSStorage &arkStorage, const IObjectHandlePolicy &akHandlePolicy,
                                       const IVMSaveLoadInterface &akSaveLoadInterface, const IVirtualMachine &akVM,
                                       const IStackCallbackSaveInterface &arkStackCallbackSaveInterface) : rkStorage(arkStorage),
                                       kHandlePolicy(akHandlePolicy), kSaveLoadInterface(akSaveLoadInterface), kVM(akVM),
                                       rkStackCallbackSaveInterface(arkStackCallbackSaveInterface), bSuccess(true) {}

bool WriteStacksFunctor::QSuccess() const {
    return bSuccess;
}

WriteFunctionMsgFunctor::WriteFunctionMsgFunctor(BSStorage &arkStorage, const IVMSaveLoadInterface &akSaveLoadInterface) :
                                                 rkStorage(arkStorage), kSaveLoadInterface(akSaveLoadInterface), bSuccess(true) {}

bool WriteFunctionMsgFunctor::QSuccess() const {
    return bSuccess;
}

WriteSuspendedStackFunctor::WriteSuspendedStackFunctor(BSStorage &arkStorage, const IVMSaveLoadInterface &akSaveLoadInterface) :
                                                       rkStorage(arkStorage), kSaveLoadInterface(akSaveLoadInterface), bSuccess(true) {}

bool WriteSuspendedStackFunctor::QSuccess() const {
    return bSuccess;
}

WriteEventRelayFunctor::WriteEventRelayFunctor(BSStorage &arkStorage, const IHandleReaderWriter &akHandleReaderWriter,
                                               const IVMSaveLoadInterface &akSaveLoadInterface) : rkStorage(arkStorage),
                                               kHandleReaderWriter(akHandleReaderWriter), kSaveLoadInterface(akSaveLoadInterface),
                                               bSuccess(true) {}

bool WriteEventRelayFunctor::QSuccess() const {
    return bSuccess;
}

CollectObjectTypesFunctor::CollectObjectTypesFunctor(BSScrapArray<BSFixedString> &arkTargetArray) : rkTargetArray(arkTargetArray),
                                                     uiCurIndex(0) {}

BSContainer::ForEachResult CollectObjectTypesFunctor::operator()(const BSFixedString &arFixedString, unsigned int auiValue) {
    rkTargetArray[uiCurIndex] = arFixedString;
    ++uiCurIndex;
    return BSContainer::Continue;
}

DeadlockedStacksCollectionFunctor::DeadlockedStacksCollectionFunctor(const BSTScrapSet<unsigned int> &akPotentiallyDeadlockedStacks) :
                                                                     kPotentiallyDeadlockedStacks(akPotentiallyDeadlockedStacks) {}

const BSScrapArray<SuspendedStack> &DeadlockedStacksCollectionFunctor::QDeadlockedStacks() const {
    return kDeadlockedStacks;
}

ScriptNode::ScriptNode(const BSFixedString &asName) : sScriptName(asName) {}

BuildChildReferenceFunctor::BuildChildReferenceFunctor(BSTHashMap<BSFixedString,
                                                       BSTSmartPointer<ScriptNode, BSTSmartPointerIntrusiveRefCount>,
                                                       BSTDefaultScatterTable> &arkChildScriptReference) :
                                                       rkReference(arkChildScriptReference) {}

BSContainer::ForEachResult BuildReloadListFunctor::operator()(const BSFixedString &asScriptName) {
    ProcessType(asScriptName);
    return BSContainer::Continue;
}

RemoveAllEventRelaysFunctor::RemoveAllEventRelaysFunctor(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &apDestObj) :
                                                         pDestObj(apDestObj) {}

}}}  // namespace BSScript::Internal

namespace BSScript { namespace Internal {

void FunctionMessage::PreSave(IVMSaveLoadInterface &arkSaveLoadInterface) const {
    if (pFuncQuery)
        pFuncQuery->PreSave(arkSaveLoadInterface);
}

void SuspendedStack::PreSave(IVMSaveLoadInterface &arkSaveLoadInterface) const {
    if (pFuncCallQuery)
        pFuncCallQuery->PreSave(arkSaveLoadInterface);
}

void VMProcess(void *apData) {
    static_cast<CodeTasklet *>(apData)->Process();
}

bool VirtualMachine::Initialize() {
    bInitialized = true;
    return true;
}

void VirtualMachine::SetLoader(ILoader *apNewLoader) {
    BSAutoLock<BSSpinLock> autoLock(kTypeInfoLock);
    kLinker.SetLoader(apNewLoader);
}

void VirtualMachine::SetLinkedCallback(ITypeLinkedCallback *apTypeLinkedCallback) {
    BSAutoLock<BSSpinLock> autoLock(kTypeInfoLock);
    kLinker.SetLinkedCallback(apTypeLinkedCallback);
}

void VirtualMachine::SetOverstressed(bool abOverstressed) {
    bOverstressed = abOverstressed;
}

bool VirtualMachine::GetScriptObjectType(const BSFixedString &auiTypeID,
                                         BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &arObjType) {
    AutoMemContext memContext(MC_VM_SYSTEM, true, BS_FILE, 1872);
    BSAutoLock<BSSpinLock> autoLock(kTypeInfoLock);
    return GetObjectTypeImpl(auiTypeID, arObjType);
}

bool VirtualMachine::GetScriptStructType(const BSFixedString &asStructTypeName,
                                         BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> &arStructType) {
    AutoMemContext memContext(MC_VM_SYSTEM, true, BS_FILE, 2010);
    BSAutoLock<BSSpinLock> autoLock(kTypeInfoLock);
    return GetStructTypeImpl(asStructTypeName, arStructType);
}

}}  // namespace BSScript::Internal

bool BSScript::Internal::VirtualMachine::CreateArray(BSScript::TypeInfo::RawType aeElementType,
    const BSFixedString &asElementObjectTypeName, unsigned int auiElementCount, BSTSmartPointer<BSScript::Array> &arNewArray) {
    TypeInfo newType(aeElementType);
    bool bsuccess = true;
    if (aeElementType == TypeInfo::OBJECT) {
        BSTSmartPointer<ObjectTypeInfo> pobjType;
        bsuccess = GetScriptObjectType(asElementObjectTypeName, pobjType) && pobjType.GetPtr();
        if (bsuccess)
            newType = TypeInfo(pobjType, false);
    } else if (aeElementType == TypeInfo::STRUCT) {
        BSTSmartPointer<StructTypeInfo> pstructType;
        bsuccess = GetScriptStructType(asElementObjectTypeName, pstructType) && pstructType.GetPtr();
        if (bsuccess)
            newType = TypeInfo(pstructType, false);
    }
    if (bsuccess) {
        BSAutoLock<BSSpinLock> autoLock(kArraysLock);
        bsuccess = CreateArrayImpl(newType, auiElementCount, arNewArray);
    }
    return bsuccess;
}

namespace BSScript { namespace Internal {

unsigned short VirtualMachine::GetSaveGameVersion() const {
    return usCurrentSaveGameVersion;
}

void VirtualMachine::CleanupSave() {
    AutoMemContext memContext(MC_VM_SYSTEM, true, BS_FILE, 2639);
    uiSaveStructCount = 0;
    uiSaveArrayCount = 0;
    uiSaveObjectCount = 0;
    kWritableStringTable.Clear();
    kWritableTypeTable.Clear();
}

}}  // namespace BSScript::Internal

unsigned __int64 BSScript::Internal::VirtualMachine::GetSaveHandleForObject(const BSScript::Object *apObj) const {
    return reinterpret_cast<unsigned __int64>(apObj);
}

namespace BSScript { namespace Internal {

void VirtualMachine::SetSaveHandleForObject(const Object *apObj, unsigned __int64 auiSaveHandle) {}

}}  // namespace BSScript::Internal

unsigned __int64 BSScript::Internal::VirtualMachine::GetSaveHandleForStruct(const BSScript::Struct *apStruct) const {
    return reinterpret_cast<unsigned __int64>(apStruct);
}

namespace BSScript { namespace Internal {

void VirtualMachine::SetSaveHandleForStruct(const Struct *apStruct, unsigned __int64 auiSaveHandle) {}

}}  // namespace BSScript::Internal

unsigned __int64 BSScript::Internal::VirtualMachine::GetSaveHandleForArray(const BSScript::Array *apArray) const {
    return reinterpret_cast<unsigned __int64>(apArray);
}

namespace BSScript { namespace Internal {

void VirtualMachine::SetSaveHandleForArray(const Array *apArray, unsigned __int64 auiSaveHandle) {}

const WritableStringTable &VirtualMachine::GetWritableStringTable() const {
    return kWritableStringTable;
}

WritableStringTable &VirtualMachine::GetWritableStringTable() {
    return kWritableStringTable;
}

const ReadableStringTable &VirtualMachine::GetReadableStringTable() const {
    return kReadableStringTable;
}

WritableTypeTable &VirtualMachine::GetWritableTypeTable() {
    return kWritableTypeTable;
}

const WritableTypeTable &VirtualMachine::GetWritableTypeTable() const {
    return kWritableTypeTable;
}

const ReadableTypeTable &VirtualMachine::GetReadableTypeTable() const {
    return kReadableTypeTable;
}

void VirtualMachine::SetCallableFromTasklets(const char *asObjectName, const char *asFunctionName, bool abTaskletCallable) {
    SetCallableFromTasklets(asObjectName, 0, asFunctionName, abTaskletCallable);
}

}}  // namespace BSScript::Internal

bool BSScript::Internal::VirtualMachine::GetVariableValue(unsigned __int64 ahCObjHandle, const BSFixedString &asScriptName,
    unsigned int auiVarIndex, BSScript::Variable &arkVar) const {
    arkVar = Variable::QNoneValue();
    BSTSmartPointer<Object> pobj;
    const char *intermediate = asScriptName.QString();
    bool bisValid = const_cast<VirtualMachine *>(this)->FindBoundObject(ahCObjHandle, intermediate, true, pobj, false);
    Object *slot = pobj.GetPtr();
    bool bResult = bisValid && slot ? const_cast<VirtualMachine *>(this)->GetVariableValue(pobj, auiVarIndex, arkVar) : false;
    slot = pobj.GetPtr();
    return bResult;
}

namespace BSScript { namespace Internal {

bool VirtualMachine::DispatchMethodCall(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &aspSelf,
                                        const BSFixedString &aFuncName,
                                        const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable> &)> &aArguments,
                                        const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> &aspCallback) {
    return DispatchMethodCallImpl(aspSelf, aFuncName, aArguments, aspCallback, false);
}

ErrorLogger &VirtualMachine::GetErrorLogger() const {
    return rkErrorLogger;
}

const IObjectHandlePolicy &VirtualMachine::GetObjectHandlePolicy() const {
    return rkHandlePolicy;
}

IObjectHandlePolicy &VirtualMachine::GetObjectHandlePolicy() {
    return rkHandlePolicy;
}

const ObjectBindPolicy &VirtualMachine::GetObjectBindPolicy() const {
    return rkObjectBindPolicy;
}

ObjectBindPolicy &VirtualMachine::GetObjectBindPolicy() {
    return rkObjectBindPolicy;
}

ISavePatcherInterface &VirtualMachine::GetSavePatcherInterface() {
    return rkSavePatcherInterface;
}

void VirtualMachine::RegisterForLogEvent(BSTEventSink<LogEvent> *apSink) {
    AutoMemContext memContext(MC_VM_SYSTEM, true, BS_FILE, 4081);
    rkErrorLogger.RegisterSink(apSink);
}

void VirtualMachine::UnregisterForLogEvent(BSTEventSink<LogEvent> *apSink) {
    AutoMemContext memContext(MC_VM_SYSTEM, true, BS_FILE, 4089);
    rkErrorLogger.UnregisterSink(apSink);
}

void VirtualMachine::RegisterForStatsEvent(BSTEventSink<StatsEvent> *apSink) {
    AutoMemContext memContext(MC_VM_SYSTEM, true, BS_FILE, 0x1001);
    RegisterSink(apSink);
}

void VirtualMachine::UnregisterForStatsEvent(BSTEventSink<StatsEvent> *apSink) {
    AutoMemContext memContext(MC_VM_SYSTEM, true, BS_FILE, 0x1009);
    UnregisterSink(apSink);
}

unsigned __int64 VirtualMachine::GetBoundHandle(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &apObj) const {
    if (apObj)
        return apObj->GetHandle();
    return rkHandlePolicy.EmptyHandle();
}

}}  // namespace BSScript::Internal

void BSScript::Internal::VirtualMachine::StackIsFrozen(BSScript::Stack *apStack) {
    apStack->SetFreezeState(Stack::FREEZE_FROZEN);
    BSAutoLock<BSSpinLock> klock(kFrozenStacksLock);
    apStack->SetNext(kFrozenStacksListHead);
    kFrozenStacksListHead = apStack;
    ++uiFrozenStackCount;
}
