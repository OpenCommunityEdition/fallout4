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

void BGSCameraPathManager::RemoveLoadedPath(BGSCameraPath *apPath) {
    if (apPath)
        LoadedPathArray.Remove(apPath);
}

NiFormArray *BGSCameraPathManager::GetRootPathArray() {
    return &PathArray;
}
