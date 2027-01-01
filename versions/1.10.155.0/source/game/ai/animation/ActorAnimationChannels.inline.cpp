// The inline functions and templates of headers that the original's compiler wrote out for ActorAnimationChannels.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace AnimationSpeedInformationTypes { struct __declspec(dllexport) GraphSpeedInput; }
class __declspec(dllexport) PlayerControls;
class __declspec(dllexport) bhkCharacterController;

#include "bsanimation/animationspeedinformation.h"
#include "bscore/bstobjectarena.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/animation/actoranimationchannels.h"
#include "game/ai/movement/playercontrols.h"

template BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::BSTObjectArena();
template BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::~BSTObjectArena();
template float const & ActorMovementDeltaSmoothedChannel<Actor, float>::QLastMovementDelta() const;
