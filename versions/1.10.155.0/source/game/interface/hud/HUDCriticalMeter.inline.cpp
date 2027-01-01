// The inline functions and templates of headers that the original's compiler wrote out for HUDCriticalMeter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) Value; } }
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) HUDMeter;
class __declspec(dllexport) BSGFxObject;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/playercharacter.h"
#include "game/interface/hud/hudmeterbase.h"
#include "scaleform/gfx/gfx_player.h"

template void BSGFxObject::InvokeT<unsigned int, unsigned int>(char const *, unsigned int, unsigned int);
