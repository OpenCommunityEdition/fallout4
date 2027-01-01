// The inline functions and templates of headers that the original's compiler wrote out for BGSSaveLoadInitialData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSSaveLoadInitialData;
class __declspec(dllexport) BGSLoadFormData;
#ifdef BETAVERSION
class __declspec(dllexport) BGSChangeFlags;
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
#include "bsshader/visibility/bsvisdb.h"
#include "game/savegame/bgssaveloadformidmap.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/bgssaveloadinitialdata.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#ifdef BETAVERSION
#include "game/savegame/bgschangeflags.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<BGSSaveLoadFormIDMap * (BGSSaveLoadGame::*)(), &BGSSaveLoadGame::GetWorldspaceFormIDMap>;
