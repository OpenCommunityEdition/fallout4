// The inline functions and templates of headers that the original's compiler wrote out for TESStatsDB.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bstevent.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/tesforms/character/tesquest.h"
#endif

#ifdef BETAVERSION
template BSTEventSink<InventoryInterface::CountChangedEvent>::~BSTEventSink();
template BSTEventSink<QuestStatus::Event>::~BSTEventSink();
template void BSTEventSource<InventoryInterface::CountChangedEvent>::RegisterSink(BSTEventSink<InventoryInterface::CountChangedEvent> *);
template void BSTEventSource<InventoryInterface::CountChangedEvent>::UnregisterSink(BSTEventSink<InventoryInterface::CountChangedEvent> *);
#endif
