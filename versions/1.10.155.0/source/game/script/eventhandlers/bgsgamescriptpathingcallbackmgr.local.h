#pragma once
#include "bscore/bscoretypes.h"

class BSStorage;
namespace GameScript { namespace Internal { class LatentPathingCallback; }}

namespace GameScript {

namespace `anonymous-namespace' {

class SavePathingCallbackFunctor {
    SavePathingCallbackFunctor(const GameScript::`anonymous-namespace'::SavePathingCallbackFunctor &);
public:
    SavePathingCallbackFunctor(BSStorage &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(const unsigned int &, const GameScript::Internal::LatentPathingCallback &);
private:
    GameScript::`anonymous-namespace'::SavePathingCallbackFunctor & operator=(const GameScript::`anonymous-namespace'::SavePathingCallbackFunctor &);
    bool bSuccess;  // 0x0
    BSStorage & rkStorage;  // 0x8
};

}  // namespace `anonymous-namespace'

}  // namespace GameScript
