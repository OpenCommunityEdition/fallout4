#include "bscore/bsscraparray.h"
#include "bsmain/bspointerhandle.h"
#include "game/interface/hud/hudmarkerutils.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/tesforms/world/tesobjectrefr.h"

CompassLocationComparator::CompassLocationComparator(const BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > &arMarkers, const NiPoint3 &arPlayerLocation) : rMarkers(arMarkers), PlayerLocation(arPlayerLocation) {}
