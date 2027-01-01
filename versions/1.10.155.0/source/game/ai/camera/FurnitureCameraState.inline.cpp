// The inline functions and templates of headers that the original's compiler wrote out for FurnitureCameraState.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PlayerCamera;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoreutils.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/camera/playercamera.h"
#include "shared/camera/tescamera.h"

template PlayerCamera * BSBetaDyncast<PlayerCamera *, TESCamera *>(TESCamera *);
