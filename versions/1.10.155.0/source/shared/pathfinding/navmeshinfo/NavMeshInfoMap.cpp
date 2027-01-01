#include "bsmain/xinisetting.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesobjectcell.h"

namespace {

SettingT<INISettingCollection> bFixNavmeshInfosOnLoadSC("bFixNavmeshInfosOnLoad:Pathfinding", false);
SettingT<INISettingCollection> bUseTaskletsToRecomputeBoundsSC("bUseTaskletsToRecomputeBounds:Pathfinding", false);

unsigned int GetKeyForInteriorCell(TESObjectCELL *apInteriorCell) {
    return apInteriorCell->GetFormID();
}

}  // namespace
