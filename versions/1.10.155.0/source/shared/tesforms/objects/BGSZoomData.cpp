#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/bgszoomdata.h"

BGSZoomData::Data::Data(const BGSZoomData::Data &arCopy) : fFOVMult(arCopy.fFOVMult), uiOverlay(arCopy.uiOverlay),
                        uiISModFormID(arCopy.uiISModFormID), CameraOffset(arCopy.CameraOffset) {}

BGSZoomData::Data &BGSZoomData::Data::operator=(const BGSZoomData::Data &arCopy) {
    fFOVMult = arCopy.fFOVMult;
    uiOverlay = arCopy.uiOverlay;
    uiISModFormID = arCopy.uiISModFormID;
    CameraOffset = arCopy.CameraOffset;
    return *this;
}

BGSZoomData::Data::~Data() {}

void BGSZoomData::InitializeData() {
    ClearData();
}

void BGSZoomData::Copy(TESForm *apCopy) {
    if (apCopy) {
        ZoomData = static_cast<BGSZoomData *>(apCopy)->ZoomData;
        pISMod = static_cast<BGSZoomData *>(apCopy)->pISMod;
        CopyAllComponents(apCopy);
    }
}
