#include "bsmain/xinisetting.h"
#include "shared/tesforms/world/tesland.h"
#include "shared/tesforms/world/teslandtexture.h"
#include "shared/tesforms/world/tesobjectcell.h"

SettingT<INISettingCollection> bDisableLandTextureLoad("bDisableLandTextureLoad:Display", false);
SettingT<INISettingCollection> bCurrentCellOnly("bCurrentCellOnly:Landscape", false);

SettingT<INISettingCollection> TESObjectLAND::sDefaultLandDiffuseTexture("sDefaultLandDiffuseTexture:Landscape",
    "Ground\\CommonwealthDefault01_d.dds");

SettingT<INISettingCollection> TESObjectLAND::sDefaultLandNormalTexture("sDefaultLandNormalTexture:Landscape",
    "Ground\\CommonwealthDefault01_n.dds");

SettingT<INISettingCollection> TESObjectLAND::sDefaultLandSpecularTexture("sDefaultLandSpecularTexture:Landscape",
    "Ground\\CommonwealthDefault01_s.dds");

void TESObjectLAND::GetCellXY(int &arX, int &arY) const {
    if (pLoadedData) {
        arX = pLoadedData->iCellX;
        arY = pLoadedData->iCellY;
    } else if (pParentCell) {
        pParentCell->GetDataXandY(arX, arY);
    } else {
        arY = 0;
        arX = 0;
    }
}

int TESObjectLAND::GetCellX() const {
    if (pLoadedData)
        return pLoadedData->iCellX;
    if (pParentCell)
        return pParentCell->GetDataX();
    return 0;
}

int TESObjectLAND::GetCellY() const {
    if (pLoadedData)
        return pLoadedData->iCellY;
    if (pParentCell)
        return pParentCell->GetDataY();
    return 0;
}

void TESObjectLAND::AssignTexture(const COORD_DATA &aCoord, TESLandTexture *apTexture) {
    Data.iFlags |= 4;
}

TESLandTexture *TESObjectLAND::GetDefaultTexture(unsigned char acBlock) {
    if (acBlock < 4 &&pLoadedData)
        return pLoadedData->pDefQuadTexture[acBlock];
    return 0;
}

void TESObjectLAND::SetDefaultTexture(unsigned char acBlock, TESLandTexture *apTexture) {
    if (pLoadedData && acBlock < 4)
        pLoadedData->pDefQuadTexture[acBlock] = apTexture;
}

void TESObjectLAND::SetTexture(unsigned char acBlock, unsigned short asTexIndex, TESLandTexture *apTexture) {
    if (acBlock < 4 && asTexIndex < 12 &&pLoadedData)
        pLoadedData->pQuadTextureArray[acBlock][asTexIndex] = apTexture;
}

void TESObjectLAND::RemoveTextureFromArrays(unsigned char acBlock, unsigned short asRemoveIndex, bool abUpdatePercents) {
    RemoveTextureFromArrays(acBlock, asRemoveIndex, pLoadedData, abUpdatePercents);
}
