#pragma once
#include "bspathfinding/imovementdebugrenderinginterface.h"
#include "bscore/bstarray.h"
#include "bspathfinding/imovementplannersetarbitration.h"
#include "bspathfinding/movementarbiter.h"
#include "bssystem/bstsmartpointer.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/ninode.h"
#endif

class BSFixedString;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSTArrayHeapAllocator;
class IMovementControllerRegisterInterface;
class IMovementParameters;
class MovementAgent;
class MovementPlannerAgentReturnDataSmallDelta;
class MovementVector;
class NiPoint3;
struct BSTObjectArenaScrapAlloc;
struct IMovementPlannerAgent;
struct MovementHandlerUpdateDataSmallDelta;
struct MovementPlannerUpdateDataSmallDelta;
struct MovementUpdateDataLargeDelta;
struct MovementUpdateDataSmallDelta;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U> class IMovementAgentDataTracker;
template <class T> class MovementArbitrationScheme;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace VelocityObstacle { class ObstacleMovingSphere; }

class MovementPlannerArbiter : public MovementArbiter, public IMovementPlannerSetArbitration
#ifdef BETAVERSION
    , public IMovementDebugRenderingInterface
#endif
{
public:
    struct StateData {
        StateData() : fTimeSinceLastUnblockedTranslation(0.0f), bArbitrateResults(true) {}
        float fTimeSinceLastUnblockedTranslation;  // 0x0
        bool bArbitrateResults;  // 0x4
    };
    MovementPlannerArbiter();
    virtual ~MovementPlannerArbiter();
    virtual const BSFixedString & GetPipelineStage() const;
    virtual const BSFixedString & GetArbiterType() const;
    static const BSFixedString & QClassArbiterType();
    virtual unsigned char GetArbiterSaveType() const;
    static unsigned char QClassArbiterSaveType();
    virtual void Activate();
    virtual void Init(BSPathingStreamRead &);
    virtual void RegisterWithController(IMovementControllerRegisterInterface & arRegisterInterface);
    virtual void UnregisterWithController();
private:
    void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta & arUpdateData, MovementHandlerUpdateDataSmallDelta & arRetUpdateData);
public:
    virtual void UpdateSmallDelta(MovementUpdateDataSmallDelta & arUpdateData);
    virtual void UpdateLargeDelta(MovementUpdateDataLargeDelta & arUpdateData);
    virtual bool AddAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount> & aspAgent);
    virtual bool RemoveAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount> & aspAgent);
    virtual void RemoveAllAgents();
    virtual void SetTranslationArbitration(const BSTSmartPointer<MovementArbitrationScheme<MovementVector>, BSTSmartPointerIntrusiveRefCount> & aspTranslationArbitration);
    virtual void SetAngleArbitration(const BSTSmartPointer<MovementArbitrationScheme<NiPoint3>, BSTSmartPointerIntrusiveRefCount> & aspAngleArbitration);
    virtual void SetMovementParametersArbitration(const BSTSmartPointer<MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> >, BSTSmartPointerIntrusiveRefCount> & aspMovementParametersArbitration);
    virtual void DoNotArbitrateNextFrame();
    virtual bool GetArbitrateNextFrame() const;
    virtual float GetTimeSinceLastUnblockedTranslation() const;
    virtual void SaveGame(BSPathingStreamWrite & arStream) const;
    virtual void LoadGame(BSPathingStreamRead & arStream);
#ifdef BETAVERSION
    virtual IMovementDebugRenderingInterface *GetDebugRenderingInterface();
    virtual void EnableDebugRendering();
    virtual void DisableDebugRendering();
#endif
    void SetDataTracker(IMovementAgentDataTracker<IMovementPlannerAgent, MovementPlannerAgentReturnDataSmallDelta> & arTracker);
    static bool CheckVelocityAgainstMovingSpheres(const BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32> & arMovingSpheres, const NiPoint3 & arLocation, const NiPoint3 & arVelocity, bool abMovingOnly, float & arfInOutMinTOI);
private:
    void ModifyTranslationForObstacles(MovementHandlerUpdateDataSmallDelta & arRetUpdateData, const MovementVector & arPathVector);
    MovementPlannerArbiter::StateData State;  // 0x20
    unsigned int MyID;  // 0x28
    BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator> pAgentsA;  // 0x30
    BSTSmartPointer<MovementArbitrationScheme<MovementVector>, BSTSmartPointerIntrusiveRefCount> spTranslationArbitrationScheme;  // 0x48
    BSTSmartPointer<MovementArbitrationScheme<NiPoint3>, BSTSmartPointerIntrusiveRefCount> spAngleArbitrationScheme;  // 0x50
    BSTSmartPointer<MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> >, BSTSmartPointerIntrusiveRefCount> spParametersArbitrationScheme;  // 0x58
    IMovementControllerRegisterInterface * pRegisterInterface;  // 0x60
#ifdef BETAVERSION
    BSTArray<NiPoint3, BSTArrayHeapAllocator> Translations;
    NiPointer<NiNode> spDebugGeometry;
#endif
    IMovementAgentDataTracker<IMovementPlannerAgent, MovementPlannerAgentReturnDataSmallDelta> * pDataTracker;  // 0x68
#ifdef BETAVERSION
private:
    void ClearDebugGeometry();
    void CreateDebugGeometry();
#endif
};
