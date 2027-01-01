#include "bsmain/xinisetting.h"
#include "shared/tesforms/world/exteriorcellloader.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesworldspace.h"

SettingT<INISettingCollection> bBackgroundCellLoads("bBackgroundCellLoads:BackgroundLoad", true);

CELL_LOAD_DATA::CELL_LOAD_DATA(int aiX, int aiY, TESWorldSpace *apWorld, bool abFull3D, bool abPreload) : pWorld(apWorld), pCell(0), iX(aiX), iY(aiY), uiState(0), bFull3D(abFull3D), bInterior(false), bPreload(abPreload) {}

CELL_LOAD_DATA::CELL_LOAD_DATA(TESObjectCELL *apInterior, bool abFull3D) : pWorld(0), pCell(apInterior), iX(0), iY(0), uiState(0), bFull3D(abFull3D), bInterior(true), bPreload(false) {}
