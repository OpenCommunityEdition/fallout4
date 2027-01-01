#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstsingleton.h"

class IMovementFormIDManager;
class MovementControllerAI;
struct IMovementControllerFunctor;
struct IMovementState;

struct IMovementControllerFunctor {
    virtual ~IMovementControllerFunctor() {}
    virtual BSContainer::ForEachResult operator()(MovementControllerAI &) = 0;
};

class IMovementFormIDManager : public BSTSingletonExplicit<IMovementFormIDManager> {
public:
    virtual ~IMovementFormIDManager() {}
    virtual IMovementState * GetMovementState(unsigned int) const = 0;
    virtual void ForOneMovementController(unsigned int, IMovementControllerFunctor &) const = 0;
    virtual void ForEachMovementController(IMovementControllerFunctor &) const = 0;
    virtual bool IsPlayerWaiting() const = 0;
    IMovementFormIDManager();
};
