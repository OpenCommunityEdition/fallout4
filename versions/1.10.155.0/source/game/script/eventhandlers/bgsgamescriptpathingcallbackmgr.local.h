#pragma once
#include "bscore/bscoretypes.h"

class BSStorage;

namespace GameScript {
namespace Internal {
class LatentPathingCallback;
}}

namespace GameScript {

namespace {

class SavePathingCallbackFunctor {
    SavePathingCallbackFunctor(const SavePathingCallbackFunctor &);
public:
    SavePathingCallbackFunctor(BSStorage &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(const unsigned int &, const Internal::LatentPathingCallback &);
private:
    SavePathingCallbackFunctor &operator=(const SavePathingCallbackFunctor &);
    bool bSuccess;
    BSStorage &rkStorage;
};

}  // namespace

}  // namespace GameScript
