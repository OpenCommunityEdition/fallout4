#include "bscore/memorymanager.h"
#include "game/interface/companionapp/commands/pipboycommand.h"
#include "game/interface/companionapp/commands/pipboycommandresult.h"
#include "game/interface/companionapp/commands/toggleradiostationcommand.h"
#include "game/interface/pipboydatamanager.h"
#include "game/interface/pipboyobject.h"

ToggleRadioStationCommand::ToggleRadioStationCommand(unsigned int auiId) : PipboyCommand(auiId), uiRadioStationId(0xFFFFFFFF) {}

const PipboyCommandResult *ToggleRadioStationCommand::DoValidate() const {
    const PipboyObject *pRadioStation = PipboyDataManager::QInstance().QRadioData().GetRadioStation(uiRadioStationId);
    return new PipboyCommandResult(uiId, pRadioStation != 0, false);
}
