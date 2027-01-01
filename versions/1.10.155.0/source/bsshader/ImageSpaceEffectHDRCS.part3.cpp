#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x1428d37c0
// ImageSpaceEffectHDRCS::~ImageSpaceEffectHDRCS   imagespaceeffecthdrcs.cpp:45
namespace f4m_1428d37d0 {
// Gamebryo NiTArray (src: Gamebryo SDK layout): sizes are 16-bit.
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    void SetAt(uint32_t index, const T& element)
    {
        if (index >= size)
        {
            size = (uint16_t)(index + 1);
            if (element != T(0))
                ++usedSize;
        }
        else if (element != T(0))
        {
            if (base[index] == T(0))
                ++usedSize;
        }
        else if (base[index] != T(0))
        {
            --usedSize;
        }
        base[index] = element;
    }

    T* base;            // 0x08
    uint16_t maxSize;   // 0x10
    uint16_t size;      // 0x12
    uint16_t usedSize;  // 0x14
    uint16_t growBy;    // 0x16
};

class ImageSpaceTexture
{
public:
    virtual ~ImageSpaceTexture();
};

class ImageSpaceEffect_FUN_1428ce190
{
public:
    virtual ~ImageSpaceEffect_FUN_1428ce190();

    char pad08[0x28 - 0x8];
    NiTArray<ImageSpaceTexture*> textures;          // 0x28
};

// src: RTTI (class name)
class ImageSpaceEffectHDRCS : public ImageSpaceEffect_FUN_1428ce190
{
public:
    virtual ~ImageSpaceEffectHDRCS() throw();
};

ImageSpaceEffectHDRCS::~ImageSpaceEffectHDRCS() throw()
{
    for (uint32_t i = 0; i < 9; ++i)
    {
        if (textures.base[i])
        {
            delete textures.base[i];
            textures.SetAt(i, 0);
        }
    }
}
}   // namespace f4m_1428d37d0

// @f4 0x1428d3870
// ImageSpaceEffectHDRCS::Setup   imagespaceeffecthdrcs.cpp:57
namespace f4m_1428d3880 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int* state);
void* MemoryManager_Allocate(MemoryManager*, size_t size, unsigned alignment, bool aligned);

struct ShaderPass;
struct ShaderBase {
    char shaderState[0x118];
};
struct ImageEffectBase { const void* dispatch; };
struct ImageShader : ShaderBase, ImageEffectBase {
    char effectState[0xa0];
    bool enabled;
    char textureState[0x2f];
    unsigned textureCount;
    char targetState[0x14];
    unsigned targetCount;
};
struct ImageManager {
    char managerState[0x18];
    ImageEffectBase** effects;
};
struct PassArray {
    ShaderPass** entries;
    unsigned short capacity, size, occupied, growBy;

    void SetAt(unsigned short index, ShaderPass* pass) {
        if (index >= size) {
            size = index + 1;
            if (pass) ++occupied;
        } else if (pass) {
            if (!entries[index]) ++occupied;
        } else if (entries[index]) {
            --occupied;
        }
        entries[index] = pass;
    }
};
struct RenderTargets {
    const void* dispatch;
    void** entries;
    unsigned short capacity, size, occupied, growBy;
};
struct ImageEffect {
    char effectState[0x30];
    PassArray passes;
    RenderTargets targets;
};

ShaderPass* ImageSpaceShaderParam_ctor(void* storage);
void ImageSpaceShaderParam_SetBlurClearMode(ShaderPass*);
void ImageSpaceShaderParam_ResizeConstantGroup(ShaderPass*, unsigned textures, unsigned targets);
void ImageSpaceShaderParam_SetPixelConstant(ShaderPass*, unsigned slot, const float* constants, unsigned size);
void ImageSpaceEffect_SetEffectCount(ImageEffect*, unsigned passCount);
void NiTArray_SetSize(RenderTargets*, unsigned count);
void ImageSpaceEffect_SetEffect(ImageEffect*, unsigned index, ImageEffectBase& shader, ShaderPass* pass, unsigned flags);
extern const float fDownSample1024[];

static inline ShaderPass* NewShaderPass() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, 0x90, 0, false);
    return storage ? ImageSpaceShaderParam_ctor(storage) : 0;
}

void ImageSpaceEffectHDRCS_Setup(ImageEffect* effect, ImageManager* manager)
{
    ImageSpaceEffect_SetEffectCount(effect, 9);
    NiTArray_SetSize(&effect->targets, 3);
    {
        ShaderPass* pass = NewShaderPass();
        ImageSpaceShaderParam_SetBlurClearMode(pass);
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[102]);
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        ImageSpaceShaderParam_SetPixelConstant(pass, 2, fDownSample1024, 64);
        shader->enabled = false;
        ImageSpaceEffect_SetEffect(effect, 4, *shader, pass, 0);
        effect->passes.SetAt(4, pass);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageSpaceShaderParam_SetBlurClearMode(pass);
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[110]);
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        shader->enabled = false;
        ImageSpaceEffect_SetEffect(effect, 5, *shader, pass, 0);
        effect->passes.SetAt(5, pass);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageSpaceShaderParam_SetBlurClearMode(pass);
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[111]);
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        shader->enabled = false;
        ImageSpaceEffect_SetEffect(effect, 6, *shader, pass, 0);
        effect->passes.SetAt(6, pass);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageSpaceShaderParam_SetBlurClearMode(pass);
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[113]);
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        shader->enabled = false;
        ImageSpaceEffect_SetEffect(effect, 8, *shader, pass, 0);
        effect->passes.SetAt(8, pass);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[99]);
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        shader->enabled = true;
        ImageSpaceEffect_SetEffect(effect, 2, *shader, pass, 0);
        effect->passes.SetAt(2, pass);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[100]);
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        shader->enabled = true;
        ImageSpaceEffect_SetEffect(effect, 3, *shader, pass, 0);
        effect->passes.SetAt(3, pass);
    }
}
}   // namespace f4m_1428d3880

// @f4 0x1428d4dc0
// ImageSpaceEffectHDRCS::Shutdown   imagespaceeffecthdrcs.h:57
namespace f4m_1428d4dd0 {
extern unsigned char ImageSpaceEffectHDRCS_spAdaptedLight[];
extern int32_t DAT_1438cb908;
extern uint8_t ImageSpaceEffectHDRCS_bClearAdaptedLight;

void ImageSpaceTexture_ClearTexture(void*);

void ImageSpaceEffectHDRCS_Shutdown()
{
    if (DAT_1438cb908 >= 0) {
        ImageSpaceTexture_ClearTexture(ImageSpaceEffectHDRCS_spAdaptedLight);
    }
    ImageSpaceEffectHDRCS_bClearAdaptedLight = 0;
}
}   // namespace f4m_1428d4dd0

// @f4 0x142b50030
// `dynamic initializer for 'ImageSpaceEffectHDRCS::spAdaptedLight''   imagespaceeffecthdrcs.cpp:23
namespace f4m_142b50040 {
void atexit_f(void (*)());
void destroy_spAdaptedLight();

void init_spAdaptedLight()
{
    atexit_f(destroy_spAdaptedLight);
}
}   // namespace f4m_142b50040

// @f4 0x142c0ba60
// `dynamic atexit destructor for 'ImageSpaceEffectHDRCS::spAdaptedLight''
namespace f4m_142c0ba70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ImageSpaceEffectHDRCS_spAdaptedLight;
void ImageSpaceTexture_dtor(void *object);

void destroy_spAdaptedLight() { ImageSpaceTexture_dtor(&ImageSpaceEffectHDRCS_spAdaptedLight); }
}   // namespace f4m_142c0ba70
