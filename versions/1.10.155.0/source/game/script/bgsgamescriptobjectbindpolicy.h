#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstset.h"
#include "bscore/bstsmallsharedarray.h"
#include "bsscript/bsscriptboundscript.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptobjectbindpolicy.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
template <class T, class U> class BSTScrapHashMap;
template <class T> class BSScrapArray;
template <class T> class BSTSmallSharedArray;

namespace BSScript {
class BoundScript;
class Object;
class Variable;
struct IHandleReaderWriter;
}

namespace GameScript {
class ObjectBindPolicy;
}

namespace GameScript {

class ObjectBindPolicy : public BSScript::ObjectBindPolicy {
public:
    struct QueuedObject {
        QueuedObject(const BSTSmartPointer<BSScript::Object> &akCreatedObject, const BSScript::MergedBoundScript &akBoundInfo)
            : kCreatedObject(akCreatedObject), kBoundInfo(akBoundInfo) {}

        BSTSmartPointer<BSScript::Object> kCreatedObject;
        BSScript::MergedBoundScript kBoundInfo;
    };
    class ResolveQueuedObjectFunctor {
        ResolveQueuedObjectFunctor(const ResolveQueuedObjectFunctor &);
    public:
        ResolveQueuedObjectFunctor(unsigned __int64 akHandle,
                                   ObjectBindPolicy &arObjBindPolicy) : kHandle(akHandle), rObjBindPolicy(arObjBindPolicy) {}
        BSContainer::ForEachResult operator()(const QueuedObject &arQueuedObj);
    private:
        ResolveQueuedObjectFunctor &operator=(const ResolveQueuedObjectFunctor &);
        unsigned __int64 kHandle;
        ObjectBindPolicy &rObjBindPolicy;
    };
    class ResolveObjectListFunctor {
        ResolveObjectListFunctor(const ResolveObjectListFunctor &arObjBindPolicy);
    public:
        ResolveObjectListFunctor(ObjectBindPolicy &arObjBindPolicy) : rObjBindPolicy(arObjBindPolicy) {}
        BSContainer::ForEachResult operator()(unsigned __int64 akHandle, const BSTSmallSharedArray<QueuedObject> &akList);
    private:
        ResolveObjectListFunctor &operator=(const ResolveObjectListFunctor &);
        ObjectBindPolicy &rObjBindPolicy;
    };
    class InitQueuedObjects {
        InitQueuedObjects(const InitQueuedObjects &arObjBindPolicy);
    public:
        InitQueuedObjects(ObjectBindPolicy &arObjBindPolicy) : rObjBindPolicy(arObjBindPolicy) {}
        BSContainer::ForEachResult operator()(unsigned __int64 akHandle);
    private:
        InitQueuedObjects &operator=(const InitQueuedObjects &);
        ObjectBindPolicy &rObjBindPolicy;
    };
    struct ClearQueuedObjects {
        void operator()(unsigned __int64 akHandle, const BSTSmallSharedArray<QueuedObject> &arValue) const;
    };
    typedef BSTSmallSharedArray<QueuedObject> QueuedObjectArray;
    typedef BSTHashMap<unsigned __int64, BSTSmallSharedArray<QueuedObject>, BSTDefaultScatterTable> QueuedObjectMap;
private:
    ObjectBindPolicy(const ObjectBindPolicy &);
public:
    ObjectBindPolicy() : bResolveCalled(false), bIgnoringClear(false), bInitialLoadDone(false) {}
    void InitScripts(unsigned __int64 auiCObjHandle);
    void InitInventoryItemScripts(unsigned __int64 auiInventoryObj, unsigned __int64 auiBaseObj);
    void ResolveScriptProperties();

    bool ResolveHasBeenCalled() const {
        BSAutoLock<BSSpinLock> kLock(kQueueLock);
        return bResolveCalled;
    }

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
    virtual unsigned int GetExtraInfoSize(unsigned __int64) const { return 0; }
    virtual void WriteExtraInfo(unsigned __int64, const BSScript::IHandleReaderWriter &, BSStorage &) const {  }
    virtual void ReadExtraInfo(unsigned __int64 auiCObjHandle, unsigned short ausHandleVersion,
                               const BSScript::IHandleReaderWriter &akHandleReaderWriter, const BSStorage &akStorage);
    virtual bool IsIgnoringClear() const;
    virtual void ResolveProperties(unsigned __int64 auiCObjTarget, const BSTSmartPointer<BSScript::Object> &akObject,
                                   const BSScript::MergedBoundScript &akBoundScript, bool abPostSaveConstOnly);
    virtual void ResolveProperties(unsigned __int64 auiCObjTarget, const BSTSmartPointer<BSScript::Object> &akObject,
                                   const BSTSmartPointer<BSScript::BoundScript> &akBoundScript, bool abPostSaveConstOnly);
    virtual void ConvertProperties(unsigned __int64 auiCObjTarget, const BSScript::MergedBoundScript &akBoundScript, bool abConstOnly,
                                   BSTScrapHashMap<BSFixedString, BSScript::Variable> &arkProperties,
                                   unsigned int &aruiNonConvertedProperties) const;
    virtual void ConvertProperties(unsigned __int64 auiCObjTarget, const BSTSmartPointer<BSScript::BoundScript> &akBoundScript,
                                   bool abConstOnly, BSTScrapHashMap<BSFixedString, BSScript::Variable> &arkProperties,
                                   unsigned int &aruiNonConvertedProperties) const;
private:
    ObjectBindPolicy &operator=(const ObjectBindPolicy &);
    void InitScriptsImpl(unsigned __int64 auiObject, const BSScrapArray<BSScript::MergedBoundScript> &aBoundInfoA,
                         bool abCreateIfNecessary);
    void ReadQuestFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion,
                                    const BSScript::IHandleReaderWriter &akHandleReaderWriter, unsigned short ausHandleVersion,
                                    const BSStorage &akStorage);
    void ReadAliases(const BSScript::IHandleReaderWriter &arkHandleReaderWriter, unsigned short ausHandleVersion,
                     const BSStorage &arkStorage);
    void ReadTopicInfoFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion,
                                        const BSScript::IHandleReaderWriter &akHandleReaderWriter, unsigned short ausHandleVersion,
                                        const BSStorage &akStorage);
    void ReadSceneFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion,
                                    const BSScript::IHandleReaderWriter &akHandleReaderWriter, unsigned short ausHandleVersion,
                                    const BSStorage &akStorage);
    void ReadPackageFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion,
                                      const BSScript::IHandleReaderWriter &akHandleReaderWriter, unsigned short ausHandleVersion,
                                      const BSStorage &akStorage);
    void ReadPerkFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion,
                                   const BSScript::IHandleReaderWriter &akHandleReaderWriter, unsigned short ausHandleVersion,
                                   const BSStorage &akStorage);
    void ReadTerminalFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion,
                                       const BSScript::IHandleReaderWriter &akHandleReaderWriter, unsigned short ausHandleVersion,
                                       const BSStorage &akStorage);
    static void ReadFragment(const BSStorage &akStorage, BSFixedString &arsObjName, BSFixedString &arsFuncName);
    mutable BSSpinLock kQueueLock;
    bool bResolveCalled;
    bool bIgnoringClear;
    bool bInitialLoadDone;
    BSTHashMap<unsigned __int64, BSTSmallSharedArray<QueuedObject>, BSTDefaultScatterTable> kQueuedObjects;
    BSTArray<unsigned __int64> kQueuedAliases;
    BSTSet<unsigned __int64, BSTScatterTableDefaultHashPolicy> kInitiallyLoadedObjects;
};

}  // namespace GameScript
