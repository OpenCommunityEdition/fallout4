#include "bsmain/bsproceduralgeometry.h"
#include "bsmain/bsprocedurallightningcontroller.h"
#include "bsmain/bsprocedurallightningcontroller.local.h"
#include "gamebryo/corelibs/nimain/nishadeproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

const BSProceduralGeometry::Lightning::Instance &BSProceduralLightningTasklet::QInstance() const {
    return LightningInstance;
}

bool BSProceduralLightningTasklet::QComplete() const {
    return bComplete;
}

void BSProceduralLightningController::SetShaderProperty(const NiPointer<NiShadeProperty> &aspProperty) {
    spShaderProperty = aspProperty;
}
