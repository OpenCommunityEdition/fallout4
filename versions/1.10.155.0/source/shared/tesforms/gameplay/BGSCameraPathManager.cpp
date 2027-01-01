#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "shared/misc/niformarray.h"
#include "shared/tesforms/gameplay/bgscamerapath.h"
#include "shared/tesforms/gameplay/bgscamerapathmanager.h"

BGSCameraPathManager::BGSCameraPathManager() : pEvaluatingActionRef(0) {}

BGSCameraPathManager::~BGSCameraPathManager() {}

BGSCameraPath *BGSCameraPathManager::GetDefaultPath() {
    return pDefaultPath;
}

NiFormArray *BGSCameraPathManager::GetRootPathArray() {
    return &PathArray;
}
