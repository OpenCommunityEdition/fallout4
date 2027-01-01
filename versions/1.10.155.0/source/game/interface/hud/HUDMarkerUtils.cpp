#include "bscore/bsscraparray.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "game/ai/playercharacter.h"
#include "game/interface/hud/hudmarkerutils.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalue.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern NiPointer<PlayerCharacter> pPlayer;
extern SettingT<GameSettingCollection> fSurvivalCompassLocationMaxDist;
extern SettingT<GameSettingCollection> fHUDCompassLocationMaxDist;

CompassLocationComparator::CompassLocationComparator(const BSScrapArray<BSPointerHandle<TESObjectREFR,
                                                     BSUntypedPointerHandle<21, 5> > > &arMarkers, const NiPoint3 &arPlayerLocation) :
                                                     rMarkers(arMarkers), PlayerLocation(arPlayerLocation) {}

namespace HUDMarkerUtils {

float GetLocationMaxDistance() {
    if (pPlayer->GetDifficultyLevel() == DIFFICULTY_TRUE_SURVIVAL)
        return fSurvivalCompassLocationMaxDist.Float();
    return fHUDCompassLocationMaxDist.Float();
}

}  // namespace HUDMarkerUtils
