#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "shared/misc/refvisualization.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\misc\\RefVisualization.cpp"

void RefVisualizationController::CopyMembers(RefVisualizationController *pDest, NiCloningProcess &arCloneData) {
    AutoMemContext memContext(MC_GB_ANIMATION, true, BS_FILE, 73);
    NiTimeController::CopyMembers(pDest, arCloneData);
}
