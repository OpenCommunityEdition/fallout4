#include "bscore/bsassert.h"
#include "bscore/win32/bsstring_win32.h"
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

const char *BSMeshCombinerComputeShader::GetMacroName(Macros aMacro) {
    static const char *pMacroNames[] = {"POSITION_AS32BITS", "NORMAL_ATTRIBUTE", "BINORMAL_ATTRIBUTE", "COLOR_REMAP", "COLOR_ATTRIBUTE"};
    return pMacroNames[aMacro];
}

const char *BSMeshCombinerComputeShader::GetIndexBufferCSMacroName(IndexBufferCSMacros aMacro) {
    static const char *pMacroNames[] = {"DST_NOT_ALIGNED", "SRC_NOT_ALIGNED", "EVEN_NUMBER_OF_INDICES"};
    return pMacroNames[aMacro];
}

void BSMeshCombinerComputeShader::PrepareVertexBufferCopyMacros(unsigned int aTechnique, BSGraphics::ShaderMacro *apMacros,
                                                                unsigned int aMacroSize) {
    BSASSERT(258, aTechnique < 2, "aTechnique<2");
    PrepareMeshCombinerMacros(aTechnique, apMacros, aMacroSize);
}

void BSMeshCombinerComputeShader::PrepareMergeInstancedVertexBufferCopyMacros(unsigned int aTechnique,
    BSGraphics::ShaderMacro *apMacros, unsigned int aMacroSize) {
    apMacros->Name = "GROUP_DIM_X";
    unsigned int threadsPerGroup = Threads2ExponentS;
    unsigned int uiValue = 1 << threadsPerGroup;
    char *buffer = ThreadsPerGroupDefinitionS;
    BSsprintf(buffer, 10, "%u", uiValue);
    apMacros->Definition = buffer;
    if (aTechnique) {
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
    } else {
        apMacros[1].Name = "ADD_COLOR_ATTRIBUTE";
        apMacros[1].Definition = "";
    }
    apMacros[2].Name = 0;
    apMacros[2].Definition = 0;
}
