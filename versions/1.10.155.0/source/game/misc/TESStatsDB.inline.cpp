// The inline functions and templates of headers that the original's compiler wrote out for TESStatsDB.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstevent.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/actor.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#endif

#ifdef BETAVERSION
template BSTEventSink<InventoryInterface::CountChangedEvent>::~BSTEventSink();
template BSTEventSink<Activation::Event>::~BSTEventSink();
template BSTEventSink<ActorKill::Event>::~BSTEventSink();
template BSTEventSink<QuestStatus::Event>::~BSTEventSink();
template void BSTEventSource<InventoryInterface::CountChangedEvent>::RegisterSink(BSTEventSink<InventoryInterface::CountChangedEvent> *);
template void BSTEventSource<InventoryInterface::CountChangedEvent>::UnregisterSink(BSTEventSink<InventoryInterface::CountChangedEvent> *);
#endif
