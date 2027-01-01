#include "bscore/bscrc32.h"
#include "bshavok/bhkworld.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathingnumericidvisitor.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/pathing/pathingcell.h"
#include "shared/pathfinding/pathing/pathingcellinfo.h"
#include "shared/tesforms/world/tesobjectcell.h"

PathingCell::PathingCell() {}

PathingCell::PathingCell(const PathingCellInfo &arInfo) : Info(arInfo) {}

PathingCell::~PathingCell() {}

unsigned int PathingCell::GetClassType() {
    static unsigned int icrc = 0;
    if (!icrc)
        BSCRC32::GenerateCRC(icrc, "PathingCell", BSCRC32::FORCE_CASE_NONE, 0);
    return icrc;
}

unsigned int PathingCell::GetType() const {
    static unsigned int icrc = 0;
    if (!icrc)
        BSCRC32::GenerateCRC(icrc, "PathingCell", BSCRC32::FORCE_CASE_NONE, 0);
    return icrc;
}

bool PathingCell::IsEqual(const BSTSmartPointer<BSPathingCell> &arspCell) const {
    static unsigned int icrc = 0;
    BSPathingCell *pPathingCell = arspCell.GetPtr();
    if (pPathingCell != this) {
        if (pPathingCell) {
            unsigned int type = icrc;
            if (!type) {
                BSCRC32::GenerateCRC(icrc, "PathingCell", BSCRC32::FORCE_CASE_NONE, 0);
                type = icrc;
            }
            if (pPathingCell->GetType() != type
                || static_cast<PathingCell *>(arspCell.GetPtr())->Info.QWorldSpaceID() != Info.QWorldSpaceID()
                || static_cast<PathingCell *>(arspCell.GetPtr())->Info.QCellID() != Info.QCellID())
                return false;
        } else {
            return false;
        }
    }
    return true;
}

bhkWorld *PathingCell::GetBhkWorld() const {
    TESObjectCELL *pCell = GetCell();
    if (pCell)
        return pCell->GetbhkWorld();
    return 0;
}

bool PathingCell::QValid() const {
    return Info.QWorldSpaceID() != 0 || Info.QCellID() != 0;
}

bool PathingCell::QAttached() const {
    TESObjectCELL *pcell = GetCell();
    TESObjectCELL *pObjectCELL = pcell;
    if (pObjectCELL) {
        if (pObjectCELL->GetAttached())
            return true;
    }
    return false;
}

void PathingCell::FixupNumericID(BSPathingNumericIDVisitor &arVisitor) {
    unsigned int id = Info.QWorldSpaceID();
    if (id) {
        arVisitor.FixupNumericID(id);
        Info.SetWorldSpaceID(id);
    } else {
        id = Info.QCellID();
        arVisitor.FixupNumericID(id);
        Info.SetCellID(id);
    }
}
