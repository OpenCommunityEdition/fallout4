#include "bsshader/bsrenderpass.h"
#include "bsshader/bsshader.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/shaders/bsdistanttreeshader.h"
#include "bsshader/shaders/bsdistanttreeshaderproperty.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

BSDistantTreeShaderProperty::~BSDistantTreeShaderProperty() {
    spTexture[0] = 0;
}

int BSDistantTreeShaderProperty::QShader() const {
    return 2;
}

bool BSDistantTreeShaderProperty::SetupGeometry(BSGeometry *apGeometry) {
    return true;
}

BSShaderProperty::RenderPassArray *BSDistantTreeShaderProperty::GetRenderPasses(BSGeometry *apGeometry, unsigned int auiValue,
                                                                                BSShaderAccumulator *apShaderAccumulator) {
    if (auiValue >= 13 && auiValue <= 17)
        return 0;
    if (auiValue >= 22 && auiValue <= 23)
        return GetSilhouetteRenderPass(apGeometry);
    if (!kRenderPassList.QHead())
        kRenderPassList.Add(BSDistantTreeShader::pInstance, this, apGeometry, 0, 0, 0, 0, 0, 0)->eAccumulationHint = 8;
    return &kRenderPassList;
}
