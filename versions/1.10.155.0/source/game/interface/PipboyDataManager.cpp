#include "bscompanion/bsbinaryserializer.h"
#include "bscore/bstevent.h"
#include "bsmenu/ui.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/pipboydatagroup.h"
#include "game/interface/pipboydatamanager.h"
#include "game/interface/pipboyobject.h"

const BSFixedString PipboyDataManager::LogObjectKeySC("Log");
const BSFixedString PipboyDataManager::MapObjectKeySC("Map");
const BSFixedString PipboyDataManager::RadioObjectKeySC("Radio");
const BSFixedString PipboyDataManager::QuestObjectKeySC("Quests");
const BSFixedString PipboyDataManager::StatsObjectKeySC("Stats");
const BSFixedString PipboyDataManager::PlayerInfoObjectKeySC("PlayerInfo");
const BSFixedString PipboyDataManager::PlayerInventoryObjectKeySC("Inventory");
const BSFixedString PipboyDataManager::WorkshopObjectKeySC("Workshop");
const BSFixedString PipboyDataManager::PerksObjectKeySC("Perks");
const BSFixedString PipboyDataManager::SpecialObjectKeySC("Special");
const BSFixedString PipboyDataManager::StatusObjectKeySC("Status");

void PipboyDataManager::Update() {
    LockData();
    UI::QInstance().BeginMenuStateChange();
    StatusData.Update();
    ThrottleManager.Update();
    ForEachDataGroup([](PipboyDataGroup *apGroup) {
        apGroup->DispatchChanges();
    });
    RootObject.ClearDirtyToGame();
    UI::QInstance().EndMenuStateChange();
    UnlockData();
}

void PipboyDataManager::RegisterSink(BSTEventSink<PipboyValueChangedEvent> &rSink, PipboyDataManager::DATA_GROUP aeGroup) {
    if (aeGroup < DATA_GROUP_COUNT)
        DataGroups[aeGroup]->RegisterSink(&rSink);
}

void PipboyDataManager::UnregisterSink(BSTEventSink<PipboyValueChangedEvent> &rSink, PipboyDataManager::DATA_GROUP aeGroup) {
    if (aeGroup < DATA_GROUP_COUNT)
        DataGroups[aeGroup]->UnregisterSink(&rSink);
}

void PipboyDataManager::PrintToLog() {}

void PipboyDataManager::Clear() {
    ForEachDataGroupReverse([](PipboyDataGroup *apGroup) {
        apGroup->Clear();
    });
}

void PipboyDataManager::Populate(bool abNewGame) {
    ForEachDataGroup([&](PipboyDataGroup *apGroup) {
        apGroup->Populate(abNewGame);
    });
}

bool PipboyDataManager::IsDataAvailable() const {
    return StatusData.IsDataAvailable();
}

bool PipboyDataManager::IsReadOnly() const {
    return StatusData.IsReadOnly();
}

void PipboyDataManager::LockData() {
    ForEachDataGroup([](PipboyDataGroup *apGroup) {
        apGroup->LockDataGroup();
    });
}

void PipboyDataManager::UnlockData() {
    ForEachDataGroup([](PipboyDataGroup *apGroup) {
        apGroup->UnlockDataGroup();
    });
}

void PipboyDataManager::SerializeChanges(BSBinarySerializer &arSerializer, bool aFullSerialize) {
    for (unsigned int i = 0; i < 11; ++i)
        DataGroups[i]->LockDataGroup();
    RootObject.SerializeChanges(arSerializer, aFullSerialize);
    for (unsigned int j = 0; j < 11; ++j)
        DataGroups[j]->UnlockDataGroup();
}
