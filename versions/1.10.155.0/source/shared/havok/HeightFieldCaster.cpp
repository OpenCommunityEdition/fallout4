#include "shared/havok/heightfieldcaster.local.h"
#include "shared/tesforms/world/tesobjectcell.h"

float HeightFieldCaster::QCastLen() const {
    return fCastLen;
}

namespace HeightField {

void CreateHiResForWorldSpace() {}

void CreateForCell(TESObjectCELL *apCell) {}

unsigned int QHighResEdgeSize() {
    return 33;
}

}  // namespace HeightField
