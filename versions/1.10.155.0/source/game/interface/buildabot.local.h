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
    ChangeRegistrationForTransformDelta(Actor & arActor, bool abRegisterScene);
    BSContainer::ForEachResult operator()(BShkbAnimationGraph & arhkbGraph);
private:
    BuildABot::ChangeRegistrationForTransformDelta & operator=(const BuildABot::ChangeRegistrationForTransformDelta &);
    Actor & rActor;  // 0x0
    bool bRegisterScene;  // 0x8
};

}  // namespace BuildABot
