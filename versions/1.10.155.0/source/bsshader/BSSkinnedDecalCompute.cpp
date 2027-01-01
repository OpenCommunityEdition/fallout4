#include "bscore/memorymanager.h"
#include "bsmain/bsiostream.h"
#include "bsshader/bscomputeshader.h"

namespace BSSkinnedDecalCompute { extern BSComputeShader *pSkinnedDecalCS; }

namespace BSSkinnedDecalCompute {

void CompileShaders() {}

void ReloadShaders() {
    pSkinnedDecalCS->FreeComputeShaders();
}

void InitSDM(BSIStream *apStream) {
    BSComputeShader *pComputeShader = new BSComputeShader("SkinnedDecalCS");
    pSkinnedDecalCS = pComputeShader;
    pComputeShader->LoadTechniquesFromStream(apStream);
}

void KillSDM() {
    pSkinnedDecalCS->FreeComputeShaders();
}

}  // namespace BSSkinnedDecalCompute
