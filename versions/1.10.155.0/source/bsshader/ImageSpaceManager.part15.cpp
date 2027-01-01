#include "f4_common.h"


// @f4 0x1427db1a0
// ImageSpaceManager::CreatePartialScreenGeometry   imagespacemanager.cpp:693
namespace f4m_1427db1b0 {
extern uint32_t BSGraphics_gRenderTargetManager;
extern uint32_t DAT_14384fd34;
void ImageSpaceManager_CreatePartialScreenGeometry(void* object, float x, float y);

// Runs ImageSpaceManager_CreatePartialScreenGeometry with the position scaled by the screen size at 0x14384fd30.
void ImageSpaceManager_CreatePartialScreenGeometry_2(void* object, uint32_t x, uint32_t y)
{
    ImageSpaceManager_CreatePartialScreenGeometry(object, static_cast<float>(x) / static_cast<float>(BSGraphics_gRenderTargetManager), static_cast<float>(y) / static_cast<float>(DAT_14384fd34));
}
}   // namespace f4m_1427db1b0

// @f4 0x142802900
// BSImagespaceShaderBrightPassHDRBlurY15_1024CS::GetImagespaceFXMacros   bsimagespaceshaderblurcs.h:763
namespace f4m_142802910 {
struct ShaderMacro_142802910 {
    const char* name;
    const char* value;

    ShaderMacro_142802910(const char* name, const char* value)
        : name(name), value(value) {}
};

struct ShaderMacroTable_142802910 {
    ShaderMacro_142802910 entries[5];
};

extern const char DAT_143087464[];   // "TEXTAP"
extern const char DAT_143087ce8[];
extern const char DAT_142c4bb83[];   // ""
extern const char DAT_143088790[];   // "BRIGHTPASS"
extern const char DAT_143089ef8[];   // "GRIDSIZE_Y"
extern const char DAT_1430893f8[];   // "1010"
extern const char DAT_143089154[];

struct BSImagespaceShaderBrightPassHDRBlurY15_1024CS {
    ShaderMacroTable_142802910 BSImagespaceShaderBrightPassHDRBlurY15_1024CS_GetImagespaceFXMacros();
};

ShaderMacroTable_142802910 BSImagespaceShaderBrightPassHDRBlurY15_1024CS::BSImagespaceShaderBrightPassHDRBlurY15_1024CS_GetImagespaceFXMacros()
{
    ShaderMacroTable_142802910 defines = { {
        ShaderMacro_142802910(DAT_143087464, DAT_143087ce8),
        ShaderMacro_142802910(DAT_143088790, DAT_142c4bb83),
        ShaderMacro_142802910(DAT_143089ef8, DAT_1430893f8),
        ShaderMacro_142802910(DAT_143089154, DAT_142c4bb83),
        ShaderMacro_142802910(0, 0)
    } };
    return defines;
}
}   // namespace f4m_142802910

// @f4 0x142802960
// BSImagespaceShaderBrightPassHDRBlurY15_180CS::GetImagespaceFXMacros   bsimagespaceshaderblurcs.h:697
namespace f4m_142802970 {
struct ShaderMacro_142802970 {
    const char* name;
    const char* value;

    ShaderMacro_142802970(const char* name, const char* value)
        : name(name), value(value) {}
};

struct ShaderMacroTable_142802970 {
    ShaderMacro_142802970 entries[5];
};

extern const char DAT_143087464[];
extern const char DAT_143087ce8[];
extern const char DAT_142c4bb83[];
extern const char DAT_143088790[];
extern const char DAT_143089ef8[];
extern const char DAT_14308a8a4[];
extern const char DAT_143089154[];

struct BSImagespaceShaderBrightPassHDRBlurY15_180CS {
    ShaderMacroTable_142802970 BSImagespaceShaderBrightPassHDRBlurY15_180CS_GetImagespaceFXMacros();
};

ShaderMacroTable_142802970 BSImagespaceShaderBrightPassHDRBlurY15_180CS::BSImagespaceShaderBrightPassHDRBlurY15_180CS_GetImagespaceFXMacros()
{
    ShaderMacroTable_142802970 defines = { {
        ShaderMacro_142802970(DAT_143087464, DAT_143087ce8),
        ShaderMacro_142802970(DAT_143088790, DAT_142c4bb83),
        ShaderMacro_142802970(DAT_143089ef8, DAT_14308a8a4),
        ShaderMacro_142802970(DAT_143089154, DAT_142c4bb83),
        ShaderMacro_142802970(0, 0)
    } };
    return defines;
}
}   // namespace f4m_142802970

// @f4 0x1428029c0
// BSImagespaceShaderBrightPassHDRBlurY15_270CS::GetImagespaceFXMacros   bsimagespaceshaderblurcs.h:730
namespace f4m_1428029d0 {
struct ShaderMacro_1428029d0 {
    const char* name;
    const char* value;

    ShaderMacro_1428029d0(const char* name, const char* value)
        : name(name), value(value) {}
};

struct ShaderMacroTable_1428029d0 {
    ShaderMacro_1428029d0 entries[5];
};

extern const char DAT_143087464[];   // "TEXTAP"
extern const char DAT_143087ce8[];
extern const char DAT_142c4bb83[];
extern const char DAT_143088790[];   // "BRIGHTPASS"
extern const char DAT_143089ef8[];   // "GRIDSIZE_Y"
extern const char DAT_143089ef4[];
extern const char DAT_143089154[];

struct BSImagespaceShaderBrightPassHDRBlurY15_270CS {
    ShaderMacroTable_1428029d0 BSImagespaceShaderBrightPassHDRBlurY15_270CS_GetImagespaceFXMacros();
};

ShaderMacroTable_1428029d0 BSImagespaceShaderBrightPassHDRBlurY15_270CS::BSImagespaceShaderBrightPassHDRBlurY15_270CS_GetImagespaceFXMacros()
{
    ShaderMacroTable_1428029d0 defines = { {
        ShaderMacro_1428029d0(DAT_143087464, DAT_143087ce8),
        ShaderMacro_1428029d0(DAT_143088790, DAT_142c4bb83),
        ShaderMacro_1428029d0(DAT_143089ef8, DAT_143089ef4),
        ShaderMacro_1428029d0(DAT_143089154, DAT_142c4bb83),
        ShaderMacro_1428029d0(0, 0)
    } };
    return defines;
}
}   // namespace f4m_1428029d0

// @f4 0x142802e30
// BSImagespaceShaderHDRDownSample16LightAdapt::GetImagespaceFXMacros   bsimagespaceshaderhdr.h:396
namespace f4m_142802e40 {
struct ShaderMacro {
    const char* name;
    const char* value;
    ShaderMacro() {}
    ShaderMacro(const char* key, const char* text) : name(key), value(text) {}
};
struct ShaderDefines {
    ShaderMacro macros[4];
};

extern const char DAT_142d01c28[];
extern const char DAT_142c4bb83[];
extern const char DAT_14308db48[];

class BSImagespaceShaderHDRDownSample16LightAdapt {
public:
    ShaderDefines BSImagespaceShaderHDRDownSample16LightAdapt_GetImagespaceFXMacros();
};
ShaderDefines BSImagespaceShaderHDRDownSample16LightAdapt::BSImagespaceShaderHDRDownSample16LightAdapt_GetImagespaceFXMacros()
{
    ShaderDefines result = { {
        ShaderMacro("DOWNSAMPLE", DAT_142d01c28),
        ShaderMacro("DOWNADAPT", DAT_142c4bb83),
        ShaderMacro(DAT_14308db48, DAT_142c4bb83),
        ShaderMacro(NULL, NULL)
    } };
    return result;
}
}   // namespace f4m_142802e40

// @f4 0x142802f00
// BSImagespaceShaderHDRDownSample16LumClamp::GetImagespaceFXMacros   bsimagespaceshaderhdr.h:294
namespace f4m_142802f10 {
struct ShaderMacro {
    const char* name;
    const char* value;
    ShaderMacro() {}
    ShaderMacro(const char* key, const char* text) : name(key), value(text) {}
};
struct ShaderDefines {
    ShaderMacro macros[4];
};

extern const char DAT_142d01c28[];
extern const char DAT_142c4bb83[];
extern const char DAT_14308db48[];

class ImageSpaceShader {
public:
    ShaderDefines BSImagespaceShaderHDRDownSample16LumClamp_GetImagespaceFXMacros();
};
ShaderDefines ImageSpaceShader::BSImagespaceShaderHDRDownSample16LumClamp_GetImagespaceFXMacros()
{
    ShaderDefines result = { {
        ShaderMacro("DOWNSAMPLE", DAT_142d01c28),
        ShaderMacro("LUMCLAMP", DAT_142c4bb83),
        ShaderMacro(DAT_14308db48, DAT_142c4bb83),
        ShaderMacro(NULL, NULL)
    } };
    return result;
}
}   // namespace f4m_142802f10

// @f4 0x142802f50
// BSImagespaceShaderHDRDownSample2LightAdaptCS::GetImagespaceFXMacros   bsimagespaceshaderhdrcs.h:182
namespace f4m_142802f60 {
struct ShaderMacro {
    const char* name;
    const char* value;
    ShaderMacro() {}
    ShaderMacro(const char* key, const char* text) : name(key), value(text) {}
};
struct ShaderDefines {
    ShaderMacro macros[4];
};

extern const char DAT_14308ee08[];
extern const char DAT_142c4bb83[];
extern const char DAT_14308db48[];

class BSImagespaceShaderHDRDownSample2LightAdaptCS {
public:
    ShaderDefines BSImagespaceShaderHDRDownSample2LightAdaptCS_GetImagespaceFXMacros();
};
ShaderDefines BSImagespaceShaderHDRDownSample2LightAdaptCS::BSImagespaceShaderHDRDownSample2LightAdaptCS_GetImagespaceFXMacros()
{
    ShaderDefines result = { {
        ShaderMacro("DOWNSAMPLE", DAT_14308ee08),
        ShaderMacro("DOWNADAPT", DAT_142c4bb83),
        ShaderMacro(DAT_14308db48, DAT_142c4bb83),
        ShaderMacro(NULL, NULL)
    } };
    return result;
}
}   // namespace f4m_142802f60

// @f4 0x1428030c0
// BSImagespaceShaderHDRDownSample4RGB2Lum::GetImagespaceFXMacros   bsimagespaceshaderhdr.h:147
namespace f4m_1428030d0 {
struct ShaderMacro_1428030d0 {
    const char* name;
    const char* value;
    ShaderMacro_1428030d0(const char* name, const char* value)
        : name(name), value(value) {}
};

struct ShaderMacroTable_1428030d0 {
    ShaderMacro_1428030d0 entries[4];
};

extern const char DAT_14308d9c8[];
extern const char DAT_142d01c20[];
extern const char DAT_142c4bb83[];
extern const char DAT_14308db48[];
extern const char DAT_14308dca8[];

struct BSImagespaceShaderHDRDownSample4RGB2Lum {
    ShaderMacroTable_1428030d0 BSImagespaceShaderHDRDownSample4RGB2Lum_GetImagespaceFXMacros();
};

ShaderMacroTable_1428030d0 BSImagespaceShaderHDRDownSample4RGB2Lum::BSImagespaceShaderHDRDownSample4RGB2Lum_GetImagespaceFXMacros()
{
    ShaderMacroTable_1428030d0 defines = { {
        ShaderMacro_1428030d0(DAT_14308d9c8, DAT_142d01c20),
        ShaderMacro_1428030d0(DAT_14308db48, DAT_142c4bb83),
        ShaderMacro_1428030d0(DAT_14308dca8, DAT_142c4bb83),
        ShaderMacro_1428030d0(0, 0)
    } };
    return defines;
}
}   // namespace f4m_1428030d0

// @f4 0x142803110
// BSImagespaceShaderHDRDownSample64RGB2LumCS::GetImagespaceFXMacros   bsimagespaceshaderhdrcs.h:139
namespace f4m_142803120 {
// src: PC_PDB_2019 0x142803120
// BSImagespaceShaderHDRDownSample64RGB2LumCS::GetImagespaceFXMacros (BSShader/ImageSpaceManager.cpp):
// fills the compute shader's preprocessor macros and ends the list with an empty entry.

namespace BSGraphics
{
    // src: PC_PDB_2019 (BSGraphics::ShaderMacro)
    struct ShaderMacro
    {
        const char* Name;          // 00
        const char* Definition;    // 08
    };
}

// src: PC_PDB_2019 (BSImagespaceShaderHDRDownSample64RGB2LumCS, reduced)
class BSImagespaceShaderHDRDownSample64RGB2LumCS
{
public:
    virtual BSGraphics::ShaderMacro* GetImagespaceFXMacros(BSGraphics::ShaderMacro* apMacros);
};

BSGraphics::ShaderMacro* BSImagespaceShaderHDRDownSample64RGB2LumCS::GetImagespaceFXMacros(BSGraphics::ShaderMacro* apMacros)
{
    int i = 0;
    apMacros[i].Name = "DOWNSAMPLE";
    apMacros[i++].Definition = "64";
    apMacros[i].Name = "LUM";
    apMacros[i++].Definition = "";
    apMacros[i].Name = "RGB2LUM";
    apMacros[i++].Definition = "";
    apMacros[i].Name = 0;
    apMacros[i].Definition = 0;
    return apMacros;
}
}   // namespace f4m_142803120

// @f4 0x142803e80
// BSImagespaceShaderMap::PostRender   bsimagespaceshadermap.h:55
namespace f4m_142803e90 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern unsigned tls_index;                  // thread-local storage index  // src: PDB 1.10.155
extern __declspec(thread) void* BSGraphics_pContext;  // device context bound to this thread  // src: PDB 1.10.155
extern __declspec(thread) void* BSGraphics_pCurContext;  // renderer context bound to this thread  // src: PDB 1.10.155
extern void* BSGraphics_pDefaultContext;                     // BSGraphics::pDefaultContext  // src: CommonLibF4

namespace BSGraphics
{
// src: PDB 1.10.155
enum AlphaBlendWriteMode : int
{
    ALPHA_BLEND_WRITE_MODE_DISABLED = 0x0,
    ALPHA_BLEND_WRITE_MODE_RGB = 0x1,
    ALPHA_BLEND_WRITE_MODE_RGBA = 0x2,
    ALPHA_BLEND_WRITE_MODE_COUNT = 0xD,
    ALPHA_BLEND_WRITE_MODE_DEFAULT = 0x1,
};
}

// Per-renderer blend/dirty state, kept in sync through the shadow copy.
struct BSGraphicsRendererShadowState
{
    int uiDirty;                              // 0000
    char pad_0004[0xCC];
    BSGraphics::AlphaBlendWriteMode eAlphaBlendWriteMode;  // 00D0  // src: PDB 1.10.155
};

// BSGraphics::Renderer  // src: PDB 1.10.155
struct BSGraphicsRenderer
{
    char pad_0000[0x1B70];
    BSGraphicsRendererShadowState shadowState;  // 1B70
};

// BSImagespaceShaderNoiseNormalmap::PostRender  // src: PDB 1.10.155
// Restores the RGB write mode when the renderer left the blend state elsewhere.
struct BSImagespaceShaderMap
{
    void PostRender();
};

// src: PC_PDB_2019 0x142803e90
void BSImagespaceShaderMap::PostRender()
{
    BSGraphicsRendererShadowState* shadowState;
    if (BSGraphics_pCurContext != nullptr)
        shadowState = &((BSGraphicsRenderer*)BSGraphics_pCurContext)->shadowState;
    else
        shadowState = &((BSGraphicsRenderer*)BSGraphics_pDefaultContext)->shadowState;

    if (shadowState->eAlphaBlendWriteMode != BSGraphics::ALPHA_BLEND_WRITE_MODE_RGB)
    {
        shadowState->uiDirty |= 0x10;
        shadowState->eAlphaBlendWriteMode = BSGraphics::ALPHA_BLEND_WRITE_MODE_RGB;
    }
}
}   // namespace f4m_142803e90

// @f4 0x142803ed0
// BSImagespaceShaderNoiseNormalmap::PostRender   bsimagespaceshadernoise.h:120
namespace f4m_142803ee0 {
extern unsigned tls_index;                  // thread-local storage index  // src: PDB 1.10.155
extern __declspec(thread) void* BSGraphics_pContext;  // device context bound to this thread  // src: PDB 1.10.155
extern __declspec(thread) void* BSGraphics_pCurContext;  // renderer context bound to this thread  // src: PDB 1.10.155
extern void* BSGraphics_pDefaultContext;                     // BSGraphics::pDefaultContext  // src: CommonLibF4

namespace BSGraphics
{
// src: PDB 1.10.155
enum AlphaBlendWriteMode : int
{
    ALPHA_BLEND_WRITE_MODE_DISABLED = 0x0,
    ALPHA_BLEND_WRITE_MODE_RGB = 0x1,
    ALPHA_BLEND_WRITE_MODE_RGBA = 0x2,
    ALPHA_BLEND_WRITE_MODE_COUNT = 0xD,
    ALPHA_BLEND_WRITE_MODE_DEFAULT = 0x1,
};
}

// Per-renderer blend/dirty state, kept in sync through the shadow copy.
struct BSGraphicsRendererShadowState
{
    int uiDirty;                              // 0000
    char pad_0004[0xCC];
    BSGraphics::AlphaBlendWriteMode eAlphaBlendWriteMode;  // 00D0  // src: PDB 1.10.155
};

// BSGraphics::Renderer  // src: PDB 1.10.155
struct BSGraphicsRenderer
{
    char pad_0000[0x1B70];
    BSGraphicsRendererShadowState shadowState;  // 1B70
};

// BSImagespaceShaderNoiseNormalmap::PostRender  // src: PDB 1.10.155
// Restores the RGB write mode when the renderer left the blend state elsewhere.
void BSImagespaceShaderNoiseNormalmap_PostRender(void* thisPtr)
{
    BSGraphicsRendererShadowState* shadowState;
    if (BSGraphics_pCurContext != nullptr)
        shadowState = &((BSGraphicsRenderer*)BSGraphics_pCurContext)->shadowState;
    else
        shadowState = &((BSGraphicsRenderer*)BSGraphics_pDefaultContext)->shadowState;

    if (shadowState->eAlphaBlendWriteMode != BSGraphics::ALPHA_BLEND_WRITE_MODE_RGB)
    {
        shadowState->uiDirty |= 0x10;
        shadowState->eAlphaBlendWriteMode = BSGraphics::ALPHA_BLEND_WRITE_MODE_RGB;
    }
}
}   // namespace f4m_142803ee0

// @f4 0x142803f20
// BSImagespaceShaderNoiseScrollAndBlend::PostRender   bsimagespaceshadernoise.h:79
namespace f4m_142803f30 {
struct ShaderSamplerState_142803f30 {
    uint32_t dirtyFlags;
    char unknown[0xcc];
    uint32_t samplerMode;

    void SetSamplerMode(uint32_t mode)
    {
        if (samplerMode != mode) {
            dirtyFlags |= 0x10;
            samplerMode = mode;
        }
    }
};

struct ShaderRenderContext_142803f30 {
    char unknown[0x1b70];
    ShaderSamplerState_142803f30 samplerState;
};

extern __declspec(thread) ShaderRenderContext_142803f30* BSGraphics_pCurContext;
extern ShaderRenderContext_142803f30* BSGraphics_pDefaultContext;

struct BSImagespaceShaderNoiseScrollAndBlend {
    void BSImagespaceShaderNoiseScrollAndBlend_PostRender();
};

void BSImagespaceShaderNoiseScrollAndBlend::BSImagespaceShaderNoiseScrollAndBlend_PostRender()
{
    ShaderRenderContext_142803f30* local = BSGraphics_pCurContext;
    ShaderSamplerState_142803f30& state = local ? local->samplerState : BSGraphics_pDefaultContext->samplerState;
    state.SetSamplerMode(1);
}
}   // namespace f4m_142803f30

// @f4 0x142803f90
// BSImagespaceShaderCopyScaleBias::PreRender   bsimagespaceshadercopy.h:115
namespace f4m_142803fa0 {
extern "C" void ImageSpaceTexture_SetClampMode(void* rcx, uint32_t edx);

void BSImagespaceShaderCopyScaleBias_PreRender(void* rcx) {
    void* ptr_160 = *(void**)((uint8_t*)rcx + 0x160);
    void* ptr_8 = *(void**)((uint8_t*)ptr_160 + 0x8);
    uint32_t edx = 3;

    ImageSpaceTexture_SetClampMode(ptr_8, edx);
}
}   // namespace f4m_142803fa0

// @f4 0x142803fb0
// BSImagespaceShaderCopyVisAlpha::PreRender   bsimagespaceshadercopy.h:146
namespace f4m_142803fc0 {
extern "C" void ImageSpaceTexture_SetClampMode(void* rcx, uint32_t edx);

void BSImagespaceShaderCopyVisAlpha_PreRender(void* rcx) {
    void* ptr_160 = *(void**)((uint8_t*)rcx + 0x160);
    void* ptr_8 = *(void**)((uint8_t*)ptr_160 + 0x8);
    uint32_t edx = 3;

    ImageSpaceTexture_SetClampMode(ptr_8, edx);
}
}   // namespace f4m_142803fc0

// @f4 0x142803fd0
// BSImagespaceShaderMap::PreRender   bsimagespaceshadermap.h:51
namespace f4m_142803fe0 {
struct ShaderSamplerState_142803fe0 {
    uint32_t dirtyFlags;
    char unknown[0xcc];
    uint32_t samplerMode;

    void SetSamplerMode(uint32_t mode)
    {
        if (samplerMode != mode) {
            dirtyFlags |= 0x10;
            samplerMode = mode;
        }
    }
};

struct ShaderRenderContext_142803fe0 {
    char unknown[0x1b70];
    ShaderSamplerState_142803fe0 samplerState;
};

extern __declspec(thread) ShaderRenderContext_142803fe0* BSGraphics_pCurContext;
extern ShaderRenderContext_142803fe0* BSGraphics_pDefaultContext;

struct BSImagespaceShaderMap {
    void BSImagespaceShaderMap_PreRender();
};

void BSImagespaceShaderMap::BSImagespaceShaderMap_PreRender()
{
    ShaderRenderContext_142803fe0* local = BSGraphics_pCurContext;
    ShaderSamplerState_142803fe0& state = local ? local->samplerState : BSGraphics_pDefaultContext->samplerState;
    state.SetSamplerMode(2);
}
}   // namespace f4m_142803fe0

// @f4 0x142806400
// BSImagespaceShaderGammaCorrectResize::SetupGeometry   bsimagespaceshadergammacorrect.h:74
namespace f4m_142806410 {

struct GpuBuffer;
struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

struct TextureStage {
    GpuBuffer*& GetPixelConstantBuffer(uint32_t slot)
    {
        const size_t buffersOffset = 0x638;
        return RenderField<GpuBuffer*>(this, buffersOffset + slot * sizeof(GpuBuffer*));
    }
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

static inline TextureStage& GetTextureStage()
{
    const size_t textureStageOffset = 0x1b70;
    RenderContext* current = BSGraphics_pCurContext;
    if (current)
        return RenderField<TextureStage>(current, textureStageOffset);
    return RenderField<TextureStage>(BSGraphics_pDefaultContext, textureStageOffset);
}

struct BSImagespaceShaderGammaCorrectResize {
    void BSImagespaceShaderGammaCorrectResize_SetupGeometry(uint32_t technique);
};

struct ShaderBufferLayout {
    uint8_t GetParameterIndex(uint32_t parameter) const
    {
        const size_t parameterOffset = 0x58;
        return *(reinterpret_cast<const uint8_t*>(this) + parameterOffset + parameter);
    }
};

struct ShaderBufferSlot {
    GpuBuffer* buffer;
    float* constants;

    float* GetParameter(uint8_t index, float* fallback)
    {
        return index != UINT8_MAX ? constants + index : fallback;
    }
};

struct ImageResource;

struct ShaderImages {
    ImageResource* dimensionsSource;
    ImageResource* sourceImage;
};

struct Float4 {
    float x;
    float y;
    float z;
    float w;
};

struct MappedResource {
    void* data;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

struct GraphicsDevice {
    const void* methods;

    void Map(GpuBuffer* buffer, MappedResource& mapped)
    {
        typedef int32_t (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t, uint32_t, uint32_t, MappedResource*);
        const uint32_t writeDiscard = 4;
        static_cast<const Method*>(methods)[14](this, buffer, 0, writeDiscard, 0, &mapped);
    }

    void Unmap(GpuBuffer* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t);
        static_cast<const Method*>(methods)[15](this, buffer, 0);
    }

    void BindPixelConstantBuffer(uint32_t slot, GpuBuffer* const* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, uint32_t, uint32_t, GpuBuffer* const*);
        static_cast<const Method*>(methods)[16](this, slot, 1, buffer);
    }
};

extern __declspec(thread) GraphicsDevice* BSGraphics_pContext;
extern ShaderBufferLayout* BSShader_pCurrentPixelShader;
extern Float4 DAT_146722240;
extern float DAT_143850cb8;
extern float DAT_143850cbc;
void ImageSpaceTexture_SetToDevice(ImageResource* image, uint32_t slot);

ShaderBufferSlot* BSGraphics_Context_GetConstantBuffer(RenderContext* context, const ShaderBufferLayout* layout, int32_t bank);
void BSGraphics_CheckCurrentThread();

void BSImagespaceShaderGammaCorrectResize::BSImagespaceShaderGammaCorrectResize_SetupGeometry(uint32_t)
{
    const size_t imagesOffset = 0x160;
    ImageResource* source = RenderField<ShaderImages*>(this, imagesOffset)->sourceImage;
    if (source)
        ImageSpaceTexture_SetToDevice(source, 0);

    ShaderBufferLayout* layout = BSShader_pCurrentPixelShader;
    BSGraphics_CheckCurrentThread();
    ShaderBufferSlot* slot = BSGraphics_Context_GetConstantBuffer(BSGraphics_pCurContext, layout, 2);
    if (slot->buffer) {
        MappedResource mapped;
        BSGraphics_pContext->Map(slot->buffer, mapped);
        slot->constants = static_cast<float*>(mapped.data);
    }

    float* fallback = &DAT_146722240.x;
    float* scale = slot->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(0), fallback);
    scale[0] = DAT_143850cb8;
    scale[1] = DAT_143850cbc;

    BSGraphics_CheckCurrentThread();
    if (slot->buffer)
        BSGraphics_pContext->Unmap(slot->buffer);

    BSGraphics_CheckCurrentThread();
    const uint32_t constantBufferSlot = 2;
    GpuBuffer*& binding = GetTextureStage().GetPixelConstantBuffer(constantBufferSlot);
    if (slot->buffer != binding) {
        BSGraphics_pContext->BindPixelConstantBuffer(constantBufferSlot, &slot->buffer);
        binding = slot->buffer;
    }
}
}   // namespace f4m_142806410

// @f4 0x142806570
// BSImagespaceShaderHUDGlassMarkers::SetupGeometry   bsimagespaceshaderhudglass.h:159
namespace f4m_142806580 {
struct MarkerColor {
  float r, g, b, a;
};
struct MarkerLayout {
  unsigned char shaderData[0x58];
  unsigned char offsets[0x18];
};
struct ConstantGroup {
  void *buffer;
  float *data;
  MarkerColor &at(unsigned char offset) {
    return *reinterpret_cast<MarkerColor *>(data + offset);
  }
};
struct MappedResource {
  void *data;
  unsigned rowPitch, depthPitch;
};
struct DeviceContext;
typedef void (*BindBuffers)(DeviceContext *, unsigned, unsigned, void *const *);
struct DeviceMethods {
  void *baseMethods[7];
  BindBuffers VSSetConstantBuffers;
  void *drawMethods[6];
  long (*Map)(DeviceContext *, void *, unsigned, unsigned, unsigned,
              MappedResource *);
  void (*Unmap)(DeviceContext *, void *, unsigned);
  BindBuffers PSSetConstantBuffers;
};
struct DeviceContext {
  DeviceMethods *methods;
};
struct DirtyMask {
  unsigned bits;
  void set(unsigned slot) { bits |= 1u << slot; }
};
struct MarkerBindings {
  char header[0x14];
  unsigned textureDirty;
  DirtyMask stateDirty;
  char rasterState[0x3a0 - 0x1c];
  unsigned textureMode[16];

  void *textures[16];
  unsigned minMip[16];
  char otherBindings[0x630 - 0x4a0];
  void *vertex;
  void *otherVertexBuffers[2];
  void *pixel;
};
struct MarkerRenderer {
  char rendererData[0x1b70];
  MarkerBindings bindings;
};

extern MarkerRenderer *BSGraphics_pDefaultContext;
extern __declspec(thread) DeviceContext *BSGraphics_pContext;
extern __declspec(thread) MarkerRenderer *BSGraphics_pCurContext;
extern MarkerLayout *BSShader_pCurrentVertexShader, *BSShader_pCurrentPixelShader;
extern MarkerColor DAT_146722240, DAT_146722200;
extern void BSGraphics_CheckCurrentThread();
extern ConstantGroup *BSGraphics_Context_GetConstantBuffer_2(MarkerRenderer *, MarkerLayout *, unsigned);
extern ConstantGroup *BSGraphics_Context_GetConstantBuffer(MarkerRenderer *, MarkerLayout *, unsigned);

static inline MarkerBindings &currentBindings() {
  return BSGraphics_pCurContext ? BSGraphics_pCurContext->bindings : BSGraphics_pDefaultContext->bindings;
}

static inline void mapConstants(ConstantGroup &group) {
  if (group.buffer) {
    MappedResource mapped;
    BSGraphics_pContext->methods->Map(BSGraphics_pContext, group.buffer, 0, 4, 0, &mapped);
    group.data = static_cast<float *>(mapped.data);
  }
}
static inline void unmapConstants(ConstantGroup &group) {
  if (group.buffer)
    BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, group.buffer, 0);
}

struct MarkerTexture {
  void *view;
  char resource[0x34];
  unsigned char currentMipLevel;
};
struct BSRenderPass;
struct BSImagespaceShaderHUDGlassMarkers {
  char shaderState[0x240];
  MarkerTexture *texture;
  float scale[2];
  MarkerColor color;
  void SetupGeometry(BSRenderPass *pass);
};

// src: RTTI BSImagespaceShaderHUDGlassMarkers, geometry setup virtual.
void BSImagespaceShaderHUDGlassMarkers::SetupGeometry(BSRenderPass *pass) {
  MarkerLayout *layout = BSShader_pCurrentVertexShader;
  BSGraphics_CheckCurrentThread();
  ConstantGroup &vertex = *BSGraphics_Context_GetConstantBuffer_2(BSGraphics_pCurContext, layout, 2);
  mapConstants(vertex);
  layout = BSShader_pCurrentPixelShader;
  BSGraphics_CheckCurrentThread();
  ConstantGroup &pixel = *BSGraphics_Context_GetConstantBuffer(BSGraphics_pCurContext, layout, 2);
  mapConstants(pixel);
  unsigned char slot = BSShader_pCurrentVertexShader->offsets[16];
  MarkerColor &uv = slot != 255 ? vertex.at(slot) : DAT_146722200;
  uv.r = scale[0];
  uv.g = scale[1];
  slot = BSShader_pCurrentPixelShader->offsets[0];
  MarkerColor &color = slot != 255 ? pixel.at(slot) : DAT_146722240;
  color.r = this->color.r;
  color.g = this->color.g;
  color.b = this->color.b;
  color.a = this->color.a;
  BSGraphics_CheckCurrentThread();
  unmapConstants(vertex);
  unmapConstants(pixel);
  BSGraphics_CheckCurrentThread();
  MarkerBindings &state = currentBindings();
  if (vertex.buffer != state.vertex) {
    BSGraphics_pContext->methods->VSSetConstantBuffers(BSGraphics_pContext, 2, 1,
                                                 &vertex.buffer);
    state.vertex = vertex.buffer;
  }
  if (pixel.buffer != state.pixel) {
    BSGraphics_pContext->methods->PSSetConstantBuffers(BSGraphics_pContext, 2, 1,
                                                 &pixel.buffer);
    state.pixel = pixel.buffer;
  }
  MarkerBindings &mode = currentBindings();
  if (mode.textureMode[0] != 1) {
    mode.stateDirty.set(0);
    mode.textureMode[0] = 1;
  }
  MarkerTexture *value = texture;
  const unsigned slotIndex = 0;
  void *resource = value ? value->view : 0;
  MarkerBindings &pipeline = currentBindings();
  if (pipeline.textures[slotIndex] != resource) {
    pipeline.textureDirty |= 1u << slotIndex;
    pipeline.textures[slotIndex] = resource;
    if (value && pipeline.minMip[slotIndex] != value->currentMipLevel) {
      pipeline.minMip[slotIndex] = value->currentMipLevel;
      pipeline.stateDirty.set(slotIndex);
    }
  }
}
}   // namespace f4m_142806580

// @f4 0x142807730
// BSImagespaceShaderVLSSliceScatterInterp::SetupGeometry   bsimagespaceshadervls.h:692
namespace f4m_142807740 {
struct GpuBuffer;
struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

struct TextureStage {
    GpuBuffer*& GetPixelConstantBuffer(uint32_t slot)
    {
        const size_t buffersOffset = 0x638;
        return RenderField<GpuBuffer*>(this, buffersOffset + slot * sizeof(GpuBuffer*));
    }
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

static inline TextureStage& GetTextureStage()
{
    const size_t textureStageOffset = 0x1b70;
    RenderContext* current = BSGraphics_pCurContext;
    if (current)
        return RenderField<TextureStage>(current, textureStageOffset);
    return RenderField<TextureStage>(BSGraphics_pDefaultContext, textureStageOffset);
}

struct BSImagespaceShaderVLSSliceScatterInterp {
    void BSImagespaceShaderVLSSliceScatterInterp_SetupGeometry(uint32_t technique);
};

struct ShaderBufferLayout {
    uint8_t GetParameterIndex(uint32_t parameter) const
    {
        const size_t parameterOffset = 0x58;
        return *(reinterpret_cast<const uint8_t*>(this) + parameterOffset + parameter);
    }
};

struct ShaderBufferSlot {
    GpuBuffer* buffer;
    float* constants;
};

struct MappedResource {
    void* data;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

struct GraphicsDevice {
    const void* methods;

    void Map(GpuBuffer* buffer, MappedResource& mapped)
    {
        typedef int32_t (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t, uint32_t, uint32_t, MappedResource*);
        const uint32_t writeDiscard = 4;
        static_cast<const Method*>(methods)[14](this, buffer, 0, writeDiscard, 0, &mapped);
    }

    void Unmap(GpuBuffer* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t);
        static_cast<const Method*>(methods)[15](this, buffer, 0);
    }

    void BindPixelConstantBuffer(uint32_t slot, GpuBuffer* const* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, uint32_t, uint32_t, GpuBuffer* const*);
        static_cast<const Method*>(methods)[16](this, slot, 1, buffer);
    }
};

extern __declspec(thread) GraphicsDevice* BSGraphics_pContext;
extern ShaderBufferLayout* BSShader_pCurrentPixelShader;

ShaderBufferSlot* BSGraphics_Context_GetConstantBuffer(RenderContext* context, const ShaderBufferLayout* layout, int32_t bank);
void BSGraphics_CheckCurrentThread();

void BSImagespaceShaderVLSSliceScatterInterp::BSImagespaceShaderVLSSliceScatterInterp_SetupGeometry(uint32_t)
{
    ShaderBufferLayout* layout = BSShader_pCurrentPixelShader;
    BSGraphics_CheckCurrentThread();
    ShaderBufferSlot* slot = BSGraphics_Context_GetConstantBuffer(BSGraphics_pCurContext, layout, 2);
    if (slot->buffer) {
        MappedResource mapped;
        BSGraphics_pContext->Map(slot->buffer, mapped);
        slot->constants = static_cast<float*>(mapped.data);
    }

    uint8_t index = BSShader_pCurrentPixelShader->GetParameterIndex(0);
    if (index != UINT8_MAX) {
        float* size = slot->constants + index;
        size[0] = 512.0f;
        size[1] = 128.0f;
    }

    BSGraphics_CheckCurrentThread();
    if (slot->buffer)
        BSGraphics_pContext->Unmap(slot->buffer);

    BSGraphics_CheckCurrentThread();
    const uint32_t constantBufferSlot = 2;
    GpuBuffer*& binding = GetTextureStage().GetPixelConstantBuffer(constantBufferSlot);
    if (slot->buffer != binding) {
        BSGraphics_pContext->BindPixelConstantBuffer(constantBufferSlot, &slot->buffer);
        binding = slot->buffer;
    }
}
}   // namespace f4m_142807740

// @f4 0x1428081d0
// BSImagespaceShaderVLSSliceStencil::SetupGeometry   bsimagespaceshadervls.h:283
namespace f4m_1428081e0 {
struct GpuBuffer;
struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

struct TextureStage {
    GpuBuffer*& GetPixelConstantBuffer(uint32_t slot)
    {
        const size_t buffersOffset = 0x638;
        return RenderField<GpuBuffer*>(this, buffersOffset + slot * sizeof(GpuBuffer*));
    }
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

static inline TextureStage& GetTextureStage()
{
    const size_t textureStageOffset = 0x1b70;
    RenderContext* current = BSGraphics_pCurContext;
    if (current)
        return RenderField<TextureStage>(current, textureStageOffset);
    return RenderField<TextureStage>(BSGraphics_pDefaultContext, textureStageOffset);
}

struct BSImagespaceShaderVLSSliceStencil {
    void BSImagespaceShaderVLSSliceStencil_SetupGeometry(uint32_t technique);
};

struct ShaderBufferLayout {
    uint8_t GetParameterIndex(uint32_t parameter) const
    {
        const size_t parameterOffset = 0x58;
        return *(reinterpret_cast<const uint8_t*>(this) + parameterOffset + parameter);
    }
};

struct ShaderBufferSlot {
    GpuBuffer* buffer;
    float* constants;
};

struct MappedResource {
    void* data;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

struct GraphicsDevice {
    const void* methods;

    void Map(GpuBuffer* buffer, MappedResource& mapped)
    {
        typedef int32_t (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t, uint32_t, uint32_t, MappedResource*);
        const uint32_t writeDiscard = 4;
        static_cast<const Method*>(methods)[14](this, buffer, 0, writeDiscard, 0, &mapped);
    }

    void Unmap(GpuBuffer* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t);
        static_cast<const Method*>(methods)[15](this, buffer, 0);
    }

    void BindPixelConstantBuffer(uint32_t slot, GpuBuffer* const* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, uint32_t, uint32_t, GpuBuffer* const*);
        static_cast<const Method*>(methods)[16](this, slot, 1, buffer);
    }
};

extern __declspec(thread) GraphicsDevice* BSGraphics_pContext;
extern ShaderBufferLayout* BSShader_pCurrentPixelShader;

ShaderBufferSlot* BSGraphics_Context_GetConstantBuffer(RenderContext* context, const ShaderBufferLayout* layout, int32_t bank);
void BSGraphics_CheckCurrentThread();

void BSImagespaceShaderVLSSliceStencil::BSImagespaceShaderVLSSliceStencil_SetupGeometry(uint32_t)
{
    ShaderBufferLayout* layout = BSShader_pCurrentPixelShader;
    BSGraphics_CheckCurrentThread();
    ShaderBufferSlot* slot = BSGraphics_Context_GetConstantBuffer(BSGraphics_pCurContext, layout, 2);
    if (slot->buffer) {
        MappedResource mapped;
        BSGraphics_pContext->Map(slot->buffer, mapped);
        slot->constants = static_cast<float*>(mapped.data);
    }

    uint8_t index = BSShader_pCurrentPixelShader->GetParameterIndex(0);
    if (index != UINT8_MAX) {
        float* size = slot->constants + index;
        size[0] = 0.0f;
        size[1] = 0.0f;
        size[2] = 512.0f;
        size[3] = 128.0f;
    }

    BSGraphics_CheckCurrentThread();
    if (slot->buffer)
        BSGraphics_pContext->Unmap(slot->buffer);

    BSGraphics_CheckCurrentThread();
    const uint32_t constantBufferSlot = 2;
    GpuBuffer*& binding = GetTextureStage().GetPixelConstantBuffer(constantBufferSlot);
    if (slot->buffer != binding) {
        BSGraphics_pContext->BindPixelConstantBuffer(constantBufferSlot, &slot->buffer);
        binding = slot->buffer;
    }
}
}   // namespace f4m_1428081e0

// @f4 0x142808370
// BSImagespaceShaderDownsampleDepth::SetupTechnique   bsimagespaceshadercopy.h:222
namespace f4m_142808380 {
struct ShaderState_142808380 {
    unsigned dirtyFlags;
    char unknown[0xcc];
    unsigned samplerMode;
};

struct ShaderContext_142808380 {
    char unknown[0x1b70];
    ShaderState_142808380 state;
};

struct BSImagespaceShaderDownsampleDepth;
bool BSShader_BeginTechnique(BSImagespaceShaderDownsampleDepth*, unsigned, unsigned, unsigned, unsigned);
extern __declspec(thread) ShaderContext_142808380* BSGraphics_pCurContext;
extern ShaderContext_142808380* BSGraphics_pDefaultContext;
extern unsigned BSImagespaceShader_kAlphaBlendWriteMode;

struct BSImagespaceShaderDownsampleDepth {
    bool BSImagespaceShaderDownsampleDepth_SetupTechnique();
};

bool BSImagespaceShaderDownsampleDepth::BSImagespaceShaderDownsampleDepth_SetupTechnique()
{
    const bool active = BSShader_BeginTechnique(this, 0, 0, 0, 0);
    if (active) {
        ShaderState_142808380& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
        const unsigned mode = BSImagespaceShader_kAlphaBlendWriteMode;
        if (state.samplerMode != mode) {
            state.dirtyFlags |= 0x10;
            state.samplerMode = mode;
        }
    }
    return active;
}
}   // namespace f4m_142808380

// @f4 0x1428083e0
// BSImagespaceShaderSSLRBlurH::SetupTechnique   bsimagespaceshadersslrblur.h:69
namespace f4m_1428083f0 {
struct RenderPassState {
    unsigned int dirty;
    unsigned flags[4];
    unsigned vertexViewsDirty;
    unsigned samplerDirty;
    unsigned char shaderBindings[0xa8 - 0x1c];
    unsigned int depthMode;
    unsigned char depthState[0xc8 - 0xac];
    unsigned int blendMode;
    unsigned char blendState[4];
    unsigned int writeMode;
    unsigned char pipelineBindings[0x360 - 0xd4];
    unsigned addressMode[16];
    unsigned filterMode[16];
    unsigned char otherBindings[0x620 - 0x3e0];
    void* geometryConstantBuffer;
};

struct RenderPassContext {
    unsigned char contextData[0x1b70];
    RenderPassState state;
};

struct ContextMethods {
    void* deviceMethods[7];
    void (*VSSetConstantBuffers)(void*, unsigned, unsigned, void**);
    void* shaderMethods[7];
    void (*Unmap)(void*, void*, unsigned);
};
struct DeviceContext {
    ContextMethods* methods;
};

struct ConstantGroup {
    void* buffer;
    float* data;
};
struct VertexShaderInfo {
    unsigned char shaderData[0x69];
    unsigned char constantIndex;
};

extern __declspec(thread) RenderPassContext* BSGraphics_pCurContext;
extern __declspec(thread) DeviceContext* BSGraphics_pContext;
extern RenderPassContext* BSGraphics_pDefaultContext;
extern VertexShaderInfo* BSShader_pCurrentVertexShader;
extern void* BSShader_pCurrentPixelShader;
extern char BSGraphics_gRenderer;
extern float DAT_146722200[];

inline RenderPassState& CurrentPassState()
{
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

struct RenderTargetManager {
    unsigned char managerData[0xc80];
};
extern RenderTargetManager BSGraphics_gRenderTargetManager;

class BSShader;
extern bool BSShader_BeginTechnique(BSShader* self, unsigned int auiVsID, unsigned int auiHsID, unsigned int auiDsID, unsigned int auiPsID);
extern void BSGraphics_RenderTargetManager_SetTextureRenderTarget(void* self, unsigned int aStage, int aRenderTarget, bool aCopy);
extern ConstantGroup* BSGraphics_Renderer_GetShaderConstantGroup_2(void* self, void* apShader, int aeLevel);
extern unsigned int BSGraphics_RenderTargetManager_QCurrentRenderTargetWidth(void* self);
extern unsigned int BSGraphics_RenderTargetManager_QCurrentRenderTargetHeight(void* self);
extern void BSGraphics_CheckCurrentThread();

class BSShader {
public:
    virtual void Destroy();
    unsigned char shaderData[0x110];
};
class BSImagespaceShader : public BSShader {
public:
    unsigned char effectData[0x118];
};
class BSImagespaceShaderSSLRBlurH : public BSImagespaceShader {
public:
    virtual bool SetupTechnique(unsigned int);
};

// src: PC_PDB_2019 0x1428083f0
bool BSImagespaceShaderSSLRBlurH::SetupTechnique(unsigned int)
{
    bool success = BSShader_BeginTechnique(this, 0, 0, 0, 0);
    if (!BSShader_pCurrentPixelShader)
        return success;
    {
        {
            RenderPassState& state = CurrentPassState();
            if (state.depthMode != 0) {
                state.dirty |= 4;
                state.depthMode = 0;
            }
        }
        {
            RenderPassState& state = CurrentPassState();
            if (state.blendMode != 0) {
                state.dirty |= 0x10;
                state.blendMode = 0;
            }
        }
        {
            RenderPassState& state = CurrentPassState();
            if (state.writeMode != 2) {
                state.dirty |= 0x10;
                state.writeMode = 2;
            }
        }
        BSGraphics_RenderTargetManager_SetTextureRenderTarget(&BSGraphics_gRenderTargetManager, 0, 5, false);
        if (BSShader_pCurrentVertexShader->constantIndex != 0xff) {
            ConstantGroup* group = BSGraphics_Renderer_GetShaderConstantGroup_2(&BSGraphics_gRenderer, BSShader_pCurrentVertexShader, 0);
            unsigned char index = BSShader_pCurrentVertexShader->constantIndex;
            float* constants = index != 0xff ? group->data + index : DAT_146722200;
            constants[0] = (float)BSGraphics_RenderTargetManager_QCurrentRenderTargetWidth(&BSGraphics_gRenderTargetManager);
            constants[1] = (float)BSGraphics_RenderTargetManager_QCurrentRenderTargetHeight(&BSGraphics_gRenderTargetManager);
            BSGraphics_CheckCurrentThread();
            if (group->buffer)
                BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, group->buffer, 0);
            BSGraphics_CheckCurrentThread();
            RenderPassState& state = CurrentPassState();
            if (group->buffer != state.geometryConstantBuffer) {
                BSGraphics_pContext->methods->VSSetConstantBuffers(BSGraphics_pContext, 0, 1, &group->buffer);
                state.geometryConstantBuffer = group->buffer;
            }
        }
        BSGraphics_RenderTargetManager_SetTextureRenderTarget(&BSGraphics_gRenderTargetManager, 1, 5, false);
        {
            RenderPassState& state = CurrentPassState();
            if (state.addressMode[0] != 0) {
                state.samplerDirty |= 1;
                state.addressMode[0] = 0;
            }
            if (state.filterMode[0] != 1) {
                state.samplerDirty |= 1;
                state.filterMode[0] = 1;
            }
        }
        {
            RenderPassState& state = CurrentPassState();
            if (state.addressMode[1] != 0) {
                state.samplerDirty |= 2;
                state.addressMode[1] = 0;
            }
            if (state.filterMode[1] != 1) {
                state.samplerDirty |= 2;
                state.filterMode[1] = 1;
            }
        }
    }
    return success;
}
}   // namespace f4m_1428083f0

// @f4 0x142808690
// BSImagespaceShaderSSLRBlurV::SetupTechnique   bsimagespaceshadersslrblur.h:162
namespace f4m_1428086a0 {
struct RenderPassState {
    unsigned int dirty;
    unsigned flags[4];
    unsigned vertexViewsDirty;
    unsigned samplerDirty;
    unsigned char shaderBindings[0xa8 - 0x1c];
    unsigned int depthMode;
    unsigned char depthState[0xc8 - 0xac];
    unsigned int blendMode;
    unsigned char blendState[4];
    unsigned int writeMode;
    unsigned char pipelineBindings[0x360 - 0xd4];
    unsigned addressMode[16];
    unsigned filterMode[16];
    unsigned char otherBindings[0x620 - 0x3e0];
    void* geometryConstantBuffer;
};

struct RenderPassContext {
    unsigned char contextData[0x1b70];
    RenderPassState state;
};

extern __declspec(thread) RenderPassContext* BSGraphics_pCurContext;
extern RenderPassContext* BSGraphics_pDefaultContext;
extern void* BSShader_pCurrentPixelShader;

inline RenderPassState& CurrentPassState()
{
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

struct RenderTargetManager {
    unsigned char managerData[0xc80];
};
extern RenderTargetManager BSGraphics_gRenderTargetManager;

class BSShader;
extern bool BSShader_BeginTechnique(BSShader* self, unsigned int auiVsID, unsigned int auiHsID, unsigned int auiDsID, unsigned int auiPsID);
extern void BSGraphics_RenderTargetManager_SetTextureRenderTarget(void* self, unsigned int aStage, int aRenderTarget, bool aCopy);

class BSShader {
public:
    virtual void Destroy();
    unsigned char shaderData[0x110];
};
class BSImagespaceShader : public BSShader {
public:
    unsigned char effectData[0x118];
};
class BSImagespaceShaderSSLRBlurV : public BSImagespaceShader {
public:
    virtual bool SetupTechnique(unsigned int);
};

// src: PC_PDB_2019 0x1428086a0
bool BSImagespaceShaderSSLRBlurV::SetupTechnique(unsigned int)
{
    bool success = BSShader_BeginTechnique(this, 0, 0, 0, 0);
    if (!BSShader_pCurrentPixelShader)
        return success;
    {
        {
            RenderPassState& state = CurrentPassState();
            if (state.depthMode != 0) {
                state.dirty |= 4;
                state.depthMode = 0;
            }
        }
        {
            RenderPassState& state = CurrentPassState();
            if (state.blendMode != 0) {
                state.dirty |= 0x10;
                state.blendMode = 0;
            }
        }
        {
            RenderPassState& state = CurrentPassState();
            if (state.writeMode != 2) {
                state.dirty |= 0x10;
                state.writeMode = 2;
            }
        }
        BSGraphics_RenderTargetManager_SetTextureRenderTarget(&BSGraphics_gRenderTargetManager, 0, 6, false);
        BSGraphics_RenderTargetManager_SetTextureRenderTarget(&BSGraphics_gRenderTargetManager, 1, 5, false);
        {
            RenderPassState& state = CurrentPassState();
            if (state.addressMode[0] != 0) {
                state.samplerDirty |= 1;
                state.addressMode[0] = 0;
            }
            if (state.filterMode[0] != 1) {
                state.samplerDirty |= 1;
                state.filterMode[0] = 1;
            }
        }
        {
            RenderPassState& state = CurrentPassState();
            if (state.addressMode[1] != 0) {
                state.samplerDirty |= 2;
                state.addressMode[1] = 0;
            }
            if (state.filterMode[1] != 1) {
                state.samplerDirty |= 2;
                state.filterMode[1] = 1;
            }
        }
    }
    return success;
}
}   // namespace f4m_1428086a0

// @f4 0x142808830
// BSImagespaceShaderSSLRPrepass::SetupTechnique   bsimagespaceshadersslrprepass.h:84
namespace f4m_142808840 {
// Sets up the render state for an image-space pass: fills the pass's pixel constants
// (target size, a screen value and three fixed colour rows), binds the constant buffer
// and sets the depth, stencil, raster and sampler states the pass needs.

struct ShaderLayout {
    uint8_t header[0x58];
    uint8_t sizeSlot;
    uint8_t colorSlotA;
    uint8_t colorSlotB;
};

struct ConstantGroup {
    void* buffer;
    float* data;
};

struct Device;
struct DeviceOps {
    void* methods[15];
    void (*unmap)(Device* device, void* buffer, uint32_t flags);
    void (*pixelBuffer)(Device* device, uint32_t slot, uint32_t count, ConstantGroup* group);
};
struct Device {
    DeviceOps* ops;
};

struct RenderState {
    uint32_t dirty;
    uint8_t unk04[0x14];
    uint32_t samplersDirty;
    uint8_t unk1C[0x8c];
    uint32_t depthMode;
    uint32_t stencilMode;
    uint32_t unkB0;
    uint32_t stencilRef;
    uint8_t unkB8[0x10];
    uint32_t alphaBlend;
    uint32_t unkCC;
    uint32_t rasterMode;
    uint8_t unkD4[0x28c];
    uint32_t addressMode[16];
    uint32_t filterMode[16];
    uint8_t unk3E0[0x258];
    void* pixelBuffers[3];

    void SetDepthMode(uint32_t mode)
    {
        if (depthMode != mode) {
            dirty |= 4;
            depthMode = mode;
        }
    }
    void SetStencil(uint32_t mode, uint32_t ref)
    {
        if (stencilMode != mode || stencilRef != ref) {
            dirty |= 4;
            stencilMode = mode;
            stencilRef = ref;
        }
    }
    void SetAlphaBlend(uint32_t mode)
    {
        if (alphaBlend != mode) {
            dirty |= 0x10;
            alphaBlend = mode;
        }
    }
    void SetRasterMode(uint32_t mode)
    {
        if (rasterMode != mode) {
            dirty |= 0x10;
            rasterMode = mode;
        }
    }
    void SetAddressMode(uint32_t slot, uint32_t mode)
    {
        if (addressMode[slot] != mode) {
            samplersDirty |= 1u << slot;
            addressMode[slot] = mode;
        }
    }
    void SetFilterMode(uint32_t slot, uint32_t mode)
    {
        if (filterMode[slot] != mode) {
            samplersDirty |= 1u << slot;
            filterMode[slot] = mode;
        }
    }
    void SetSampler(uint32_t slot, uint32_t address, uint32_t filter)
    {
        SetAddressMode(slot, address);
        SetFilterMode(slot, filter);
    }
};

struct Renderer {
    uint8_t context[0x1b70];
    RenderState state;
};

struct Float2 {
    float x;
    float y;
};

struct ScreenInfo {
    uint8_t unk000[0x170];
    Float2 value;
};

extern __declspec(thread) Renderer* BSGraphics_pCurContext;
extern __declspec(thread) Device* BSGraphics_pContext;
extern Renderer* BSGraphics_pDefaultContext;
extern ShaderLayout* BSShader_pCurrentPixelShader;
extern ScreenInfo* BSShaderManager_spCamera;
extern uint32_t BSImagespaceShader_kAlphaBlendWriteMode;
extern char BSGraphics_gRenderer;
extern char BSGraphics_gRenderTargetManager;
extern float DAT_1438c9d88;
extern float DAT_1438c9db8;
extern float DAT_1438c9dd0;
extern float DAT_1438c9de8;
extern float DAT_1438c9e00;
extern float DAT_1438c9e30;
extern float DAT_1438c9da0;
extern float DAT_1438c9e18;

bool BSShader_BeginTechnique(void* pass, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
ConstantGroup* BSGraphics_Renderer_GetShaderConstantGroup(void* owner, ShaderLayout* layout, uint32_t index);
uint32_t BSGraphics_RenderTargetManager_QCurrentRenderTargetWidth(void* target);
uint32_t BSGraphics_RenderTargetManager_QCurrentRenderTargetHeight(void* target);
void BSGraphics_CheckCurrentThread();
void BSGraphics_RenderTargetManager_SetTextureDepth(void* target, uint32_t a, uint32_t b);
void BSGraphics_RenderTargetManager_SetTextureRenderTarget(void* target, uint32_t slot, uint32_t id, uint32_t flags);
void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(void* target);

static inline RenderState& State()
{
    if (BSGraphics_pCurContext)
        return BSGraphics_pCurContext->state;
    return BSGraphics_pDefaultContext->state;
}

bool BSImagespaceShaderSSLRPrepass_SetupTechnique(void* pass)
{
    bool ready = BSShader_BeginTechnique(pass, 0, 0, 0, 0);
    if (ready)
        State().SetRasterMode(BSImagespaceShader_kAlphaBlendWriteMode);
    if (BSShader_pCurrentPixelShader) {
        ConstantGroup* group = BSGraphics_Renderer_GetShaderConstantGroup(&BSGraphics_gRenderer, BSShader_pCurrentPixelShader, 0);
        if (BSShader_pCurrentPixelShader->sizeSlot != 0xff) {
            float* c = &group->data[BSShader_pCurrentPixelShader->sizeSlot];
            c[0] = (float)BSGraphics_RenderTargetManager_QCurrentRenderTargetWidth(&BSGraphics_gRenderTargetManager);
            c[1] = (float)BSGraphics_RenderTargetManager_QCurrentRenderTargetHeight(&BSGraphics_gRenderTargetManager);
            float y = BSShaderManager_spCamera->value.y;
            c[2] = BSShaderManager_spCamera->value.x;
            c[3] = y;
        }
        if (BSShader_pCurrentPixelShader->colorSlotA != 0xff) {
            float* c = &group->data[BSShader_pCurrentPixelShader->colorSlotA];
            c[0] = DAT_1438c9d88;
            c[1] = DAT_1438c9db8;
            c[2] = DAT_1438c9dd0;
            c[3] = DAT_1438c9de8;
        }
        if (BSShader_pCurrentPixelShader->colorSlotB != 0xff) {
            float* c = &group->data[BSShader_pCurrentPixelShader->colorSlotB];
            c[0] = DAT_1438c9e00;
            c[1] = DAT_1438c9e30;
            c[2] = DAT_1438c9da0;
            c[3] = DAT_1438c9e18;
        }
        BSGraphics_CheckCurrentThread();
        if (group->buffer)
            BSGraphics_pContext->ops->unmap(BSGraphics_pContext, group->buffer, 0);
        BSGraphics_CheckCurrentThread();
        RenderState& state = State();
        if (group->buffer != state.pixelBuffers[0]) {
            BSGraphics_pContext->ops->pixelBuffer(BSGraphics_pContext, 0, 1, group);
            state.pixelBuffers[0] = group->buffer;
        }
        State().SetDepthMode(0);
        State().SetAlphaBlend(0);
        State().SetRasterMode(2);
        BSGraphics_RenderTargetManager_SetTextureDepth(&BSGraphics_gRenderTargetManager, 0, 1);
        BSGraphics_RenderTargetManager_SetTextureRenderTarget(&BSGraphics_gRenderTargetManager, 1, 0x1b, 0);
        BSGraphics_RenderTargetManager_SetTextureRenderTarget(&BSGraphics_gRenderTargetManager, 2, 0x1d, 0);
        State().SetSampler(0, 0, 0);
        State().SetSampler(1, 0, 0);
        State().SetSampler(2, 0, 2);
        BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
        State().SetDepthMode(0);
        State().SetStencil(0xc, 0);
    }
    return ready;
}
}   // namespace f4m_142808840

// @f4 0x142808cc0
// BSImagespaceShaderSSLRRaytracing::SetupTechnique   bsimagespaceshadersslrraytracing.h:82
namespace f4m_142808cd0 {
// The renderer's cached pipeline state: what is bound, and which parts changed.
struct ShadowState_142808cd0
{
    uint32_t dirtyFlags;           // 0x000
    uint32_t unk004[5];                  // 0x004
    uint32_t samplerChangedMask;           // 0x018
    uint8_t unk01c[0xa8 - 0x1c];
    uint32_t unk0a8;                     // 0x0a8 (flag 4)
    uint8_t unk0ac[0xc8 - 0xac];
    uint32_t unk0c8;                     // 0x0c8 (flag 0x10)
    uint32_t unk0cc;                     // 0x0cc
    uint32_t unk0d0;                     // 0x0d0 (flag 0x10)
    uint8_t unk0d4[0x360 - 0xd4];
    uint32_t samplerWrapModes[16];    // 0x360
    uint32_t samplerFilters[16];     // 0x3a0
    uint8_t unk3e0[0x638 - 0x3e0];
    void* activeShader;                 // 0x638
};

// Per-context renderer data; the shadow state sits 0x1b70 bytes in.
struct RenderContext_142808cd0
{
    uint8_t unk0000[0x1b70];
    ShadowState_142808cd0 stateBlock;     // 0x1b70
};

// A compiled shader with its constant buffer.
struct ShaderProgram
{
    void* shader;                        // 0x00
    float* constants;                    // 0x08
};

// The device context the renderer issues its calls through.
class RendererDeviceContext
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn0a();
    virtual void vfn0b();
    virtual void vfn0c();
    virtual void vfn0d();
    virtual void vfn0e();
    virtual void SetShader(void* shader, void* classInstances);              // 0x78
    virtual void SetConstants(int start, int count, ShaderProgram* program); // 0x80
};

// The pass's shader description: the constant slot of each parameter group.
struct PassShaderInfo
{
    uint8_t unk00[0x58];
    uint8_t viewportSlot;                // 0x58
    uint8_t colorScaleSlot;              // 0x59
    uint8_t colorBiasSlot;               // 0x5a
};

// The camera's near and far planes.
struct RenderCameraState
{
    uint8_t unk000[0x170];
    float nearPlane;                     // 0x170
    float farPlane;                      // 0x174
};

extern __declspec(thread) RenderContext_142808cd0* BSGraphics_pCurContext;
extern __declspec(thread) RendererDeviceContext* BSGraphics_pContext;
extern RenderContext_142808cd0* BSGraphics_pDefaultContext;

extern const uint32_t BSImagespaceShader_kAlphaBlendWriteMode;
extern PassShaderInfo* BSShader_pCurrentPixelShader;
extern RenderCameraState* BSShaderManager_spCamera;
extern uint8_t BSGraphics_gRenderer;
extern uint8_t BSGraphics_gRenderTargetManager;
extern const float DAT_1438c9d88;
extern const float DAT_1438c9db8;
extern const float DAT_1438c9dd0;
extern const float DAT_1438c9de8;
extern const float DAT_1438c9e00;
extern const float DAT_1438c9e30;
extern const float DAT_1438c9da0;
extern const float DAT_1438c9e18;

bool BSShader_BeginTechnique(void* pass, void* arg1, void* arg2, void* arg3, int flags);
ShaderProgram* BSGraphics_Renderer_GetShaderConstantGroup(void* cache, PassShaderInfo* info, int flags);
uint32_t BSGraphics_RenderTargetManager_QCurrentRenderTargetWidth(void* state);
uint32_t BSGraphics_RenderTargetManager_QCurrentRenderTargetHeight(void* state);
void BSGraphics_CheckCurrentThread();
void BSGraphics_RenderTargetManager_SetTextureRenderTarget(void* state, int slot, int mode, int flags);

static inline ShadowState_142808cd0* GetShadowState()
{
    RenderContext_142808cd0* context = BSGraphics_pCurContext;
    return context != NULL ? &context->stateBlock : &BSGraphics_pDefaultContext->stateBlock;
}

static inline void SetShadowStateA8(uint32_t value)
{
    ShadowState_142808cd0* state = GetShadowState();
    if (state->unk0a8 != value)
    {
        state->dirtyFlags |= 4;
        state->unk0a8 = value;
    }
}

static inline void SetShadowStateC8(uint32_t value)
{
    ShadowState_142808cd0* state = GetShadowState();
    if (state->unk0c8 != value)
    {
        state->dirtyFlags |= 0x10;
        state->unk0c8 = value;
    }
}

static inline void SetShadowStateD0(const uint32_t& value)
{
    ShadowState_142808cd0* state = GetShadowState();
    const uint32_t mode = value;
    if (state->unk0d0 != mode)
    {
        state->dirtyFlags |= 0x10;
        state->unk0d0 = mode;
    }
}

static inline void SetSampler(uint32_t slot, uint32_t addressMode, uint32_t filterMode)
{
    ShadowState_142808cd0* state = GetShadowState();
    if (state->samplerWrapModes[slot] != addressMode)
    {
        state->samplerChangedMask |= 1 << slot;
        state->samplerWrapModes[slot] = addressMode;
    }
    if (state->samplerFilters[slot] != filterMode)
    {
        state->samplerChangedMask |= 1 << slot;
        state->samplerFilters[slot] = filterMode;
    }
}

// Sets up the pass: its rasterizer state, the shader and its constants
// (viewport size, camera planes, color scale and bias), and the samplers.
bool BSImagespaceShaderSSLRRaytracing_SetupTechnique(void* pass)
{
    const bool ready = BSShader_BeginTechnique(pass, NULL, NULL, NULL, 0);
    if (ready)
        SetShadowStateD0(BSImagespaceShader_kAlphaBlendWriteMode);

    if (BSShader_pCurrentPixelShader == NULL)
        return ready;

    ShaderProgram* program = BSGraphics_Renderer_GetShaderConstantGroup(&BSGraphics_gRenderer, BSShader_pCurrentPixelShader, 0);
    const uint8_t viewportSlot = BSShader_pCurrentPixelShader->viewportSlot;
    if (viewportSlot != 0xff)
    {
        float* values = &program->constants[viewportSlot];
        values[0] = static_cast<float>(BSGraphics_RenderTargetManager_QCurrentRenderTargetWidth(&BSGraphics_gRenderTargetManager));
        values[1] = static_cast<float>(BSGraphics_RenderTargetManager_QCurrentRenderTargetHeight(&BSGraphics_gRenderTargetManager));
        const RenderCameraState* camera = BSShaderManager_spCamera;
        const float nearPlane = camera->nearPlane;
        const float farPlane = camera->farPlane;
        values[2] = nearPlane;
        values[3] = farPlane;
    }
    const uint8_t colorScaleSlot = BSShader_pCurrentPixelShader->colorScaleSlot;
    if (colorScaleSlot != 0xff)
    {
        float* values = &program->constants[colorScaleSlot];
        values[0] = DAT_1438c9d88;
        values[1] = DAT_1438c9db8;
        values[2] = DAT_1438c9dd0;
        values[3] = DAT_1438c9de8;
    }
    const uint8_t colorBiasSlot = BSShader_pCurrentPixelShader->colorBiasSlot;
    if (colorBiasSlot != 0xff)
    {
        float* values = &program->constants[colorBiasSlot];
        values[0] = DAT_1438c9e00;
        values[1] = DAT_1438c9e30;
        values[2] = DAT_1438c9da0;
        values[3] = DAT_1438c9e18;
    }

    BSGraphics_CheckCurrentThread();
    if (program->shader != NULL)
        BSGraphics_pContext->SetShader(program->shader, NULL);
    BSGraphics_CheckCurrentThread();

    ShadowState_142808cd0* state = GetShadowState();
    if (program->shader != state->activeShader)
    {
        BSGraphics_pContext->SetConstants(0, 1, program);
        state->activeShader = program->shader;
    }

    SetShadowStateA8(0);
    SetShadowStateC8(0);
    SetShadowStateD0(2);
    BSGraphics_RenderTargetManager_SetTextureRenderTarget(&BSGraphics_gRenderTargetManager, 0, 40, 0);
    BSGraphics_RenderTargetManager_SetTextureRenderTarget(&BSGraphics_gRenderTargetManager, 1, 4, 0);
    BSGraphics_RenderTargetManager_SetTextureRenderTarget(&BSGraphics_gRenderTargetManager, 2, 8, 0);
    BSGraphics_RenderTargetManager_SetTextureRenderTarget(&BSGraphics_gRenderTargetManager, 3, 2, 0);
    SetSampler(0, 0, 0);
    SetSampler(1, 0, 2);
    SetSampler(2, 0, 0);
    SetSampler(3, 0, 2);
    return ready;
}
}   // namespace f4m_142808cd0
