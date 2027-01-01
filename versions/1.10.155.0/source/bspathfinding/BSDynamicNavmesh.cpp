#include "bspathfinding/bsdynamicnavmesh.h"

bool DynamicNavmesh::BuildThread::HasTask() const {
    return spBuildTask != 0;
}
