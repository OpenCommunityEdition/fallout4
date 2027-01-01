// The inline functions and templates of headers that the original's compiler wrote out for FirstPersonState.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) FirstPersonState;
class __declspec(dllexport) PlayerCamera;
class __declspec(dllexport) PlayerControls;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/aiprocess.h"
#include "game/ai/camera/firstpersonstate.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/movement/playercontrols.h"
#include "shared/misc/lipsynchanimdb.h"

