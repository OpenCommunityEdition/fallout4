#pragma once

class BSComputeShader;
class BSIStream;
namespace BSGraphics { struct ShaderMacro; }

class BSMeshCombinerComputeShader {
public:
    enum Macros : unsigned int {
        POSITION_AS32BITS,
        NORMAL_ATTRIBUTE,
        BINORMAL_ATTRIBUTE,
        COLOR_REMAP,
        COLOR_ATTRIBUTE,
        MACROS_COUNT,
        TOTAL_MACROS_COUNT,
    };
    enum IndexBufferCSMacros : unsigned int {
        DST_NOT_ALIGNED,
        SRC_NOT_ALIGNED,
        EVEN_NUMBER_OF_INDICES,
        IB_MACROS_COUNT,
        IB_TOTAL_MACROS_CONT,
    };
    static void InitSDM(BSIStream * apStream);
    static void ReloadShaders();
    static void KillSDM();
    static void ClearShaders();
    static unsigned int QThreadsExponentPerGroup() { return Threads2ExponentS; }
    static void SetThreadsPerGroup(unsigned int a2Exponent);
    static unsigned int QThreadsPerGroup() { return 1 << Threads2ExponentS; }
    static void PrepareMeshCombinerMacros(unsigned int aTechnique, BSGraphics::ShaderMacro * apMacros, unsigned int aMacroSize);
    static void PrepareVertexBufferCopyMacros(unsigned int aTechnique, BSGraphics::ShaderMacro * apMacros, unsigned int aMacroSize);
    static void PrepareIndexBufferCopyMacros(unsigned int aTechnique, BSGraphics::ShaderMacro * apMacros, unsigned int aMacroSize);
    static void PrepareMergeInstancedVertexBufferCopyMacros(unsigned int aTechnique, BSGraphics::ShaderMacro * apMacros, unsigned int aMacroSize);
    static unsigned int QMeshCombinerTechniqueNumber() { return 32; }
    static unsigned int QIndexBufferCSTechniqueNumber() { return 8; }
    static unsigned int QVertexBufferCopyCSTechniqueNumber() { return 2; }
    static unsigned int QMergeInstancedVertexBufferCopyCSTechniqueNumber() { return 2; }
private:
    static const char * GetMacroName(BSMeshCombinerComputeShader::Macros aMacro);
    static const char * GetIndexBufferCSMacroName(BSMeshCombinerComputeShader::IndexBufferCSMacros aMacro);
    static void CompileShaders();
    static void CompileMeshCombinerShader();
    static void CompileVertexBufferCopyShaders();
    static void CompileIndexBufferOffsetShaders();
    static void CompileMergeInstancedVertexBufferCopyShaders();
public:
    static BSComputeShader * pMeshCombinerCS;
    static BSComputeShader * pVertexBufferCopyCS;
    static BSComputeShader * pIndexBufferOffsetCS;
    static BSComputeShader * pMergeInstancedVertexBufferCopyCS;
private:
    static unsigned int Threads2ExponentS;
    static char ThreadsPerGroupDefinitionS[10];
    static unsigned int VertexBufferMacroCountS;
};
