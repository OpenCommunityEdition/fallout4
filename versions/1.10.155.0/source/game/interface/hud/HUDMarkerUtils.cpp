#include "bscore/bsscraparray.h"
#include "bscore/bstobjectarena.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/setting.h"
#include "game/ai/playercharacter.h"
#include "game/interface/hud/hudmarkerdata.h"
#include "game/interface/hud/hudmarkerutils.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalue.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern NiPointer<PlayerCharacter> pPlayer;
extern SettingT<GameSettingCollection> fSurvivalCompassLocationMaxDist;
extern SettingT<GameSettingCollection> fHUDCompassLocationMaxDist;

CompassLocationComparator::CompassLocationComparator(const BSScrapArray<BSPointerHandle<TESObjectREFR,
                                                     BSUntypedPointerHandle<21, 5> > > &arMarkers, const NiPoint3 &arPlayerLocation) :
                                                     rMarkers(arMarkers), PlayerLocation(arPlayerLocation) {}

CalculateCompassMarkersFunctor::CalculateCompassMarkersFunctor() : uiLocationUpdateIndex(0) {
}

void CalculateCompassMarkersFunctor::CalculateCompassAngle(BSPointerHandle<TESObjectREFR> ahCompassRef, MarkerIconTypes auiMarkerFrame,
    bool abShowFloatingQuestMarker, bool abHostile) {
    AutoMemContext tempMemContext(MC_UI_SYSTEM, false, __FILE__, __LINE__);
    if (HUDMarkerDataA.QSize() < 48) {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptargetRef(ahCompassRef);
        if (sptargetRef && sptargetRef != pPlayer)
            HUDMarkerDataA.Add(HUDMarkerData(*sptargetRef, auiMarkerFrame, abShowFloatingQuestMarker, abHostile));
    }
}

namespace HUDMarkerUtils {

float GetLocationMaxDistance() {
    if (pPlayer->GetDifficultyLevel() == DIFFICULTY_TRUE_SURVIVAL)
        return fSurvivalCompassLocationMaxDist.Float();
    return fHUDCompassLocationMaxDist.Float();
}

}  // namespace HUDMarkerUtils
