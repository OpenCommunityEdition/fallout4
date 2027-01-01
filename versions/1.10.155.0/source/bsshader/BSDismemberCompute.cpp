#include "bsshader/bscomputeshader.h"

namespace BSDismemberCompute { extern BSComputeShader *pDismemberCS; }

namespace BSDismemberCompute {

void CompileShaders() {}

void ReloadShaders() {
    pDismemberCS->FreeComputeShaders();
}

void KillSDM() {
    pDismemberCS->FreeComputeShaders();
}

}  // namespace BSDismemberCompute
