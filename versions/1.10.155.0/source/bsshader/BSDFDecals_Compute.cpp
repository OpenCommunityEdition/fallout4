#include "bscore/memorymanager.h"
#include "bsmain/bsiostream.h"
#include "bsshader/bscomputeshader.h"

namespace BSDFDecals_Compute { extern BSComputeShader *pDFDecalCS; }

namespace BSDFDecals_Compute {

void CompileShaders() {}

void ReloadShaders() {
    pDFDecalCS->FreeComputeShaders();
}

void InitSDM(BSIStream *apStream) {
    BSComputeShader *pComputeShader = new BSComputeShader("DFDecalsCS");
    pDFDecalCS = pComputeShader;
    pComputeShader->LoadTechniquesFromStream(apStream);
}

void KillSDM() {
    pDFDecalCS->FreeComputeShaders();
}

}  // namespace BSDFDecals_Compute
