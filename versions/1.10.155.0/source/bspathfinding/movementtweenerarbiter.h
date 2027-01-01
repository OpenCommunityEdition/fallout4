#pragma once
#include "bscore/bstarray.h"
#include "bspathfinding/imovementquerytweener.h"
#include "bspathfinding/imovementsettweener.h"
#include "bspathfinding/movementarbiter.h"
#include "bspathfinding/movementcorrection.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSFixedString;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSTArrayHeapAllocator;
class IMovementControllerRegisterInterface;
class MovementAgent;
class NiTransform;
struct IMovementTweenerAgent;
struct MovementHandlerOutputDataSmallDelta;
struct MovementTweenerAgentOutputData;
struct MovementTweenerOutputData;
struct MovementUpdateDataLargeDelta;
struct MovementUpdateDataSmallDelta;
template <class T, class U> class IMovementAgentDataTracker;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class MovementTweenerArbiter : public MovementArbiter, public IMovementSetTweener, public IMovementQueryTweener {
public:
    struct StateData {
        StateData() :
            AccumTranslation(NiPoint3::ZERO),
            AccumRotation(NiPoint3::ZERO),
            LastFrameSpeedVector(NiPoint3::ZERO),
            fLastFrameRotationSpeed(0.0f) {
        }
        NiPoint3 AccumTranslation;  // 0x0
        NiPoint3 AccumRotation;  // 0xc
        NiPoint3 LastFrameSpeedVector;  // 0x18
        float fLastFrameRotationSpeed;  // 0x24
    };
    MovementTweenerArbiter();
    virtual ~MovementTweenerArbiter();
    virtual const BSFixedString & GetPipelineStage() const;
    virtual const BSFixedString & GetArbiterType() const;
    static const BSFixedString & QClassArbiterType();
    virtual unsigned char GetArbiterSaveType() const;
    static unsigned char QClassArbiterSaveType();
    virtual void RegisterWithController(IMovementControllerRegisterInterface & arRegisterInterface);
    virtual void UnregisterWithController();
    virtual void Activate();
    virtual void Init(BSPathingStreamRead &);
    virtual void UpdateSmallDelta(MovementUpdateDataSmallDelta & arUpdateData);
    virtual void UpdateLargeDelta(MovementUpdateDataLargeDelta &);
    virtual bool SetupTweenerForNextAnim(const MovementCorrection & arCorrection);
    virtual void ClearTweenerData();
    virtual void InitTweeningCorrection();
    virtual bool GetTransform(NiTransform & arRetTransform) const;
    virtual bool GetCCTransform(NiTransform & arRetTransform) const;
    virtual bool GetSpeeds(NiPoint3 & arRetSpeedVector, float & afRetRotationSpeed) const;
    virtual const MovementCorrection & GetCorrection() const;
    virtual bool GetTweenerActive() const;
    virtual float GetTweenerTimeRemaining() const;
    virtual bool AddAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount> & aspAgent);
    virtual bool RemoveAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount> & aspAgent);
    virtual void RemoveAllAgents();
    virtual void SaveGame(BSPathingStreamWrite & arStream) const;
    virtual void LoadGame(BSPathingStreamRead & arStream);
    void SetDataTracker(IMovementAgentDataTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData> & arTracker);
private:
    void Update(const MovementHandlerOutputDataSmallDelta & arUpdateData, MovementTweenerOutputData & arRetData);
    void ResetAccumulatedData();
    MovementTweenerArbiter::StateData State;  // 0x28
    MovementCorrection ErrorCorrection;  // 0x50
    unsigned int MyID;  // 0xe0
    BSTArray<IMovementTweenerAgent *, BSTArrayHeapAllocator> pAgentsA;  // 0xe8
    IMovementControllerRegisterInterface * pRegisterInterface;  // 0x100
    IMovementAgentDataTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData> * pDataTracker;  // 0x108
};
