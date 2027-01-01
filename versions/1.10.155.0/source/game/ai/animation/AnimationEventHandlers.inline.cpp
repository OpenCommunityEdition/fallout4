// The inline functions and templates of headers that the original's compiler wrote out for AnimationEventHandlers.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace RagdollSystemUtils { struct __declspec(dllexport) GetRagdollPhysicsWorldFunctor; }
class __declspec(dllexport) ActorValue;
class __declspec(dllexport) BGSIronSights;
class __declspec(dllexport) PlayerCamera;

#include "bsanimation/bsanimationgraphmanager.h"
#include "game/ai/camera/playercamera.h"
#include "shared/ai/actorvalue.h"
#include "shared/animation/ragdollsystemutils.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/events/bgsstoryeventmanager.h"

template unsigned int BGSStoryEventManager::AddEvent<BGSIronSights>(BGSIronSights const &);
template void BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::EaseInRagdollConstraints>(RagdollSystemUtils::EaseInRagdollConstraints &);
template void BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::GetRagdollPhysicsWorldFunctor>(RagdollSystemUtils::GetRagdollPhysicsWorldFunctor &);
