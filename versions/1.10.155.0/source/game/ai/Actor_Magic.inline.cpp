// The inline functions and templates of headers that the original's compiler wrote out for Actor_Magic.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ActorValue;
class __declspec(dllexport) BGSCureEvent;
class __declspec(dllexport) BGSInfectionEvent;
class __declspec(dllexport) BGSNewVoicePowerEvent;

#include "shared/ai/actorvalue.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobject.h"

template bool BGSObjectInstance::operator==<TESBoundObject>(TESBoundObject *) const;
template unsigned int BGSStoryEventManager::AddEvent<BGSCureEvent>(BGSCureEvent const &);
template unsigned int BGSStoryEventManager::AddEvent<BGSInfectionEvent>(BGSInfectionEvent const &);
template unsigned int BGSStoryEventManager::AddEvent<BGSNewVoicePowerEvent>(BGSNewVoicePowerEvent const &);
