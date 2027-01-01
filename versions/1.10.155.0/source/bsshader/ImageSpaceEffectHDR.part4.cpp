#include "f4_common.h"
#include <math.h>
#include <stdlib.h>
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142868a30
// ImageSpaceEffectHDR::~ImageSpaceEffectHDR   imagespaceeffecthdr.cpp:103
namespace f4m_142868a40 {
extern "C" void ImageSpaceEffect_dtor(void* self);
extern "C" void* DAT_143098588;

struct Cls_142868a40 {
    void* vtable;
    uint8_t unk08[0x28];
    void** unk30;
    uint16_t unk38;
    uint16_t unk3a;
    uint16_t unk3c;
};

extern "C" void ImageSpaceEffectHDR_dtor(Cls_142868a40* self)
{
    self->vtable = &DAT_143098588;
    uint32_t esi = 0;
    uint32_t edi = 0;
    do {
        void** arr = self->unk30;
        void* rcx = arr[edi];
        if (rcx != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
            uint16_t ax = self->unk3a;
            if (esi >= ax) {
                self->unk3a = static_cast<uint16_t>(esi + 1);
            } else {
                void** arr2 = self->unk30;
                if (arr2[edi] != nullptr) {
                    self->unk3c = static_cast<uint16_t>(self->unk3c - 1);
                }
            }
            void** arr3 = self->unk30;
            arr3[edi] = nullptr;
        }
        ++esi;
        ++edi;
    } while (esi < 9);
    ImageSpaceEffect_dtor(self);
}
}   // namespace f4m_142868a40

// @f4 0x142868ae0
// ImageSpaceEffectHDR::Setup   imagespaceeffecthdr.cpp:115
namespace f4m_142868af0 {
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
extern const float fDownSample1024NoFiltering[];

static inline ShaderPass* NewShaderPass() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, 0x90, 0, false);
    return storage ? ImageSpaceShaderParam_ctor(storage) : 0;
}

void ImageSpaceEffectHDR_Setup(ImageEffect* effect, ImageManager* manager)
{
    ImageSpaceEffect_SetEffectCount(effect, 9);
    NiTArray_SetSize(&effect->targets, 3);
    {
        ShaderPass* pass = NewShaderPass();
        ImageSpaceShaderParam_SetBlurClearMode(pass);
        ImageEffectBase* const& base = manager->effects[102];
        ImageShader* shader = static_cast<ImageShader*>(base);
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        ImageSpaceShaderParam_SetPixelConstant(pass, 2, fDownSample1024, 64);
        shader->enabled = false;
        ImageSpaceEffect_SetEffect(effect, 4, *shader, pass, 0);
        effect->passes.SetAt(4, pass);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageSpaceShaderParam_SetBlurClearMode(pass);
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[104]);
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        ImageSpaceShaderParam_SetPixelConstant(pass, 2, fDownSample1024, 64);
        shader->enabled = false;
        ImageSpaceEffect_SetEffect(effect, 5, *shader, pass, 0);
        effect->passes.SetAt(5, pass);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageSpaceShaderParam_SetBlurClearMode(pass);
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[103]);
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        ImageSpaceShaderParam_SetPixelConstant(pass, 2, fDownSample1024NoFiltering, 256);
        shader->enabled = false;
        ImageSpaceEffect_SetEffect(effect, 6, *shader, pass, 0);
        effect->passes.SetAt(6, pass);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageSpaceShaderParam_SetBlurClearMode(pass);
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[108]);
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        ImageSpaceShaderParam_SetPixelConstant(pass, 3, fDownSample1024NoFiltering, 256);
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
}   // namespace f4m_142868af0

// @f4 0x142869d70
// ImageSpaceTexture::AcquireTarget   imagespacetexture.h:96
namespace f4m_142869d80 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	char pad1c[0x8];
	unsigned char u24;
};

extern char BSGraphics_gRenderTargetManager[];
unsigned char BSGraphics_RenderTargetManager_QIsAcquiredRenderTarget(void*, unsigned int);
void BSGraphics_RenderTargetManager_AcquireRenderTarget(void*, unsigned int);
unsigned char BSGraphics_RenderTargetManager_QIsAcquiredDepthStencil(void*, unsigned int);
void BSGraphics_RenderTargetManager_AcquireDepthStencil(void*, unsigned int);

void ImageSpaceTexture_AcquireTarget(Object* apThis)
{
	unsigned int v0 = apThis->u10;
	if ((int)v0 >= 0)
	{
	unsigned char r0 = BSGraphics_RenderTargetManager_QIsAcquiredRenderTarget(BSGraphics_gRenderTargetManager, v0);
	unsigned char v1 = !(unsigned char)r0;
	apThis->u24 = v1;
	if (!v1)
	{
	return;
	}
	BSGraphics_RenderTargetManager_AcquireRenderTarget(BSGraphics_gRenderTargetManager, apThis->u10);
	return;
	}
	unsigned int v2 = apThis->u14;
	if ((int)v2 >= 0)
	{
	unsigned char r2 = BSGraphics_RenderTargetManager_QIsAcquiredDepthStencil(BSGraphics_gRenderTargetManager, v2);
	unsigned char v3 = !(unsigned char)r2;
	apThis->u24 = v3;
	if (!v3)
	{
	return;
	}
	BSGraphics_RenderTargetManager_AcquireDepthStencil(BSGraphics_gRenderTargetManager, apThis->u14);
	return;
	}
	unsigned int v4 = apThis->u18;
	if ((int)v4 >= 0)
	{
	unsigned char r4 = BSGraphics_RenderTargetManager_QIsAcquiredDepthStencil(BSGraphics_gRenderTargetManager, v4);
	unsigned char v5 = !(unsigned char)r4;
	apThis->u24 = v5;
	if (v5)
	{
	BSGraphics_RenderTargetManager_AcquireDepthStencil(BSGraphics_gRenderTargetManager, apThis->u18);
	return;
	}
	}
}
}   // namespace f4m_142869d80

// @f4 0x142869e50
// ImageSpaceTexture::ReleaseTarget   imagespacetexture.h:127
namespace f4m_142869e60 {
extern "C" void BSGraphics_RenderTargetManager_ReleaseRenderTarget(void* self, int value);
extern "C" void BSGraphics_RenderTargetManager_ReleaseDepthStencil(void* self, int value);
extern "C" char BSGraphics_gRenderTargetManager;

struct Cls_142869e60 {
    uint8_t unk00[0x10];
    int32_t i10;
    int32_t i14;
    int32_t i18;
    uint8_t unk1c[0x8];
    uint8_t b24;
};

extern "C" void ImageSpaceTexture_ReleaseTarget(Cls_142869e60* self)
{
    if (self->b24 != 0) {
        if (self->i10 >= 0) {
            BSGraphics_RenderTargetManager_ReleaseRenderTarget(&BSGraphics_gRenderTargetManager, self->i10);
            self->b24 = 0;
            return;
        }
        if (self->i14 >= 0) {
            BSGraphics_RenderTargetManager_ReleaseDepthStencil(&BSGraphics_gRenderTargetManager, self->i14);
            self->b24 = 0;
            return;
        }
        if (self->i18 >= 0) {
            BSGraphics_RenderTargetManager_ReleaseDepthStencil(&BSGraphics_gRenderTargetManager, self->i18);
            self->b24 = 0;
            return;
        }
    }
    self->b24 = 0;
}
}   // namespace f4m_142869e60

// @f4 0x142869eb0
// ImageSpaceEffectHDR::Shutdown   imagespaceeffecthdr.h:63
namespace f4m_142869ec0 {
extern "C" {
    void ImageSpaceTexture_ClearTexture(void* param_rcx);
}

extern "C" {
    extern int32_t DAT_1438c9848;
    extern uint8_t ImageSpaceEffectHDR_spAdaptedLight;
    extern uint8_t ImageSpaceEffectHDR_bClearAdaptedLight;
}

void ImageSpaceEffectHDR_Shutdown()
{
    if (DAT_1438c9848 >= 0)
    {
        ImageSpaceTexture_ClearTexture(&ImageSpaceEffectHDR_spAdaptedLight);
    }

    ImageSpaceEffectHDR_bClearAdaptedLight = 0;
}
}   // namespace f4m_142869ec0

// @f4 0x142b4cf80
// `dynamic initializer for 'ImageSpaceEffectHDR::spAdaptedLight''   imagespaceeffecthdr.cpp:25
namespace f4m_142b4cf90 {
void atexit_f(void (*)());
void destroy_spAdaptedLight();

void init_spAdaptedLight()
{
    atexit_f(destroy_spAdaptedLight);
}
}   // namespace f4m_142b4cf90

// @f4 0x142c0a250
// `dynamic atexit destructor for 'ImageSpaceEffectHDR::spAdaptedLight''
namespace f4m_142c0a260 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ImageSpaceEffectHDR_spAdaptedLight;
void ImageSpaceTexture_dtor(void *object);

void destroy_spAdaptedLight() { ImageSpaceTexture_dtor(&ImageSpaceEffectHDR_spAdaptedLight); }
}   // namespace f4m_142c0a260
