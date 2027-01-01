#include "bscore/memorymanager.h"
#include "game/ai/camera/worldcameramode.h"
#include "game/ai/playercharacter.h"
#include "game/interface/companionapp/commands/pipboycommand.h"
#include "game/interface/companionapp/commands/pipboycommandresult.h"
#include "game/interface/companionapp/commands/setcustommapmarkercommand.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"

SetCustomMapMarkerCommand::SetCustomMapMarkerCommand(unsigned int auiId) : PipboyCommand(auiId), fPositionX(0.0f), fPositionY(0.0f),
                                                     isLocalMap(false) {}

const PipboyCommandResult *SetCustomMapMarkerCommand::DoExecute() {
    TESWorldSpace *area;
    if (isLocalMap) {
        if (pPlayer->GetWorldSpace())
            area = pPlayer->GetWorldSpace();
        else
            area = reinterpret_cast<TESWorldSpace *>(pPlayer->GetParentCell());
    } else {
        area = WorldCameraMode::DetermineMapWorld();
    }
    if (area) {
        NiPoint3 markerMapCoord(fPositionX, fPositionY, 0.0f);
        if (!isLocalMap && !area->GetFixedWorld())
            area->AdjustMapMarkerCoord(markerMapCoord, true);
        pPlayer->SetPlayerMapMarker(markerMapCoord, area);
    }
    return new PipboyCommandResult(uiId, true, false);
}
