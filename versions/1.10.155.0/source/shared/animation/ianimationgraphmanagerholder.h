#pragma once
#include "bsanimation/bshkbhkxdb.h"
#include "bscore/bsstring.h"
#include "bsmain/iomanagerdef.h"
#include "bssystem/bstsmartpointer.h"

class BSAnimationGraphChannel;
class BSAnimationGraphManager;
class BSFixedString;
class BShkbAnimationGraph;
class IAnimationGraphManagerHolder;
class IAnimationGraphManagerLoadingTask;
class IAnimationStreamRead;
class IAnimationStreamWrite;
class NiAVObject;
class NiPoint3;
class NiQuaternion;
struct BSAnimationUpdateData;
template <class T> class BSScrapArray;
template <int T> class BSStaticStringT;

class IAnimationGraphManagerHolder {
    friend class IAnimationGraphManagerLoadingTask;
protected:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString & arEventName);
    virtual void EventSuccessfullyProcessed();
private:
    virtual void ModifyInitialAnimationStateImpl(const bool);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual bool PopulateGraphNodesToTarget(BSScrapArray<NiAVObject *> &) const;
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual bool InitializeAnimationGraphVariables(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> &) const;
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> &);
    virtual void DoFailedToLoadGraph() const;
    virtual bool CreateAnimationChannels(BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> > &);
    virtual void PostCreateAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> &);
    virtual void PostChangeAnimationManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> &);
    virtual bool ShouldUpdateAnimation() const;
    virtual unsigned int GetGraphVariableCacheSize() const;
    virtual bool GetGraphVariableImpl(const BSFixedString & aGraphVarId, bool & arOut) const;
    virtual bool GetGraphVariableImpl(const BSFixedString & aGraphVarId, int & arOut) const;
    virtual bool GetGraphVariableImpl(const BSFixedString & aGraphVarId, float & arOut) const;
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, int & arOut) const;
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, bool & arOut) const;
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, float & arOut) const;
    virtual void PreUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> &) const;
    virtual void PostUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> &) const;
    virtual void PreLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> &);
    virtual void PostLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> &);
public:
    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> &aspAnimGraphMgr) const {
        return GetAnimationGraphManagerImpl(aspAnimGraphMgr);
    }

    bool HasAnimationGraphManager() const;
    void GetAnimationGraphProjectName(BSFixedString & arProjectName) const;
    bool UpdateAnimationGraphManager(const BSAnimationUpdateData & afDeltaTime);
    bool UpdateAnimationGraphManager(float afDeltaTime);
    bool NotifyAnimationGraph(const BSFixedString &arEventName) { return NotifyAnimationGraphImpl(arEventName); }
    static bool SaveAnimationGraphManager(IAnimationStreamWrite & arWriteTo, const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & aspGraphManagerToSave, bool abSaveClipInfo);
    bool SaveAnimationGraphManager(IAnimationStreamWrite & arWriteTo, bool abSaveClipInfo) const;
    static bool LoadAnimationGraphManager(IAnimationStreamRead & arReadFrom, const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & aspGraphManagerToLoad);
    bool LoadAnimationGraphManager(IAnimationStreamRead & arReadFrom);
private:
    bool RevertAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & aspAnimGraphMgr, const bool abPerformModifyInitialAnimationStateC);
public:
    bool RevertAnimationGraphManager(const bool abPerformModifyInitialAnimationStateC);
    bool GetGraphVariable(const BSFixedString & aGraphVarId, NiPoint3 & ariOut) const;
    bool GetGraphVariable(unsigned int aGraphVarId, float &arfOut) const { return GetGraphVariableImpl(aGraphVarId, arfOut); }
    bool GetGraphVariable(unsigned int aGraphVarId, int &ariOut) const { return GetGraphVariableImpl(aGraphVarId, ariOut); }
    bool GetGraphVariable(unsigned int aGraphVarId, bool &arbOut) const { return GetGraphVariableImpl(aGraphVarId, arbOut); }
    bool GetGraphVariable(const BSFixedString &arVariable, float &arfOut) const { return GetGraphVariableImpl(arVariable, arfOut); }
    bool GetGraphVariable(const BSFixedString &arVariable, int &ariOut) const { return GetGraphVariableImpl(arVariable, ariOut); }
    bool GetGraphVariable(const BSFixedString &arVariable, bool &arbOut) const { return GetGraphVariableImpl(arVariable, arbOut); }

    template <class Functor>
    void ForEachAnimationGraph(Functor &arFunctor) {
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spmanager;
        if (GetAnimationGraphManager(spmanager))
            spmanager->ForEachAnimationGraph(arFunctor);
    }

    template <class Functor>
    void ForEachAnimationGraph(const Functor &arFunctor) {
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spmanager;
        if (GetAnimationGraphManager(spmanager))
            spmanager->ForEachAnimationGraph(arFunctor);
    }

    template <class Functor>
    void VisitActiveGraph(Functor &arFunctor) {
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spmanager;
        if (GetAnimationGraphManager(spmanager))
            spmanager->VisitActiveGraph(arFunctor);
    }

    template <class Functor>
    void VisitActiveGraph(const Functor &arFunctor) {
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spmanager;
        if (GetAnimationGraphManager(spmanager))
            spmanager->VisitActiveGraph(arFunctor);
    }

    bool SetGraphVariable(const BSFixedString & arVariable, const NiQuaternion & arValue);
    bool SetGraphVariable(const BSFixedString & arVariable, const NiPoint3 & arValue);
    bool SetGraphVariable(const BSFixedString & arVariable, float arValue);
    bool SetGraphVariable(const BSFixedString & arVariable, int arValue);
    bool SetGraphVariable(const BSFixedString & arVariable, bool arValue);
    bool Retarget3D(bool abRemapBones);
private:
    IAnimationGraphManagerHolder(const IAnimationGraphManagerHolder &);
protected:
    IAnimationGraphManagerHolder();
    void InitializeGraph(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & arspAnimationGraph);
    void InitializeGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & arspGraphManager);
    bool CreateAnimationGraphManager(const BSScrapArray<BSStaticStringT<260> > & apProjectFilename);
    bool CreateAnimationGraphManager(const char * apProjectFilename);
    bool SetAnimationGraphTargets(const BSScrapArray<NiAVObject *> & arNodeToAnimate, const bool abMapBonesC);
    bool SetAnimationGraphTargets(NiAVObject & arNodeToAnimate, const bool abMapBonesC);
    bool SetAnimationGraphTargets(const bool abMapBonesC);
    void ClearAnimationGraphManager();
    bool SetAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & aspAnimGraphMgr);
    bool SetAndReinitializeGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & aspAnimGraphMgr);
    void ModifyInitialAnimationState() { ModifyInitialAnimationStateImpl(false); }
private:
    IAnimationGraphManagerHolder & operator=(const IAnimationGraphManagerHolder &);
    bool CreateAnimationGraph(const BSStaticStringT<260> & arProjectFilename, BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspGraph);
    bool SetupAnimationChannels(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & aspAnimGraphMgr, BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> > & arChannelA) const;
};

class IAnimationGraphManagerLoadingTask : public BShkbHkxDB::QueuedHandles {
public:
    enum eBackgroundStates {
        IDLE,
        QUEUED,
        BUSY,
        COMPLETED,
        ABORTED,
    };
private:
    virtual IAnimationGraphManagerHolder & GetGraphManagerToLoad() = 0;
    virtual void ReportTaskFinished();
public:
    virtual ~IAnimationGraphManagerLoadingTask();
    virtual bool Process();
    bool AttemptForceProcess();
    bool QCompleted() const { return uiState == 3; }
    bool QAborted() const { return uiState == 4; }
    void CancelLoadingTask();
private:
    IAnimationGraphManagerLoadingTask(const IAnimationGraphManagerLoadingTask &);
protected:
    IAnimationGraphManagerLoadingTask(const BSStaticStringT<260> * apProjectFilenameA, unsigned int auiCount, IO_TASK_PRIORITY aePriority);
    IAnimationGraphManagerLoadingTask(const BSScrapArray<BSStaticStringT<260> > & apProjectFilename, IO_TASK_PRIORITY aePriority);
    IAnimationGraphManagerLoadingTask(const char * apProjectFilename, IO_TASK_PRIORITY aePriority);
    void ClearCurrentManager(IAnimationGraphManagerHolder & arAnimationGraphManagerHolder) { arAnimationGraphManagerHolder.ClearAnimationGraphManager(); }
    void SetDefaultTargets();
private:
    virtual void DoRequestHandles();
    virtual void DoOnCollectionFinished();
    IAnimationGraphManagerLoadingTask & operator=(const IAnimationGraphManagerLoadingTask &);
    BSStaticStringT<260> ProjectFilenameA[2];  // 0xe0
    unsigned int uiState;  // 0x310
};
