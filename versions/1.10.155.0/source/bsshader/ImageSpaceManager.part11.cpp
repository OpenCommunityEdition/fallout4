#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <d3d11.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142801ec0
// BSShader::GetBonesVertexConstant   bsshader.h:257
namespace f4m_142801ed0 {
class BSImagespaceShaderVatsTargetDebug;

int BSShader_GetBonesVertexConstant(const BSImagespaceShaderVatsTargetDebug*)
{
    return 0;
}
}   // namespace f4m_142801ed0

// @f4 0x142801ed0
// BSGraphics::GetConstantGroup   bsgraphicsrenderer.inl:106
namespace f4m_142801ee0 {
// Per-thread graphics state block; .tls + 0xb20 (template VA 0x146a8cb20).
extern __declspec(thread) void* BSGraphics_pCurContext;

namespace BSGraphics {
class PixelShader;
struct ConstantGroup;
enum ConstantGroupLevel : int {
    kLow = 0,
    kMedium = 1,
    kHigh = 2
};
ConstantGroup& GetConstantGroup(PixelShader* apShader, ConstantGroupLevel aeLevel);
}

extern "C" BSGraphics::ConstantGroup& BSGraphics_Context_GetConstantBuffer(
    void* group, BSGraphics::PixelShader* shader, int level);

// src: PC_PDB_2019 0x142801ee0
BSGraphics::ConstantGroup& BSGraphics::GetConstantGroup(
    PixelShader* apShader, ConstantGroupLevel aeLevel)
{
    return BSGraphics_Context_GetConstantBuffer(BSGraphics_pCurContext, apShader, (int)aeLevel);
}
}   // namespace f4m_142801ee0
