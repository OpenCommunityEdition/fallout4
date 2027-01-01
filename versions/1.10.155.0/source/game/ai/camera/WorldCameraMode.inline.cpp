// The inline functions and templates of headers that the original's compiler wrote out for WorldCameraMode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSTimer;
class __declspec(dllexport) BGSTerrainManager;
class __declspec(dllexport) BSShaderManager;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) TESWaterSystem;
class __declspec(dllexport) BSPortalGraphEntry;
class __declspec(dllexport) PlayerRegionState;
class __declspec(dllexport) BSSegmentedTriShape;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstimer.h"
#include "bsdevices/xprefsettings.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsportalgraph.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/camera/worldcameramode.local.h"
#include "game/ai/playerregionstate.h"
#include "gamebryo/corelibs/nimain/bssegmentedtrishape.h"
#include "shared/distantterrain/bgsdistantobjectblock.h"
#include "shared/distantterrain/bgsdistanttreeblock.h"
#include "shared/distantterrain/bgsterrainchunk.h"
#include "shared/distantterrain/bgsterrainmanager.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/gridcell.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/water/teswater.h"

template BSContainer::ForEachResult GridCellArray::ForEachAttachedCell<CullCellNodeFunctor>(CullCellNodeFunctor const &, TESObjectCELL *);
template BSContainer::ForEachResult TES::ForEachLoadedCell<CullCellNodeFunctor>(CullCellNodeFunctor const &, TESObjectCELL *) const;
