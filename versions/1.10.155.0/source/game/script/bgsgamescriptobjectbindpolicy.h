#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstset.h"
#include "bsscript/bsscriptboundscript.h"
#include "bsscript/bsscriptobjectbindpolicy.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
class BSTArrayHeapAllocator;
template <class T, class U> class BSTScrapHashMap;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSScrapArray;
template <class T> class BSTSmallSharedArray;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class BoundScript; class Object; class Variable; struct IHandleReaderWriter; }
namespace GameScript { class ObjectBindPolicy; }

namespace GameScript {

class ObjectBindPolicy : public BSScript::ObjectBindPolicy {
public:
    struct QueuedObject {
        QueuedObject(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & akCreatedObject, const BSScript::MergedBoundScript & akBoundInfo);
        BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> kCreatedObject;  // 0x0
        BSScript::MergedBoundScript kBoundInfo;  // 0x8
    };
    class ResolveQueuedObjectFunctor {
        ResolveQueuedObjectFunctor(const GameScript::ObjectBindPolicy::ResolveQueuedObjectFunctor &);
    public:
        ResolveQueuedObjectFunctor(unsigned __int64 akHandle, GameScript::ObjectBindPolicy & arObjBindPolicy);
        BSContainer::ForEachResult operator()(const GameScript::ObjectBindPolicy::QueuedObject & arQueuedObj);
    private:
        GameScript::ObjectBindPolicy::ResolveQueuedObjectFunctor & operator=(const GameScript::ObjectBindPolicy::ResolveQueuedObjectFunctor &);
        unsigned __int64 kHandle;  // 0x0
        GameScript::ObjectBindPolicy & rObjBindPolicy;  // 0x8
    };
    class ResolveObjectListFunctor {
        ResolveObjectListFunctor(const GameScript::ObjectBindPolicy::ResolveObjectListFunctor & arObjBindPolicy);
    public:
        ResolveObjectListFunctor(GameScript::ObjectBindPolicy & arObjBindPolicy);
        BSContainer::ForEachResult operator()(unsigned __int64 akHandle, const BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject> & akList);
    private:
        GameScript::ObjectBindPolicy::ResolveObjectListFunctor & operator=(const GameScript::ObjectBindPolicy::ResolveObjectListFunctor &);
        GameScript::ObjectBindPolicy & rObjBindPolicy;  // 0x0
    };
    class InitQueuedObjects {
        InitQueuedObjects(const GameScript::ObjectBindPolicy::InitQueuedObjects & arObjBindPolicy);
    public:
        InitQueuedObjects(GameScript::ObjectBindPolicy & arObjBindPolicy);
        BSContainer::ForEachResult operator()(unsigned __int64 akHandle);
    private:
        GameScript::ObjectBindPolicy::InitQueuedObjects & operator=(const GameScript::ObjectBindPolicy::InitQueuedObjects &);
        GameScript::ObjectBindPolicy & rObjBindPolicy;  // 0x0
    };
    struct ClearQueuedObjects {
        void operator()(unsigned __int64 akHandle, const BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject> & arValue) const;
    };
    typedef BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject> QueuedObjectArray;
    typedef BSTHashMap<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>, BSTDefaultScatterTable> QueuedObjectMap;
private:
    ObjectBindPolicy(const GameScript::ObjectBindPolicy &);
public:
    ObjectBindPolicy();
    void InitScripts(unsigned __int64 auiCObjHandle);
    void InitInventoryItemScripts(unsigned __int64 auiInventoryObj, unsigned __int64 auiBaseObj);
    void ResolveScriptProperties();
    bool ResolveHasBeenCalled() const;
    void StartSaveLoad();
    void EndSaveLoad();
    void ResetAllScripts();
    void DropAllRunningData();
    void ResolveNPCTemplate(unsigned __int64 auiNPCHandle);
    void HandleObjectDeletion(unsigned __int64 auiCObjHandle);
protected:
    virtual void EnsureBaseDataLoaded(unsigned __int64 auiCObjHandle);
    virtual void ObjectNoLongerNeeded(unsigned __int64 aCObjHandle);
    virtual void AddBoundInfoImpl(unsigned __int64 auiCObjHandle);
    virtual void ClearBoundInfoImpl(unsigned __int64 auiCObjHandle);
    virtual void ClearDiskLoadedBoundInfoImpl(unsigned __int64 auiCObjHandle);
    virtual void ClearAllBoundInfoImpl();
    virtual void PostBindObject(unsigned __int64 aCObjHandle) const;
    virtual unsigned int GetExtraInfoSize(unsigned __int64) const;
    virtual void WriteExtraInfo(unsigned __int64, const BSScript::IHandleReaderWriter &, BSStorage &) const;
    virtual void ReadExtraInfo(unsigned __int64 auiCObjHandle, unsigned short ausHandleVersion, const BSScript::IHandleReaderWriter & akHandleReaderWriter, const BSStorage & akStorage);
    virtual bool IsIgnoringClear() const;
    virtual void ResolveProperties(unsigned __int64 auiCObjTarget, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & akObject, const BSScript::MergedBoundScript & akBoundScript, bool abPostSaveConstOnly);
    virtual void ResolveProperties(unsigned __int64 auiCObjTarget, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & akObject, const BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> & akBoundScript, bool abPostSaveConstOnly);
    virtual void ConvertProperties(unsigned __int64 auiCObjTarget, const BSScript::MergedBoundScript & akBoundScript, bool abConstOnly, BSTScrapHashMap<BSFixedString, BSScript::Variable> & arkProperties, unsigned int & aruiNonConvertedProperties) const;
    virtual void ConvertProperties(unsigned __int64 auiCObjTarget, const BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> & akBoundScript, bool abConstOnly, BSTScrapHashMap<BSFixedString, BSScript::Variable> & arkProperties, unsigned int & aruiNonConvertedProperties) const;
private:
    GameScript::ObjectBindPolicy & operator=(const GameScript::ObjectBindPolicy &);
    void InitScriptsImpl(unsigned __int64 auiObject, const BSScrapArray<BSScript::MergedBoundScript> & aBoundInfoA, bool abCreateIfNecessary);
    void ReadQuestFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion, const BSScript::IHandleReaderWriter & akHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage & akStorage);
    void ReadAliases(const BSScript::IHandleReaderWriter & arkHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage & arkStorage);
    void ReadTopicInfoFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion, const BSScript::IHandleReaderWriter & akHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage & akStorage);
    void ReadSceneFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion, const BSScript::IHandleReaderWriter & akHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage & akStorage);
    void ReadPackageFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion, const BSScript::IHandleReaderWriter & akHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage & akStorage);
    void ReadPerkFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion, const BSScript::IHandleReaderWriter & akHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage & akStorage);
    void ReadTerminalFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion, const BSScript::IHandleReaderWriter & akHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage & akStorage);
    static void ReadFragment(const BSStorage & akStorage, BSFixedString & arsObjName, BSFixedString & arsFuncName);
    BSSpinLock kQueueLock;  // 0x50
    bool bResolveCalled;  // 0x58
    bool bIgnoringClear;  // 0x59
    bool bInitialLoadDone;  // 0x5a
    BSTHashMap<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>, BSTDefaultScatterTable> kQueuedObjects;  // 0x60
    BSTArray<unsigned __int64, BSTArrayHeapAllocator> kQueuedAliases;  // 0x90
    BSTSet<unsigned __int64, BSTScatterTableDefaultHashPolicy> kInitiallyLoadedObjects;  // 0xa8
};

}  // namespace GameScript
