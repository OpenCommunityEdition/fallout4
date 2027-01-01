#include "bscore/bsassert.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "bsshader/bsmeshcombinercomputeshader.h"

#undef BS_FILE
#define BS_FILE "BSMeshCombinerComputeShader.cpp"

void BSMeshCombinerComputeShader::CompileShaders() {}

void BSMeshCombinerComputeShader::CompileMeshCombinerShader() {}

void BSMeshCombinerComputeShader::CompileVertexBufferCopyShaders() {}

void BSMeshCombinerComputeShader::CompileIndexBufferOffsetShaders() {}

void BSMeshCombinerComputeShader::CompileMergeInstancedVertexBufferCopyShaders() {}

void BSMeshCombinerComputeShader::SetThreadsPerGroup(unsigned int a2Exponent) {
    Threads2ExponentS = a2Exponent;
    ClearShaders();
}

void BSMeshCombinerComputeShader::ReloadShaders() {
    ClearShaders();
}

void BSMeshCombinerComputeShader::KillSDM() {
    ClearShaders();
}

void BSMeshCombinerComputeShader::PrepareVertexBufferCopyMacros(unsigned int aTechnique, BSGraphics::ShaderMacro *apMacros,
                                                                unsigned int aMacroSize) {
    BSASSERT(258, aTechnique < 2, "aTechnique<2");
    PrepareMeshCombinerMacros(aTechnique, apMacros, aMacroSize);
}
