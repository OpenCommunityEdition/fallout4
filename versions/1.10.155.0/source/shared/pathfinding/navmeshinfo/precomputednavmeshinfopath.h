#pragma once
#include "bspathfinding/bsprecomputednavmeshinfopath.h"

class PrecomputedNavmeshInfoPathMap : public BSPrecomputedNavmeshInfoPathMap {
public:
    PrecomputedNavmeshInfoPathMap();
    ~PrecomputedNavmeshInfoPathMap();
    void PrecomputePathsFromRoadMarkers();
private:
    void Kill();
};
