#include "bsshader/imagespacedata.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesimagespace.h"

TESImageSpace::~TESImageSpace() {
    spLutTexture = 0;
    TESForm::ClearData();
}

void TESImageSpace::InitializeData() {
    Data.fHDRDataA[0] = 3.0f;
    Data.fHDRDataA[1] = 7.0f;
    Data.fHDRDataA[2] = 0.6f;
    Data.fHDRDataA[3] = 0.5f;
    Data.fHDRDataA[4] = 0.15f;
    Data.fTintDataA[1] = 0.0f;
    Data.fTintDataA[2] = 0.0f;
    Data.fTintDataA[3] = 0.0f;
    Data.fDOFDataA[0] = 0.0f;
    Data.fDOFDataA[1] = 0.0f;
    Data.fDOFDataA[2] = 0.0f;
    Data.fDOFDataA[4] = 0.0f;
    Data.fDOFDataA[5] = 0.0f;
    Data.fHDRDataA[5] = 0.15f;
    Data.fHDRDataA[7] = 1.5f;
    Data.fHDRDataA[6] = 1.8f;
    Data.fHDRDataA[8] = 3.0f;
    Data.fCinematicDataA[0] = 0.9f;
    Data.fCinematicDataA[1] = 1.5f;
    Data.fCinematicDataA[2] = 1.1f;
    Data.fTintDataA[0] = 0.0f;
}

void TESImageSpace::MakeDefaultInterior() {
    Data.fHDRDataA[0] = 3.0f;
    Data.fHDRDataA[1] = 7.0f;
    Data.fHDRDataA[2] = 0.6f;
    Data.fHDRDataA[3] = 0.5f;
    Data.fHDRDataA[4] = 0.15f;
    Data.fTintDataA[1] = 0.0f;
    Data.fTintDataA[2] = 0.0f;
    Data.fTintDataA[3] = 0.0f;
    Data.fDOFDataA[0] = 0.0f;
    Data.fDOFDataA[1] = 0.0f;
    Data.fDOFDataA[2] = 0.0f;
    Data.fDOFDataA[4] = 0.0f;
    Data.fDOFDataA[5] = 0.0f;
    Data.fHDRDataA[5] = 0.15f;
    Data.fHDRDataA[7] = 1.5f;
    Data.fHDRDataA[6] = 1.8f;
    Data.fHDRDataA[8] = 3.0f;
    Data.fCinematicDataA[0] = 0.9f;
    Data.fCinematicDataA[1] = 1.5f;
    Data.fCinematicDataA[2] = 1.1f;
    Data.fTintDataA[0] = 0.0f;
}

void TESImageSpace::MakeDefaultExterior() {
    Data.fHDRDataA[0] = 3.0f;
    Data.fHDRDataA[1] = 7.0f;
    Data.fHDRDataA[2] = 0.6f;
    Data.fHDRDataA[3] = 0.5f;
    Data.fHDRDataA[4] = 0.15f;
    Data.fTintDataA[1] = 0.0f;
    Data.fTintDataA[2] = 0.0f;
    Data.fTintDataA[3] = 0.0f;
    Data.fDOFDataA[0] = 0.0f;
    Data.fDOFDataA[1] = 0.0f;
    Data.fDOFDataA[2] = 0.0f;
    Data.fDOFDataA[4] = 0.0f;
    Data.fDOFDataA[5] = 0.0f;
    Data.fHDRDataA[5] = 0.15f;
    Data.fHDRDataA[7] = 1.5f;
    Data.fHDRDataA[6] = 1.8f;
    Data.fHDRDataA[8] = 3.0f;
    Data.fCinematicDataA[0] = 0.9f;
    Data.fCinematicDataA[1] = 1.5f;
    Data.fCinematicDataA[2] = 1.1f;
    Data.fTintDataA[0] = 0.0f;
}
