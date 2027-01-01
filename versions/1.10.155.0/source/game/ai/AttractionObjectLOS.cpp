#include "bscore/bsspinlock.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/attractionobjectlos.local.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace AttractionObjectLOSUtils {

CacheEntry::CacheEntry(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahOwner,
                       BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget) : hOwner(ahOwner), hTarget(ahTarget),
                       bVisible(false), bQueued(false) {}

unsigned __int64 MakeKey(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahOwner,
                         BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget) {
    return static_cast<unsigned __int64>(ahTarget) << 32 | ahOwner;
}

}  // namespace AttractionObjectLOSUtils

namespace {

BSSpinLock AttractMapLock;

}  // namespace
