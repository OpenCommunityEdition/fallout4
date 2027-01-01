#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bspathfinding/bspathmanager.h"

namespace {

struct CollectPendingRequests : public BSPathManager::IPendingRequestVisitor {
private:
    CollectPendingRequests(const CollectPendingRequests &);
public:
    CollectPendingRequests(BSScrapArray<BSPathManager::PathBuiltDebugStruct> &arOutPathInfo, unsigned int *apuiCounts);
    virtual BSContainer::ForEachResult operator()(const BSPathManager::PathBuiltDebugStruct &arPathInfo);
private:
    CollectPendingRequests &operator=(const CollectPendingRequests &);
    BSScrapArray<BSPathManager::PathBuiltDebugStruct> &rOutPathInfo;
    unsigned int *puiCounts;
};

}  // namespace
