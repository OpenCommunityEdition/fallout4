#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/bgssaveloadinitialdata.h"

extern BGSSaveLoadGame *pSaveLoadGame;

void CellInitialData::Initialize(ExteriorCellInitialDataChar *apExteriorCellInitialDataChar) {
    iCellX = apExteriorCellInitialDataChar->cCellX;
    iCellY = apExteriorCellInitialDataChar->cCellY;
    iDetachTime = apExteriorCellInitialDataChar->iDetachTime;
    iWorldSpaceID = pSaveLoadGame->GetWorldspaceFormIDMap()->GetFormID(apExteriorCellInitialDataChar->sWorldSpaceIDIndex);
}

void CellInitialData::Initialize(ExteriorCellInitialDataShort *apExteriorCellInitialDataChar) {
    iCellX = apExteriorCellInitialDataChar->sCellX;
    iCellY = apExteriorCellInitialDataChar->sCellY;
    iDetachTime = apExteriorCellInitialDataChar->iDetachTime;
    iWorldSpaceID = pSaveLoadGame->GetWorldspaceFormIDMap()->GetFormID(apExteriorCellInitialDataChar->sWorldSpaceIDIndex);
}

void CellInitialData::Initialize(InteriorCellInitialData *apExteriorCellInitialDataChar) {
    iCellX = 0;
    iCellY = 0;
    int iDetachTime2 = apExteriorCellInitialDataChar->iDetachTime;
    iWorldSpaceID = 0;
    iDetachTime = iDetachTime2;
}

unsigned int BGSSaveLoadInitialData::GetInitialDataTypeDataSize(INITIAL_DATA_TYPE aeType) {
    return iInitialDataTypeData[aeType].cSize;
}
