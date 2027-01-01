#include "bscore/bsstring.h"
#include "bscore/memorymanager.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "game/ai/playercharacter.h"
#include "game/interface/companionapp/commands/fasttravelcommand.h"
#include "game/interface/companionapp/commands/fasttravelcommandresult.h"
#include "game/interface/companionapp/commands/pipboycommand.h"
#include "game/interface/companionapp/commands/pipboycommandresult.h"
#include "game/interface/pipboydatamanager.h"
#include "game/interface/pipboymapdata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> sNoFastTravelSurvivalModeOfferToPlaceMarker;
namespace nsPipboyMenu { bool CheckHardcoreFastTravel(unsigned int markerID); }

FastTravelCommand::FastTravelCommand(unsigned int auiId) : PipboyCommand(auiId), uiMarkerId(0xFFFFFFFF) {}

const PipboyCommandResult *FastTravelCommand::DoExecute() {
    BSPointerHandle<TESObjectREFR> locationHandle = PipboyDataManager::QInstance().QMapData().GetTravelLocationRefr(uiMarkerId);
    if (locationHandle != BSUntypedPointerHandle<>::hNull)
        pPlayer->QueueFastTravel(locationHandle, true);
    return new FastTravelCommandResult(uiId, true, true, BSStringT<char, -1, DynamicMemoryManagementPol>());
}

CheckHardcoreFastTravelCommand::CheckHardcoreFastTravelCommand(unsigned int auiId) : PipboyCommand(auiId), uiMarkerId(0xFFFFFFFF) {}

const PipboyCommandResult *CheckHardcoreFastTravelCommand::DoExecute() {
    BSStringT<char, -1, DynamicMemoryManagementPol> fastTravelFailureMessage;
    bool bcanFastTravel = nsPipboyMenu::CheckHardcoreFastTravel(uiMarkerId);
    if (!bcanFastTravel)
        fastTravelFailureMessage.Set(sNoFastTravelSurvivalModeOfferToPlaceMarker.uValue.str, 0);
    FastTravelCommandResult *pFastTravelCommandResult = 0;
    pFastTravelCommandResult = new FastTravelCommandResult(uiId, true, bcanFastTravel, fastTravelFailureMessage);
    return pFastTravelCommandResult;
}
