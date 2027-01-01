#include "shared/formcomponents/tesform.h"
#include "shared/los/bgslosgenfile.h"
#include "shared/los/bgslosgenquad.h"
#include "shared/tesforms/world/tesobjectcell.h"

unsigned short BGSLOSGenQuad::ConvertBaseHeight(unsigned short ausBaseHeight) {
    return ausBaseHeight & ~0xF;
}

void BGSLOSGenQuad::Save(BGSLOSGenFile *apFile) const {
    apFile->Write(WorldCenter);
    apFile->Write(GridPoint);
    apFile->Write(usHeight);
    apFile->Write(usBaseHeight);
    apFile->Write(usQuadIndex);
    apFile->Write(usQuadGroupIndex);
    apFile->Write(usNextQuadIndex);
    apFile->Write(usPrevQuadIndex);
    apFile->Write(ucValidDirections);
    unsigned int uiFormID = pCell->GetFormID();
    apFile->Write(uiFormID);
    for (unsigned int i = 0; i < 9; ++i)
        apFile->Write(Directions[i]);
}

void BGSLOSGenQuad::Load(BGSLOSGenFile *apFile) {
    apFile->Read(WorldCenter);
    apFile->Read(GridPoint);
    apFile->Read(usHeight);
    apFile->Read(usBaseHeight);
    apFile->Read(usQuadIndex);
    apFile->Read(usQuadGroupIndex);
    apFile->Read(usNextQuadIndex);
    apFile->Read(usPrevQuadIndex);
    apFile->Read(ucValidDirections);
    unsigned int uiValue = 0;
    apFile->Read(uiValue);
    pCell = static_cast<TESObjectCELL *>(TESForm::GetFormByNumericID(uiValue));
    for (unsigned int i = 0; i < 9; ++i)
        apFile->Read(Directions[i]);
}

void BGSLOSGenQuadGroup::Save(BGSLOSGenFile *apFile) const {
    apFile->Write(usQuadGroupIndex);
    apFile->Write(usNextQuadGroupIndex);
    apFile->Write(usPrevQuadGroupIndex);
}

void BGSLOSGenQuadGroup::Load(BGSLOSGenFile *apFile) {
    apFile->Read(usQuadGroupIndex);
    apFile->Read(usNextQuadGroupIndex);
    apFile->Read(usPrevQuadGroupIndex);
}
