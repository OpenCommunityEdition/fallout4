#include "f4_common.h"
#include <math.h>
#include <stdlib.h>
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1428689e0
// ImageSpaceEffectHDR::ImageSpaceEffectHDR   imagespaceeffecthdr.cpp:97
namespace f4m_1428689f0 {
extern "C" void ImageSpaceEffect_ctor(void* self);
extern "C" void NiTArray_SetSize(void* self, int mode);
extern "C" void* DAT_143098588;
extern "C" uint8_t DAT_1438c9868;

struct ImageSpaceEffectHDR_1428689f0 {
    void* vtable;
    uint8_t flag08;
    uint8_t unk09[0x37];
    uint8_t unk40[0x10];
};

extern "C" ImageSpaceEffectHDR_1428689f0* ImageSpaceEffectHDR_ctor(ImageSpaceEffectHDR_1428689f0* self)
{
    ImageSpaceEffect_ctor(self);
    self->vtable = &DAT_143098588;
    NiTArray_SetSize(&self->unk40, 3);
    self->flag08 = (DAT_1438c9868 == 0) ? 1 : 0;
    return self;
}
}   // namespace f4m_1428689f0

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

// @f4 0x142869a20
// ImageSpaceEffectHDR::ClearAdaptedLight   imagespaceeffecthdr.cpp:416
namespace f4m_142869a30 {
extern "C" {
    void ImageSpaceTexture_ClearTexture(void* param_rcx);
}

extern "C" {
    extern int32_t DAT_1438c9848;
    extern uint8_t ImageSpaceEffectHDR_spAdaptedLight;
    extern uint8_t ImageSpaceEffectHDR_bClearAdaptedLight;
}

void ImageSpaceEffectHDR_ClearAdaptedLight()
{
    if (DAT_1438c9848 >= 0)
    {
        ImageSpaceTexture_ClearTexture(&ImageSpaceEffectHDR_spAdaptedLight);
    }

    ImageSpaceEffectHDR_bClearAdaptedLight = 0;
}
}   // namespace f4m_142869a30

// @f4 0x142869a50
// ImageSpaceEffectHDR::UpdateParams   imagespaceeffecthdr.cpp:426
namespace f4m_142869a60 {
class BSTriShape;
class ImageSpaceEffectParam;
class ImageSpaceManager;
struct EffectDesc;
class ImageSpaceTexture;

// src: CommonLibF4 ImageSpaceEffect interface and array layout.
template<class T>
struct EffectArray {
    void* vtable;
    T* data;
    uint16_t capacity, end, size, growBy;
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape*, ImageSpaceEffectParam*);
    virtual void Dispatch(ImageSpaceEffectParam*, bool, uint32_t, EffectDesc*);
    virtual void Setup(ImageSpaceManager*, ImageSpaceEffectParam*);
    virtual void Shutdown();
    virtual void BorrowTextures(ImageSpaceEffectParam*);
    virtual void ReturnTextures();
    virtual void UpdateComputeShaderParam(uint32_t);
    virtual bool IsActive();
    virtual bool UpdateParams(ImageSpaceEffectParam*);

    bool isActive, paramsChanged;
    EffectArray<ImageSpaceEffect*> effectList;
    EffectArray<ImageSpaceEffectParam*> effectParamList;
    EffectArray<ImageSpaceTexture*> textures;
    EffectArray<ImageSpaceTexture*> vsTextures;
    EffectArray<void*> effectInputs;
    EffectArray<int32_t*> effectOutput;
    bool isComputeShader;
    uint32_t nbOutput;
    bool useDynamicResolution;
};

class ImageSpaceEffectHDR : public ImageSpaceEffect {
public:
    virtual bool UpdateParams(ImageSpaceEffectParam*);
};

struct HDRSettings {
    float eyeAdaptSpeed, bloomBlurRadius, bloomThreshold, bloomScale;
    float receiveBloomThreshold, white, sunlightScale, skyScale, eyeAdaptStrength;
};
struct CinematicSettings { float saturation, brightness, contrast; };
struct ColorOverlay { float amount, r, g, b; };
class ImageSpaceManager {
public:
    uint8_t managerState[0x80];
    HDRSettings hdr;
    CinematicSettings cinematic;
    ColorOverlay tint;
    float depthOfField[6];
    ColorOverlay fade;
};
struct ImageSpaceTextureState {
    uint8_t state[0x10];
    int target;
};

extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern bool ImageSpaceEffectHDR_bEditor, ImageSpaceEffectHDR_bClearAdaptedLight;
extern ImageSpaceTextureState ImageSpaceEffectHDR_spAdaptedLight;
extern float DAT_143850cb8, DAT_143850cbc, DAT_146721b9c;
void ImageSpaceTexture_ClearTexture(ImageSpaceTextureState*);
void ImageSpaceShaderParam_SetPixelConstant_2(ImageSpaceEffectParam*, int index, float x, float y, float z, float w);
void ImageSpaceShaderParam_SetBlurClearMode(ImageSpaceEffectParam*);

// src: ImageSpaceEffectHDR RTTI, UpdateParams virtual slot and CommonLibF4 image-space settings.
bool ImageSpaceEffectHDR::UpdateParams(ImageSpaceEffectParam*)
{
    if (ImageSpaceEffectHDR_bEditor) {
        if (ImageSpaceEffectHDR_spAdaptedLight.target >= 0)
            ImageSpaceTexture_ClearTexture(&ImageSpaceEffectHDR_spAdaptedLight);
        ImageSpaceEffectHDR_bClearAdaptedLight = false;
    }

    const ImageSpaceManager& settings = *ImageSpaceManager_pInstance;
    float saturation = settings.cinematic.saturation;
    float brightness = settings.cinematic.brightness;
    float contrast = settings.cinematic.contrast;
    float tintAmount = settings.tint.amount;
    float red = settings.tint.r, green = settings.tint.g, blue = settings.tint.b;
    float fadeAmount = settings.fade.amount;
    float fadeRed = settings.fade.r, fadeGreen = settings.fade.g, fadeBlue = settings.fade.b;

    float blur = settings.hdr.bloomBlurRadius;
    float threshold = settings.hdr.receiveBloomThreshold;
    float white = settings.hdr.white;
    float strength = settings.hdr.eyeAdaptStrength;
    if (blur > 1.0f)
        blur = 0.02f;
    ImageSpaceEffectParam* pass;
    if (fadeAmount > 0.0f) {
        pass = effectParamList.data[3];
        ImageSpaceShaderParam_SetPixelConstant_2(pass, 4, fadeRed, fadeGreen, fadeBlue, fadeAmount);
    } else {
        pass = effectParamList.data[2];
    }
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 0, threshold, white, strength, blur);
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 1, saturation, 0.0f, contrast, brightness);
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 2, red, green, blue, tintAmount);
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 3, DAT_143850cb8, DAT_143850cbc, 1.0f / DAT_143850cb8, 1.0f / DAT_143850cbc);

    ImageSpaceEffectParam* adapt = effectParamList.data[8];
    float frameTime = DAT_146721b9c;
    ImageSpaceShaderParam_SetBlurClearMode(adapt);
    float fraction = 1.0f - powf(1.0f - ImageSpaceManager_pInstance->hdr.eyeAdaptSpeed * 0.01f, frameTime * 30.0f);
    ImageSpaceShaderParam_SetPixelConstant_2(adapt, 1, 0.0f, 0.0f, fraction, fraction);
    return true;
}
}   // namespace f4m_142869a60

// @f4 0x142869d10
// ImageSpaceEffectHDR::`scalar deleting destructor'
namespace f4m_142869d20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectHDR_dtor(void*, int);

void* ImageSpaceEffectHDR_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ImageSpaceEffectHDR_dtor(apArg1, apArg2);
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
}   // namespace f4m_142869d20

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
