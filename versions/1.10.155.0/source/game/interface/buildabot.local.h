#pragma once
#include "bscore/bscoretypes.h"

class Actor;
class BShkbAnimationGraph;
namespace BuildABot { struct ChangeRegistrationForTransformDelta; }

namespace BuildABot {

struct ChangeRegistrationForTransformDelta {
private:
    ChangeRegistrationForTransformDelta(const BuildABot::ChangeRegistrationForTransformDelta &);
public:
    ChangeRegistrationForTransformDelta(Actor &arActor, bool abRegisterScene);
    BSContainer::ForEachResult operator()(BShkbAnimationGraph &arhkbGraph);
private:
    BuildABot::ChangeRegistrationForTransformDelta & operator=(const BuildABot::ChangeRegistrationForTransformDelta &);
    Actor &rActor;
    bool bRegisterScene;
};

}  // namespace BuildABot
