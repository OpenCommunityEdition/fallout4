#include "bscore/memorymanager.h"
#include "bsmain/bsiostream.h"
#include "bsshader/bscomputeshader.h"

namespace BSDismemberCompute { extern BSComputeShader *pDismemberCS; }

namespace BSDismemberCompute {

void CompileShaders() {}

void ReloadShaders() {
    pDismemberCS->FreeComputeShaders();
}

void InitSDM(BSIStream *apStream) {
    BSComputeShader *pComputeShader = new BSComputeShader("DismemberCS");
    pDismemberCS = pComputeShader;
    pComputeShader->LoadTechniquesFromStream(apStream);
}

void KillSDM() {
    pDismemberCS->FreeComputeShaders();
}

}  // namespace BSDismemberCompute
