#include "bssystem/bsfixedstring.h"
#include "shared/distantterrain/bgsterrainutils.h"

namespace { extern BSFixedString ToggleRefExtraName; }

BGSTerrainSettings::BGSTerrainSettings() : bHasLOD(false), sMinX(0), sMinY(0), uiDimension(0), uiMinLevelWithData(0), uiMaxLevelWithData(0) {}

BGSTerrainSettings::BGSTerrainSettings(const BGSTerrainSettings &arRhs) : bHasLOD(arRhs.bHasLOD), sMinX(arRhs.sMinX), sMinY(arRhs.sMinY), uiDimension(arRhs.uiDimension), uiMinLevelWithData(arRhs.uiMinLevelWithData), uiMaxLevelWithData(arRhs.uiMaxLevelWithData) {}

const BGSTerrainSettings &BGSTerrainSettings::operator=(const BGSTerrainSettings &arRhs) {
    bHasLOD = arRhs.bHasLOD;
    sMinX = arRhs.sMinX;
    sMinY = arRhs.sMinY;
    uiDimension = arRhs.uiDimension;
    uiMinLevelWithData = arRhs.uiMinLevelWithData;
    uiMaxLevelWithData = arRhs.uiMaxLevelWithData;
    return *this;
}

BSFixedString &BGSTerrainUtils::QToggleRefExtraName() {
    return ToggleRefExtraName;
}
