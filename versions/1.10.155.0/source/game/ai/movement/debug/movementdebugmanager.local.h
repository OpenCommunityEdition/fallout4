#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bsttuple.h"
#include "bspathfinding/imovementpathmanageragent.h"
#include "bspathfinding/ipathbuilder.h"
#include "bspathfinding/movementagentdatatracker.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/movement/debug/movementdebugtypes.h"
#include "game/ai/movement/movementcontrollernpc.h"

class BSFixedString;
class BSPathingLocation;
class BSPathingRequest;
class BSPathingSolution;
class BSTArrayHeapAllocator;
class IDebugVariableCollection;
class MovementAgent;
class MovementDebugManagerImpl;
class MovementPlannerAgentReturnDataSmallDelta;
struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshTriLocation;
struct IMovementHandlerAgent;
struct IMovementPathManagerAgent;
struct IMovementPlannerAgent;
struct IMovementTweenerAgent;
struct MovementHandlerOutputDataSmallDelta;
struct MovementHandlerUpdateDataSmallDelta;
struct MovementTweenerAgentOutputData;
struct MovementUpdateDataSmallDelta;
struct PathingRequestData;
struct SmallDeltaHandlerOutputData;
struct SmallDeltaHandlerUpdateData;
struct SmallDeltaPlannerOutputData;
struct SmallDeltaTweenerAgentOutputData;

class MovementDebugManagerImpl {
public:
    template <class T, class U, class V>
    class MovementAgentDataTrackerBase {
    public:
        typedef T AgentT;
        typedef V StoredDataT;
        virtual ~MovementAgentDataTrackerBase();
    private:
        MovementAgentDataTrackerBase(const MovementDebugManagerImpl::MovementAgentDataTrackerBase<T, U, V> &);
    public:
        MovementAgentDataTrackerBase();
        void TrackAgentData(const T &arAgent, const U &arData);
        bool GetTrackedData(const T &arAgent, V &arOutData) const;
        void ClearData();
    private:
        const MovementDebugManagerImpl::MovementAgentDataTrackerBase<T, U, V> &operator=(const MovementDebugManagerImpl::MovementAgentDataTrackerBase<T, U, V> &);
    protected:
        BSSpinLock Lock;
    private:
        BSTHashMap<const T *, V> Data;
    };
    template <class T, class U, class V>
    class MovementAgentDataTracker : public MovementDebugManagerImpl::MovementAgentDataTrackerBase<T, U, V>, public IMovementAgentDataTracker<T, U> {
    public:
        MovementAgentDataTracker();
        virtual ~MovementAgentDataTracker();
        virtual void TrackAgentData(const T &arAgent, const U &arData);
    };
    class MovementPathManagerDataTracker : public IMovementPathManagerDataTracker, public IPathBuilderTracker, public MovementDebugManagerImpl::MovementAgentDataTrackerBase<IMovementPathManagerAgent, MovementPathManagerAgentReturnData::AGENT_RESULT, MovementPathManagerAgentReturnData::AGENT_RESULT> {
    public:
        MovementPathManagerDataTracker();
        virtual ~MovementPathManagerDataTracker();
        virtual void TrackAgentData(const IMovementPathManagerAgent &arAgent, const MovementPathManagerAgentReturnData::AGENT_RESULT &arData);
        virtual void TrackPathingRequest(const BSTSmartPointer<BSPathingRequest> &aspRequest);
        static bool FindRequestDataByRequest(const PathingRequestData &arRequestData, const BSTSmartPointer<BSPathingRequest> &aspRequest);
        virtual void TrackPathingRequestResult(const BSTSmartPointer<BSPathingRequest> &aspMatchingRequest, const BSTSmartPointer<BSPathingSolution> &aspSolution);
        bool QLastRequestData(PathingRequestData &arOutData) const;
        void GetRequests(BSScrapArray<PathingRequestData> &arOutRequests) const;
        void ClearData();
        virtual void TrackMessage(unsigned int aiSeverity, const char *apFormatString, char *aArgs);
        virtual void TrackMessageWithPathingLocation(const BSPathingLocation &arLocation, unsigned int aiSeverity, const char *apFormatString, char *aArgs);
        virtual void TrackNavmeshSearchResult(const BSScrapArray<BSFastNavmeshTriLocation> &, const BSScrapArray<BSFastNavmeshEdgeHandle> &);
        void GetLastPathBuilderMessages(BSScrapArray<BSTTuple<unsigned int, BSFixedString> > &arOutMessages) const;
        void SetInitialRequest(const PathingRequestData &arRequestData);
    private:
        void AddRequest(const PathingRequestData &arRequestData);
        static const unsigned int uiMaxRequestHistory;
        BSTArray<PathingRequestData> RequestDataA;
        BSTArray<BSTTuple<unsigned int, BSFixedString> > PathBuilderInfos;
    };
    class MovementControllerDataTracker : public IMovementControllerDataTracker {
    public:
        MovementControllerDataTracker();
        virtual ~MovementControllerDataTracker();
        virtual void TrackData(const MovementUpdateDataSmallDelta &arData);
        const MovementUpdateStoredData &QTrackedData() const;
    private:
        MovementUpdateStoredData Data;
    };
    typedef MovementDebugManagerImpl::MovementPathManagerDataTracker PathManagerAgentTrackerType;
    typedef MovementDebugManagerImpl::MovementAgentDataTracker<IMovementPlannerAgent, MovementPlannerAgentReturnDataSmallDelta, SmallDeltaPlannerOutputData> PlannerAgentTrackerType;
    typedef MovementDebugManagerImpl::MovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta, SmallDeltaHandlerUpdateData> HandlerAgentUpdateDataTrackerType;
    typedef MovementDebugManagerImpl::MovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta, SmallDeltaHandlerOutputData> HandlerAgentOutputDataTrackerType;
    typedef MovementDebugManagerImpl::MovementAgentDataTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData, SmallDeltaTweenerAgentOutputData> TweenerAgentTrackerType;
    MovementDebugManagerImpl();
    ~MovementDebugManagerImpl();
    void Update(bool abUpdateData);
private:
    void CreateOverlay();
    void RemoveOverlay();
    void UpdateOverlay();
    unsigned int AddPathManagerAgent(const BSTSmartPointer<MovementAgent> &aspAgent, const BSFixedString &arAgentType);
    unsigned int AddPlannerAgent(const BSTSmartPointer<MovementAgent> &aspAgent, const BSFixedString &arAgentType);
    unsigned int AddHandlerAgent(const BSTSmartPointer<MovementAgent> &aspAgent, const BSFixedString &arAgentType);
    unsigned int AddTweenerAgent(const BSTSmartPointer<MovementAgent> &aspAgent, const BSFixedString &arAgentType);
    void AttachTrackers();
    void DetachTrackers();
    unsigned int iActorID;
    BSTSmartPointer<MovementControllerNPC> spMovementControllerNPC;
    MovementDebugManagerImpl::MovementControllerDataTracker ControllerTracker;
    BSTSmartPointer<IDebugVariableCollection> spVariables;
    BSTSmartPointer<IDebugVariableCollection> spOutputGraphs;
    BSTSmartPointer<IDebugVariableCollection> spCurrentRequestInfo;
    BSTSmartPointer<IDebugVariableCollection> spMaxSpeeds;
    BSTSmartPointer<IDebugVariableCollection> spRequestMessages;
    BSTSmartPointer<IDebugVariableCollection> spPath;
    BSTSmartPointer<IDebugVariableCollection> spPathManagerVariables;
    BSTArray<BSTSmartPointer<MovementAgent> > PathManagerAgents;
    MovementDebugManagerImpl::MovementPathManagerDataTracker PathManagerAgentTracker;
    BSTSmartPointer<IDebugVariableCollection> spPlannerVariables;
    BSTArray<BSTSmartPointer<MovementAgent> > PlannerAgents;
    MovementDebugManagerImpl::MovementAgentDataTracker<IMovementPlannerAgent, MovementPlannerAgentReturnDataSmallDelta, SmallDeltaPlannerOutputData> PlannerAgentTracker;
    BSTSmartPointer<IDebugVariableCollection> spHandlerVariables;
    BSTArray<BSTSmartPointer<MovementAgent> > HandlerAgents;
    MovementDebugManagerImpl::MovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta, SmallDeltaHandlerUpdateData> HandlerAgentUpdateDataTracker;
    MovementDebugManagerImpl::MovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta, SmallDeltaHandlerOutputData> HandlerAgentOutputDataTracker;
    BSTSmartPointer<IDebugVariableCollection> spTweenerVariables;
    BSTArray<BSTSmartPointer<MovementAgent> > TweenerAgents;
    MovementDebugManagerImpl::MovementAgentDataTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData, SmallDeltaTweenerAgentOutputData> TweenerAgentTracker;
    BSTSmartPointer<IDebugVariableCollection> spPathBuilderMessages;
    MovementControllerNPC::MOVEMENT_TYPE eLastMovementType;
    unsigned int iFirstHandlerAgentIndex;
};

namespace {

class TurnViewerOnOff {
    TurnViewerOnOff(const TurnViewerOnOff &);
public:
    TurnViewerOnOff(const BSTSmartPointer<IDebugVariableCollection> &, bool);
    BSContainer::ForEachResult operator()(MovementAgent *) const;
private:
    const TurnViewerOnOff &operator=(const TurnViewerOnOff &);
    BSTSmartPointer<IDebugVariableCollection> spCollection;
    bool bEnable;
};

template <class T>
class UpdateReturnData {
    UpdateReturnData(const UpdateReturnData<T> &);
public:
    UpdateReturnData(const T &, IDebugVariableCollection &);
    BSContainer::ForEachResult operator()(MovementAgent *) const;
private:
    UpdateReturnData<T> &operator=(const UpdateReturnData<T> &);
    const T &rTracker;
    IDebugVariableCollection &rCollection;
};

class UpdateHandlerDataFunctor {
    UpdateHandlerDataFunctor(const UpdateHandlerDataFunctor &);
public:
    UpdateHandlerDataFunctor(const BSTSmartPointer<IDebugVariableCollection> &, MovementDebugManagerImpl::MovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta, SmallDeltaHandlerUpdateData> &, MovementDebugManagerImpl::MovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta, SmallDeltaHandlerOutputData> &, unsigned int);
    BSContainer::ForEachResult operator()(const IMovementHandlerAgent &);
private:
    UpdateHandlerDataFunctor &operator=(const UpdateHandlerDataFunctor &);
    BSTSmartPointer<IDebugVariableCollection> spCollection;
    MovementDebugManagerImpl::MovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta, SmallDeltaHandlerUpdateData> &rInTracker;
    MovementDebugManagerImpl::MovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta, SmallDeltaHandlerOutputData> &rOutTracker;
    unsigned int iCurrentLineIndex;
};

struct AddAgentViewers {
    typedef unsigned int (MovementDebugManagerImpl::*AddAgentMethod)(const BSTSmartPointer<MovementAgent> &, const BSFixedString &);
private:
    AddAgentViewers(const AddAgentViewers &);
public:
    AddAgentViewers(const BSFixedString &, MovementDebugManagerImpl &, unsigned int (MovementDebugManagerImpl::*)(const BSTSmartPointer<MovementAgent> &, const BSFixedString &));
    BSContainer::ForEachResult operator()(MovementAgent *);
private:
    AddAgentViewers &operator=(const AddAgentViewers &);
    const BSFixedString &rStage;
    unsigned int (MovementDebugManagerImpl::*pMethod)(const BSTSmartPointer<MovementAgent> &, const BSFixedString &);
    MovementDebugManagerImpl &rManager;
};

}  // namespace
