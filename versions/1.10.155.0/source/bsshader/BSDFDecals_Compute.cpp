#include "bsshader/bscomputeshader.h"

namespace BSDFDecals_Compute { extern BSComputeShader *pDFDecalCS; }

namespace BSDFDecals_Compute {

void CompileShaders() {}

void ReloadShaders() {
    pDFDecalCS->FreeComputeShaders();
}

void KillSDM() {
    pDFDecalCS->FreeComputeShaders();
}

}  // namespace BSDFDecals_Compute
