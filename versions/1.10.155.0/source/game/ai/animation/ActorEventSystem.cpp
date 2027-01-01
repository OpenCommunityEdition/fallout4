#include "bsanimation/bsresponse.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/animation/actoreventsystem.h"
#include "game/ai/animation/actoreventsystem.local.h"

namespace {

const BSFixedString ResponseDefinitionRootDirSC("Meshes/Responses/");

MapResponseLookup::MapResponseLookup(BSTHashMap<BSFixedString,
                                     BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>,
                                     BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> &arMapToInitialize) :
                                     rMapToInitialize(arMapToInitialize) {}

}  // namespace
