#include "bscore/bstevent.h"
#include "game/interface/pipboydatagroup.h"
#include "game/interface/pipboydatamanager.h"

void PipboyDataManager::RegisterSink(BSTEventSink<PipboyValueChangedEvent> &rSink, PipboyDataManager::DATA_GROUP aeGroup) {
    if (aeGroup < DATA_GROUP_COUNT)
        DataGroups[aeGroup]->RegisterSink(&rSink);
}

void PipboyDataManager::UnregisterSink(BSTEventSink<PipboyValueChangedEvent> &rSink, PipboyDataManager::DATA_GROUP aeGroup) {
    if (aeGroup < DATA_GROUP_COUNT)
        DataGroups[aeGroup]->UnregisterSink(&rSink);
}

void PipboyDataManager::PrintToLog() {}

void PipboyDataManager::Populate(bool abNewGame) {
    for (unsigned int i = 0; i < 11; ++i)
        DataGroups[i]->Populate(abNewGame);
}

bool PipboyDataManager::IsDataAvailable() const {
    return StatusData.IsDataAvailable();
}

bool PipboyDataManager::IsReadOnly() const {
    return StatusData.IsReadOnly();
}

void PipboyDataManager::LockData() {
    for (unsigned int i = 0; i < 11; ++i)
        DataGroups[i]->LockDataGroup();
}

void PipboyDataManager::UnlockData() {
    for (unsigned int i = 0; i < 11; ++i)
        DataGroups[i]->UnlockDataGroup();
}
