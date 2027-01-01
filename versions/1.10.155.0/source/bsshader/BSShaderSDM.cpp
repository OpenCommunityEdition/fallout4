#include "bsshader/bsfadenode.h"
#include "bsshader/bsrenderpass.h"
#include "bsshader/bsshadermaterial.h"
#include "bsshader/bsshaderutil.h"
#include "bsshader/shaders/bsdfprepassshader.h"
#include "bsshader/shaders/bseffectshadermaterial.h"
#include "bsshader/shaders/bslightingshadermaterial.h"

extern bool bShaderInitialized;
namespace BSMaterialDB { void KillSDM(); }
namespace BSPrecomputedVisibility { void KillSDM(); }
namespace BSDFCompositeShaderEnvmapAccumulator { void Kill(); }

namespace BSShaderSDM {

void KillSDM() {
    if (bShaderInitialized) {
        BSMaterialDB::KillSDM();
        BSPrecomputedVisibility::KillSDM();
        BSDFCompositeShaderEnvmapAccumulator::Kill();
        BSFadeNode::KillSDM();
        BSShaderUtil::KillSDM();
        BSRenderPass::KillSDM();
        bShaderInitialized = false;
        BSShaderMaterial::DestroyDefault();
        BSEffectShaderMaterial::DestroyDefault();
        BSLightingShaderMaterial::DestroyDefault();
        BSDFPrePassShader::KillSDM();
    }
}

}  // namespace BSShaderSDM
