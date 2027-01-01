// The inline functions and templates of headers that the original's compiler wrote out for HUDComponentBase.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CountdownTimer;
class __declspec(dllexport) HUDModes;
class __declspec(dllexport) HUDComponentBase;
#ifdef BETAVERSION
namespace Scaleform { namespace GFx { class __declspec(dllexport) Value; } }
#endif

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/interface/countdowntimer.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudmodes.h"
#ifdef BETAVERSION
#include "scaleform/gfx/gfx_player.h"
#endif

