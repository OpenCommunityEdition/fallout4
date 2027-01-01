#include "bscore/bstarray.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"

bool BSGFxShaderFXTarget::ShouldUseChildQuads() const {
    return ShaderFXObjectsA.QSize() != 0;
}
