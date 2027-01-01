// The inline functions and templates of headers that the original's compiler wrote out for BGSMiscEvents.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSAddToPlayerInventoryEvent;
class __declspec(dllexport) BGSArrestEvent;
class __declspec(dllexport) BGSAttractionObject;
class __declspec(dllexport) BGSBribeNPCEvent;
class __declspec(dllexport) BGSCastMagicEvent;
class __declspec(dllexport) BGSChangeLocationEvent;
class __declspec(dllexport) BGSClearLocationEvent;
class __declspec(dllexport) BGSCraftItemEvent;
class __declspec(dllexport) BGSCrimeGoldEvent;
class __declspec(dllexport) BGSCureEvent;
class __declspec(dllexport) BGSDialogueEvent;
class __declspec(dllexport) BGSDiscoverDeadBodyEvent;
class __declspec(dllexport) BGSEscapeJailEvent;
class __declspec(dllexport) BGSFavorEvent;
class __declspec(dllexport) BGSFlatterNPCEvent;
class __declspec(dllexport) BGSHackTerminal;
class __declspec(dllexport) BGSHelloEvent;
class __declspec(dllexport) BGSIncreaseLevelEvent;
class __declspec(dllexport) BGSInfectionEvent;
class __declspec(dllexport) BGSIntimidateNPCEvent;
class __declspec(dllexport) BGSIronSights;
class __declspec(dllexport) BGSJailEvent;
class __declspec(dllexport) BGSLocationLoadedStoryEvent;
class __declspec(dllexport) BGSNewVoicePowerEvent;
class __declspec(dllexport) BGSOnActorAttachEvent;
class __declspec(dllexport) BGSPayFine;
class __declspec(dllexport) BGSPickLockEvent;
class __declspec(dllexport) BGSPickPocket;
class __declspec(dllexport) BGSPlayerGetsFavorEvent;
class __declspec(dllexport) BGSRelationshipChangeRankEvent;
class __declspec(dllexport) BGSRemoveFromPlayerEvent;
class __declspec(dllexport) BGSScriptEvent;
class __declspec(dllexport) BGSServedTime;
class __declspec(dllexport) BGSStartQuestEvent;
class __declspec(dllexport) BGSTrespassEvent;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/events/bgsstoryeventautoregister.h"

template BGSStoryEventAutoRegister<BGSAddToPlayerInventoryEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSArrestEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSAttractionObject>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSBribeNPCEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSCastMagicEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSChangeLocationEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSClearLocationEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSCraftItemEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSCrimeGoldEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSCureEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSDialogueEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSDiscoverDeadBodyEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSEscapeJailEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSFavorEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSFlatterNPCEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSHackTerminal>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSHelloEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSIncreaseLevelEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSInfectionEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSIntimidateNPCEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSIronSights>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSJailEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSLocationLoadedStoryEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSNewVoicePowerEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSOnActorAttachEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSPayFine>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSPickLockEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSPickPocket>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSPlayerGetsFavorEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSRelationshipChangeRankEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSRemoveFromPlayerEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSScriptEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSServedTime>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSStartQuestEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSTrespassEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
