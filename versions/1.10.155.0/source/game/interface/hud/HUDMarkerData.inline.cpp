// The inline functions and templates of headers that the original's compiler wrote out for HUDMarkerData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) HUDMarkerData;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/interface/hud/hudmarkerdata.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#include "shared/extradata/mapmarkerdata.h"
#endif

#ifdef BETAVERSION
template MapMarkerData const & mustDerefHelper::mustDerefT<MapMarkerData>(MapMarkerData const *, char const *);
#endif
