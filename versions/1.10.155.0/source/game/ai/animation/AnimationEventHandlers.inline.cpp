// The inline functions and templates of headers that the original's compiler wrote out for AnimationEventHandlers.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace RagdollSystemUtils { struct __declspec(dllexport) GetRagdollPhysicsWorldFunctor; }
class __declspec(dllexport) TESObjectWEAP;
class __declspec(dllexport) ActorValue;
class __declspec(dllexport) BGSIronSights;
class __declspec(dllexport) BSTerrainEffect;
class __declspec(dllexport) PlayerCamera;

#include "game/ai/camera/playercamera.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "shared/ai/actorvalue.h"
#include "shared/animation/ragdollsystemutils.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/tempeffects/bsterraineffect.h"
#include "shared/tesforms/objects/tesobjectweap.h"

template unsigned int BGSStoryEventManager::AddEvent<BGSIronSights>(BGSIronSights const &);
template unsigned int CombatEventUtilities::GetEventID<CombatMotionStateChangeEvent const>();
template bool CombatEventSource::IsEventRegistered<CombatMotionStateChangeEvent const>() const;
template bool CombatEventSource::Notify<CombatMotionStateChangeEvent>(CombatMotionStateChangeEvent const &);
template bool CombatEventSource::NotifyInternal<CombatMotionStateChangeEvent const>(CombatMotionStateChangeEvent const &);
template void CombatDelegate<void (CombatMotionStateChangeEvent const &)>::operator()(CombatMotionStateChangeEvent const &) const;
template unsigned int CombatEventT<CombatMotionStateChangeEvent>::QEventID();
