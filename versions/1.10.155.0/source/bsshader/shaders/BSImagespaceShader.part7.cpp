#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x1428c8ffc
// ??_EBSImagespaceShader@@WBBI@EAAPEAXI@Z
namespace f4m_1428c900c {
// src: RTTI BSReloadShaderI and BSShader
class BSReloadShaderI
{
public:
    virtual void ReloadShaders(bool reload) = 0;
};

// src: reasoned from the shader stages and the size of the BSShader base
template <class Shader>
struct ShaderTable
{
    size_t hashPolicy;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* sentinel;
    void* allocator;
    Shader** entries;
};

namespace BSGraphics
{
    class VertexShader;
    class PixelShader;
    class HullShader;
    class DomainShader;
    class ComputeShader;
}

class BSShader : public NiRefObject, public BSReloadShaderI
{
public:
    virtual ~BSShader();
    virtual void ReloadShaders(bool reload);

    unsigned int shaderType;
    const char* shaderName;
    ShaderTable<BSGraphics::VertexShader> vertexShaders;
    ShaderTable<BSGraphics::PixelShader> pixelShaders;
    ShaderTable<BSGraphics::HullShader> hullShaders;
    ShaderTable<BSGraphics::DomainShader> domainShaders;
    ShaderTable<BSGraphics::ComputeShader> computeShaders;
};

static_assert(sizeof(BSShader) == 0x118, "ImageSpaceEffect base offset");

// src: RTTI ImageSpaceEffect
class ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffect();
};

// src: RTTI BSImagespaceShader
// src: PC_PDB_2019 0x1428c8290
// The ImageSpaceEffect destructor entry forwards to the complete shader.
class BSImagespaceShader : public BSShader, public ImageSpaceEffect
{
public:
    virtual ~BSImagespaceShader();
};

// src: RTTI BSImagespaceShader, ImageSpaceEffect destructor entry
// Only the base adjustment is modeled here. The bases own their cleanup.
BSImagespaceShader::~BSImagespaceShader()
{
}
}   // namespace f4m_1428c900c
