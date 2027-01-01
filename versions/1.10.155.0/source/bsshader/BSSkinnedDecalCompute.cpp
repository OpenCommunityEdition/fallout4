#include "bsshader/bscomputeshader.h"

namespace BSSkinnedDecalCompute { extern BSComputeShader *pSkinnedDecalCS; }

namespace BSSkinnedDecalCompute {

void CompileShaders() {}

void ReloadShaders() {
    pSkinnedDecalCS->FreeComputeShaders();
}

void KillSDM() {
    pSkinnedDecalCS->FreeComputeShaders();
}

}  // namespace BSSkinnedDecalCompute
