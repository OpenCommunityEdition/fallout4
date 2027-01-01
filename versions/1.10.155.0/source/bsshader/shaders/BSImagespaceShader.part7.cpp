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

// @f4 0x1428c9010
// BSImagespaceShader::`scalar deleting destructor'
namespace f4m_1428c9020 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShader_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1428c9020

// @f4 0x142b4fc70
// `dynamic initializer for 'BSImagespaceShader::DefaultParam''   bsimagespaceshader.cpp:31
namespace f4m_142b4fc80 {
struct GlobalObject;
extern GlobalObject BSImagespaceShader_DefaultParam;
void ImageSpaceShaderParam_ctor(GlobalObject* object);
void destroy_DefaultParam();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_DefaultParam()
{
    ImageSpaceShaderParam_ctor(&BSImagespaceShader_DefaultParam);
    return atexit_f(destroy_DefaultParam);
}
}   // namespace f4m_142b4fc80

// @f4 0x142c0b870
// `dynamic atexit destructor for 'BSImagespaceShader::DefaultParam''
namespace f4m_142c0b880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSImagespaceShader_DefaultParam;
void ImageSpaceShaderParam_dtor(void *object);

void destroy_DefaultParam() { ImageSpaceShaderParam_dtor(&BSImagespaceShader_DefaultParam); }
}   // namespace f4m_142c0b880
