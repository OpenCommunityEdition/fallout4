#include "shared/pathfinding/navmeshinfo/precomputednavmeshinfopath.h"

PrecomputedNavmeshInfoPathMap::PrecomputedNavmeshInfoPathMap() {}

PrecomputedNavmeshInfoPathMap::~PrecomputedNavmeshInfoPathMap() {
    ClearPrecomputedPaths();
}

void PrecomputedNavmeshInfoPathMap::Kill() {
    ClearPrecomputedPaths();
}
