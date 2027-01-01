#pragma once
#include "bscore/bscoretypes.h"

class Actor;
class ActorKnowledge;
template <class T> class NiPointer;

namespace LockUtils {

struct FindActorToWarn {
    FindActorToWarn(Actor * apActor);
    BSContainer::ForEachResult operator()(unsigned int, const NiPointer<ActorKnowledge> &);
    Actor * QActorToWarn() const;
    bool QNeedToRepeat() const;
private:
    Actor * pActor;  // 0x0
    Actor * pActorToWarn;  // 0x8
    bool bNeedToRepeat;  // 0x10
};

}  // namespace LockUtils
