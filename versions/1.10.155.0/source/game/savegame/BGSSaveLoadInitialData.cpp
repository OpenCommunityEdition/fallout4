#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/bgssaveloadinitialdata.h"
#include "game/savegame/buffers/bgsunloadedformbuffer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/globalfunc.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"

extern BGSSaveLoadGame *pSaveLoadGame;

namespace {

TESForm *GetSaveLocationFormForRef(TESObjectREFR *apRef) {
    if (apRef) {
        TESWorldSpace *worldSpace = apRef->GetWorldSpace();
        TESObjectCELL *pparentcell = apRef->GetParentCell();
        if (worldSpace) {
            if (!pparentcell)
                return worldSpace;
            if (!pparentcell->IsSkyCell())
                return worldSpace;
        }
        return pparentcell;
    }
    return 0;
}

}  // namespace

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

bool ReferenceInitialData::GetOriginalLocationCellAndWorld(TESObjectCELL *&arpCell, TESWorldSpace *&arpWorld) {
    unsigned int uikey = iOriginalLocationID;
    TESForm *plocation = TESForm::GetFormByNumericID(uikey);
    bool bresult = GetLocationCellOrWorld(plocation, arpCell, arpWorld);
    TESWorldSpace *pWorldSpace = arpWorld;
    if (pWorldSpace) {
        short iValue = iOriginalCellX;
        unsigned short uiValue = iOriginalCellY;
        unsigned int uiOtherValue = TESWorldSpace::GetKeyForCellCoord(iValue, uiValue);
        TESObjectCELL *result = pWorldSpace->GetCellFromKey(uiOtherValue);
        arpCell = result;
    }
    return bresult;
}

unsigned int BGSSaveLoadInitialData::GetInitialDataTypeDataSize(INITIAL_DATA_TYPE aeType) {
    return iInitialDataTypeData[aeType].cSize;
}

unsigned int BGSSaveLoadInitialData::LoadInitialDataStruct(const BGSUnloadedFormBuffer &arUnloadedFormBuffer, INITIAL_DATA_TYPE aeType,
    void *apInitialDataBuffer) {
    char pbuffer[128];
    if (!aeType)
        return 0;
    arUnloadedFormBuffer.CopyData(pbuffer, GetInitialDataTypeSize(aeType));
    return static_cast<unsigned __int64>(LoadInitialDataStruct(pbuffer, aeType, apInitialDataBuffer));
}
