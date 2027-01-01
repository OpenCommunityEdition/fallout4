#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathinglocation.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/fileio/tes.h"
#include "shared/pathfinding/pathing/pathingcell.h"
#include "shared/tesforms/world/bgsworldlocation.h"
#include "shared/tesforms/world/tesobjectcell.h"

extern TES *tes;

BGSWorldLocation BGSWorldLocation::INVALID;

BGSWorldLocation::BGSWorldLocation(const BSPathingLocation &arPathingLocation) : Point(arPathingLocation.GetLocation()) {
    if (&*arPathingLocation.GetCell())
        pSpace = static_cast<PathingCell *>(&*arPathingLocation.GetCell())->GetParentSpace();
    else
        pSpace = 0;
}

bool BGSWorldLocation::IsLocationLoaded() const {
    TESObjectCELL *pCell = GetCell();
    if (!pCell)
        return false;
    return tes->IsCellLoaded(pCell, false);
}

bool BGSWorldLocation::IsLocationAttached() const {
    TESObjectCELL *pCell = GetCell();
    if (!pCell)
        return false;
    return tes->IsCellLoaded(pCell, true);
}

bool BGSWorldLocation::CheckSpace(TESForm *apSpace) {
    if (!apSpace)
        return true;

    switch (apSpace->GetFormType()) {
    case WRLD_ID:
        return true;
    case CELL_ID:
        if (static_cast<TESObjectCELL *>(apSpace)->GetInterior())
            return true;
        break;
    }
    return false;
}
