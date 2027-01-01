#include "bscore/bstarrayalg.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bsnavmeshinfomap.h"
#include "shared/formcomponents/tesform.h"
#include "shared/pathfinding/navmeshinfo/navmeshinfomap.h"
#include "shared/tesforms/world/tesobjectcell.h"

namespace {

SettingT<INISettingCollection> bFixNavmeshInfosOnLoadSC("bFixNavmeshInfosOnLoad:Pathfinding", false);
SettingT<INISettingCollection> bUseTaskletsToRecomputeBoundsSC("bUseTaskletsToRecomputeBounds:Pathfinding", false);

unsigned int GetKeyForInteriorCell(TESObjectCELL *apInteriorCell) {
    return apInteriorCell->GetFormID();
}

}  // namespace

NavMeshInfoMap::NavMeshInfoMap() : bUpdateAll(false), bInit(false) {
    SetFormType(NAVI_ID);
}

void NavMeshInfoMap::OnNavmeshDeleted(unsigned int auiNavMeshID) {
    BSNavmeshInfo *pinfo = GetNavmeshInfo(auiNavMeshID);
    if (pinfo) {
        RemoveNavMeshInfo(auiNavMeshID);
        AddUnique(StaleNavmeshInfos, *reinterpret_cast<BSNavmeshInfo *const *>(&pinfo));
    }
}
