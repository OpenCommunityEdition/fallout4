#pragma once
#include <memory>
#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstfreelist.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstset.h"
#include "bsscript/bsscriptarray.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptinternalifunccallquery.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptlinkerprocessor.h"
#include "bsscript/bsscriptobjectbindpolicy.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscriptutilities.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstmessagequeue.h"
#include "bssystem/bstpointerandflags.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
struct BSTObjectArenaScrapAlloc;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U> class BSTScrapHashMap;
template <class T> class BSScrapArray;
template <class T> class BSTEventSink;
template <class T> class BSTScrapSet;
template <class T> class BSTSmallSharedArray;
template <class T> class BSTThreadScrapFunction;

namespace BSJobs {
class JobList;
}

namespace BSScript {
class Array;
class BoundScript;
class ICachedErrorMessage;
class IClientVM;
class IFunction;
class IProfilePolicy;
class ISavePatcherInterface;
class IStackCallbackFunctor;
class IStackCallbackSaveInterface;
class ITypeLinkedCallback;
class IVMSaveLoadInterface;
class IVirtualMachine;
class Object;
class ObjectBindPolicy;
class ObjectTypeInfo;
class PropertyTypeInfo;
class Stack;
class Struct;
class StructTypeInfo;
struct IHandleReaderWriter;
struct ILoader;
struct IMemoryPagePolicy;
struct IObjectHandlePolicy;
struct LogEvent;
struct StatsEvent;
}

namespace BSScript {
namespace Internal {
class AttachedScript;
class CodeTasklet;
class EventRelay;
class IFuncCallQuery;
class VirtualMachine;
struct FunctionMessage;
struct SuspendedStack;
}}

namespace BSScript {

namespace Internal {

struct FunctionMessage {
    enum Type {
        MSG_INVALID,
        MSG_CALL,
        MSG_RETURN,
        MSG_MAX,
    };
    FunctionMessage(Type aeType, Stack *apStack,
                    const BSTSmartPointer<IFuncCallQuery> &apQuery) : eType(aeType), pStack(apStack), pFuncQuery(apQuery) {}
    FunctionMessage(Type aeType, Stack *apStack) : eType(aeType), pStack(apStack) {}
    FunctionMessage() : eType(MSG_INVALID) {}
    void PreSave(IVMSaveLoadInterface &arkSaveLoadInterface) const;
    bool WriteMessage(BSStorage &arkStorage, const IVMSaveLoadInterface &akSaveLoadInterface) const;
    bool ReadMessage(const BSStorage &akStorage, const IVMSaveLoadInterface &akSaveLoadInterface, IVirtualMachine &arkVM,
                     bool &arbDataValid);
    Type eType;
    BSTSmartPointer<Stack> pStack;
    BSTSmartPointer<IFuncCallQuery> pFuncQuery;
};

class AttachedScript : public BSTPointerAndFlags<BSTSmartPointer<Object>, 1> {
public:
    typedef BSTPointerAndFlags<BSTSmartPointer<Object>, 1> BaseClass;
    AttachedScript(const AttachedScript &arOther) : BaseClass(arOther) {}

    AttachedScript(const BSTSmartPointer<Object> &arspObj, bool abLoaded) : BaseClass(arspObj) {
        SetLoadedFromDisk(abLoaded);
    }

    AttachedScript(Object *arspObj, bool abLoaded) : BaseClass(arspObj) {
        SetLoadedFromDisk(abLoaded);
    }

    AttachedScript() {}
    void SetLoadedFromDisk(bool abLoaded) { SetFlag(0, abLoaded); }
    bool QLoadedFromDisk() const { return QFlag(0); }
};

struct SuspendedStack {
    SuspendedStack(const SuspendedStack &arOther) : pStack(arOther.pStack), pFuncCallQuery(arOther.pFuncCallQuery) {}
    SuspendedStack(Stack *apStack, const BSTSmartPointer<IFuncCallQuery> &apQuery) : pStack(apStack), pFuncCallQuery(apQuery) {}
    SuspendedStack() {}

    SuspendedStack &operator=(const SuspendedStack &arOther) {
        pStack = arOther.pStack;
        pFuncCallQuery = arOther.pFuncCallQuery;
        return *this;
    }

    void PreSave(IVMSaveLoadInterface &arkSaveLoadInterface) const;
    bool WriteStack(BSStorage &arkStorage, const IVMSaveLoadInterface &akSaveLoadInterface) const;
    bool ReadStack(const BSStorage &akStorage, const IVMSaveLoadInterface &akSaveLoadInterface, IVirtualMachine &arkVM, bool &arbDataValid);
    BSTSmartPointer<Stack> pStack;
    BSTSmartPointer<IFuncCallQuery> pFuncCallQuery;
};

class VirtualMachine : public IVirtualMachine,
                       public IVMObjectBindInterface,
                       public IVMSaveLoadInterface,
                       public IVMDebugInterface,
                       private BSTEventSource<StatsEvent> {
public:
    enum FreezeState {
        FREEZE_UNFROZEN,
        FREEZE_WAITING_ON_STACKS,
        FREEZE_FROZEN,
    };
    enum FunctionCallStatus {
        FCS_READYONSTACK,
        FCS_RETURNED,
        FCS_QUEUED,
    };
    struct PendingLatentReturn {
        PendingLatentReturn(unsigned int aStackID, const Variable &aRetVal) : StackID(aStackID), ReturnValue(aRetVal) {}
        unsigned int StackID;
        Variable ReturnValue;
    };
    struct LoadedArrayEntry {
        LoadedArrayEntry(unsigned int apNewArray) : uiArraySize(apNewArray) {}
        LoadedArrayEntry(const BSTSmartPointer<Array> &apNewArray)
            : pArray(apNewArray), uiArraySize(apNewArray != 0 ? apNewArray->QElementCount() : 0) {}
        LoadedArrayEntry() : uiArraySize(0) {}
        BSTSmartPointer<Array> pArray;
        unsigned int uiArraySize;
    };
    struct QueuedUnbindRefs {
        QueuedUnbindRefs(const BSTSmartPointer<Object> &apNewObj, unsigned int auiRefCount) : pObj(apNewObj), uiRefCount(auiRefCount) {}
        QueuedUnbindRefs(const BSTSmartPointer<Object> &apNewObj) : pObj(apNewObj), uiRefCount(1) {}
        BSTSmartPointer<Object> pObj;
        unsigned int uiRefCount;
    };
    typedef BSTHashMap<unsigned int, BSFixedString, BSTDefaultScatterTable> TypeIDToObjectTypeMapType;
    typedef BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable> ObjectTypeToTypeIDMapType;
    typedef BSTStaticFreeList<FunctionMessage, 1024> FunctionMessagePool;
    typedef BSTCommonLLMessageQueue<FunctionMessage> FunctionMessageQueue;
    typedef BSTCommonStaticMessageQueue<SuspendedStack, 128> SuspendStackQueue;
    typedef BSTHashMap<unsigned __int64, BSTSmallSharedArray<AttachedScript>, BSTDefaultScatterTable> AttachedScriptMap;
private:
    VirtualMachine(const VirtualMachine &);
public:
    VirtualMachine(ErrorLogger &arkErrorLogger, IMemoryPagePolicy &arkMemoryPagePolicy, IObjectHandlePolicy &arkHandlePolicy,
                   ObjectBindPolicy &arkObjectBindPolicy, IClientVM &arkClientVM,
                   IStackCallbackSaveInterface &arkStackCallbackSaveInterface, IProfilePolicy *apProfilePolicy,
                   ISavePatcherInterface &arkSavePatcherInterface);
    virtual ~VirtualMachine();
    bool Initialize();
    void Release();
    virtual void SetLoader(ILoader *apNewLoader);
    virtual void SetLinkedCallback(ITypeLinkedCallback *apTypeLinkedCallback);
    virtual void Update(float afUpdateBudget);
    virtual void UpdateTasklets(float aUpdateBudget);
    virtual void SetOverstressed(bool abOverstressed);
    virtual bool IsCompletelyFrozen() const;
    virtual bool RegisterObjectType(unsigned int auiTypeID, const char *asObjectTypeName);
    virtual bool GetScriptObjectType(const BSFixedString &auiTypeID, BSTSmartPointer<ObjectTypeInfo> &arObjType);
    virtual bool GetScriptObjectType(unsigned int auiTypeID, BSTSmartPointer<ObjectTypeInfo> &arObjType);
    virtual bool GetScriptObjectTypeNoLoad(const BSFixedString &auiTypeID, BSTSmartPointer<ObjectTypeInfo> &arObjType) const;
    virtual bool GetScriptObjectTypeNoLoad(unsigned int auiTypeID, BSTSmartPointer<ObjectTypeInfo> &arObjType) const;
    virtual bool GetTypeIDForScriptObject(const BSFixedString &asObjectTypeName, unsigned int &auiTypeID) const;
    virtual void GetScriptObjectsWithATypeID(BSScrapArray<BSFixedString> &arkObjectTypeList) const;
    virtual bool GetParentNativeType(const BSFixedString &asChildTypeName, BSTSmartPointer<ObjectTypeInfo> &arParentType);
    virtual bool TypeIsValid(const BSFixedString &asObjectTypeName);
    virtual bool ReloadType(const char *asObjectTypeName);
    virtual void CalculateFullReloadList(const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> &akScriptSet,
                                         BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &arkScriptList) const;
    virtual bool GetScriptStructType(const BSFixedString &asStructTypeName, BSTSmartPointer<StructTypeInfo> &arStructType);
    virtual bool GetScriptStructTypeNoLoad(const BSFixedString &asStructTypeName, BSTSmartPointer<StructTypeInfo> &arStructType) const;
    virtual bool GetChildStructTypes(const BSFixedString &asParentObjectName,
                                     BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &arStructTypesA) const;
    virtual bool CreateObject(const BSFixedString &asObjectTypeName, unsigned int akProperties, BSTSmartPointer<Object> &arNewObj);
    virtual bool CreateObject(const BSFixedString &asObjectTypeName, const BSTScrapHashMap<BSFixedString, Variable> &akProperties,
                              BSTSmartPointer<Object> &arNewObj);
    virtual bool CreateObject(const BSFixedString &asObjectTypeName, BSTSmartPointer<Object> &arNewObj);
    virtual bool CreateStruct(const BSFixedString &asStructTypeName, BSTSmartPointer<Struct> &arNewStruct);
    virtual bool CreateArray(const TypeInfo &akType, unsigned int auiElementCount, BSTSmartPointer<Array> &arNewArray);
    virtual bool CreateArray(TypeInfo::RawType aeElementType, const BSFixedString &asElementObjectTypeName, unsigned int auiElementCount,
                             BSTSmartPointer<Array> &arNewArray);
    virtual bool BindNativeMethod(IFunction *apFunction);
    virtual void SetCallableFromTasklets(const char *asObjectName, const char *asStateName, const char *asFunctionName,
                                         bool abTaskletCallable);
    virtual void SetCallableFromTasklets(const char *asObjectName, const char *asFunctionName, bool abTaskletCallable);
    virtual void ForEachBoundObject(unsigned __int64 aCObjHandle,
                                    const BSTThreadScrapFunction<BSContainer::ForEachResult __cdecl(Object *)> &aFunctor);
    virtual bool FindBoundObject(unsigned __int64 auiCObjHandle, const char *asObjectTypeName, bool abAllowConst,
                                 BSTSmartPointer<Object> &arAttachedObj, bool abExactMatch) const;
    virtual void MoveBoundObjects(unsigned __int64 auiSourceHandle, unsigned __int64 auiDestHandle);
    virtual void ResetAllBoundObjects(unsigned __int64 auiCObjHandle);
    virtual bool CastObject(const BSTSmartPointer<Object> &apSourceObj, const BSTSmartPointer<ObjectTypeInfo> &apTargetType,
                            BSTSmartPointer<Object> &arCastedObj);
    virtual bool SetPropertyValue(const BSTSmartPointer<Object> &apSelf, const char *asPropName, const Variable &akNewValue,
                                  const BSTSmartPointer<IStackCallbackFunctor> &aspCallback);
    virtual bool GetPropertyValue(const BSTSmartPointer<Object> &apSelf, const char *asPropName,
                                  const BSTSmartPointer<IStackCallbackFunctor> &akCallback);
    virtual bool GetVariableValue(const BSTSmartPointer<Object> &apObj, unsigned int auiVarIndex, Variable &arkVar) const;
    virtual bool GetVariableValue(unsigned __int64 ahCObjHandle, const BSFixedString &asScriptName, unsigned int auiVarIndex,
                                  Variable &arkVar) const;
    virtual bool HandleImplementsEvent(unsigned __int64 ahObject, const BSFixedString &asEventName) const;
    virtual bool AddEventRelay(unsigned __int64 ahSourceObject, const BSFixedString &asEventName, const BSTSmartPointer<Object> &apDestObj);
    virtual void RemoveEventRelay(unsigned __int64 ahSourceObject, const BSFixedString &asEventName,
                                  const BSTSmartPointer<Object> &apDestObj);
    virtual void RemoveAllEventRelays(const BSTSmartPointer<Object> &apDestObj);
    virtual void SendEvent(unsigned __int64 aCObjHandle, const BSFixedString &aEventName,
                           const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable> &)> &aArguments,
                           const BSTThreadScrapFunction<bool __cdecl(BSTSmartPointer<Object> const &)> &aFilter,
                           const BSTSmartPointer<IStackCallbackFunctor> &aspCallback);
    virtual bool DispatchStaticCall(const BSFixedString &aObjName, const BSFixedString &aFuncName,
                                    const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable> &)> &aArguments,
                                    const BSTSmartPointer<IStackCallbackFunctor> &aspCallback);
    virtual bool DispatchMethodCall(const BSTSmartPointer<Object> &aspSelf, const BSFixedString &aFuncName,
                                    const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable> &)> &aArguments,
                                    const BSTSmartPointer<IStackCallbackFunctor> &aspCallback);
    virtual bool DispatchMethodCall(unsigned __int64 aCObjHandle, const BSFixedString &aObjName, const BSFixedString &aFuncName,
                                    const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable> &)> &aArguments,
                                    const BSTSmartPointer<IStackCallbackFunctor> &aspCallback);
    virtual bool DispatchUnboundMethodCall(unsigned __int64 aCObjHandle, const BSTSmartPointer<BoundScript> &aspScript,
                                           const BSFixedString &aFuncName,
                                           const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable> &)> &aArguments,
                                           const BSTSmartPointer<IStackCallbackFunctor> &aspCallback);
    virtual bool IsWaitingOnLatent(unsigned int auiStackID) const;
    virtual void ReturnFromLatent(unsigned int auiStackID, const Variable &arRetValue);
    virtual ErrorLogger &GetErrorLogger() const;
    virtual IObjectHandlePolicy &GetObjectHandlePolicy();
    virtual const IObjectHandlePolicy &GetObjectHandlePolicy() const;
    virtual ObjectBindPolicy &GetObjectBindPolicy();
    virtual const ObjectBindPolicy &GetObjectBindPolicy() const;
    virtual ISavePatcherInterface &GetSavePatcherInterface();
    virtual void RegisterForLogEvent(BSTEventSink<LogEvent> *apSink);
    virtual void UnregisterForLogEvent(BSTEventSink<LogEvent> *apSink);
    virtual void RegisterForStatsEvent(BSTEventSink<StatsEvent> *apSink);
    virtual void UnregisterForStatsEvent(BSTEventSink<StatsEvent> *apSink);
    virtual unsigned __int64 GetBoundHandle(const BSTSmartPointer<Object> &apObj) const;
    virtual bool TypeCanBeBound(const BSFixedString &asObjType, unsigned __int64 auiCObjHandle);
    virtual void BindObject(const BSTSmartPointer<Object> &apObj, unsigned __int64 auiCObjHandle, bool abLoadedFromDisk);
    virtual void HandleLoadedBinding(const BSTSmartPointer<Object> &apObj, unsigned __int64 auiCObjHandle, bool abLoadedFromDisk);
    virtual void RemoveAllBoundObjects(unsigned __int64 auiCObjHandle);
    virtual void RemoveAllDiskLoadedBoundObjects(unsigned __int64 auiCObjHandle);
    virtual void HandleCObjectDeletion(unsigned __int64 auiCObjHandle);
    virtual void UnbindObject(const BSTSmartPointer<Object> &arspObject);
    virtual bool InitObjectProperties(const BSTSmartPointer<Object> &arObj, const BSTScrapHashMap<BSFixedString, Variable> &akProperties,
                                      unsigned int auiNonConvertedProperties, bool abRunInitAfter);
    virtual bool SaveGame(BSStorage &arBuffer, const IHandleReaderWriter &akHandleReaderWriter, bool abCalculatingSize);
    virtual bool LoadGame(const BSStorage &arBuffer, const IHandleReaderWriter &akHandleReaderWriter, bool &arbDataValid,
                          bool &arbDataMissing);
    virtual void MarkSaveInvalid(BSStorage &arBuffer);
    virtual unsigned short GetSaveGameVersion() const;
    virtual void CleanupSave();
    virtual void CleanupLoad();
    virtual void DropAllRunningData();
    virtual unsigned __int64 GetSaveHandleForObject(const Object *apObj) const;
    virtual void SetSaveHandleForObject(const Object *apObj, unsigned __int64 auiSaveHandle);
    virtual bool GetObjectBySaveHandle(unsigned __int64 aHandle, const TypeInfo &aDesiredType, BSTSmartPointer<Object> &arObj) const;
    virtual bool GetObjectBySaveHandle(unsigned __int64 auiHandle, BSTSmartPointer<Object> &arObj) const;
    virtual unsigned __int64 GetSaveHandleForStruct(const Struct *apStruct) const;
    virtual void SetSaveHandleForStruct(const Struct *apStruct, unsigned __int64 auiSaveHandle);
    virtual bool GetStructBySaveHandle(unsigned __int64 auiHandle, BSTSmartPointer<Struct> &arpStruct) const;
    virtual unsigned __int64 GetSaveHandleForArray(const Array *apArray) const;
    virtual void SetSaveHandleForArray(const Array *apArray, unsigned __int64 auiSaveHandle);
    virtual bool GetArrayBySaveHandle(unsigned __int64 auiHandle, BSTSmartPointer<Array> &arArray) const;
    virtual bool GetStackByID(unsigned int auiStackID, BSTSmartPointer<Stack> &arStack) const;
    virtual WritableStringTable &GetWritableStringTable();
    virtual const WritableStringTable &GetWritableStringTable() const;
    virtual const ReadableStringTable &GetReadableStringTable() const;
    virtual const WritableTypeTable &GetWritableTypeTable() const;
    virtual WritableTypeTable &GetWritableTypeTable();
    virtual const ReadableTypeTable &GetReadableTypeTable() const;
    virtual bool CreateEmptyTasklet(Stack *apStack, BSTSmartPointer<CodeTasklet> &arpNewTasklet);
    virtual void DumpRunningStacksToLog();
    virtual void DumpStackFrameToLog(unsigned int auiStackID, unsigned int auiFrame, bool abVerbose);
    virtual void GetStackFrame(unsigned int auiStackID, unsigned int auiFrame, bool abWantFilename, BSFixedString &arsStackFrame);
    virtual void DumpPersistenceInformationToLog(const char *apLinePrefix, unsigned __int64 aObject) const;
    virtual void DumpEventRelayInformationToLog(const char *apLinePrefix, unsigned __int64 aObject, const BSFixedString &aScriptName) const;
    bool GetProperty(const BSTSmartPointer<ObjectTypeInfo> &apObjType, const char *asPropName,
                     BSTSmartPointer<ObjectTypeInfo> &apFoundObjType, PropertyTypeInfo &akProperty) const;
    bool GetStaticFunction(const char *asObjectName, const char *asFunctionName, BSTSmartPointer<ObjectTypeInfo> &apObj,
                           BSTSmartPointer<IFunction> &apFunc);
    bool GetMethod(const BSTSmartPointer<ObjectTypeInfo> &apObjType, const BSFixedString &asMethodName, const BSFixedString &asState,
                   BSTSmartPointer<ObjectTypeInfo> &apFoundObjType, BSTSmartPointer<IFunction> &apMethod) const;
    bool CanCastObject(const BSTSmartPointer<ObjectTypeInfo> &akObjType, const BSTSmartPointer<Object> &akSourceObj) const;
    bool QueueFunctionCall(Stack *apStack, const BSTSmartPointer<IFuncCallQuery> &akQuery);
    bool QueueReturn(Stack *apStack);
    void StackIsFrozen(Stack *apStack);
    void SetWaitingForLatent(unsigned int auiStackID);
    bool StartScriptExecution(Stack *apStack);
    FunctionCallStatus AttemptFunctionCall(Stack *apStack, const BSTSmartPointer<IFuncCallQuery> &apQuery, bool abInScriptTasklet);
    bool AttemptFunctionReturn(Stack *apStack, bool abPopFrame, bool abInScriptTasklet);
    template <class T>
    void ForEachLoadedType(T &arkFunctor) const {
        BSAutoLock<BSSpinLock> kLock(kTypeInfoLock);
        kObjectTypeMap.ForEach(arkFunctor);
    }

    void PushTask(CodeTasklet *apTask) {
        BSAutoLock<BSSpinLock> kLock(kFuncQueueLock);
        VMTaskA.Add(apTask);
    }
    virtual void TasksToJobs(BSJobs::JobList &arJobList);
private:
    VirtualMachine &operator=(const VirtualMachine &);
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage &aErrorFunctor, unsigned int aStackID,
                                         ErrorLogger::Severity aSeverity) const;
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage &aErrorFunctor, ErrorLogger::Severity aSeverity) const;
    void ProcessResetQueue(float afTimeBudget);
    void ProcessMessageQueue(float afTimeBudget, unsigned int &aruiRunningStacksCount, unsigned int &aruiWaitingFunctionMessagesCount);
    void ProcessResumeQueue(float afTimeBudget, unsigned int &aruiSuspendedStacksCount);
    bool ProcessArrayCleanup(float afTimeBudget);
    bool ProcessStructCleanup(float afTimeBudget);
    bool ProcessObjectCleanup(float afTimeBudget, unsigned int &aruiDetachedObjectsCount);
    bool ProcessUnneededObjectCleanup(float aTimeBudget);
    void ForceFullGarbageCollection();
    bool AdjustLocks(const BSTSmartPointer<Object> &apSelfToLock, const BSTSmartPointer<Object> &apSelfToUnlock, Stack *apStack,
                     bool &abSelfWasLocked) const;
    bool GetObjectTypeImpl(const BSFixedString &aName, BSTSmartPointer<ObjectTypeInfo> &arspObjectType);
    bool AttemptObjectReset(const BSTSmartPointer<Object> &apObjToReset);
    bool GetStructTypeImpl(const BSFixedString &asName, BSTSmartPointer<StructTypeInfo> &arStructType);
    bool AttemptStackThaw(Stack *apStack);
    bool SuspendStack(Stack *apStack, const BSTSmartPointer<IFuncCallQuery> &apQuery);
    bool PopNextStackToResume(SuspendedStack &arkSuspendedStack);
    void SwapSuspensionQueues();
    void CreateStack(unsigned int auiStackID, Stack::StackType aeType, const BSTSmartPointer<IStackCallbackFunctor> &akCallback,
                     const BSTSmartPointer<Object> &akObjToUnbind, BSTSmartPointer<Stack> &arNewStack);
    void CreateStack(Stack::StackType aeType, const BSTSmartPointer<IStackCallbackFunctor> &akCallback,
                     const BSTSmartPointer<Object> &akObjToUnbind, BSTSmartPointer<Stack> &arNewStack);
    void EmptyStack(Stack *apStack);
    void CleanUpStack(Stack *apStack);
    bool StackExists(unsigned int auiStackID) {
        BSTSmartPointer<Stack> kTemp;
        return GetStackByID(auiStackID, kTemp);
    }
    void CleanUpScriptList(BSTSmallSharedArray<AttachedScript> &akList);
    void CallOnInit(const BSTSmartPointer<Object> &apSelf);
    bool CreateDetachedObject(const BSFixedString &asObjectTypeName, BSTSmartPointer<Object> &arNewObj);
    bool CreateArrayImpl(const TypeInfo &akElementType, unsigned int auiElementCount, BSTSmartPointer<Array> &arNewArray);
    bool AllStacksFrozen() const;
    bool PopNextFunctionMessage(FunctionMessage &arkMessage);
    bool FindBoundObjectImpl(unsigned __int64 auiCObjHandle, const char *asObjectTypeName, bool abAllowConst, bool abMatchExactType,
                             BSTSmartPointer<Object> &arAttachedObj) const;
    bool DispatchMethodCallImpl(const BSTSmartPointer<Object> &aspSelf, const BSFixedString &aFuncName,
                                const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable> &)> &aArguments,
                                const BSTSmartPointer<IStackCallbackFunctor> &aspCallback, bool aUnbindSelfAfterCall);
    bool DispatchPropCallImpl(bool aIsGetter, const BSTSmartPointer<Object> &aspSelf, const BSFixedString &aPropName,
                              const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable> &)> &aArguments,
                              const BSTSmartPointer<IStackCallbackFunctor> &aspCallback);
    void PreSave();
    bool SaveObjectTable(BSStorage &akStorage, const IHandleReaderWriter &akHandleReaderWriter) const;
    bool LoadObjectTable(const BSStorage &aStorage, const IHandleReaderWriter &aHandleReaderWriter, unsigned int &aruiObjCount,
                         BSTScrapSet<unsigned __int64> &arObjToLoadBaseDataOn, bool &arbDataValid);
    bool SaveStructTable(BSStorage &arStorage) const;
    bool LoadStructTable(const BSStorage &aStorage, unsigned int &aruiStructCount, bool &arbDataValid);
    bool SaveArrayTable(BSStorage &akStorage) const;
    bool LoadArrayTable(const BSStorage &aStorage, unsigned int &aruiArrayCount, bool &arbDataValid);
    bool SaveStackTable(BSStorage &akStorage) const;
    bool LoadStackTable(const BSStorage &akStorage, unsigned int &aruiStackCount, bool &arbDataValid);
    bool SaveObjects(BSStorage &akStorage) const;
    bool LoadObjects(const BSStorage &akStorage, unsigned int auiObjCount, bool &arbDataValid,
                     BSTScrapSet<unsigned int> &arkPossiblyDeadlockedStacks);
    bool SaveStructs(BSStorage &arStorage) const;
    bool LoadStructs(const BSStorage &aStorage, unsigned int auiStructCount, bool &arbDataValid);
    bool SaveArrays(BSStorage &akStorage) const;
    bool LoadArrays(const BSStorage &akStorage, unsigned int auiArrayCount, bool &arbDataValid);
    bool SaveStacks(BSStorage &akStorage) const;
    bool LoadStacks(const BSStorage &akStorage, unsigned int auiStackCount, bool &arbDataValid);
    bool SaveFuncMsgQueue(BSStorage &akStorage);
    bool LoadFuncMsgQueue(const BSStorage &akStorage, bool &arbDataValid);
    bool SaveQueuedUnbindArray(BSStorage &akStorage) const;
    bool LoadQueuedUnbindArray(const BSStorage &akStorage, bool &arbDataValid);
    bool SavePendingLatentReturns(BSStorage &arStorage) const;
    bool LoadPendingLatentReturns(const BSStorage &aStorage, bool &arDataValid);
    bool SaveEventRelays(BSStorage &akStorage, const IHandleReaderWriter &akHandleReaderWriter) const;
    bool LoadEventRelays(const BSStorage &akStorage, const IHandleReaderWriter &akHandleReaderWriter, bool &arbDataValid);
    bool SaveSuspendQueues(BSStorage &akStorage);
    bool LoadSuspendQueue(const BSStorage &akStorage, BSTCommonStaticMessageQueue<SuspendedStack, 128> &akTargetQueue,
                          BSTArray<SuspendedStack> &akTargetOverflow, bool &arbDataValid);
    static const unsigned int uiVMFunctionMsgMaxC;
    static const unsigned int uiVMSuspendStackMaxC;
    ErrorLogger &rkErrorLogger;
    IMemoryPagePolicy &rkMemoryPagePolicy;
    IObjectHandlePolicy &rkHandlePolicy;
    ObjectBindPolicy &rkObjectBindPolicy;
    IClientVM &rkClientVM;
    IStackCallbackSaveInterface &rkStackCallbackSaveInterface;
    IProfilePolicy *pProfilePolicy;
    ISavePatcherInterface &rkSavePatcherInterface;
    mutable BSSpinLock kTypeInfoLock;
    LinkerProcessor kLinker;
    BSTHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo>, BSTDefaultScatterTable> kObjectTypeMap;
    BSTHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo>, BSTDefaultScatterTable> kStructTypeMap;
    BSTHashMap<unsigned int, BSFixedString, BSTDefaultScatterTable> kTypeIDToObjectType;
    BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable> kObjectTypeToTypeID;
    BSTArray<BSTSmartPointer<ObjectTypeInfo>> kTypesToUnload;
    BSSpinLock kFuncQueueLock;
    BSTStaticFreeList<FunctionMessage, 1024> kFuncMsgPool;
    BSTCommonLLMessageQueue<FunctionMessage> kFuncMsgQueue;
    BSTArray<FunctionMessage> kOverflowFuncMsgArray;
    BSTArray<CodeTasklet *> VMTaskA;
    unsigned int uiWaitingFunctionMessages;
    bool bOverstressed;
    bool bInitialized;
    BSTCommonStaticMessageQueue<SuspendedStack, 128> kSuspendQueue1;
    BSTCommonStaticMessageQueue<SuspendedStack, 128> kSuspendQueue2;
    BSTArray<SuspendedStack> kOverflowSuspendArray1;
    BSTArray<SuspendedStack> kOverflowSuspendArray2;
    BSSpinLock kSuspendQueueLock;
    BSTCommonStaticMessageQueue<SuspendedStack, 128> *pStacksToResume;
    BSTArray<SuspendedStack> *pStacksToResumeOverflow;
    BSTCommonStaticMessageQueue<SuspendedStack, 128> *pStacksToSuspend;
    BSTArray<SuspendedStack> *pStacksToSuspendOverflow;
    BSSpinLock kRunningStacksLock;
    BSTHashMap<unsigned int, BSTSmartPointer<Stack>, BSTDefaultScatterTable> kAllRunningStacks;
    BSTHashMap<unsigned int, BSTSmartPointer<Stack>, BSTDefaultScatterTable> kWaitingLatentReturns;
    unsigned int uiNextStackID;
    mutable BSSpinLock kFrozenStacksLock;
    BSTArray<std::unique_ptr<PendingLatentReturn, std::default_delete<PendingLatentReturn> >> PendingLatentReturns;
    BSTSmartPointer<Stack> kFrozenStacksListHead;
    unsigned int uiFrozenStackCount;
    FreezeState eFreezeState;
    mutable BSSpinLock kAttachedScriptsLock;
    BSTHashMap<unsigned __int64, BSTSmallSharedArray<AttachedScript>, BSTDefaultScatterTable> kAttachedScripts;
    unsigned int uiNextObjectToClean;
    unsigned __int64 NextAttachedObjToClean;
    BSTArray<BSTSmartPointer<Object>> kDetachedScripts;
    BSSpinLock StructsLock;
    unsigned int uiNextStructToClean;
    BSTArray<BSTSmartPointer<Struct>> AllStructs;
    BSSpinLock kArraysLock;
    unsigned int uiNextArrayToClean;
    BSTArray<BSTSmartPointer<Array>> kArrays;
    BSSpinLock kObjectResetLock;
    BSTArray<BSTSmartPointer<Object>> kObjectsAwaitingReset;
    BSSpinLock LoadTableLock;
    BSTHashMap<unsigned __int64, BSTSmartPointer<Object>, BSTDefaultScatterTable> LoadTable;
    BSTHashMap<unsigned __int64, unsigned __int64, BSTDefaultScatterTable> LoadHandlesTable;
    BSTHashMap<unsigned __int64, BSTSmartPointer<Struct>, BSTDefaultScatterTable> StructLoadTable;
    BSTHashMap<unsigned __int64, LoadedArrayEntry, BSTDefaultScatterTable> ArrayLoadTable;
    BSSpinLock kQueuedUnbindLock;
    BSTArray<QueuedUnbindRefs> kQueuedUnbinds;
    BSSpinLock kEventRelayLock;
    BSTHashMap<unsigned __int64, BSTSmartPointer<EventRelay>, BSTDefaultScatterTable> kEventRelays;
    unsigned short usCurrentSaveGameVersion;
    unsigned int uiSaveObjectCount;
    unsigned int uiSaveStructCount;
    unsigned int uiSaveArrayCount;
    WritableStringTable kWritableStringTable;
    ReadableStringTable kReadableStringTable;
    WritableTypeTable kWritableTypeTable;
    ReadableTypeTable kReadableTypeTable;
};

}  // namespace Internal

}  // namespace BSScript
