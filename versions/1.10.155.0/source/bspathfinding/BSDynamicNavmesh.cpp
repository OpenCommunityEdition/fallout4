#include "bscore/bsthread.h"
#include "bspathfinding/bsdynamicnavmesh.h"

void DynamicNavmesh::Shutdown() {
    if (pBuildThread) {
        if (pBuildThread->QIsThreadActive()) {
            pBuildThread->Shutdown();
            pBuildThread->Close();
        }
        delete pBuildThread;
        pBuildThread = 0;
    }
}

void DynamicNavmesh::ForceUpdate() {
    bNeedsBuild = true;
    LastModificationTime = 0.0f;
    Update();
}

bool DynamicNavmesh::BuildThread::HasTask() const {
    return spBuildTask != 0;
}
