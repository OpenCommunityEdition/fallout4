#include "bscore/bsthread.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathmanager.local.h"
#include "bspathfinding/ipathbuilder.h"

SettingT<INISettingCollection> bBackgroundPathing("bBackgroundPathing:Pathfinding", true);
SettingT<INISettingCollection> bDisableUnloadedPathsSC("bDisableUnloadedPaths:Pathfinding", false);
SettingT<INISettingCollection> iMaxQueuedPathingRequests("iMaxQueuedPathingRequests:Pathfinding", 50);
SettingT<INISettingCollection> fPathManagerDebugInfoWindowSC("fPathManagerDebugInfoWindow:Pathfinding", 1.0f);

void PathingTaskData::SetWaitingForRayCasts(bool abWait) {
    bWaitingForRayCasts = abWait;
}

void PathingTaskData::SetWaitingForHavokPath(bool abWait) {
    bWaitingForHavokPath = abWait;
}

bool PathingTaskData::QWaitingForHavok() const {
    return bWaitingForRayCasts || bWaitingForHavokPath;
}

IPathBuilder *PathingTaskData::QPathBuilder() const {
    return pPathBuilder;
}

bool PathManagerImpl::QIsServerThread(unsigned int aiThread) const {
    return aiThread == Server.GetThreadID();
}

void PathingTaskData::TaskYield() {
    bYielding = true;
}

bool PathManagerImpl::QPaused() {
    return eState == PATH_MANAGER_STATE_PAUSED;
}

bool PathManagerImpl::QIdle() {
    return eState == PATH_MANAGER_STATE_IDLE;
}

bool PathManagerImpl::QCancelPaths() const {
    return bCancelPaths;
}
