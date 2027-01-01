#pragma once
#include <memory>
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstfreelist.h"
#include "bscore/bsthashmap.h"
#include "bsscript/bsscripterrorlogger.h"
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
class BSTArrayHeapAllocator;
struct BSTObjectArenaScrapAlloc;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U> class BSTScrapHashMap;
template <class T, class U> class BSTSet;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BSTEventSink;
template <class T> class BSTScrapSet;
template <class T> class BSTSmallSharedArray;
template <class T> class BSTThreadScrapFunction;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSJobs { class JobList; }
namespace BSScript { class Array; class BoundScript; class ICachedErrorMessage; class IClientVM; class IFunction; class IProfilePolicy; class ISavePatcherInterface; class IStackCallbackFunctor; class IStackCallbackSaveInterface; class ITypeLinkedCallback; class IVMSaveLoadInterface; class IVirtualMachine; class Object; class ObjectBindPolicy; class ObjectTypeInfo; class PropertyTypeInfo; class Stack; class Struct; class StructTypeInfo; struct IHandleReaderWriter; struct ILoader; struct IMemoryPagePolicy; struct IObjectHandlePolicy; struct LogEvent; struct StatsEvent; }
namespace BSScript { namespace Internal { class AttachedScript; class CodeTasklet; class EventRelay; class IFuncCallQuery; class VirtualMachine; struct FunctionMessage; struct SuspendedStack; }}

namespace BSScript {

namespace Internal {

struct FunctionMessage {
    enum Type {
        MSG_INVALID,
        MSG_CALL,
        MSG_RETURN,
        MSG_MAX,
    };
    FunctionMessage(BSScript::Internal::FunctionMessage::Type aeType, BSScript::Stack * apStack, const BSTSmartPointer<BSScript::Internal::IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> & apQuery);
    FunctionMessage(BSScript::Internal::FunctionMessage::Type aeType, BSScript::Stack * apStack);
    FunctionMessage();
    void PreSave(BSScript::IVMSaveLoadInterface & arkSaveLoadInterface) const;
    bool WriteMessage(BSStorage & arkStorage, const BSScript::IVMSaveLoadInterface & akSaveLoadInterface) const;
    bool ReadMessage(const BSStorage & akStorage, const BSScript::IVMSaveLoadInterface & akSaveLoadInterface, BSScript::IVirtualMachine & arkVM, bool & arbDataValid);
    BSScript::Internal::FunctionMessage::Type eType;  // 0x0
    BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> pStack;  // 0x8
    BSTSmartPointer<BSScript::Internal::IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> pFuncQuery;  // 0x10
};

class AttachedScript : public BSTPointerAndFlags<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, 1> {
public:
    typedef BSTPointerAndFlags<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, 1> BaseClass;
    AttachedScript(const BSScript::Internal::AttachedScript & arOther);
    AttachedScript(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & arspObj, bool abLoaded);
    AttachedScript(BSScript::Object * arspObj, bool abLoaded);
    AttachedScript();
    void SetLoadedFromDisk(bool abLoaded);
    bool QLoadedFromDisk() const;
};

struct SuspendedStack {
    SuspendedStack(const BSScript::Internal::SuspendedStack & arOther);
    SuspendedStack(BSScript::Stack * apStack, const BSTSmartPointer<BSScript::Internal::IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> & apQuery);
    SuspendedStack();
    BSScript::Internal::SuspendedStack & operator=(const BSScript::Internal::SuspendedStack & arOther);
    void PreSave(BSScript::IVMSaveLoadInterface & arkSaveLoadInterface) const;
    bool WriteStack(BSStorage & arkStorage, const BSScript::IVMSaveLoadInterface & akSaveLoadInterface) const;
    bool ReadStack(const BSStorage & akStorage, const BSScript::IVMSaveLoadInterface & akSaveLoadInterface, BSScript::IVirtualMachine & arkVM, bool & arbDataValid);
    BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> pStack;  // 0x0
    BSTSmartPointer<BSScript::Internal::IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> pFuncCallQuery;  // 0x8
};

class VirtualMachine : public BSScript::IVirtualMachine, public BSScript::IVMObjectBindInterface, public BSScript::IVMSaveLoadInterface, public BSScript::IVMDebugInterface, private BSTEventSource<BSScript::StatsEvent> {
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
        PendingLatentReturn(unsigned int aStackID, const BSScript::Variable & aRetVal);
        unsigned int StackID;  // 0x0
        BSScript::Variable ReturnValue;  // 0x8
    };
    struct LoadedArrayEntry {
        LoadedArrayEntry(unsigned int apNewArray);
        LoadedArrayEntry(const BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount> & apNewArray);
        LoadedArrayEntry();
        BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount> pArray;  // 0x0
        unsigned int uiArraySize;  // 0x8
    };
    struct QueuedUnbindRefs {
        QueuedUnbindRefs(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apNewObj, unsigned int auiRefCount);
        QueuedUnbindRefs(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apNewObj);
        BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> pObj;  // 0x0
        unsigned int uiRefCount;  // 0x8
    };
    typedef BSTHashMap<unsigned int, BSFixedString, BSTDefaultScatterTable> TypeIDToObjectTypeMapType;
    typedef BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable> ObjectTypeToTypeIDMapType;
    typedef BSTStaticFreeList<BSScript::Internal::FunctionMessage, 1024> FunctionMessagePool;
    typedef BSTCommonLLMessageQueue<BSScript::Internal::FunctionMessage> FunctionMessageQueue;
    typedef BSTCommonStaticMessageQueue<BSScript::Internal::SuspendedStack, 128> SuspendStackQueue;
    typedef BSTHashMap<unsigned __int64, BSTSmallSharedArray<BSScript::Internal::AttachedScript>, BSTDefaultScatterTable> AttachedScriptMap;
private:
    VirtualMachine(const BSScript::Internal::VirtualMachine &);
public:
    VirtualMachine(BSScript::ErrorLogger & arkErrorLogger, BSScript::IMemoryPagePolicy & arkMemoryPagePolicy, BSScript::IObjectHandlePolicy & arkHandlePolicy, BSScript::ObjectBindPolicy & arkObjectBindPolicy, BSScript::IClientVM & arkClientVM, BSScript::IStackCallbackSaveInterface & arkStackCallbackSaveInterface, BSScript::IProfilePolicy * apProfilePolicy, BSScript::ISavePatcherInterface & arkSavePatcherInterface);
    virtual ~VirtualMachine();
    bool Initialize();
    void Release();
    virtual void SetLoader(BSScript::ILoader * apNewLoader);
    virtual void SetLinkedCallback(BSScript::ITypeLinkedCallback * apTypeLinkedCallback);
    virtual void Update(float afUpdateBudget);
    virtual void UpdateTasklets(float aUpdateBudget);
    virtual void SetOverstressed(bool abOverstressed);
    virtual bool IsCompletelyFrozen() const;
    virtual bool RegisterObjectType(unsigned int auiTypeID, const char * asObjectTypeName);
    virtual bool GetScriptObjectType(const BSFixedString & auiTypeID, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> & arObjType);
    virtual bool GetScriptObjectType(unsigned int auiTypeID, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> & arObjType);
    virtual bool GetScriptObjectTypeNoLoad(const BSFixedString & auiTypeID, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> & arObjType) const;
    virtual bool GetScriptObjectTypeNoLoad(unsigned int auiTypeID, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> & arObjType) const;
    virtual bool GetTypeIDForScriptObject(const BSFixedString & asObjectTypeName, unsigned int & auiTypeID) const;
    virtual void GetScriptObjectsWithATypeID(BSScrapArray<BSFixedString> & arkObjectTypeList) const;
    virtual bool GetParentNativeType(const BSFixedString & asChildTypeName, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> & arParentType);
    virtual bool TypeIsValid(const BSFixedString & asObjectTypeName);
    virtual bool ReloadType(const char * asObjectTypeName);
    virtual void CalculateFullReloadList(const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> & akScriptSet, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> & arkScriptList) const;
    virtual bool GetScriptStructType(const BSFixedString & asStructTypeName, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount> & arStructType);
    virtual bool GetScriptStructTypeNoLoad(const BSFixedString & asStructTypeName, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount> & arStructType) const;
    virtual bool GetChildStructTypes(const BSFixedString & asParentObjectName, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> & arStructTypesA) const;
    virtual bool CreateObject(const BSFixedString & asObjectTypeName, unsigned int akProperties, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & arNewObj);
    virtual bool CreateObject(const BSFixedString & asObjectTypeName, const BSTScrapHashMap<BSFixedString, BSScript::Variable> & akProperties, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & arNewObj);
    virtual bool CreateObject(const BSFixedString & asObjectTypeName, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & arNewObj);
    virtual bool CreateStruct(const BSFixedString & asStructTypeName, BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount> & arNewStruct);
    virtual bool CreateArray(const BSScript::TypeInfo & akType, unsigned int auiElementCount, BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount> & arNewArray);
    virtual bool CreateArray(BSScript::TypeInfo::RawType aeElementType, const BSFixedString & asElementObjectTypeName, unsigned int auiElementCount, BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount> & arNewArray);
    virtual bool BindNativeMethod(BSScript::IFunction * apFunction);
    virtual void SetCallableFromTasklets(const char * asObjectName, const char * asStateName, const char * asFunctionName, bool abTaskletCallable);
    virtual void SetCallableFromTasklets(const char * asObjectName, const char * asFunctionName, bool abTaskletCallable);
    virtual void ForEachBoundObject(unsigned __int64 aCObjHandle, const BSTThreadScrapFunction<BSContainer::ForEachResult __cdecl(BSScript::Object *)> & aFunctor);
    virtual bool FindBoundObject(unsigned __int64 auiCObjHandle, const char * asObjectTypeName, bool abAllowConst, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & arAttachedObj, bool abExactMatch) const;
    virtual void MoveBoundObjects(unsigned __int64 auiSourceHandle, unsigned __int64 auiDestHandle);
    virtual void ResetAllBoundObjects(unsigned __int64 auiCObjHandle);
    virtual bool CastObject(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apSourceObj, const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> & apTargetType, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & arCastedObj);
    virtual bool SetPropertyValue(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apSelf, const char * asPropName, const BSScript::Variable & akNewValue, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> & aspCallback);
    virtual bool GetPropertyValue(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apSelf, const char * asPropName, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> & akCallback);
    virtual bool GetVariableValue(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObj, unsigned int auiVarIndex, BSScript::Variable & arkVar) const;
    virtual bool GetVariableValue(unsigned __int64 ahCObjHandle, const BSFixedString & asScriptName, unsigned int auiVarIndex, BSScript::Variable & arkVar) const;
    virtual bool HandleImplementsEvent(unsigned __int64 ahObject, const BSFixedString & asEventName) const;
    virtual bool AddEventRelay(unsigned __int64 ahSourceObject, const BSFixedString & asEventName, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apDestObj);
    virtual void RemoveEventRelay(unsigned __int64 ahSourceObject, const BSFixedString & asEventName, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apDestObj);
    virtual void RemoveAllEventRelays(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apDestObj);
    virtual void SendEvent(unsigned __int64 aCObjHandle, const BSFixedString & aEventName, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> & aArguments, const BSTThreadScrapFunction<bool __cdecl(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &)> & aFilter, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> & aspCallback);
    virtual bool DispatchStaticCall(const BSFixedString & aObjName, const BSFixedString & aFuncName, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> & aArguments, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> & aspCallback);
    virtual bool DispatchMethodCall(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & aspSelf, const BSFixedString & aFuncName, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> & aArguments, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> & aspCallback);
    virtual bool DispatchMethodCall(unsigned __int64 aCObjHandle, const BSFixedString & aObjName, const BSFixedString & aFuncName, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> & aArguments, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> & aspCallback);
    virtual bool DispatchUnboundMethodCall(unsigned __int64 aCObjHandle, const BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> & aspScript, const BSFixedString & aFuncName, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> & aArguments, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> & aspCallback);
    virtual bool IsWaitingOnLatent(unsigned int auiStackID) const;
    virtual void ReturnFromLatent(unsigned int auiStackID, const BSScript::Variable & arRetValue);
    virtual BSScript::ErrorLogger & GetErrorLogger() const;
    virtual BSScript::IObjectHandlePolicy & GetObjectHandlePolicy();
    virtual const BSScript::IObjectHandlePolicy & GetObjectHandlePolicy() const;
    virtual BSScript::ObjectBindPolicy & GetObjectBindPolicy();
    virtual const BSScript::ObjectBindPolicy & GetObjectBindPolicy() const;
    virtual BSScript::ISavePatcherInterface & GetSavePatcherInterface();
    virtual void RegisterForLogEvent(BSTEventSink<BSScript::LogEvent> * apSink);
    virtual void UnregisterForLogEvent(BSTEventSink<BSScript::LogEvent> * apSink);
    virtual void RegisterForStatsEvent(BSTEventSink<BSScript::StatsEvent> * apSink);
    virtual void UnregisterForStatsEvent(BSTEventSink<BSScript::StatsEvent> * apSink);
    virtual unsigned __int64 GetBoundHandle(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObj) const;
    virtual bool TypeCanBeBound(const BSFixedString & asObjType, unsigned __int64 auiCObjHandle);
    virtual void BindObject(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObj, unsigned __int64 auiCObjHandle, bool abLoadedFromDisk);
    virtual void HandleLoadedBinding(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObj, unsigned __int64 auiCObjHandle, bool abLoadedFromDisk);
    virtual void RemoveAllBoundObjects(unsigned __int64 auiCObjHandle);
    virtual void RemoveAllDiskLoadedBoundObjects(unsigned __int64 auiCObjHandle);
    virtual void HandleCObjectDeletion(unsigned __int64 auiCObjHandle);
    virtual void UnbindObject(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & arspObject);
    virtual bool InitObjectProperties(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & arObj, const BSTScrapHashMap<BSFixedString, BSScript::Variable> & akProperties, unsigned int auiNonConvertedProperties, bool abRunInitAfter);
    virtual bool SaveGame(BSStorage & arBuffer, const BSScript::IHandleReaderWriter & akHandleReaderWriter, bool abCalculatingSize);
    virtual bool LoadGame(const BSStorage & arBuffer, const BSScript::IHandleReaderWriter & akHandleReaderWriter, bool & arbDataValid, bool & arbDataMissing);
    virtual void MarkSaveInvalid(BSStorage & arBuffer);
    virtual unsigned short GetSaveGameVersion() const;
    virtual void CleanupSave();
    virtual void CleanupLoad();
    virtual void DropAllRunningData();
    virtual unsigned __int64 GetSaveHandleForObject(const BSScript::Object * apObj) const;
    virtual void SetSaveHandleForObject(const BSScript::Object * apObj, unsigned __int64 auiSaveHandle);
    virtual bool GetObjectBySaveHandle(unsigned __int64 aHandle, const BSScript::TypeInfo & aDesiredType, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & arObj) const;
    virtual bool GetObjectBySaveHandle(unsigned __int64 auiHandle, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & arObj) const;
    virtual unsigned __int64 GetSaveHandleForStruct(const BSScript::Struct * apStruct) const;
    virtual void SetSaveHandleForStruct(const BSScript::Struct * apStruct, unsigned __int64 auiSaveHandle);
    virtual bool GetStructBySaveHandle(unsigned __int64 auiHandle, BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount> & arpStruct) const;
    virtual unsigned __int64 GetSaveHandleForArray(const BSScript::Array * apArray) const;
    virtual void SetSaveHandleForArray(const BSScript::Array * apArray, unsigned __int64 auiSaveHandle);
    virtual bool GetArrayBySaveHandle(unsigned __int64 auiHandle, BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount> & arArray) const;
    virtual bool GetStackByID(unsigned int auiStackID, BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> & arStack) const;
    virtual BSScript::Internal::WritableStringTable & GetWritableStringTable();
    virtual const BSScript::Internal::WritableStringTable & GetWritableStringTable() const;
    virtual const BSScript::Internal::ReadableStringTable & GetReadableStringTable() const;
    virtual const BSScript::Internal::WritableTypeTable & GetWritableTypeTable() const;
    virtual BSScript::Internal::WritableTypeTable & GetWritableTypeTable();
    virtual const BSScript::Internal::ReadableTypeTable & GetReadableTypeTable() const;
    virtual bool CreateEmptyTasklet(BSScript::Stack * apStack, BSTSmartPointer<BSScript::Internal::CodeTasklet, BSTSmartPointerIntrusiveRefCount> & arpNewTasklet);
    virtual void DumpRunningStacksToLog();
    virtual void DumpStackFrameToLog(unsigned int auiStackID, unsigned int auiFrame, bool abVerbose);
    virtual void GetStackFrame(unsigned int auiStackID, unsigned int auiFrame, bool abWantFilename, BSFixedString & arsStackFrame);
    virtual void DumpPersistenceInformationToLog(const char * apLinePrefix, unsigned __int64 aObject) const;
    virtual void DumpEventRelayInformationToLog(const char * apLinePrefix, unsigned __int64 aObject, const BSFixedString & aScriptName) const;
    bool GetProperty(const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> & apObjType, const char * asPropName, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> & apFoundObjType, BSScript::PropertyTypeInfo & akProperty) const;
    bool GetStaticFunction(const char * asObjectName, const char * asFunctionName, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> & apObj, BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> & apFunc);
    bool GetMethod(const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> & apObjType, const BSFixedString & asMethodName, const BSFixedString & asState, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> & apFoundObjType, BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> & apMethod) const;
    bool CanCastObject(const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> & akObjType, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & akSourceObj) const;
    bool QueueFunctionCall(BSScript::Stack * apStack, const BSTSmartPointer<BSScript::Internal::IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> & akQuery);
    bool QueueReturn(BSScript::Stack * apStack);
    void StackIsFrozen(BSScript::Stack * apStack);
    void SetWaitingForLatent(unsigned int auiStackID);
    bool StartScriptExecution(BSScript::Stack * apStack);
    BSScript::Internal::VirtualMachine::FunctionCallStatus AttemptFunctionCall(BSScript::Stack * apStack, const BSTSmartPointer<BSScript::Internal::IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> & apQuery, bool abInScriptTasklet);
    bool AttemptFunctionReturn(BSScript::Stack * apStack, bool abPopFrame, bool abInScriptTasklet);
    void PushTask(BSScript::Internal::CodeTasklet * apTask);
    virtual void TasksToJobs(BSJobs::JobList & arJobList);
private:
    BSScript::Internal::VirtualMachine & operator=(const BSScript::Internal::VirtualMachine &);
    virtual void PostCachedErrorToLogger(const BSScript::ICachedErrorMessage & aErrorFunctor, unsigned int aStackID, BSScript::ErrorLogger::Severity aSeverity) const;
    virtual void PostCachedErrorToLogger(const BSScript::ICachedErrorMessage & aErrorFunctor, BSScript::ErrorLogger::Severity aSeverity) const;
    void ProcessResetQueue(float afTimeBudget);
    void ProcessMessageQueue(float afTimeBudget, unsigned int & aruiRunningStacksCount, unsigned int & aruiWaitingFunctionMessagesCount);
    void ProcessResumeQueue(float afTimeBudget, unsigned int & aruiSuspendedStacksCount);
    bool ProcessArrayCleanup(float afTimeBudget);
    bool ProcessStructCleanup(float afTimeBudget);
    bool ProcessObjectCleanup(float afTimeBudget, unsigned int & aruiDetachedObjectsCount);
    bool ProcessUnneededObjectCleanup(float aTimeBudget);
    void ForceFullGarbageCollection();
    bool AdjustLocks(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apSelfToLock, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apSelfToUnlock, BSScript::Stack * apStack, bool & abSelfWasLocked) const;
    bool GetObjectTypeImpl(const BSFixedString & aName, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> & arspObjectType);
    bool AttemptObjectReset(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObjToReset);
    bool GetStructTypeImpl(const BSFixedString & asName, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount> & arStructType);
    bool AttemptStackThaw(BSScript::Stack * apStack);
    bool SuspendStack(BSScript::Stack * apStack, const BSTSmartPointer<BSScript::Internal::IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> & apQuery);
    bool PopNextStackToResume(BSScript::Internal::SuspendedStack & arkSuspendedStack);
    void SwapSuspensionQueues();
    void CreateStack(unsigned int auiStackID, BSScript::Stack::StackType aeType, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> & akCallback, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & akObjToUnbind, BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> & arNewStack);
    void CreateStack(BSScript::Stack::StackType aeType, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> & akCallback, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & akObjToUnbind, BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> & arNewStack);
    void EmptyStack(BSScript::Stack * apStack);
    void CleanUpStack(BSScript::Stack * apStack);
    bool StackExists(unsigned int auiStackID);
    void CleanUpScriptList(BSTSmallSharedArray<BSScript::Internal::AttachedScript> & akList);
    void CallOnInit(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apSelf);
    bool CreateDetachedObject(const BSFixedString & asObjectTypeName, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & arNewObj);
    bool CreateArrayImpl(const BSScript::TypeInfo & akElementType, unsigned int auiElementCount, BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount> & arNewArray);
    bool AllStacksFrozen() const;
    bool PopNextFunctionMessage(BSScript::Internal::FunctionMessage & arkMessage);
    bool FindBoundObjectImpl(unsigned __int64 auiCObjHandle, const char * asObjectTypeName, bool abAllowConst, bool abMatchExactType, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & arAttachedObj) const;
    bool DispatchMethodCallImpl(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & aspSelf, const BSFixedString & aFuncName, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> & aArguments, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> & aspCallback, bool aUnbindSelfAfterCall);
    bool DispatchPropCallImpl(bool aIsGetter, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & aspSelf, const BSFixedString & aPropName, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> & aArguments, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> & aspCallback);
    void PreSave();
    bool SaveObjectTable(BSStorage & akStorage, const BSScript::IHandleReaderWriter & akHandleReaderWriter) const;
    bool LoadObjectTable(const BSStorage & aStorage, const BSScript::IHandleReaderWriter & aHandleReaderWriter, unsigned int & aruiObjCount, BSTScrapSet<unsigned __int64> & arObjToLoadBaseDataOn, bool & arbDataValid);
    bool SaveStructTable(BSStorage & arStorage) const;
    bool LoadStructTable(const BSStorage & aStorage, unsigned int & aruiStructCount, bool & arbDataValid);
    bool SaveArrayTable(BSStorage & akStorage) const;
    bool LoadArrayTable(const BSStorage & aStorage, unsigned int & aruiArrayCount, bool & arbDataValid);
    bool SaveStackTable(BSStorage & akStorage) const;
    bool LoadStackTable(const BSStorage & akStorage, unsigned int & aruiStackCount, bool & arbDataValid);
    bool SaveObjects(BSStorage & akStorage) const;
    bool LoadObjects(const BSStorage & akStorage, unsigned int auiObjCount, bool & arbDataValid, BSTScrapSet<unsigned int> & arkPossiblyDeadlockedStacks);
    bool SaveStructs(BSStorage & arStorage) const;
    bool LoadStructs(const BSStorage & aStorage, unsigned int auiStructCount, bool & arbDataValid);
    bool SaveArrays(BSStorage & akStorage) const;
    bool LoadArrays(const BSStorage & akStorage, unsigned int auiArrayCount, bool & arbDataValid);
    bool SaveStacks(BSStorage & akStorage) const;
    bool LoadStacks(const BSStorage & akStorage, unsigned int auiStackCount, bool & arbDataValid);
    bool SaveFuncMsgQueue(BSStorage & akStorage);
    bool LoadFuncMsgQueue(const BSStorage & akStorage, bool & arbDataValid);
    bool SaveQueuedUnbindArray(BSStorage & akStorage) const;
    bool LoadQueuedUnbindArray(const BSStorage & akStorage, bool & arbDataValid);
    bool SavePendingLatentReturns(BSStorage & arStorage) const;
    bool LoadPendingLatentReturns(const BSStorage & aStorage, bool & arDataValid);
    bool SaveEventRelays(BSStorage & akStorage, const BSScript::IHandleReaderWriter & akHandleReaderWriter) const;
    bool LoadEventRelays(const BSStorage & akStorage, const BSScript::IHandleReaderWriter & akHandleReaderWriter, bool & arbDataValid);
    bool SaveSuspendQueues(BSStorage & akStorage);
    bool LoadSuspendQueue(const BSStorage & akStorage, BSTCommonStaticMessageQueue<BSScript::Internal::SuspendedStack, 128> & akTargetQueue, BSTArray<BSScript::Internal::SuspendedStack, BSTArrayHeapAllocator> & akTargetOverflow, bool & arbDataValid);
    static const unsigned int uiVMFunctionMsgMaxC;
    static const unsigned int uiVMSuspendStackMaxC;
    BSScript::ErrorLogger & rkErrorLogger;  // 0x80
    BSScript::IMemoryPagePolicy & rkMemoryPagePolicy;  // 0x88
    BSScript::IObjectHandlePolicy & rkHandlePolicy;  // 0x90
    BSScript::ObjectBindPolicy & rkObjectBindPolicy;  // 0x98
    BSScript::IClientVM & rkClientVM;  // 0xa0
    BSScript::IStackCallbackSaveInterface & rkStackCallbackSaveInterface;  // 0xa8
    BSScript::IProfilePolicy * pProfilePolicy;  // 0xb0
    BSScript::ISavePatcherInterface & rkSavePatcherInterface;  // 0xb8
    BSSpinLock kTypeInfoLock;  // 0xc0
    BSScript::LinkerProcessor kLinker;  // 0xc8
    BSTHashMap<BSFixedString, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kObjectTypeMap;  // 0x168
    BSTHashMap<BSFixedString, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kStructTypeMap;  // 0x198
    BSTHashMap<unsigned int, BSFixedString, BSTDefaultScatterTable> kTypeIDToObjectType;  // 0x1c8
    BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable> kObjectTypeToTypeID;  // 0x1f8
    BSTArray<BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kTypesToUnload;  // 0x228
    BSSpinLock kFuncQueueLock;  // 0x240
    BSTStaticFreeList<BSScript::Internal::FunctionMessage, 1024> kFuncMsgPool;  // 0x248
    BSTCommonLLMessageQueue<BSScript::Internal::FunctionMessage> kFuncMsgQueue;  // 0x8260
    BSTArray<BSScript::Internal::FunctionMessage, BSTArrayHeapAllocator> kOverflowFuncMsgArray;  // 0x8288
    BSTArray<BSScript::Internal::CodeTasklet *, BSTArrayHeapAllocator> VMTaskA;  // 0x82a0
    unsigned int uiWaitingFunctionMessages;  // 0x82b8
    bool bOverstressed;  // 0x82bc
    bool bInitialized;  // 0x82bd
    BSTCommonStaticMessageQueue<BSScript::Internal::SuspendedStack, 128> kSuspendQueue1;  // 0x8300
    BSTCommonStaticMessageQueue<BSScript::Internal::SuspendedStack, 128> kSuspendQueue2;  // 0xa000
    BSTArray<BSScript::Internal::SuspendedStack, BSTArrayHeapAllocator> kOverflowSuspendArray1;  // 0xbd00
    BSTArray<BSScript::Internal::SuspendedStack, BSTArrayHeapAllocator> kOverflowSuspendArray2;  // 0xbd18
    BSSpinLock kSuspendQueueLock;  // 0xbd30
    BSTCommonStaticMessageQueue<BSScript::Internal::SuspendedStack, 128> * pStacksToResume;  // 0xbd38
    BSTArray<BSScript::Internal::SuspendedStack, BSTArrayHeapAllocator> * pStacksToResumeOverflow;  // 0xbd40
    BSTCommonStaticMessageQueue<BSScript::Internal::SuspendedStack, 128> * pStacksToSuspend;  // 0xbd48
    BSTArray<BSScript::Internal::SuspendedStack, BSTArrayHeapAllocator> * pStacksToSuspendOverflow;  // 0xbd50
    BSSpinLock kRunningStacksLock;  // 0xbd58
    BSTHashMap<unsigned int, BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kAllRunningStacks;  // 0xbd60
    BSTHashMap<unsigned int, BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kWaitingLatentReturns;  // 0xbd90
    unsigned int uiNextStackID;  // 0xbdc0
    BSSpinLock kFrozenStacksLock;  // 0xbdc4
    BSTArray<std::unique_ptr<BSScript::Internal::VirtualMachine::PendingLatentReturn, std::default_delete<BSScript::Internal::VirtualMachine::PendingLatentReturn> >, BSTArrayHeapAllocator> PendingLatentReturns;  // 0xbdd0
    BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> kFrozenStacksListHead;  // 0xbde8
    unsigned int uiFrozenStackCount;  // 0xbdf0
    BSScript::Internal::VirtualMachine::FreezeState eFreezeState;  // 0xbdf4
    BSSpinLock kAttachedScriptsLock;  // 0xbdf8
    BSTHashMap<unsigned __int64, BSTSmallSharedArray<BSScript::Internal::AttachedScript>, BSTDefaultScatterTable> kAttachedScripts;  // 0xbe00
    unsigned int uiNextObjectToClean;  // 0xbe30
    unsigned __int64 NextAttachedObjToClean;  // 0xbe38
    BSTArray<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kDetachedScripts;  // 0xbe40
    BSSpinLock StructsLock;  // 0xbe58
    unsigned int uiNextStructToClean;  // 0xbe60
    BSTArray<BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> AllStructs;  // 0xbe68
    BSSpinLock kArraysLock;  // 0xbe80
    unsigned int uiNextArrayToClean;  // 0xbe88
    BSTArray<BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kArrays;  // 0xbe90
    BSSpinLock kObjectResetLock;  // 0xbea8
    BSTArray<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kObjectsAwaitingReset;  // 0xbeb0
    BSSpinLock LoadTableLock;  // 0xbec8
    BSTHashMap<unsigned __int64, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> LoadTable;  // 0xbed0
    BSTHashMap<unsigned __int64, unsigned __int64, BSTDefaultScatterTable> LoadHandlesTable;  // 0xbf00
    BSTHashMap<unsigned __int64, BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> StructLoadTable;  // 0xbf30
    BSTHashMap<unsigned __int64, BSScript::Internal::VirtualMachine::LoadedArrayEntry, BSTDefaultScatterTable> ArrayLoadTable;  // 0xbf60
    BSSpinLock kQueuedUnbindLock;  // 0xbf90
    BSTArray<BSScript::Internal::VirtualMachine::QueuedUnbindRefs, BSTArrayHeapAllocator> kQueuedUnbinds;  // 0xbf98
    BSSpinLock kEventRelayLock;  // 0xbfb0
    BSTHashMap<unsigned __int64, BSTSmartPointer<BSScript::Internal::EventRelay, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kEventRelays;  // 0xbfb8
    unsigned short usCurrentSaveGameVersion;  // 0xbfe8
    unsigned int uiSaveObjectCount;  // 0xbfec
    unsigned int uiSaveStructCount;  // 0xbff0
    unsigned int uiSaveArrayCount;  // 0xbff4
    BSScript::Internal::WritableStringTable kWritableStringTable;  // 0xbff8
    BSScript::Internal::ReadableStringTable kReadableStringTable;  // 0xc010
    BSScript::Internal::WritableTypeTable kWritableTypeTable;  // 0xc028
    BSScript::Internal::ReadableTypeTable kReadableTypeTable;  // 0xc038
};

}  // namespace Internal

}  // namespace BSScript
