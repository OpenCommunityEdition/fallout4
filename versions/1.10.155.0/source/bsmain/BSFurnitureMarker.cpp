#include "bscore/bstarray.h"
#include "bsmain/bsfurnituremarker.h"

void BSFurnitureMarkerNode::AddMarker(const BSFurnitureMarker &aMarker) {
    MarkersA.Add(aMarker);
}

const BSFurnitureMarker &BSFurnitureMarkerNode::GetMarker(unsigned int auiMarker) const {
    return MarkersA[auiMarker];
}
