#include "bscore/bscrc32.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingnumericidvisitor.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/pathfinding/pathing/pathingdoor.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace {

BGSDefaultObject ExpensivePathingDoorDO_SC("ExpensivePathingDoor_DO", KYWD_ID, "Keyword that marks a door as expensive to path through");
SettingT<INISettingCollection> fExpensiveDoorCost("fExpensiveDoorCost:Pathfinding", 30000.0f);

}  // namespace

PathingDoor::PathingDoor() : DoorID(0) {
    ThisSideDoorLoc.SetUnused();
    OtherSideDoorLoc.SetUnused();
}

PathingDoor::~PathingDoor() {}

PathingDoor::PathingDoor(unsigned int aDoorID) : DoorID(aDoorID) {
    ThisSideDoorLoc.SetUnused();
    OtherSideDoorLoc.SetUnused();
}

unsigned int PathingDoor::GetClassType() {
    unsigned int icrc;
    BSCRC32::GenerateCRC(icrc, "PathingDoor", BSCRC32::FORCE_CASE_NONE, 0);
    return icrc;
}

unsigned int PathingDoor::GetType() const {
    unsigned int icrc;
    BSCRC32::GenerateCRC(icrc, "PathingDoor", BSCRC32::FORCE_CASE_NONE, 0);
    return icrc;
}

unsigned int PathingDoor::GetNumericID() const {
    return DoorID;
}

void PathingDoor::FixupNumericID(BSPathingNumericIDVisitor &arVisitor) {
    arVisitor.FixupNumericID(DoorID);
}
