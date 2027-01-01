#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bshavok/bspistoncontroller.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/niobject.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

BSPistonController::BSPistonController() : NiCollisionObject(0), pUpperMountTarget(0), pUpperMountPoint(0), fShaftLength(0.0f),
                                       fPistonLength(0.0f), bEnabled(true) {}

NiObject *BSPistonController::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext memContext(MC_GB_ANIMATION, true, __FILE__, __LINE__);
    BSPistonController *pPistonController = new BSPistonController;
    CopyMembers(pPistonController, arCloneData);
    return pPistonController;
}
