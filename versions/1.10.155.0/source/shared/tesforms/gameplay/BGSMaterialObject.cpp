#include "bscore/bstarray.h"
#include "bsmain/bsmaterialobject.h"
#include "shared/tesforms/gameplay/bgsmaterialobject.h"

BGSMaterialObject::~BGSMaterialObject() {
    BGSMaterialObject::ClearData();
}

void BGSMaterialObject::EnsureLoaded() {
    if (PropertyA.QSize() == 0 && FileDataA.QSize() != 0)
        LoadPropertiesFromFileData();
}
