#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscrapset.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
class BSTArrayHeapAllocator;
struct BSTObjectArenaScrapAlloc;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> class BSTSet;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BSTScrapSet;
template <class T> class BSTSmallSharedArray;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class Array; class ErrorLogger; class IStackCallbackSaveInterface; class IVMSaveLoadInterface; class IVirtualMachine; class Object; class ObjectTypeInfo; class Stack; class Struct; struct IHandleReaderWriter; struct IObjectHandlePolicy; }
namespace BSScript { namespace Internal { class AttachedScript; class EventRelay; class VirtualMachine; struct FunctionMessage; struct SuspendedStack; }}

namespace BSScript {

namespace Internal {

namespace `anonymous-namespace' {

class FreezeStacksFunctor {
    FreezeStacksFunctor(const BSScript::Internal::`anonymous-namespace'::FreezeStacksFunctor &);
public:
    FreezeStacksFunctor();
    BSContainer::ForEachResult operator()(unsigned int, const BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> &);
private:
    BSScript::Internal::`anonymous-namespace'::FreezeStacksFunctor & operator=(const BSScript::Internal::`anonymous-namespace'::FreezeStacksFunctor &);
};

class ThawStacksFunctor {
    ThawStacksFunctor(const BSScript::Internal::`anonymous-namespace'::ThawStacksFunctor &);
public:
    ThawStacksFunctor();
    BSContainer::ForEachResult operator()(unsigned int, const BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> &);
private:
    BSScript::Internal::`anonymous-namespace'::ThawStacksFunctor & operator=(const BSScript::Internal::`anonymous-namespace'::ThawStacksFunctor &);
};

class DumpEmptyWaitingCallsFunctor {
    DumpEmptyWaitingCallsFunctor(const BSScript::Internal::`anonymous-namespace'::DumpEmptyWaitingCallsFunctor &);
public:
    DumpEmptyWaitingCallsFunctor(BSTScrapSet<unsigned int> &, BSScript::ErrorLogger &);
    BSContainer::ForEachResult operator()(const BSScript::Internal::SuspendedStack &);
    BSContainer::ForEachResult operator()(const BSScript::Internal::FunctionMessage &);
private:
    BSScript::Internal::`anonymous-namespace'::DumpEmptyWaitingCallsFunctor & operator=(const BSScript::Internal::`anonymous-namespace'::DumpEmptyWaitingCallsFunctor &);
    BSTScrapSet<unsigned int> & rkStacksAlreadyDumped;  // 0x0
    BSScript::ErrorLogger & rkErrorLogger;  // 0x8
};

class DumpRunningStacksFunctor {
    DumpRunningStacksFunctor(const BSScript::Internal::`anonymous-namespace'::DumpRunningStacksFunctor &);
public:
    DumpRunningStacksFunctor(const BSTScrapSet<unsigned int> &, BSScript::ErrorLogger &);
    BSContainer::ForEachResult operator()(unsigned int, const BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> &);
private:
    BSScript::Internal::`anonymous-namespace'::DumpRunningStacksFunctor & operator=(const BSScript::Internal::`anonymous-namespace'::DumpRunningStacksFunctor &);
    const BSTScrapSet<unsigned int> & kStacksAlreadyDumped;  // 0x0
    BSScript::ErrorLogger & rkErrorLogger;  // 0x8
};

class PreSaveFunctor {
    PreSaveFunctor(const BSScript::Internal::`anonymous-namespace'::PreSaveFunctor &);
public:
    PreSaveFunctor(BSScript::IVMSaveLoadInterface &, const BSScript::IVirtualMachine &);
    unsigned int QObjectCount() const;
    unsigned int QStructCount() const;
    unsigned int QArrayCount() const;
    BSContainer::ForEachResult operator()(unsigned __int64, const BSTSmartPointer<BSScript::Internal::EventRelay, BSTSmartPointerIntrusiveRefCount> &);
    BSContainer::ForEachResult operator()(const BSScript::Internal::SuspendedStack &);
    BSContainer::ForEachResult operator()(const BSScript::Internal::FunctionMessage &);
    BSContainer::ForEachResult operator()(unsigned int, const BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> &);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount> &);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount> &);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &);
    BSContainer::ForEachResult operator()(unsigned __int64, const BSTSmallSharedArray<BSScript::Internal::AttachedScript> &);
    BSContainer::ForEachResult operator()(const BSScript::Internal::AttachedScript &);
private:
    BSScript::Internal::`anonymous-namespace'::PreSaveFunctor & operator=(const BSScript::Internal::`anonymous-namespace'::PreSaveFunctor &);
    BSScript::IVMSaveLoadInterface & rSaveLoadInterface;  // 0x0
    const BSScript::IVirtualMachine & TheVM;  // 0x8
    unsigned int uiObjectCount;  // 0x10
    unsigned int uiStructCount;  // 0x14
    unsigned int uiArrayCount;  // 0x18
};

class WriteObjectTableEntryFunctor {
    WriteObjectTableEntryFunctor(const BSScript::Internal::`anonymous-namespace'::WriteObjectTableEntryFunctor &);
public:
    WriteObjectTableEntryFunctor(BSStorage &, const BSScript::IHandleReaderWriter &, const BSScript::IObjectHandlePolicy &, const BSScript::IVMSaveLoadInterface &, const BSScript::IVirtualMachine &, unsigned __int64);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(const BSScript::Internal::AttachedScript &);
private:
    BSScript::Internal::`anonymous-namespace'::WriteObjectTableEntryFunctor & operator=(const BSScript::Internal::`anonymous-namespace'::WriteObjectTableEntryFunctor &);
    BSStorage & rkStorage;  // 0x0
    const BSScript::IHandleReaderWriter & kHandleReaderWriter;  // 0x8
    const BSScript::IObjectHandlePolicy & kHandlePolicy;  // 0x10
    const BSScript::IVMSaveLoadInterface & kSaveLoadInterface;  // 0x18
    const BSScript::IVirtualMachine & kVM;  // 0x20
    unsigned __int64 kObjHandle;  // 0x28
    bool bSuccess;  // 0x30
};

class WriteObjectTableFunctor {
    WriteObjectTableFunctor(const BSScript::Internal::`anonymous-namespace'::WriteObjectTableFunctor &);
public:
    WriteObjectTableFunctor(BSStorage &, const BSScript::IHandleReaderWriter &, const BSScript::IObjectHandlePolicy &, const BSScript::IVMSaveLoadInterface &, const BSScript::IVirtualMachine &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(unsigned __int64, const BSTSmallSharedArray<BSScript::Internal::AttachedScript> &);
private:
    BSScript::Internal::`anonymous-namespace'::WriteObjectTableFunctor & operator=(const BSScript::Internal::`anonymous-namespace'::WriteObjectTableFunctor &);
    BSStorage & rkStorage;  // 0x0
    const BSScript::IHandleReaderWriter & kHandleReaderWriter;  // 0x8
    const BSScript::IObjectHandlePolicy & kHandlePolicy;  // 0x10
    const BSScript::IVMSaveLoadInterface & kSaveLoadInterface;  // 0x18
    const BSScript::IVirtualMachine & kVM;  // 0x20
    bool bSuccess;  // 0x28
};

class WriteDetachedObjectTableFunctor {
    WriteDetachedObjectTableFunctor(const BSScript::Internal::`anonymous-namespace'::WriteDetachedObjectTableFunctor &);
public:
    WriteDetachedObjectTableFunctor(BSStorage &, const BSScript::IVMSaveLoadInterface &, const BSScript::IVirtualMachine &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &);
private:
    BSScript::Internal::`anonymous-namespace'::WriteDetachedObjectTableFunctor & operator=(const BSScript::Internal::`anonymous-namespace'::WriteDetachedObjectTableFunctor &);
    BSStorage & rkStorage;  // 0x0
    const BSScript::IVMSaveLoadInterface & kSaveLoadInterface;  // 0x8
    const BSScript::IVirtualMachine & kVM;  // 0x10
    bool bSuccess;  // 0x18
};

class WriteArrayTableFunctor {
    WriteArrayTableFunctor(const BSScript::Internal::`anonymous-namespace'::WriteArrayTableFunctor &);
public:
    WriteArrayTableFunctor(BSStorage &, const BSScript::IVMSaveLoadInterface &, const BSScript::IVirtualMachine &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount> &);
private:
    BSScript::Internal::`anonymous-namespace'::WriteArrayTableFunctor & operator=(const BSScript::Internal::`anonymous-namespace'::WriteArrayTableFunctor &);
    BSStorage & rStorage;  // 0x0
    const BSScript::IVMSaveLoadInterface & SaveLoadInterface;  // 0x8
    const BSScript::IVirtualMachine & TheVM;  // 0x10
    bool bSuccess;  // 0x18
};

class WriteStackTableFunctor {
    WriteStackTableFunctor(const BSScript::Internal::`anonymous-namespace'::WriteStackTableFunctor &);
public:
    WriteStackTableFunctor(BSStorage &, const BSScript::IVirtualMachine &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(unsigned int, const BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> &);
private:
    BSScript::Internal::`anonymous-namespace'::WriteStackTableFunctor & operator=(const BSScript::Internal::`anonymous-namespace'::WriteStackTableFunctor &);
    BSStorage & rkStorage;  // 0x0
    const BSScript::IVirtualMachine & kVM;  // 0x8
    bool bSuccess;  // 0x10
};

class WriteSingleObjectFunctor {
    WriteSingleObjectFunctor(const BSScript::Internal::`anonymous-namespace'::WriteSingleObjectFunctor &);
public:
    WriteSingleObjectFunctor(BSStorage &, const BSScript::IObjectHandlePolicy &, const BSScript::IVMSaveLoadInterface &, const BSScript::IVirtualMachine &, unsigned __int64);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &);
    BSContainer::ForEachResult operator()(const BSScript::Internal::AttachedScript &);
private:
    BSScript::Internal::`anonymous-namespace'::WriteSingleObjectFunctor & operator=(const BSScript::Internal::`anonymous-namespace'::WriteSingleObjectFunctor &);
    void WriteObjectToDisk(const BSScript::Object *);
    BSStorage & rkStorage;  // 0x0
    const BSScript::IObjectHandlePolicy & kHandlePolicy;  // 0x8
    const BSScript::IVMSaveLoadInterface & kSaveLoadInterface;  // 0x10
    const BSScript::IVirtualMachine & kVM;  // 0x18
    unsigned __int64 kObjHandle;  // 0x20
    bool bSuccess;  // 0x28
};

class WriteObjectsFunctor {
    WriteObjectsFunctor(const BSScript::Internal::`anonymous-namespace'::WriteObjectsFunctor &);
public:
    WriteObjectsFunctor(BSStorage &, const BSScript::IObjectHandlePolicy &, const BSScript::IVirtualMachine &, const BSScript::IVMSaveLoadInterface &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(unsigned __int64, const BSTSmallSharedArray<BSScript::Internal::AttachedScript> &);
private:
    BSScript::Internal::`anonymous-namespace'::WriteObjectsFunctor & operator=(const BSScript::Internal::`anonymous-namespace'::WriteObjectsFunctor &);
    BSStorage & rkStorage;  // 0x0
    const BSScript::IObjectHandlePolicy & kHandlePolicy;  // 0x8
    const BSScript::IVirtualMachine & kVM;  // 0x10
    const BSScript::IVMSaveLoadInterface & kSaveLoadInterface;  // 0x18
    bool bSuccess;  // 0x20
};

class WriteArraysFunctor {
    WriteArraysFunctor(const BSScript::Internal::`anonymous-namespace'::WriteArraysFunctor &);
public:
    WriteArraysFunctor(BSStorage &, const BSScript::IVMSaveLoadInterface &, const BSScript::IVirtualMachine &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount> &);
private:
    BSScript::Internal::`anonymous-namespace'::WriteArraysFunctor & operator=(const BSScript::Internal::`anonymous-namespace'::WriteArraysFunctor &);
    BSStorage & rkStorage;  // 0x0
    const BSScript::IVMSaveLoadInterface & kSaveLoadInterface;  // 0x8
    const BSScript::IVirtualMachine & kVM;  // 0x10
    bool bSuccess;  // 0x18
};

class WriteStacksFunctor {
    WriteStacksFunctor(const BSScript::Internal::`anonymous-namespace'::WriteStacksFunctor &);
public:
    WriteStacksFunctor(BSStorage &, const BSScript::IObjectHandlePolicy &, const BSScript::IVMSaveLoadInterface &, const BSScript::IVirtualMachine &, const BSScript::IStackCallbackSaveInterface &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(unsigned int, const BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> &);
private:
    BSScript::Internal::`anonymous-namespace'::WriteStacksFunctor & operator=(const BSScript::Internal::`anonymous-namespace'::WriteStacksFunctor &);
    BSStorage & rkStorage;  // 0x0
    const BSScript::IObjectHandlePolicy & kHandlePolicy;  // 0x8
    const BSScript::IVMSaveLoadInterface & kSaveLoadInterface;  // 0x10
    const BSScript::IVirtualMachine & kVM;  // 0x18
    const BSScript::IStackCallbackSaveInterface & rkStackCallbackSaveInterface;  // 0x20
    bool bSuccess;  // 0x28
};

class WriteFunctionMsgFunctor {
    WriteFunctionMsgFunctor(const BSScript::Internal::`anonymous-namespace'::WriteFunctionMsgFunctor &);
public:
    WriteFunctionMsgFunctor(BSStorage &, const BSScript::IVMSaveLoadInterface &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(const BSScript::Internal::FunctionMessage &);
private:
    BSScript::Internal::`anonymous-namespace'::WriteFunctionMsgFunctor & operator=(const BSScript::Internal::`anonymous-namespace'::WriteFunctionMsgFunctor &);
    BSStorage & rkStorage;  // 0x0
    const BSScript::IVMSaveLoadInterface & kSaveLoadInterface;  // 0x8
    bool bSuccess;  // 0x10
};

class WriteSuspendedStackFunctor {
    WriteSuspendedStackFunctor(const BSScript::Internal::`anonymous-namespace'::WriteSuspendedStackFunctor &);
public:
    WriteSuspendedStackFunctor(BSStorage &, const BSScript::IVMSaveLoadInterface &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(const BSScript::Internal::SuspendedStack &);
private:
    BSScript::Internal::`anonymous-namespace'::WriteSuspendedStackFunctor & operator=(const BSScript::Internal::`anonymous-namespace'::WriteSuspendedStackFunctor &);
    BSStorage & rkStorage;  // 0x0
    const BSScript::IVMSaveLoadInterface & kSaveLoadInterface;  // 0x8
    bool bSuccess;  // 0x10
};

class WriteEventRelayFunctor {
    WriteEventRelayFunctor(const BSScript::Internal::`anonymous-namespace'::WriteEventRelayFunctor &);
public:
    WriteEventRelayFunctor(BSStorage &, const BSScript::IHandleReaderWriter &, const BSScript::IVMSaveLoadInterface &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(unsigned __int64, const BSTSmartPointer<BSScript::Internal::EventRelay, BSTSmartPointerIntrusiveRefCount> &);
private:
    BSScript::Internal::`anonymous-namespace'::WriteEventRelayFunctor & operator=(const BSScript::Internal::`anonymous-namespace'::WriteEventRelayFunctor &);
    BSStorage & rkStorage;  // 0x0
    const BSScript::IHandleReaderWriter & kHandleReaderWriter;  // 0x8
    const BSScript::IVMSaveLoadInterface & kSaveLoadInterface;  // 0x10
    bool bSuccess;  // 0x18
};

class CollectObjectTypesFunctor {
    CollectObjectTypesFunctor(const BSScript::Internal::`anonymous-namespace'::CollectObjectTypesFunctor &);
public:
    CollectObjectTypesFunctor(BSScrapArray<BSFixedString> &);
    BSContainer::ForEachResult operator()(const BSFixedString &, unsigned int);
private:
    BSScript::Internal::`anonymous-namespace'::CollectObjectTypesFunctor & operator=(const BSScript::Internal::`anonymous-namespace'::CollectObjectTypesFunctor &);
    BSScrapArray<BSFixedString> & rkTargetArray;  // 0x0
    unsigned int uiCurIndex;  // 0x8
};

class DeadlockedStacksCollectionFunctor {
    DeadlockedStacksCollectionFunctor(const BSScript::Internal::`anonymous-namespace'::DeadlockedStacksCollectionFunctor &);
public:
    DeadlockedStacksCollectionFunctor(const BSTScrapSet<unsigned int> &);
    BSContainer::ForEachResult operator()(const BSScript::Internal::SuspendedStack &, bool &);
    const BSScrapArray<BSScript::Internal::SuspendedStack> & QDeadlockedStacks() const;
private:
    BSScript::Internal::`anonymous-namespace'::DeadlockedStacksCollectionFunctor & operator=(const BSScript::Internal::`anonymous-namespace'::DeadlockedStacksCollectionFunctor &);
    const BSTScrapSet<unsigned int> & kPotentiallyDeadlockedStacks;  // 0x0
    BSScrapArray<BSScript::Internal::SuspendedStack> kDeadlockedStacks;  // 0x8
};

class ScriptNode : public BSIntrusiveRefCounted {
public:
    ScriptNode(const BSFixedString &);
    BSFixedString sScriptName;  // 0x8
    BSTArray<BSTSmartPointer<ScriptNode, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kChildren;  // 0x10
};

class BuildChildReferenceFunctor {
    BuildChildReferenceFunctor(const BSScript::Internal::`anonymous-namespace'::BuildChildReferenceFunctor &);
public:
    BuildChildReferenceFunctor(BSTHashMap<BSFixedString, BSTSmartPointer<ScriptNode, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> &);
    BSContainer::ForEachResult operator()(const BSFixedString &, const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &);
private:
    BSScript::Internal::`anonymous-namespace'::BuildChildReferenceFunctor & operator=(const BSScript::Internal::`anonymous-namespace'::BuildChildReferenceFunctor &);
    void AddToParentNode(const BSTSmartPointer<ScriptNode, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &);
    BSTHashMap<BSFixedString, BSTSmartPointer<ScriptNode, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> & rkReference;  // 0x0
};

class BuildReloadListFunctor {
    BuildReloadListFunctor(const BSScript::Internal::`anonymous-namespace'::BuildReloadListFunctor &);
public:
    BuildReloadListFunctor(const BSScript::Internal::VirtualMachine &, const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> &, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &);
    BSContainer::ForEachResult operator()(const BSFixedString &);
private:
    BSScript::Internal::`anonymous-namespace'::BuildReloadListFunctor & operator=(const BSScript::Internal::`anonymous-namespace'::BuildReloadListFunctor &);
    void BuildChildReferenceMap();
    void ProcessType(const BSFixedString &);
    void AddScriptToList(const BSFixedString &);
    void AddNodeAndChildrenToList(const BSTSmartPointer<ScriptNode, BSTSmartPointerIntrusiveRefCount> &);
    const BSScript::Internal::VirtualMachine & kVM;  // 0x0
    const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> & kScriptSet;  // 0x8
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> & rkOutScriptList;  // 0x10
    BSTScrapSet<BSFixedString> kScriptsAccountedFor;  // 0x18
    BSTHashMap<BSFixedString, BSTSmartPointer<ScriptNode, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kChildScriptReference;  // 0x38
};

class RemoveAllEventRelaysFunctor {
    RemoveAllEventRelaysFunctor(const BSScript::Internal::`anonymous-namespace'::RemoveAllEventRelaysFunctor &);
public:
    RemoveAllEventRelaysFunctor(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &);
    BSContainer::ForEachResult operator()(unsigned __int64, const BSTSmartPointer<BSScript::Internal::EventRelay, BSTSmartPointerIntrusiveRefCount> &, bool &) const;
private:
    BSScript::Internal::`anonymous-namespace'::RemoveAllEventRelaysFunctor & operator=(const BSScript::Internal::`anonymous-namespace'::RemoveAllEventRelaysFunctor &);
    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & pDestObj;  // 0x0
};

}  // namespace `anonymous-namespace'

}  // namespace Internal

}  // namespace BSScript
