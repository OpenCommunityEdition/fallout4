// The inline functions and templates of headers that the original's compiler wrote out for WorldCameraMode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSTimer;
class __declspec(dllexport) BGSTerrainManager;
class __declspec(dllexport) BSShaderManager;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) BSPortalGraphEntry;
class __declspec(dllexport) BSSegmentedTriShape;

#include "bscore/bscoretypes.h"
#include "bscore/bstimer.h"
#include "bsmain/bsportalgraph.h"
#include "bsshader/bsshadermanager.h"
#include "game/ai/camera/worldcameramode.local.h"
#include "gamebryo/corelibs/nimain/bssegmentedtrishape.h"
#include "shared/distantterrain/bgsterrainmanager.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/gridcell.h"
#include "shared/tesforms/world/tesobjectcell.h"

template BSContainer::ForEachResult GridCellArray::ForEachAttachedCell<CullCellNodeFunctor>(CullCellNodeFunctor const &, TESObjectCELL *);
template BSContainer::ForEachResult TES::ForEachLoadedCell<CullCellNodeFunctor>(CullCellNodeFunctor const &, TESObjectCELL *) const;
