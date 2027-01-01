// The inline functions and templates of headers that the original's compiler wrote out for TESTrackedEvents.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstevent.h"
#include "game/ai/custompackages/trespasspackage.h"
#include "game/interface/menus/sleepwaitmenu.h"
#include "game/misc/calendar.h"
#include "shared/magic/spellitem.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/tesforms/character/bgsquestobjective.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/tesobjectbook.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesworldspace.h"

template SpellItem * BGSDefaultObject::QFormT<SpellItem>() const;
template TESWorldSpace * BGSDefaultObject::QFormT<TESWorldSpace>() const;
template BSTEventSink<InventoryInterface::CountChangedEvent>::~BSTEventSink();
template BSTEventSink<BooksRead::Event>::~BSTEventSink();
template BSTEventSink<DaysPassed::Event>::~BSTEventSink();
template BSTEventSink<HoursPassed::Event>::~BSTEventSink();
template BSTEventSink<LocationCleared::Event>::~BSTEventSink();
template BSTEventSink<ObjectiveState::Event>::~BSTEventSink();
template BSTEventSink<QuestStatus::Event>::~BSTEventSink();
template BSTEventSink<Trespass::Event>::~BSTEventSink();
template void BSTEventSource<InventoryInterface::CountChangedEvent>::RegisterSink(BSTEventSink<InventoryInterface::CountChangedEvent> *);
template void BSTEventSource<InventoryInterface::CountChangedEvent>::UnregisterSink(BSTEventSink<InventoryInterface::CountChangedEvent> *);
