#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstpointerandflags.h"
#include "bssystem/bstsmartpointer.h"

class IMovementControllerDataTracker;
class MovementAgent;
class MovementArbiter;
class MovementControllerAI;
struct IMovementInterface;
struct IMovementState;
struct MovementControllerActiveSetDescription;
struct MovementControllerLoadedSetDescription;
struct MovementHandlerOutputDataLargeDelta;
struct MovementHandlerOutputDataSmallDelta;
struct MovementTweenerOutputData;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class MovementControllerAI : public BSIntrusiveRefCounted, public IMovementControllerRegisterInterface {
public:
    struct IsAttachedFunctor {
        bool operator()(bool) const;
    };
    struct IsNotAttachedFunctor {
        bool operator()(bool) const;
    };
    struct IgnoreAttachedFlagFunctor {
        bool operator()(bool) const;
    };
    class ActiveArbiterSmartPtr : public BSTPointerAndFlags<BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>, 1> {
    public:
        typedef BSTPointerAndFlags<BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>, 1> BaseClass;
        ActiveArbiterSmartPtr(const MovementControllerAI::ActiveArbiterSmartPtr & arOther);
        ActiveArbiterSmartPtr(const BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount> & arspObj, bool abActive);
        ActiveArbiterSmartPtr(MovementArbiter * arspObj, bool abActive);
        ActiveArbiterSmartPtr();
        void SetActive(bool abActive);
        bool QActive() const { return QFlag(0); }
    };
    class ActiveAgentSmartPtr : public BSTPointerAndFlags<BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>, 1> {
    public:
        typedef BSTPointerAndFlags<BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>, 1> BaseClass;
        ActiveAgentSmartPtr(const MovementControllerAI::ActiveAgentSmartPtr & arOther);
        ActiveAgentSmartPtr(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount> & arspObj, bool abActive);
        ActiveAgentSmartPtr(MovementAgent * arspObj, bool abActive);
        ActiveAgentSmartPtr();
        void SetActive(bool abActive);
        bool QActive() const { return QFlag(0); }
    };
    struct KillAgentFunctor {
        struct DetachAgentFromArbiter {
        private:
            DetachAgentFromArbiter(const MovementControllerAI::KillAgentFunctor::DetachAgentFromArbiter & apAgent);
        public:
            DetachAgentFromArbiter(MovementAgent * apAgent);
            BSContainer::ForEachResult operator()(MovementArbiter * apArbiter);
        private:
            const MovementControllerAI::KillAgentFunctor::DetachAgentFromArbiter & operator=(const MovementControllerAI::KillAgentFunctor::DetachAgentFromArbiter &);
            BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount> spAgent;  // 0x0
        };
    private:
        KillAgentFunctor(const MovementControllerAI::KillAgentFunctor &);
    public:
        KillAgentFunctor(MovementControllerAI & arMovementController, const BSScrapArray<BSTTuple<unsigned int, unsigned int> > & arArbitersActiveInDescription);
        BSContainer::ForEachResult operator()(MovementControllerAI::ActiveAgentSmartPtr & arAgent);
    private:
        const MovementControllerAI::KillAgentFunctor & operator=(const MovementControllerAI::KillAgentFunctor &);
        MovementControllerAI & rMovementController;  // 0x0
        const BSScrapArray<BSTTuple<unsigned int, unsigned int> > & rArbitersActiveInDescription;  // 0x8
    };
    typedef BSTTuple<BSFixedString, IMovementInterface *> InterfaceTuple;
    virtual const IMovementState & QCurrentState() const;
    virtual void Init();
    virtual void UpdateSmallDelta(float afDeltaTime, MovementHandlerOutputDataSmallDelta & arRetData, MovementTweenerOutputData & arOutTweenerData);
    virtual void UpdateLargeDelta(float afTime, MovementHandlerOutputDataLargeDelta & aRetData);
#ifdef BETAVERSION
    virtual void SetDebugRendering(bool);
#endif
private:
    virtual void PreUpdateSmallDelta();
    virtual void PostUpdateSmallDelta();
public:
    MovementControllerAI(unsigned int aMyID);
    virtual ~MovementControllerAI();
    virtual bool RegisterInterface(const BSFixedString & arInterfaceType, IMovementInterface & arInterface);
    virtual const IMovementInterface * GetInterface(const BSFixedString & arInterfaceType) const;
    virtual IMovementInterface * GetInterface(const BSFixedString & arInterfaceType);
    template <class T>
    T *GetInterface() { return static_cast<T *>(GetInterface(T::TypeString)); }
    virtual void UnregisterInterface(const BSFixedString & arInterfaceType);
    void SetDataTracker(IMovementControllerDataTracker & arTracker);
    bool LoadSet(const MovementControllerLoadedSetDescription & arSetDescription);
    bool ActivateSet(const MovementControllerActiveSetDescription & arSetDescription);
    bool GetMovementArbiterForStage(const BSFixedString & arStageIdentifier, BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount> & arRetManager) const;
    bool GetMovementArbiter(const BSFixedString & arArbiterIdentifier, BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount> & arRetArbiter) const;
    bool GetMovementAgent(const BSFixedString & arAgentIdentifier, BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount> & arRetAgent) const;
    unsigned int QArbiterCount() const { return spArbitersA.QSize(); }
    unsigned int QAgentCount() const { return spAgentsA.QSize(); }

    template <class Functor>
    void ForEachArbiter(Functor &arFunctor) const {
        spArbitersA.ForEach(arFunctor);
    }

    template <class Functor>
    void ForEachAgent(const Functor &arFunctor) const {
        spAgentsA.ForEach(arFunctor);
    }

    // Only the agents that are active now.
    template <class Functor>
    void ForEachAttachedAgent(Functor &arFunctor) {
        for (unsigned int ui = 0; ui < spAgentsA.QSize(); ++ui) {
            if (spAgentsA[ui].QActive())
                arFunctor(spAgentsA[ui]);
        }
    }
protected:
    unsigned int QID() const { return MyID; }
private:
    void DestroyAllAgents();
    bool BuildDescriptionDeltas(const MovementControllerActiveSetDescription & arSetDescription, BSScrapArray<unsigned int> & arOutArbitersActiveNotInDescription, BSScrapArray<unsigned int> & arOutAgentsActiveNotInDescription, BSScrapArray<BSTTuple<unsigned int, unsigned int> > & arOutArbitersActiveInDescription, BSScrapArray<BSTTuple<unsigned int, unsigned int> > & arOutAgentsActiveInDescription, BSScrapArray<unsigned int> & arOutArbitersNotActiveNotInDescription, BSScrapArray<unsigned int> & arOutAgentsNotActiveNotInDescription, BSScrapArray<BSTTuple<unsigned int, unsigned int> > & arOutArbitersNotActiveInDescription, BSScrapArray<BSTTuple<unsigned int, unsigned int> > & arOutAgentsNotActiveInDescription);
    static BSContainer::ForEachResult KillArbiter(MovementControllerAI::ActiveArbiterSmartPtr & arArbiter);
    BSTSmallArray<MovementControllerAI::ActiveArbiterSmartPtr, 2> spArbitersA;  // 0x10
    BSTSmallArray<MovementControllerAI::ActiveAgentSmartPtr, 1> spAgentsA;  // 0x30
    BSTSmallArray<BSTTuple<BSFixedString, IMovementInterface *>, 11> Interfaces;  // 0x48
    BSReadWriteLock InterfacesLock;  // 0x108
    unsigned int MyID;  // 0x110
    IMovementControllerDataTracker * pDataTracker;  // 0x118
};
