#include "bsgraphics/bsgraphicstypes.h"
#include "bsshader/bsmeshcombinercomputeshader.h"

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
    PrepareMeshCombinerMacros(aTechnique, apMacros, aMacroSize);
}
