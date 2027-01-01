#pragma once
#include "bspathfinding/imovementdebugrenderinginterface.h"
#include "bscore/bstarray.h"
#include "bspathfinding/movementarbiter.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSFixedString;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSTArrayHeapAllocator;
class IMovementControllerRegisterInterface;
class MovementAgent;
class NiNode;
struct IMovementHandlerAgent;
struct MovementHandlerOutputDataLargeDelta;
struct MovementHandlerOutputDataSmallDelta;
struct MovementHandlerUpdateDataLargeDelta;
struct MovementHandlerUpdateDataSmallDelta;
struct MovementUpdateDataLargeDelta;
struct MovementUpdateDataSmallDelta;
template <class T, class U> class IMovementAgentDataTracker;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

struct MovementHandlerDebugData {
    float fMovementSpeedCommand;  // 0x0
    float fMovementDirectionCommand;  // 0x4
    float fAngleCommand;  // 0x8
    float fTimeDelta;  // 0xc
    float fMovementSpeedOutput;  // 0x10
    NiPoint3 RotationSpeedOutput;  // 0x14
    NiPoint3 MovementRotationOutput;  // 0x20
};

class MovementHandlerArbiter : public MovementArbiter
#ifdef BETAVERSION
    , public IMovementDebugRenderingInterface
#endif
{
public:
    struct StateData {
        MovementHandlerDebugData DebugData;  // 0x0
    };
    MovementHandlerArbiter();
    virtual ~MovementHandlerArbiter();
    virtual const BSFixedString & GetPipelineStage() const;
    virtual const BSFixedString & GetArbiterType() const;
    static const BSFixedString & QClassArbiterType();
    virtual unsigned char GetArbiterSaveType() const;
    static unsigned char QClassArbiterSaveType();
    virtual void RegisterWithController(IMovementControllerRegisterInterface & arRegisterInterface);
    virtual void UnregisterWithController();
    virtual void Activate();
    virtual void Init(BSPathingStreamRead & arInitStream);
private:
    void UpdateSmallDelta(MovementHandlerUpdateDataSmallDelta & arUpdateData, MovementHandlerOutputDataSmallDelta & arRetData);
public:
    virtual void UpdateSmallDelta(MovementUpdateDataSmallDelta & arUpdateData);
private:
    void UpdateLargeDelta(const MovementHandlerUpdateDataLargeDelta &, MovementHandlerOutputDataLargeDelta &);
public:
    virtual void UpdateLargeDelta(MovementUpdateDataLargeDelta & arUpdateData);
    virtual bool AddAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount> & aspAgent);
    virtual bool RemoveAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount> & aspAgent);
    virtual void RemoveAllAgents();

    template <class Functor>
    void ForEachAgent(Functor &arFunctor) const {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (unsigned int i = 0; i < pAgentsA.QSize() && eresult == BSContainer::Continue; ++i)
            eresult = arFunctor(*pAgentsA[i]);
    }

    virtual void SaveGame(BSPathingStreamWrite &) const;
    virtual void LoadGame(BSPathingStreamRead &);
#ifdef BETAVERSION
    virtual IMovementDebugRenderingInterface *GetDebugRenderingInterface();
    virtual void EnableDebugRendering();
    virtual void DisableDebugRendering();
#endif
    void SetInDataTracker(IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta> & arTracker);
    void SetOutDataTracker(IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta> & arTracker);
private:
    MovementHandlerArbiter::StateData State;  // 0x18
    unsigned int MyID;  // 0x44
    BSTArray<IMovementHandlerAgent *, BSTArrayHeapAllocator> pAgentsA;  // 0x48
    IMovementControllerRegisterInterface * pRegisterInterface;  // 0x60
    NiPointer<NiNode> spDebugGeometry;  // 0x68
    IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta> * pInDataTracker;  // 0x70
    IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta> * pOutDataTracker;  // 0x78
#ifdef BETAVERSION
private:
    void ClearDebugGeometry();
    void CreateDebugGeometry();
#endif
};
