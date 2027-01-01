#pragma once
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
struct BSTObjectArenaScrapAlloc;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U> class BSTScrapHashMap;
template <class T, class U> class BSTSet;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BSTEventSink;
template <class T> class BSTThreadScrapFunction;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSJobs { class JobList; }
namespace BSScript { class Array; class BoundScript; class ICachedErrorMessage; class IFunction; class ISavePatcherInterface; class IStackCallbackFunctor; class ITypeLinkedCallback; class IVirtualMachine; class Object; class ObjectBindPolicy; class ObjectTypeInfo; class Stack; class StackFrame; class Struct; class StructTypeInfo; class TypeInfo; class Variable; struct IHandleReaderWriter; struct ILoader; struct IObjectHandlePolicy; struct LogEvent; struct StatsEvent; }
namespace BSScript { namespace Internal { class CodeTasklet; class ReadableStringTable; class ReadableTypeTable; class WritableStringTable; class WritableTypeTable; }}

namespace BSScript {

class IClientVM {
public:
    virtual ~IClientVM();
    virtual bool IsVMFrozen() const = 0;
    virtual void PreSave() = 0;
};

class IStackCallbackSaveInterface {
public:
    virtual ~IStackCallbackSaveInterface();
    virtual bool SaveStackCallback(BSStorage &, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual bool LoadStackCallback(const BSStorage &, bool &, BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> &) const = 0;
};

class ISavePatcherInterface {
public:
    virtual ~ISavePatcherInterface();
    virtual void PatchStackFrame(BSScript::StackFrame &, BSScript::IVirtualMachine &) = 0;
};

class ITypeLinkedCallback {
public:
    virtual ~ITypeLinkedCallback();
    virtual void TypeLinked(const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &) = 0;
};

class IVMSaveLoadInterface {
public:
    typedef unsigned __int64 ObjectSaveHandle;
    typedef unsigned __int64 StructSaveHandle;
    typedef unsigned __int64 ArraySaveHandle;
    virtual ~IVMSaveLoadInterface();
    virtual bool SaveGame(BSStorage &, const BSScript::IHandleReaderWriter &, bool) = 0;
    virtual bool LoadGame(const BSStorage &, const BSScript::IHandleReaderWriter &, bool &, bool &) = 0;
    virtual void MarkSaveInvalid(BSStorage &) = 0;
    virtual unsigned short GetSaveGameVersion() const = 0;
    virtual void CleanupSave() = 0;
    virtual void CleanupLoad() = 0;
    virtual void DropAllRunningData() = 0;
    virtual unsigned __int64 GetSaveHandleForObject(const BSScript::Object *) const = 0;
    virtual void SetSaveHandleForObject(const BSScript::Object *, unsigned __int64) = 0;
    virtual bool GetObjectBySaveHandle(unsigned __int64, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual bool GetObjectBySaveHandle(unsigned __int64, const BSScript::TypeInfo &, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual unsigned __int64 GetSaveHandleForStruct(const BSScript::Struct *) const = 0;
    virtual void SetSaveHandleForStruct(const BSScript::Struct *, unsigned __int64) = 0;
    virtual bool GetStructBySaveHandle(unsigned __int64, BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual unsigned __int64 GetSaveHandleForArray(const BSScript::Array *) const = 0;
    virtual void SetSaveHandleForArray(const BSScript::Array *, unsigned __int64) = 0;
    virtual bool GetArrayBySaveHandle(unsigned __int64, BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual bool GetStackByID(unsigned int, BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual BSScript::Internal::WritableStringTable & GetWritableStringTable() = 0;
    virtual const BSScript::Internal::WritableStringTable & GetWritableStringTable() const = 0;
    virtual const BSScript::Internal::ReadableStringTable & GetReadableStringTable() const = 0;
    virtual BSScript::Internal::WritableTypeTable & GetWritableTypeTable() = 0;
    virtual const BSScript::Internal::WritableTypeTable & GetWritableTypeTable() const = 0;
    virtual const BSScript::Internal::ReadableTypeTable & GetReadableTypeTable() const = 0;
    virtual bool CreateEmptyTasklet(BSScript::Stack *, BSTSmartPointer<BSScript::Internal::CodeTasklet, BSTSmartPointerIntrusiveRefCount> &) = 0;
};

class IVMDebugInterface {
public:
    virtual ~IVMDebugInterface();
    virtual void DumpRunningStacksToLog() = 0;
    virtual void DumpStackFrameToLog(unsigned int, unsigned int, bool) = 0;
    virtual void GetStackFrame(unsigned int, unsigned int, bool, BSFixedString &) = 0;
    virtual void DumpPersistenceInformationToLog(const char *, unsigned __int64) const = 0;
    virtual void DumpEventRelayInformationToLog(const char *, unsigned __int64, const BSFixedString &) const = 0;
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void SetLoader(BSScript::ILoader *) = 0;
    virtual void SetLinkedCallback(BSScript::ITypeLinkedCallback *) = 0;
    virtual void Update(float) = 0;
    virtual void UpdateTasklets(float) = 0;
    virtual void SetOverstressed(bool) = 0;
    virtual bool IsCompletelyFrozen() const = 0;
    virtual bool RegisterObjectType(unsigned int, const char *) = 0;
    virtual bool GetScriptObjectType(unsigned int, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual bool GetScriptObjectType(const BSFixedString &, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual bool GetScriptObjectTypeNoLoad(unsigned int, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual bool GetScriptObjectTypeNoLoad(const BSFixedString &, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual bool GetTypeIDForScriptObject(const BSFixedString &, unsigned int &) const = 0;
    virtual void GetScriptObjectsWithATypeID(BSScrapArray<BSFixedString> &) const = 0;
    virtual bool GetParentNativeType(const BSFixedString &, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual bool TypeIsValid(const BSFixedString &) = 0;
    virtual bool ReloadType(const char *) = 0;
    virtual void TasksToJobs(BSJobs::JobList &) = 0;
    virtual void CalculateFullReloadList(const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> &, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &) const = 0;
    virtual bool GetScriptStructType(const BSFixedString &, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual bool GetScriptStructTypeNoLoad(const BSFixedString &, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual bool GetChildStructTypes(const BSFixedString &, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &) const = 0;
    virtual bool CreateObject(const BSFixedString &, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual bool CreateObject(const BSFixedString &, const BSTScrapHashMap<BSFixedString, BSScript::Variable> &, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual bool CreateStruct(const BSFixedString &, BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual bool CreateArray(BSScript::TypeInfo::RawType, const BSFixedString &, unsigned int, BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual bool CreateArray(const BSScript::TypeInfo &, unsigned int, BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual bool BindNativeMethod(BSScript::IFunction *) = 0;
    virtual void SetCallableFromTasklets(const char *, const char *, bool) = 0;
    virtual void SetCallableFromTasklets(const char *, const char *, const char *, bool) = 0;
    virtual void ForEachBoundObject(unsigned __int64, const BSTThreadScrapFunction<BSContainer::ForEachResult __cdecl(BSScript::Object *)> &) = 0;
    virtual bool FindBoundObject(unsigned __int64, const char *, bool, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, bool) const = 0;
    virtual void MoveBoundObjects(unsigned __int64, unsigned __int64) = 0;
    virtual void ResetAllBoundObjects(unsigned __int64) = 0;
    virtual bool CastObject(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual bool SetPropertyValue(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const char *, const BSScript::Variable &, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual bool GetPropertyValue(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const char *, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual bool GetVariableValue(unsigned __int64, const BSFixedString &, unsigned int, BSScript::Variable &) const = 0;
    virtual bool GetVariableValue(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, unsigned int, BSScript::Variable &) const = 0;
    virtual bool HandleImplementsEvent(unsigned __int64, const BSFixedString &) const = 0;
    virtual bool AddEventRelay(unsigned __int64, const BSFixedString &, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual void RemoveEventRelay(unsigned __int64, const BSFixedString &, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual void RemoveAllEventRelays(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual void SendEvent(unsigned __int64, const BSFixedString &, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> &, const BSTThreadScrapFunction<bool __cdecl(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &)> &, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual bool DispatchStaticCall(const BSFixedString &, const BSFixedString &, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> &, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual bool DispatchMethodCall(unsigned __int64, const BSFixedString &, const BSFixedString &, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> &, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual bool DispatchMethodCall(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const BSFixedString &, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> &, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual bool DispatchUnboundMethodCall(unsigned __int64, const BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> &, const BSFixedString &, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> &, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual bool IsWaitingOnLatent(unsigned int) const = 0;
    virtual void ReturnFromLatent(unsigned int, const BSScript::Variable &) = 0;
    virtual BSScript::ErrorLogger & GetErrorLogger() const = 0;
    virtual const BSScript::IObjectHandlePolicy & GetObjectHandlePolicy() const = 0;
    virtual BSScript::IObjectHandlePolicy & GetObjectHandlePolicy() = 0;
    virtual const BSScript::ObjectBindPolicy & GetObjectBindPolicy() const = 0;
    virtual BSScript::ObjectBindPolicy & GetObjectBindPolicy() = 0;
    virtual BSScript::ISavePatcherInterface & GetSavePatcherInterface() = 0;
    virtual void RegisterForLogEvent(BSTEventSink<BSScript::LogEvent> *) = 0;
    virtual void UnregisterForLogEvent(BSTEventSink<BSScript::LogEvent> *) = 0;
    virtual void RegisterForStatsEvent(BSTEventSink<BSScript::StatsEvent> *) = 0;
    virtual void UnregisterForStatsEvent(BSTEventSink<BSScript::StatsEvent> *) = 0;
private:
    virtual void PostCachedErrorToLogger(const BSScript::ICachedErrorMessage &, BSScript::ErrorLogger::Severity) const = 0;
    virtual void PostCachedErrorToLogger(const BSScript::ICachedErrorMessage &, unsigned int, BSScript::ErrorLogger::Severity) const = 0;
};

}  // namespace BSScript
