#pragma once
#include "bspathfinding/imovementquerydeltas.h"
#include "bspathfinding/movementarbiter.h"
#include "bspathfinding/movementhandleroutputdata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSFixedString;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementControllerRegisterInterface;
struct MovementUpdateDataLargeDelta;
struct MovementUpdateDataSmallDelta;

class MovementPostUpdateArbiter : public MovementArbiter, public IMovementQueryDeltas, public IMovementDeltaStore {
public:
    struct StateData {
        StateData();
        MovementHandlerOutputDataSmallDelta LastOutputData;  // 0x0
        NiPoint3 LastLocation;  // 0x40
        NiPoint3 LastOrientation;  // 0x4c
        float fLastFrameDelta;  // 0x58
    };
    MovementPostUpdateArbiter();
    virtual ~MovementPostUpdateArbiter();
    virtual const BSFixedString & GetPipelineStage() const;
    virtual const BSFixedString & GetArbiterType() const;
    static const BSFixedString & QClassArbiterType();
    virtual unsigned char GetArbiterSaveType() const;
    static unsigned char QClassArbiterSaveType();
    virtual void RegisterWithController(IMovementControllerRegisterInterface & arRegisterInterface);
    virtual void UnregisterWithController();
    virtual void Init(BSPathingStreamRead &);
    virtual void UpdateSmallDelta(MovementUpdateDataSmallDelta & arUpdateData);
    virtual void UpdateLargeDelta(MovementUpdateDataLargeDelta & arUpdateData);
    virtual void SaveGame(BSPathingStreamWrite & arStream) const;
    virtual void LoadGame(BSPathingStreamRead & arStream);
    virtual float GetMovementSpeed() const;
    virtual const NiPoint3 & GetMovementDirection() const;
    virtual const NiPoint3 & GetRotationSpeed() const;
    virtual void GetPredictedLocation(NiPoint3 & arRetLocation) const;
    virtual void StoreLastRequestedDelta(const NiPoint3 & arRequestedDeltaC);
private:
    MovementPostUpdateArbiter::StateData State;  // 0x30
    NiPoint3 LastDeltaRequested;  // 0x90
    bool bLastDeltaRequestedStored;  // 0x9c
    IMovementControllerRegisterInterface * pRegisterInterface;  // 0xa0
};
