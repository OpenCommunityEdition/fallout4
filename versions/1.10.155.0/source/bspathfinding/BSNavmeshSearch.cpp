#include "bsmain/xinisetting.h"
#include "bspathfinding/bsnavmeshsearch.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

SettingT<INISettingCollection> fMaxFitnessMultiplierSC("fMaxFitnessMultiplier:Pathfinding", 2.0f);

void BSNavmeshSearch::DrawSearch(int aiWhich, NiPointer<NiNode> &aspNode) {}
