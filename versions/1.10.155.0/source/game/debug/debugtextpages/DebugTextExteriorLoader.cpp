#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsthashmap.h"
#include "bsmenu/idebugtext.h"
#include "game/debug/debugtextpages/debugtextexteriorloader.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#include "shared/distantterrain/bgsterrainchunk.h"
#include "shared/tesforms/world/exteriorcellloader.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"

extern ExteriorCellLoader *pExteriorCellLoader;

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextExteriorLoader, "ExteriorLoader")

DebugTextExteriorLoader::DebugTextExteriorLoader(TESObjectREFR *) {
}
