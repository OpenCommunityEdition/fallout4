#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "game/ai/bgsactorevents.h"
#include "game/ai/playerregionstate.h"
#include "game/ai/playerregionstate.local.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/regions/tesregion.h"
#include "shared/regions/tesregiondatasound.h"
#include "shared/regions/tesregionpoint.h"

PlayerRegionState::PlayerRegionState(BSTEventSource<BGSActorCellEvent> *apSource) : pSource(apSource) {
    if (pSource)
        pSource->RegisterSink(this);
    TESDataHandler::QInstance().RegisterSink(this);
}

namespace {

RegionSetIntersectTester::RegionSetIntersectTester(const TESRegionPoint &arTestPoint) : rTestPoint(arTestPoint), bInsideARegion(false) {}

bool RegionSetIntersectTester::QInsideRegion() {
    return bInsideARegion;
}

}  // namespace

void PlayerRegionState::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(MyDataLock);
    apSaveGameBuffer->SaveFormID(MyData.pLastKnownWeatherRegion, 0);
    TESRegion *object = MyData.pLastKnownWeatherRegion;
    if (object)
        object = reinterpret_cast<TESRegion *>(object->GetCurrentWeather());
    apSaveGameBuffer->SaveFormID(object, 0);
}

void PlayerRegionState::GetRegionSoundsCopy(BSTArray<TESRegionSound *> &arOutSounds) {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(MyDataLock);
    MyData.RegionSoundsA.CopyTo(arOutSounds);
}
