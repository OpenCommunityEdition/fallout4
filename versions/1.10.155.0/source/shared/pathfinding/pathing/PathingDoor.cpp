#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingnumericidvisitor.h"
#include "shared/pathfinding/pathing/pathingdoor.h"

namespace {

SettingT<INISettingCollection> fExpensiveDoorCost("fExpensiveDoorCost:Pathfinding", 30000.0f);

}  // namespace

PathingDoor::~PathingDoor() {}

unsigned int PathingDoor::GetNumericID() const {
    return DoorID;
}

void PathingDoor::FixupNumericID(BSPathingNumericIDVisitor &arVisitor) {
    arVisitor.FixupNumericID(DoorID);
}
