#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscrapset.h"
#include "bscore/bstset.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
struct BSTObjectArenaScrapAlloc;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T> class BSScrapArray;
template <class T> class BSTScrapSet;
template <class T> class BSTSmallSharedArray;

namespace BSScript {
class Array;
class ErrorLogger;
class IStackCallbackSaveInterface;
class IVMSaveLoadInterface;
class IVirtualMachine;
class Object;
class ObjectTypeInfo;
class Stack;
class Struct;
struct IHandleReaderWriter;
struct IObjectHandlePolicy;
}

namespace BSScript {
namespace Internal {
class AttachedScript;
class EventRelay;
class VirtualMachine;
struct FunctionMessage;
struct SuspendedStack;
}}

namespace BSScript {

namespace Internal {

namespace {

class FreezeStacksFunctor {
    FreezeStacksFunctor(const FreezeStacksFunctor &);
public:
    FreezeStacksFunctor();
    BSContainer::ForEachResult operator()(unsigned int, const BSTSmartPointer<Stack> &);
private:
    FreezeStacksFunctor &operator=(const FreezeStacksFunctor &);
};

class ThawStacksFunctor {
    ThawStacksFunctor(const ThawStacksFunctor &);
public:
    ThawStacksFunctor();
    BSContainer::ForEachResult operator()(unsigned int, const BSTSmartPointer<Stack> &);
private:
    ThawStacksFunctor &operator=(const ThawStacksFunctor &);
};

class DumpEmptyWaitingCallsFunctor {
    DumpEmptyWaitingCallsFunctor(const DumpEmptyWaitingCallsFunctor &);
public:
    DumpEmptyWaitingCallsFunctor(BSTScrapSet<unsigned int> &, ErrorLogger &);
    BSContainer::ForEachResult operator()(const SuspendedStack &);
    BSContainer::ForEachResult operator()(const FunctionMessage &);
private:
    DumpEmptyWaitingCallsFunctor &operator=(const DumpEmptyWaitingCallsFunctor &);
    BSTScrapSet<unsigned int> &rkStacksAlreadyDumped;
    ErrorLogger &rkErrorLogger;
};

class DumpRunningStacksFunctor {
    DumpRunningStacksFunctor(const DumpRunningStacksFunctor &);
public:
    DumpRunningStacksFunctor(const BSTScrapSet<unsigned int> &, ErrorLogger &);
    BSContainer::ForEachResult operator()(unsigned int, const BSTSmartPointer<Stack> &);
private:
    DumpRunningStacksFunctor &operator=(const DumpRunningStacksFunctor &);
    const BSTScrapSet<unsigned int> &kStacksAlreadyDumped;
    ErrorLogger &rkErrorLogger;
};

class PreSaveFunctor {
    PreSaveFunctor(const PreSaveFunctor &);
public:
    PreSaveFunctor(IVMSaveLoadInterface &, const IVirtualMachine &);
    unsigned int QObjectCount() const;
    unsigned int QStructCount() const;
    unsigned int QArrayCount() const;
    BSContainer::ForEachResult operator()(unsigned __int64, const BSTSmartPointer<EventRelay> &);
    BSContainer::ForEachResult operator()(const SuspendedStack &);
    BSContainer::ForEachResult operator()(const FunctionMessage &);
    BSContainer::ForEachResult operator()(unsigned int, const BSTSmartPointer<Stack> &);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<Array> &);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<Struct> &);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<Object> &);
    BSContainer::ForEachResult operator()(unsigned __int64, const BSTSmallSharedArray<AttachedScript> &);
    BSContainer::ForEachResult operator()(const AttachedScript &);
private:
    PreSaveFunctor &operator=(const PreSaveFunctor &);
    IVMSaveLoadInterface &rSaveLoadInterface;
    const IVirtualMachine &TheVM;
    unsigned int uiObjectCount;
    unsigned int uiStructCount;
    unsigned int uiArrayCount;
};

class WriteObjectTableEntryFunctor {
    WriteObjectTableEntryFunctor(const WriteObjectTableEntryFunctor &);
public:
    WriteObjectTableEntryFunctor(BSStorage &, const IHandleReaderWriter &, const IObjectHandlePolicy &, const IVMSaveLoadInterface &,
                                 const IVirtualMachine &, unsigned __int64);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(const AttachedScript &);
private:
    WriteObjectTableEntryFunctor &operator=(const WriteObjectTableEntryFunctor &);
    BSStorage &rkStorage;
    const IHandleReaderWriter &kHandleReaderWriter;
    const IObjectHandlePolicy &kHandlePolicy;
    const IVMSaveLoadInterface &kSaveLoadInterface;
    const IVirtualMachine &kVM;
    unsigned __int64 kObjHandle;
    bool bSuccess;
};

class WriteObjectTableFunctor {
    WriteObjectTableFunctor(const WriteObjectTableFunctor &);
public:
    WriteObjectTableFunctor(BSStorage &, const IHandleReaderWriter &, const IObjectHandlePolicy &, const IVMSaveLoadInterface &,
                            const IVirtualMachine &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(unsigned __int64, const BSTSmallSharedArray<AttachedScript> &);
private:
    WriteObjectTableFunctor &operator=(const WriteObjectTableFunctor &);
    BSStorage &rkStorage;
    const IHandleReaderWriter &kHandleReaderWriter;
    const IObjectHandlePolicy &kHandlePolicy;
    const IVMSaveLoadInterface &kSaveLoadInterface;
    const IVirtualMachine &kVM;
    bool bSuccess;
};

class WriteDetachedObjectTableFunctor {
    WriteDetachedObjectTableFunctor(const WriteDetachedObjectTableFunctor &);
public:
    WriteDetachedObjectTableFunctor(BSStorage &, const IVMSaveLoadInterface &, const IVirtualMachine &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<Object> &);
private:
    WriteDetachedObjectTableFunctor &operator=(const WriteDetachedObjectTableFunctor &);
    BSStorage &rkStorage;
    const IVMSaveLoadInterface &kSaveLoadInterface;
    const IVirtualMachine &kVM;
    bool bSuccess;
};

class WriteArrayTableFunctor {
    WriteArrayTableFunctor(const WriteArrayTableFunctor &);
public:
    WriteArrayTableFunctor(BSStorage &, const IVMSaveLoadInterface &, const IVirtualMachine &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<Array> &);
private:
    WriteArrayTableFunctor &operator=(const WriteArrayTableFunctor &);
    BSStorage &rStorage;
    const IVMSaveLoadInterface &SaveLoadInterface;
    const IVirtualMachine &TheVM;
    bool bSuccess;
};

class WriteStackTableFunctor {
    WriteStackTableFunctor(const WriteStackTableFunctor &);
public:
    WriteStackTableFunctor(BSStorage &, const IVirtualMachine &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(unsigned int, const BSTSmartPointer<Stack> &);
private:
    WriteStackTableFunctor &operator=(const WriteStackTableFunctor &);
    BSStorage &rkStorage;
    const IVirtualMachine &kVM;
    bool bSuccess;
};

class WriteSingleObjectFunctor {
    WriteSingleObjectFunctor(const WriteSingleObjectFunctor &);
public:
    WriteSingleObjectFunctor(BSStorage &, const IObjectHandlePolicy &, const IVMSaveLoadInterface &, const IVirtualMachine &,
                             unsigned __int64);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<Object> &);
    BSContainer::ForEachResult operator()(const AttachedScript &);
private:
    WriteSingleObjectFunctor &operator=(const WriteSingleObjectFunctor &);
    void WriteObjectToDisk(const Object *);
    BSStorage &rkStorage;
    const IObjectHandlePolicy &kHandlePolicy;
    const IVMSaveLoadInterface &kSaveLoadInterface;
    const IVirtualMachine &kVM;
    unsigned __int64 kObjHandle;
    bool bSuccess;
};

class WriteObjectsFunctor {
    WriteObjectsFunctor(const WriteObjectsFunctor &);
public:
    WriteObjectsFunctor(BSStorage &, const IObjectHandlePolicy &, const IVirtualMachine &, const IVMSaveLoadInterface &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(unsigned __int64, const BSTSmallSharedArray<AttachedScript> &);
private:
    WriteObjectsFunctor &operator=(const WriteObjectsFunctor &);
    BSStorage &rkStorage;
    const IObjectHandlePolicy &kHandlePolicy;
    const IVirtualMachine &kVM;
    const IVMSaveLoadInterface &kSaveLoadInterface;
    bool bSuccess;
};

class WriteArraysFunctor {
    WriteArraysFunctor(const WriteArraysFunctor &);
public:
    WriteArraysFunctor(BSStorage &, const IVMSaveLoadInterface &, const IVirtualMachine &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<Array> &);
private:
    WriteArraysFunctor &operator=(const WriteArraysFunctor &);
    BSStorage &rkStorage;
    const IVMSaveLoadInterface &kSaveLoadInterface;
    const IVirtualMachine &kVM;
    bool bSuccess;
};

class WriteStacksFunctor {
    WriteStacksFunctor(const WriteStacksFunctor &);
public:
    WriteStacksFunctor(BSStorage &, const IObjectHandlePolicy &, const IVMSaveLoadInterface &, const IVirtualMachine &,
                       const IStackCallbackSaveInterface &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(unsigned int, const BSTSmartPointer<Stack> &);
private:
    WriteStacksFunctor &operator=(const WriteStacksFunctor &);
    BSStorage &rkStorage;
    const IObjectHandlePolicy &kHandlePolicy;
    const IVMSaveLoadInterface &kSaveLoadInterface;
    const IVirtualMachine &kVM;
    const IStackCallbackSaveInterface &rkStackCallbackSaveInterface;
    bool bSuccess;
};

class WriteFunctionMsgFunctor {
    WriteFunctionMsgFunctor(const WriteFunctionMsgFunctor &);
public:
    WriteFunctionMsgFunctor(BSStorage &, const IVMSaveLoadInterface &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(const FunctionMessage &);
private:
    WriteFunctionMsgFunctor &operator=(const WriteFunctionMsgFunctor &);
    BSStorage &rkStorage;
    const IVMSaveLoadInterface &kSaveLoadInterface;
    bool bSuccess;
};

class WriteSuspendedStackFunctor {
    WriteSuspendedStackFunctor(const WriteSuspendedStackFunctor &);
public:
    WriteSuspendedStackFunctor(BSStorage &, const IVMSaveLoadInterface &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(const SuspendedStack &);
private:
    WriteSuspendedStackFunctor &operator=(const WriteSuspendedStackFunctor &);
    BSStorage &rkStorage;
    const IVMSaveLoadInterface &kSaveLoadInterface;
    bool bSuccess;
};

class WriteEventRelayFunctor {
    WriteEventRelayFunctor(const WriteEventRelayFunctor &);
public:
    WriteEventRelayFunctor(BSStorage &, const IHandleReaderWriter &, const IVMSaveLoadInterface &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(unsigned __int64, const BSTSmartPointer<EventRelay> &);
private:
    WriteEventRelayFunctor &operator=(const WriteEventRelayFunctor &);
    BSStorage &rkStorage;
    const IHandleReaderWriter &kHandleReaderWriter;
    const IVMSaveLoadInterface &kSaveLoadInterface;
    bool bSuccess;
};

class CollectObjectTypesFunctor {
    CollectObjectTypesFunctor(const CollectObjectTypesFunctor &);
public:
    CollectObjectTypesFunctor(BSScrapArray<BSFixedString> &);
    BSContainer::ForEachResult operator()(const BSFixedString &, unsigned int);
private:
    CollectObjectTypesFunctor &operator=(const CollectObjectTypesFunctor &);
    BSScrapArray<BSFixedString> &rkTargetArray;
    unsigned int uiCurIndex;
};

class DeadlockedStacksCollectionFunctor {
    DeadlockedStacksCollectionFunctor(const DeadlockedStacksCollectionFunctor &);
public:
    DeadlockedStacksCollectionFunctor(const BSTScrapSet<unsigned int> &);
    BSContainer::ForEachResult operator()(const SuspendedStack &, bool &);
    const BSScrapArray<SuspendedStack> &QDeadlockedStacks() const;
private:
    DeadlockedStacksCollectionFunctor &operator=(const DeadlockedStacksCollectionFunctor &);
    const BSTScrapSet<unsigned int> &kPotentiallyDeadlockedStacks;
    BSScrapArray<SuspendedStack> kDeadlockedStacks;
};

class ScriptNode : public BSIntrusiveRefCounted {
public:
    ScriptNode(const BSFixedString &);
    BSFixedString sScriptName;
    BSTArray<BSTSmartPointer<ScriptNode>> kChildren;
};

class BuildChildReferenceFunctor {
    BuildChildReferenceFunctor(const BuildChildReferenceFunctor &);
public:
    BuildChildReferenceFunctor(BSTHashMap<BSFixedString, BSTSmartPointer<ScriptNode>, BSTDefaultScatterTable> &);
    BSContainer::ForEachResult operator()(const BSFixedString &, const BSTSmartPointer<ObjectTypeInfo> &);
private:
    BuildChildReferenceFunctor &operator=(const BuildChildReferenceFunctor &);
    void AddToParentNode(const BSTSmartPointer<ScriptNode> &, const BSTSmartPointer<ObjectTypeInfo> &);
    BSTHashMap<BSFixedString, BSTSmartPointer<ScriptNode>, BSTDefaultScatterTable> &rkReference;
};

class BuildReloadListFunctor {
    BuildReloadListFunctor(const BuildReloadListFunctor &);
public:
    BuildReloadListFunctor(const VirtualMachine &, const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> &,
                           BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &);
    BSContainer::ForEachResult operator()(const BSFixedString &);
private:
    BuildReloadListFunctor &operator=(const BuildReloadListFunctor &);
    void BuildChildReferenceMap();
    void ProcessType(const BSFixedString &);
    void AddScriptToList(const BSFixedString &);
    void AddNodeAndChildrenToList(const BSTSmartPointer<ScriptNode> &);
    const VirtualMachine &kVM;
    const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> &kScriptSet;
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &rkOutScriptList;
    BSTScrapSet<BSFixedString> kScriptsAccountedFor;
    BSTHashMap<BSFixedString, BSTSmartPointer<ScriptNode>, BSTDefaultScatterTable> kChildScriptReference;
};

class RemoveAllEventRelaysFunctor {
    RemoveAllEventRelaysFunctor(const RemoveAllEventRelaysFunctor &);
public:
    RemoveAllEventRelaysFunctor(const BSTSmartPointer<Object> &);
    BSContainer::ForEachResult operator()(unsigned __int64, const BSTSmartPointer<EventRelay> &, bool &) const;
private:
    RemoveAllEventRelaysFunctor &operator=(const RemoveAllEventRelaysFunctor &);
    const BSTSmartPointer<Object> &pDestObj;
};

}  // namespace

}  // namespace Internal

}  // namespace BSScript
