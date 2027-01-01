#pragma once
#include "bscore/bsreadwritelock.h"
#include "bsmain/bspointerhandle.h"
#include "bspathfinding/imovementtweeneragent.h"
#include "game/ai/movement/itweenernodefollowersetup.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class Actor;
class BSFixedString;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementControllerRegisterInterface;
class NiAVObject;
struct MovementHandlerOutputDataSmallDelta;
struct MovementTweenerAgentOutputData;
template <int T, int U> class BSUntypedPointerHandle;

class MovementTweenerAgentNodeFollower : public MovementTweenerAgent, public ITweenerNodeFollowerSetup {
public:
    MovementTweenerAgentNodeFollower();
    virtual ~MovementTweenerAgentNodeFollower();
    virtual void Activate();
    virtual void RegisterWithController(IMovementControllerRegisterInterface & arRegisterInterface);
    virtual void UnregisterWithController();
    virtual const BSFixedString & GetAgentType() const;
    static const BSFixedString & QClassAgentType();
    virtual unsigned char GetAgentSaveType() const;
    static unsigned char QClassAgentSaveType();
    virtual void Update(const MovementHandlerOutputDataSmallDelta &, MovementTweenerAgentOutputData &);
    virtual void SetFollowNode(NiPointer<NiAVObject> & aspNodeToFollow);
    virtual void SaveGame(BSPathingStreamWrite &) const;
    virtual void LoadGame(BSPathingStreamRead &);
private:
    IMovementControllerRegisterInterface * pRegisterInterface;  // 0x28
    unsigned int MyID;  // 0x30
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0x34
    NiPointer<NiAVObject> spNodeToFollow;  // 0x38
    BSReadWriteLock Lock;  // 0x40
};
