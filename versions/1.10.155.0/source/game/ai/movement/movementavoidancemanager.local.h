#pragma once
#include "bspathfinding/imovementavoidancemanager.h"

class Actor;
template <class T, class U> class BSPointerHandle;
template <class T> class BSScrapArray;
template <int T, int U> class BSUntypedPointerHandle;

namespace {

struct CollectHighActorsAvoidanceData {
private:
    CollectHighActorsAvoidanceData(const CollectHighActorsAvoidanceData &);
public:
    CollectHighActorsAvoidanceData(BSScrapArray<IMovementAvoidanceManager::AvoidanceData> &);
    bool operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >);
private:
    CollectHighActorsAvoidanceData & operator=(const CollectHighActorsAvoidanceData &);
    BSScrapArray<IMovementAvoidanceManager::AvoidanceData> & rOutArray;  // 0x0
};

}  // namespace
