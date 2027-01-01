#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <emmintrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x1428d65c0
// ImageSpaceEffectHUDGlass::KillSDM   imagespaceeffecthudglass.cpp:354
namespace f4m_1428d65d0 {
// Does nothing (an empty override or callback).
void ImageSpaceEffectHUDGlass_KillSDM()
{
}
}   // namespace f4m_1428d65d0

// @f4 0x1428d65d0
// ImageSpaceEffectHUDGlass::ImageSpaceEffectHUDGlass   imagespaceeffecthudglass.cpp:87
namespace f4m_1428d65e0 {
struct ImageSpaceTexture;
struct BSDynamicTriShape;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint8_t BSGraphics_gRenderer; // the renderer
extern ImageSpaceTexture DAT_1438cbab0; // Blur1Tex
extern ImageSpaceTexture DAT_1438cbad8; // Blur2Tex
extern void* DAT_14309e1a8[]; // ImageSpaceEffectHUDGlass vtable

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateAligned(size_t size, uint32_t alignment)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, alignment, true);
}

// NiTArray<ImageSpaceTexture*>: the element setter is inline.
struct ImageSpaceTextureArray
{
    void* vtable;
    ImageSpaceTexture** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;

    void SetAt(uint32_t index, ImageSpaceTexture* element)
    {
        if (index >= m_usSize) {
            m_usSize = static_cast<uint16_t>(index + 1);
            if (element)
                ++m_usESize;
        } else if (element && !m_pBase[index]) {
            ++m_usESize;
        }
        m_pBase[index] = element;
    }
};

struct ImageSpaceEffectHUDGlass
{
    void** vtable;
    uint8_t effectData[0x38];
    ImageSpaceTextureArray textures;
    uint8_t effectState[0x50];
    bool bIsActive;
    uint8_t unkA9[7];
    bool bClearMode;
    uint32_t uiCurrentGeometry;
    BSDynamicTriShape* pGeometry[5];
    BSDynamicTriShape* pClearGeometry[5];
    const void* pUIShaderFXInfoArray;
    bool UsedQuads;
};

void ImageSpaceEffect_ctor(ImageSpaceEffectHUDGlass* effect);
void NiTArray_SetSize(ImageSpaceTextureArray* textures, uint32_t size);
void ImageSpaceTexture_SetTextureRenderTarget(ImageSpaceTexture* texture, uint32_t format);
void ImageSpaceEffect_SetEffectCount(ImageSpaceEffectHUDGlass* effect, int32_t count);
BSDynamicTriShape* BSDynamicTriShape_ctor(void* memory, uint64_t vertexDesc, uint32_t vertexCount, uint32_t triangleCount, uint32_t dataSize);
void* BSGraphics_Renderer_CreateDynamicTriShape(void* renderer, uint64_t vertexDesc, uint32_t vertexCount);
void BSGeometry_SetRendererData(BSDynamicTriShape* shape, void* rendererData);

inline BSDynamicTriShape* CreateQuadGeometry(uint64_t vertexDesc)
{
    void* memory = AllocateAligned(0x1b0, 0x10);
    BSDynamicTriShape* shape = memory ? BSDynamicTriShape_ctor(memory, vertexDesc, 0x400, 0x200, 0x3000) : 0;
    return shape;
}

// Builds the HUD glass effect: two blur textures and five pairs of dynamic quad shapes.
ImageSpaceEffectHUDGlass* ImageSpaceEffectHUDGlass_ctor(ImageSpaceEffectHUDGlass* effect)
{
    ImageSpaceEffect_ctor(effect);
    effect->vtable = DAT_14309e1a8;
    effect->pUIShaderFXInfoArray = 0;
    effect->UsedQuads = false;

    NiTArray_SetSize(&effect->textures, 4);
    ImageSpaceTexture_SetTextureRenderTarget(&DAT_1438cbab0, 0x18);
    ImageSpaceTexture_SetTextureRenderTarget(&DAT_1438cbad8, 0x19);
    effect->textures.SetAt(2, &DAT_1438cbab0);
    effect->textures.SetAt(3, &DAT_1438cbad8);
    ImageSpaceEffect_SetEffectCount(effect, 8);

    const uint64_t vertexDesc = 0x840000002000030ull;
    for (size_t index = 0; index < 5; ++index) {
        effect->pGeometry[index] = CreateQuadGeometry(vertexDesc);
        BSGeometry_SetRendererData(effect->pGeometry[index], BSGraphics_Renderer_CreateDynamicTriShape(&BSGraphics_gRenderer, vertexDesc, 0x400));
        effect->pClearGeometry[index] = CreateQuadGeometry(vertexDesc);
        BSGeometry_SetRendererData(effect->pClearGeometry[index], BSGraphics_Renderer_CreateDynamicTriShape(&BSGraphics_gRenderer, vertexDesc, 0x400));
    }

    effect->bIsActive = false;
    effect->bClearMode = false;
    effect->uiCurrentGeometry = 0;
    return effect;
}
}   // namespace f4m_1428d65e0

// @f4 0x1428d6800
// ImageSpaceEffectHUDGlass::~ImageSpaceEffectHUDGlass   imagespaceeffecthudglass.cpp:109
namespace f4m_1428d6810 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    uint8_t pad38[0x2];
    unsigned short m3a; // +0x3a
    unsigned short m3c; // +0x3c
};

struct Object2
{
    virtual void vf0(int);
};

extern unsigned char DAT_14309e1a8[];
void ImageSpaceEffect_dtor(void*);

void ImageSpaceEffectHUDGlass_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_14309e1a8;
    int cur = 0;
    do
    {
        if ((*(void**)((uint8_t*)apArg1->m30 + (((unsigned __int64)(unsigned int)cur) * 8))) != 0)
        {
            Object2* sub = (Object2*)(*(void**)((uint8_t*)apArg1->m30 + (((unsigned __int64)(unsigned int)cur) * 8)));
            sub->vf0(1);
            if ((unsigned int)cur >= (unsigned int)apArg1->m3a)
            {
                apArg1->m3a = cur + 1;
            }
            else
            {
                if ((*(void**)((uint8_t*)apArg1->m30 + (((unsigned __int64)(unsigned int)cur) * 8))) != 0)
                {
                    apArg1->m3c += 0xffff;
                }
            }
            (*(void**)((uint8_t*)apArg1->m30 + (((unsigned __int64)(unsigned int)cur) * 8))) = 0;
        }
        cur = cur + 1;
    } while ((cur) < 8);
    ImageSpaceEffect_dtor(apArg1);
}
}   // namespace f4m_1428d6810

// @f4 0x1428d68b0
// ImageSpaceEffectHUDGlass::SetupHelper   imagespaceeffecthudglass.cpp:121
namespace f4m_1428d68c0 {
// MemoryManager instance storage  // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned* fence);
// MemoryManager::Allocate  // src: PDB 1.10.155
extern void* MemoryManager_Allocate(unsigned char* buffer, __int64 size, unsigned int flags, bool clear);
// ImageSpaceShaderParam constructor  // src: PDB 1.10.155
extern void* ImageSpaceShaderParam_ctor(void* block);
// ImageSpaceShaderParam::SetBlurClearMode  // src: PDB 1.10.155
extern void ImageSpaceShaderParam_SetBlurClearMode(void* param);
// ImageSpaceShaderParam::ResizeConstantGroup  // src: PDB 1.10.155
extern void ImageSpaceShaderParam_ResizeConstantGroup(void* param, unsigned int vertexSize, unsigned int pixelSize);
// ImageSpaceEffect::SetEffect  // src: PDB 1.10.155
extern void ImageSpaceEffect_SetEffect(void* self, unsigned int index, void* effect, void* param, unsigned int destTarget);
// ImageSpaceEffect::SetEffectInputs  // src: PDB 1.10.155
extern void ImageSpaceEffect_SetEffectInputs(void* self, unsigned int index, unsigned int input, unsigned int filter);
extern void ImageSpaceEffect_SetEffectInputs_2(void* self, unsigned int index, unsigned int input1, unsigned int input2, unsigned int filter1, unsigned int filter2);

struct ImageSpaceEffect;
struct ImageSpaceShaderParam;

// NiTArray<ImageSpaceEffect *>  // src: PDB 1.10.155
struct EffectArray {
    void* vftable;              // 0x00
    ImageSpaceEffect** m_pBase; // 0x08
    unsigned short m_usMaxSize; // 0x10
    unsigned short m_usSize;    // 0x12
    unsigned short m_usESize;   // 0x14
    unsigned short m_usGrowBy;  // 0x16
};

// NiTArray<ImageSpaceEffectParam *>  // src: PDB 1.10.155
struct ParamArray {
    void* vftable;  // 0x00
    void** m_pBase; // 0x08
    unsigned short m_usMaxSize; // 0x10
    unsigned short m_usSize;    // 0x12
    unsigned short m_usESize;   // 0x14
    unsigned short m_usGrowBy;  // 0x16
};

// ImageSpaceEffect  // src: PDB 1.10.155
struct ImageSpaceEffect {
    void* vftable;             // 0x00
    char pad[0x08];            // 0x08
    EffectArray pEffectList;   // 0x10
    ParamArray pEffectParamList; // 0x28
    ParamArray pTextures;      // 0x40
    char tail[0x58];           // 0x58
};

// Constant group state following an effect's texture array  // src: PDB 1.10.155
struct EffectConstants {
    char pad0[0x1c0];        // 0x000
    unsigned char bClear;    // 0x1c0
    char pad1[0x2f];         // 0x1c1
    unsigned int uiVSize;    // 0x1f0
    char pad2[0x14];         // 0x1f4
    unsigned int uiPSize;    // 0x208
};

// ImageSpaceManager  // src: PDB 1.10.155
struct ImageSpaceManager {
    char pad0[0x10];          // 0x00
    EffectArray pEffectList;  // 0x10
    char tail[0x100];         // 0x28
};

// ImageSpaceEffectHUDGlass  // src: PDB 1.10.155
struct ImageSpaceEffectHUDGlass {
    char pad0[0x28];              // 0x00
    ParamArray pEffectParamList;  // 0x28
    char tail[0x100];             // 0x40

    ImageSpaceShaderParam* SetupHelper(ImageSpaceManager* apManager, unsigned int auiIndex,
        unsigned int auiEffectIndex, unsigned int auiDestTarget,
        unsigned int auiInputTarget1, unsigned int auiInputTarget2);
};

// ImageSpaceEffectHUDGlass::SetupHelper  // src: PC_PDB_2019 0x1428d68c0
ImageSpaceShaderParam* ImageSpaceEffectHUDGlass::SetupHelper(
    ImageSpaceManager* apManager,
    unsigned int auiIndex,
    unsigned int auiEffectIndex,
    unsigned int auiDestTarget,
    unsigned int auiInputTarget1,
    unsigned int auiInputTarget2)
{
    if (DAT_1438cce00 != 2u)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    void* block = MemoryManager_Allocate(DAT_1438cc980, 0x90, 0, false);
    void*** pTextureBases = nullptr;
    ImageSpaceShaderParam* param;
    if (block != nullptr)
        param = (ImageSpaceShaderParam*)ImageSpaceShaderParam_ctor(block);
    else
        param = nullptr;
    ImageSpaceShaderParam_SetBlurClearMode(param);

    ImageSpaceEffect* effect = apManager->pEffectList.m_pBase[auiEffectIndex];
    if (effect != nullptr)
        pTextureBases = &effect[-2].pTextures.m_pBase;

    unsigned int vertexSize = ((EffectConstants*)pTextureBases)->uiVSize - 1u;
    unsigned int pixelSize = ((EffectConstants*)pTextureBases)->uiPSize;
    ((EffectConstants*)pTextureBases)->bClear = 0;
    ImageSpaceShaderParam_ResizeConstantGroup(param, vertexSize, pixelSize);

    if (auiIndex >= this->pEffectParamList.m_usSize) {
        this->pEffectParamList.m_usSize = (unsigned short)(auiIndex + 1u);
        if (param != nullptr)
            ++this->pEffectParamList.m_usESize;
    } else {
        if (param != nullptr) {
            if (this->pEffectParamList.m_pBase[auiIndex] == nullptr)
                ++this->pEffectParamList.m_usESize;
        } else if (this->pEffectParamList.m_pBase[auiIndex] != nullptr) {
            --this->pEffectParamList.m_usESize;
        }
    }
    this->pEffectParamList.m_pBase[auiIndex] = param;
    ImageSpaceEffect_SetEffect(this, auiIndex, (void*)(pTextureBases + 35), param, auiDestTarget);

    if (auiInputTarget1 != 0xffffffffu) {
        if (auiInputTarget2 == 0xffffffffu)
            ImageSpaceEffect_SetEffectInputs(this, auiIndex, auiInputTarget1, 1u);
        else
            ImageSpaceEffect_SetEffectInputs_2(this, auiIndex, auiInputTarget1, auiInputTarget2, 1u, 1u);
    }
    return param;
}
}   // namespace f4m_1428d68c0

// @f4 0x1428d6a20
// ImageSpaceEffectHUDGlass::Setup   imagespaceeffecthudglass.cpp:142
namespace f4m_1428d6a30 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

extern unsigned char fDownSample1024[];
void* NiTArray_SetSize(void*, int);
void ImageSpaceShaderParam_SetPixelConstant(void*, int, void*, int);
void* ImageSpaceEffect_SetEffectCount(void*, int);
void* ImageSpaceEffectHUDGlass_SetupHelper(void*, void*, int, int, int, int, int);

void ImageSpaceEffectHUDGlass_Setup(Object* apArg1, void* apArg2)
{
    ImageSpaceEffect_SetEffectCount(apArg1, 8);
    NiTArray_SetSize(&apArg1->m40, 4);
    ImageSpaceEffectHUDGlass_SetupHelper(apArg1, apArg2, 0, 0x9d, 0, 1, -1);
    void* result4 = ImageSpaceEffectHUDGlass_SetupHelper(apArg1, apArg2, 0 + 1, 0 + 0x66, 2, 0, -1);
    ImageSpaceEffectHUDGlass_SetupHelper(apArg1, apArg2, 0 + 2, 0x9e, 3, 2, -1);
    ImageSpaceEffectHUDGlass_SetupHelper(apArg1, apArg2, 0 + 3, 0x9f, 2, 3, -1);
    ImageSpaceEffectHUDGlass_SetupHelper(apArg1, apArg2, 0 + 4, 0x9c, 1, 0, 2);
    ImageSpaceEffectHUDGlass_SetupHelper(apArg1, apArg2, 0 + 5, 0 + 0x48, 0, 1, -1);
    ImageSpaceEffectHUDGlass_SetupHelper(apArg1, apArg2, 0 + 7, 0xce, 0, -1, -1);
    ImageSpaceShaderParam_SetPixelConstant(result4, 0 + 2, fDownSample1024, 0 + 0x40);
}
}   // namespace f4m_1428d6a30

// @f4 0x1428d6bb0
// ImageSpaceEffectHUDGlass::Render   imagespaceeffecthudglass.cpp:274
namespace f4m_1428d6bc0 {
// ImageSpaceEffectHUDGlass::Render  // src: PDB 1.10.155

extern "C" const char DAT_14309e280[];    // "HUDGlass Clear"
extern "C" void* BSGraphics_pDefaultContext;           // BSGraphics::pDefaultContext  // src: CommonLibF4
extern "C" unsigned char BSGraphics_gRenderer[]; // BSGraphics::gRenderer  // src: PDB 1.10.155
extern "C" unsigned tls_index;        // _tls_index  // src: PDB 1.10.155

namespace BSGraphics
{
enum RasterStateCullMode : int
{
    RASTER_STATE_CULL_MODE_NONE = 0,
    RASTER_STATE_CULL_MODE_BACK = 1,
    RASTER_STATE_CULL_MODE_FRONT = 2,
};

struct RendererShadowState
{
    int uiDirty;                                          // 0x00
    char pad_0004[0x10];                                  // 0x04
    int uiPSTextureDirty;                                 // 0x14
    char pad_0018[0xA4];                                  // 0x18
    BSGraphics::RasterStateCullMode eRasterStateCullMode; // 0xBC
    char pad_00C0[0x320];                                 // 0xC0
    void* pPSTexture[16];                                 // 0x3E0
};

struct Context
{
    char pad_0000[0x1B70];
    RendererShadowState ShadowState;                      // 0x1B70
};
}

extern "C" __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext; // BSGraphics::pCurrentContext  // src: PDB 1.10.155

struct BSDynamicTriShape;
struct ImageSpaceEffectParam;

struct ImageSpaceManager
{
    char pad_0000[0x30];
    BSDynamicTriShape* spScreenTriShapeColors;            // 0x30
};
extern "C" ImageSpaceManager* ImageSpaceManager_pInstance;

struct ImageSpaceEffect
{
    virtual ~ImageSpaceEffect();                          // slot 0
    virtual void Render(BSDynamicTriShape* apGeometry, ImageSpaceEffectParam* apParam); // slot 1
    virtual void Dispatch();                              // slot 2
    virtual void Setup();                                 // slot 3
    virtual void Shutdown();                              // slot 4
    virtual void BorrowTextures();                        // slot 5
    virtual void ReturnTextures();                        // slot 6
    virtual void UpdateComputeShaderParam();              // slot 7
    virtual bool IsActive();                              // slot 8
    virtual bool UpdateParams(ImageSpaceEffectParam* apParam); // slot 9
    virtual bool SetRenderStates();                       // slot 10
    virtual bool RestoreRenderStates();                   // slot 11

    bool bIsActive;                                       // 0x08
    bool bParamsChanged;                                  // 0x09
    char pad_000A[6];                                     // 0x0A
    void* pEffectList_vtbl;                               // 0x10
    ImageSpaceEffect** pEffectList_base;                  // 0x18
    char pad_0020[0x10];                                  // 0x20
    ImageSpaceEffectParam** pEffectParamList_base;        // 0x30
    char pad_0038[0x78];                                  // 0x38
};

struct ImageSpaceEffectHUDGlass : ImageSpaceEffect
{
    bool bClearMode;                                      // 0xB0
    unsigned int uiCurrentGeoemtry;                       // 0xB4
    BSDynamicTriShape* pGeometry[5];                      // 0xB8
    BSDynamicTriShape* pClearGeometry[5];                 // 0xE0

    // src: PDB 1.10.155
    void Render(BSDynamicTriShape* apGeometry, ImageSpaceEffectParam* apParam);
};

// BSGraphics::Renderer::PushDebugMarker  // src: PDB 1.10.155
extern "C" void BSGraphics_Renderer_PushDebugMarker(void* apRenderer, const char* apText);

// BSGraphics::Renderer::PopDebugMarker  // src: PDB 1.10.155
extern "C" void BSGraphics_Renderer_PopDebugMarker(void* apRenderer);

// ImageSpaceEffect::ApplyEffectTextures  // src: PDB 1.10.155
extern "C" void ImageSpaceEffect_ApplyEffectTextures(ImageSpaceEffect* apEffect, unsigned int auiStage);

// ImageSpaceEffectHUDGlass::UpdateGeometry  // src: PDB 1.10.155
extern "C" bool ImageSpaceEffectHUDGlass_UpdateGeometry(ImageSpaceEffectHUDGlass* apThis, BSDynamicTriShape* apGeometry);

// src: PDB 1.10.155
void ImageSpaceEffectHUDGlass::Render(BSDynamicTriShape* apGeometry, ImageSpaceEffectParam* apParam)
{
    if (this->bClearMode)
    {
        if (++this->uiCurrentGeoemtry == 5)
            this->uiCurrentGeoemtry = 0;
    }

    BSDynamicTriShape* shape = this->bClearMode ? this->pClearGeometry[this->uiCurrentGeoemtry] : this->pGeometry[this->uiCurrentGeoemtry];
    if (!ImageSpaceEffectHUDGlass_UpdateGeometry(this, shape))
    {
        shape = ImageSpaceManager_pInstance->spScreenTriShapeColors;
    }

    if (this->bClearMode)
    {
        BSGraphics_Renderer_PushDebugMarker(BSGraphics_gRenderer, DAT_14309e280);
        ImageSpaceEffect_ApplyEffectTextures(this, 7);

        for (int i = 0; i < 15; ++i)
        {
            BSGraphics::RendererShadowState* shadowState;
            if (BSGraphics_pCurContext != nullptr)
                shadowState = &BSGraphics_pCurContext->ShadowState;
            else
                shadowState = &((BSGraphics::Context*)BSGraphics_pDefaultContext)->ShadowState;

            if (shadowState->pPSTexture[i] != nullptr)
            {
                shadowState->pPSTexture[i] = nullptr;
                shadowState->uiPSTextureDirty |= (1 << i);
            }
        }

        ImageSpaceEffect* effect = this->pEffectList_base[7];
        BSGraphics::RendererShadowState* shadowState;
        if (BSGraphics_pCurContext != nullptr)
            shadowState = &BSGraphics_pCurContext->ShadowState;
        else
            shadowState = &((BSGraphics::Context*)BSGraphics_pDefaultContext)->ShadowState;

        if (shadowState->eRasterStateCullMode != BSGraphics::RASTER_STATE_CULL_MODE_NONE)
        {
            shadowState->uiDirty |= 8;
            shadowState->eRasterStateCullMode = BSGraphics::RASTER_STATE_CULL_MODE_NONE;
        }

        effect->Render(shape, this->pEffectParamList_base[7]);

        if (BSGraphics_pCurContext != nullptr)
            shadowState = &BSGraphics_pCurContext->ShadowState;
        else
            shadowState = &((BSGraphics::Context*)BSGraphics_pDefaultContext)->ShadowState;

        if (shadowState->eRasterStateCullMode != BSGraphics::RASTER_STATE_CULL_MODE_BACK)
        {
            shadowState->uiDirty |= 8;
            shadowState->eRasterStateCullMode = BSGraphics::RASTER_STATE_CULL_MODE_BACK;
        }

        BSGraphics_Renderer_PopDebugMarker(BSGraphics_gRenderer);
    }
    else
    {
        this->UpdateParams(apParam);

        for (int i = 0; i < 5; ++i)
        {
            ImageSpaceEffect_ApplyEffectTextures(this, i);

            ImageSpaceEffect* effect = this->pEffectList_base[i];

            BSGraphics::RendererShadowState* shadowState;
            if (BSGraphics_pCurContext != nullptr)
                shadowState = &BSGraphics_pCurContext->ShadowState;
            else
                shadowState = &((BSGraphics::Context*)BSGraphics_pDefaultContext)->ShadowState;

            if (shadowState->eRasterStateCullMode != BSGraphics::RASTER_STATE_CULL_MODE_NONE)
            {
                shadowState->uiDirty |= 8;
                shadowState->eRasterStateCullMode = BSGraphics::RASTER_STATE_CULL_MODE_NONE;
            }

            BSDynamicTriShape* renderGeo = shape;
            if (i == 1)
            {
                renderGeo = apGeometry;
            }
            else if ((unsigned int)(i - 2) <= 1 && shape != apGeometry)
            {
                renderGeo = this->pClearGeometry[this->uiCurrentGeoemtry];
            }

            effect->Render(renderGeo, this->pEffectParamList_base[i]);

            if (BSGraphics_pCurContext != nullptr)
                shadowState = &BSGraphics_pCurContext->ShadowState;
            else
                shadowState = &((BSGraphics::Context*)BSGraphics_pDefaultContext)->ShadowState;

            if (shadowState->eRasterStateCullMode != BSGraphics::RASTER_STATE_CULL_MODE_BACK)
            {
                shadowState->uiDirty |= 8;
                shadowState->eRasterStateCullMode = BSGraphics::RASTER_STATE_CULL_MODE_BACK;
            }
        }
    }
}
}   // namespace f4m_1428d6bc0

// @f4 0x1428d6e50
// ImageSpaceEffectHUDGlass::UpdateParams   imagespaceeffecthudglass.cpp:329
namespace f4m_1428d6e60 {
// src: PC_PDB_2019 (class name)
class ImageSpaceTexture {
public:
    void GetDimensions(int& aiWidth, int& aiHeight) const;
};

// src: PC_PDB_2019 (class name)
class ImageSpaceShaderParam {
public:
    void SetPixelConstant(int aiIndex, float afX, float afY, float afZ, float afW);
};

// src: PC_PDB_2019 (class name)
class ImageSpaceEffectParam;

extern float DAT_143850cb8;   // dynamic resolution width scale
extern float DAT_143850cbc;   // dynamic resolution height scale

// src: PC_PDB_2019 (class name)
class ImageSpaceEffectHUDGlass {
public:
    virtual bool UpdateParams(ImageSpaceEffectParam* apParam);

    uint8_t unk08[0x30 - 0x08];
    ImageSpaceShaderParam** pShaderParams;   // BSTArray data
    uint8_t unk38[0x48 - 0x38];
    ImageSpaceTexture** pTextures;           // BSTArray data
};

extern float DAT_1467334a0;   // fSrcWidth
extern float DAT_1467334a4;   // fSrcHeight

// src: PC_PDB_2019 0x1428d6e60
bool ImageSpaceEffectHUDGlass::UpdateParams(ImageSpaceEffectParam* apParam)
{
    const float fOne = 1.0f;
    const float fZero = 0.0f;
    int iwidth;
    int iheight;
    pTextures[1]->GetDimensions(iwidth, iheight);
    DAT_1467334a0 = fOne / static_cast<float>(iwidth);
    DAT_1467334a4 = fOne / static_cast<float>(iheight);
    ImageSpaceShaderParam* param = pShaderParams[1];
    param->SetPixelConstant(1, DAT_1467334a0, DAT_1467334a4, fZero, fZero);
    param->SetPixelConstant(0, DAT_143850cb8, DAT_143850cbc, 2.0f / (static_cast<float>(iwidth) * DAT_143850cb8),
                            2.0f / (static_cast<float>(iheight) * DAT_143850cbc));

    pTextures[2]->GetDimensions(iwidth, iheight);
    const float fWidth = static_cast<float>(iwidth);
    const float fHeight = static_cast<float>(iheight);
    pShaderParams[3]->SetPixelConstant(0, fOne / fWidth, fOne / fHeight, fZero, fZero);
    pShaderParams[2]->SetPixelConstant(0, fOne / fWidth, fOne / fHeight, fZero, fZero);
    return false;
}
}   // namespace f4m_1428d6e60

// @f4 0x1428d6fe0
// ImageSpaceEffectHUDGlass::UpdateGeometry   imagespaceeffecthudglass.cpp:158
namespace f4m_1428d6ff0 {
struct ScreenElement {
  float bounds[4];
  float parameters[8];
  float red, green, blue, alpha;
  unsigned mode, flags;
  unsigned trailing[2];
  static unsigned channel(float value) {
    return static_cast<unsigned>(value * 255.0f);
  }
  static unsigned byteValue(float value) {
    return static_cast<unsigned char>(channel(value));
  }
  static unsigned finishColor(unsigned ab, unsigned g, unsigned r) {
    return (((ab << 8) | g) << 8) | r;
  }
  unsigned packedColor() const {
    return hasAlpha() ? finishColor(((channel(alpha) << 8) | byteValue(blue)),
                                    byteValue(green), byteValue(red))
                      : finishColor((0xffffff00u | channel(blue)),
                                    byteValue(green), byteValue(red));
  }

  bool hasAlpha() const { return ((flags >> 3) & 1) != 0; }
};

struct ScreenElements {
  ScreenElement *data;
  unsigned capacity;
  unsigned allocatorState;
  unsigned size;
};

struct HUDGlassPass {
  char passState[0xb0];
  bool enlarged;
  char renderState[0x57];
  ScreenElements *elements;
  bool active;
};

struct QuadBuffer {
  char geometry[0x160];
  unsigned triangleCount;
  char drawState[0x10];
  unsigned firstTriangle;
};

struct QuadVertex {
  unsigned short x, y, z, w;
  unsigned color;
  void set(unsigned short horizontal, unsigned short vertical,
           unsigned short scale, unsigned rgba) {
    x = horizontal;
    y = vertical;
    z = 0;
    w = scale;
    color = rgba;
  }
};

extern bool DAT_1438cbb08, b49909_warnOnce;
extern float DAT_1438cbb38, DAT_1467334a0, DAT_1467334a4;
extern const __m128 DAT_14309e210, DirectX_g_XMNegativeOne, DAT_14309e220;
extern QuadVertex *BSDynamicTriShape_LockDynamicData(QuadBuffer *);
extern void BSDynamicTriShape_UnlockDynamicData(QuadBuffer *);
extern unsigned short DirectX_PackedVector_XMConvertFloatToHalf(float);

bool ImageSpaceEffectHUDGlass_UpdateGeometry(HUDGlassPass *pass, QuadBuffer *buffer) {
  pass->active = false;
  ScreenElements *elements = pass->elements;
  if (elements && elements->size && DAT_1438cbb08) {
    pass->active = true;
    float scale = pass->enlarged ? 2.0f : 1.0f;
    unsigned count = elements->size;
    scale *= DAT_1438cbb38;
    __declspec(align(16)) float expansion[4] = {
        -(DAT_1467334a0 * scale), DAT_1467334a0 * scale,
        -(DAT_1467334a4 * scale), DAT_1467334a4 * scale};
    __m128 offset = _mm_load_ps(expansion);
    if (count > 256)
      count = 256;
    if (b49909_warnOnce)
      b49909_warnOnce = elements->size > 256 ? false : b49909_warnOnce;
    __m128 bounds[256];
    for (unsigned i = 0; i < count; ++i)
      bounds[i] = _mm_add_ps(_mm_loadu_ps(elements->data[i].bounds), offset);

    buffer->triangleCount = count * 2 < 2 ? 2 : count * 2;
    QuadVertex *vertices = BSDynamicTriShape_LockDynamicData(buffer);
    if (vertices) {
      unsigned one = DirectX_PackedVector_XMConvertFloatToHalf(1.0f);
      for (unsigned i = 0; i < count; ++i) {
        __m128 clip = _mm_mul_ps(
            _mm_add_ps(_mm_mul_ps(DAT_14309e210, bounds[i]), DirectX_g_XMNegativeOne),
            DAT_14309e220);
        unsigned short left = DirectX_PackedVector_XMConvertFloatToHalf(clip.m128_f32[0]);
        unsigned short right = DirectX_PackedVector_XMConvertFloatToHalf(clip.m128_f32[1]);
        unsigned short top = DirectX_PackedVector_XMConvertFloatToHalf(clip.m128_f32[2]);
        unsigned short bottom = DirectX_PackedVector_XMConvertFloatToHalf(clip.m128_f32[3]);
        const ScreenElement &element = pass->elements->data[i];
        unsigned color = element.packedColor();
        vertices->set(left, bottom, static_cast<unsigned short>(one), color);
        ++vertices;
        vertices->set(left, top, static_cast<unsigned short>(one), color);
        ++vertices;
        vertices->set(right, top, static_cast<unsigned short>(one), color);
        ++vertices;
        vertices->set(right, bottom, static_cast<unsigned short>(one), color);
        ++vertices;
      }
      BSDynamicTriShape_UnlockDynamicData(buffer);
      buffer->firstTriangle = 0;
    }
  }
  return pass->active;
}
}   // namespace f4m_1428d6ff0

// @f4 0x1428d7360
// BSImagespaceShaderHUDGlassCopy::SetupGeometry   imagespaceeffecthudglass.cpp:359
namespace f4m_1428d7370 {
struct GpuBuffer;
struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

struct TextureStage {
    void SetDepthStencilMode(uint32_t mode, uint32_t stencilRef)
    {
        const size_t modeOffset = 0xac;
        const size_t refOffset = 0xb4;
        uint32_t& currentMode = RenderField<uint32_t>(this, modeOffset);
        uint32_t& currentRef = RenderField<uint32_t>(this, refOffset);
        if (currentMode != mode || currentRef != stencilRef) {
            RenderField<uint32_t>(this, 0) |= 4;
            currentMode = mode;
            currentRef = stencilRef;
        }
    }

    void SetFilterMode(uint32_t slot, uint32_t mode)
    {
        const size_t filterModesOffset = 0x3a0;
        const size_t dirtySamplersOffset = 0x18;
        uint32_t& current = RenderField<uint32_t>(this, filterModesOffset + slot * sizeof(mode));
        if (current != mode) {
            RenderField<uint32_t>(this, dirtySamplersOffset) |= 1u << slot;
            current = mode;
        }
    }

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

struct BSImagespaceShaderHUDGlassCopy {
    void BSImagespaceShaderHUDGlassCopy_SetupGeometry(uint32_t technique);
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
struct ShaderPassState;
extern ShaderPassState BSGraphics_gRenderTargetManager;
extern float DAT_146721be0;
extern float DAT_146721bcc;
extern uint32_t DAT_146721bd4;
void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(ShaderPassState* state, uint32_t a, uint32_t b, uint32_t c, bool d);
void BSGraphics_RenderTargetManager_SetTextureRenderTarget(ShaderPassState* state, uint32_t a, uint32_t b, uint32_t c);

ShaderBufferSlot* BSGraphics_Context_GetConstantBuffer(RenderContext* context, const ShaderBufferLayout* layout, int32_t bank);
void BSGraphics_CheckCurrentThread();

void BSImagespaceShaderHUDGlassCopy::BSImagespaceShaderHUDGlassCopy_SetupGeometry(uint32_t)
{
    ShaderBufferLayout* layout = BSShader_pCurrentPixelShader;
    BSGraphics_CheckCurrentThread();
    ShaderBufferSlot* slot = BSGraphics_Context_GetConstantBuffer(BSGraphics_pCurContext, layout, 2);
    if (slot->buffer) {
        MappedResource mapped;
        BSGraphics_pContext->Map(slot->buffer, mapped);
        slot->constants = static_cast<float*>(mapped.data);
    }

    float* fallback = &DAT_146722240.x;
    const Float4& tint = RenderField<Float4>(this, 0x240);
    float* color = slot->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(0), fallback);
    color[0] = DAT_146721be0;
    color[2] = DAT_146721be0;
    color[1] = DAT_146721be0;
    color[3] = DAT_146721bcc;
    color[0] *= tint.x;
    color[1] *= tint.y;
    color[2] *= tint.z;
    color[3] *= tint.w;
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 1, 2, 0, false);
    GetTextureStage().SetDepthStencilMode(0x1e, 0);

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
    GetTextureStage().SetFilterMode(0, 1);
    BSGraphics_RenderTargetManager_SetTextureRenderTarget(&BSGraphics_gRenderTargetManager, 0, DAT_146721bd4, 0);
}
}   // namespace f4m_1428d7370

// @f4 0x1428d75d0
// BSImagespaceShaderHUDGlassCopy::RestoreGeometry   imagespaceeffecthudglass.cpp:381
namespace f4m_1428d75e0 {
// Render state block of a renderer thread context (+0x1b70).
struct RenderStateBlock {
    uint32_t dirtyFlags;
    uint8_t unk04[0xa8];
    uint32_t depthBiasMode;
    uint32_t unkB0;
    uint32_t depthBiasLevel;

    void SetDepthBias(uint32_t mode, uint32_t level) {
        if (depthBiasMode != mode || depthBiasLevel != level) {
            depthBiasMode = mode;
            depthBiasLevel = level;
            dirtyFlags |= 4;
        }
    }
};

struct RendererThreadContext;

extern __declspec(thread) RendererThreadContext* BSGraphics_pCurContext;
extern RendererThreadContext* BSGraphics_pDefaultContext;

inline RenderStateBlock* GetRenderStateBlock() {
    RendererThreadContext* context = BSGraphics_pCurContext;
    if (context)
        return reinterpret_cast<RenderStateBlock*>(reinterpret_cast<uint8_t*>(context) + 0x1b70);
    return reinterpret_cast<RenderStateBlock*>(reinterpret_cast<uint8_t*>(BSGraphics_pDefaultContext) + 0x1b70);
}

struct BSGraphicsRenderer {
    void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(int32_t mode, uint32_t function, uint32_t reference, bool enable);
};

extern BSGraphicsRenderer BSGraphics_gRenderTargetManager;

class BSImagespaceShaderHUDGlassCopy {
public:
    void BSImagespaceShader_RestoreGeometry();
    void BSImagespaceShaderHUDGlassCopy_RestoreGeometry();
};

// src: RTTI
void BSImagespaceShaderHUDGlassCopy::BSImagespaceShaderHUDGlassCopy_RestoreGeometry() {
    BSImagespaceShader_RestoreGeometry();
    BSGraphics_gRenderTargetManager.BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(0, 3, 0, false);
    GetRenderStateBlock()->SetDepthBias(0, 0);
}
}   // namespace f4m_1428d75e0

// @f4 0x1428d7650
// BSImagespaceShaderHUDGlassCopy::Render   imagespaceeffecthudglass.cpp:388
namespace f4m_1428d7660 {
struct BSTriShape;
struct ImageSpaceEffectParam;

struct Shader_1428d7660 { uint64_t unk00; };
struct GeometryProvider_1428d7660
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    void* defaultGeometry;
};
struct RenderState_1428d7660
{
    uint32_t flags;
    uint32_t unk04, unk08, unk0c, unk10;
    uint32_t flags14;
    uint8_t unk18[0xa4];
    uint32_t mode;
    uint8_t unkc0[0x320];
    void* pointer3e0;
};
struct GlobalState_1428d7660 { uint8_t unk00[0x1b70]; };
struct RenderPass_1428d7660 { uint64_t unk00[12]; };
union TlsSlot_1428d7660 { void* address; GlobalState_1428d7660** pointer; };

extern uint32_t _tls_index;
extern "C" __declspec(thread) GlobalState_1428d7660* BSGraphics_pCurContext;
extern GeometryProvider_1428d7660* ImageSpaceManager_pInstance;
extern uint8_t BSGraphics_gRenderer;
extern GlobalState_1428d7660* BSGraphics_pDefaultContext;

extern "C" void BSGraphics_Renderer_PushDebugMarker(void*, const char*);
extern "C" void BSGraphics_Renderer_PopDebugMarker(void*);
extern "C" void BSRenderPass_ctor(void*, void*, void*, void*, uint32_t, uint8_t, void**);
extern "C" bool BSBatchRenderer_RenderPassImmediately(void*, uint32_t, bool);
extern "C" void BSBatchRenderer_EndPass();
extern "C" void BSRenderPass_dtor(void*);

static inline RenderState_1428d7660* getRenderState_1428d7660(GlobalState_1428d7660* state)
{
    return state ? (RenderState_1428d7660*)((char*)state + 0x1b70)
                 : (RenderState_1428d7660*)((char*)BSGraphics_pDefaultContext + 0x1b70);
}

// src: PC_PDB_2019 0x1428d7660
void BSImagespaceShaderHUDGlassCopy_Render(Shader_1428d7660* self, void* apGeometry, void* formal)
{
    void* geometry = apGeometry;
    if (!geometry)
        geometry = ImageSpaceManager_pInstance->defaultGeometry;

    BSGraphics_Renderer_PushDebugMarker(&BSGraphics_gRenderer, "BSImagespaceShaderHUDGlassCopy");

    RenderPass_1428d7660 pass;
    BSRenderPass_ctor(&pass, (void*)((char*)self - 0x118), 0, geometry, 0, 0, 0);

    GlobalState_1428d7660* base = BSGraphics_pCurContext;
    RenderState_1428d7660* state = getRenderState_1428d7660(base);
    if (state->mode != 0) { state->flags |= 8; state->mode = 0; }

    BSBatchRenderer_RenderPassImmediately(&pass, 0, false);

    base = BSGraphics_pCurContext;
    state = getRenderState_1428d7660(base);
    if (state->mode != 1) { state->flags |= 8; state->mode = 1; }

    base = BSGraphics_pCurContext;
    state = getRenderState_1428d7660(base);
    if (state->pointer3e0 != 0) { state->flags14 |= 1; state->pointer3e0 = 0; }

    BSBatchRenderer_EndPass();
    BSGraphics_Renderer_PopDebugMarker(&BSGraphics_gRenderer);
    BSRenderPass_dtor(&pass);
}
}   // namespace f4m_1428d7660

// @f4 0x1428d77b0
// <lambda_25963de8ecc76f5d148359de9540bfa2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1428d77c0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_25963de8_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1428d77c0

// @f4 0x1428d7840
// <lambda_feff27c955e55110c1a4dc5b75081b2e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1428d7850 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_feff27c9_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428d7850

// @f4 0x1428d7860
// <lambda_feff27c955e55110c1a4dc5b75081b2e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1428d7870 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_feff27c9(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1428d7870

// @f4 0x1428d78f0
// ImageSpaceEffectHUDGlass::`scalar deleting destructor'
namespace f4m_1428d7900 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectHUDGlass_dtor(void*, int);

void* ImageSpaceEffectHUDGlass_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ImageSpaceEffectHUDGlass_dtor(apArg1, apArg2);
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
}   // namespace f4m_1428d7900

// @f4 0x1428d7950
// `anonymous namespace'::CreateQuadData   imagespaceeffecthudglass.cpp:62
namespace f4m_1428d7960 {
struct XMHALF4  // src: reasoned
{
    uint16_t x;
    uint16_t y;
    uint16_t z;
    uint16_t w;
};

extern const __m128 DAT_14309e210;  // XMTwo {2.0f, 2.0f, 2.0f, 2.0f}
extern const __m128 DirectX_g_XMNegativeOne;  // g_XMNegativeOne {-1.0f, -1.0f, -1.0f, -1.0f}
extern const __m128 DAT_14309e220;  // {0.5f, 0.5f, 0.5f, 0.5f}

short DirectX_PackedVector_XMConvertFloatToHalf(float value);  // DirectX::PackedVector::XMConvertFloatToHalf

void CreateQuadData_f(XMHALF4* dest, const __m128* src)  // src: PDB 1.10.155
{
    __m128 transformed = _mm_mul_ps(
        _mm_add_ps(_mm_mul_ps(*src, DAT_14309e210), DirectX_g_XMNegativeOne),
        DAT_14309e220);

    dest->x = DirectX_PackedVector_XMConvertFloatToHalf(transformed.m128_f32[0]);
    dest->y = DirectX_PackedVector_XMConvertFloatToHalf(transformed.m128_f32[1]);
    dest->z = DirectX_PackedVector_XMConvertFloatToHalf(transformed.m128_f32[2]);
    dest->w = DirectX_PackedVector_XMConvertFloatToHalf(transformed.m128_f32[3]);
}
}   // namespace f4m_1428d7960

// @f4 0x142b50040
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142b50050 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142b50050

// @f4 0x142b50050
// `anonymous namespace'::`dynamic initializer for 'Blur1Tex''   imagespaceeffecthudglass.cpp:25
namespace f4m_142b50060 {
void atexit_f(void (*)());
void destroy_Blur1Tex();

void init_Blur1Tex()
{
    atexit_f(destroy_Blur1Tex);
}
}   // namespace f4m_142b50060

// @f4 0x142b50060
// `anonymous namespace'::`dynamic initializer for 'Blur2Tex''   imagespaceeffecthudglass.cpp:26
namespace f4m_142b50070 {
void atexit_f(void (*)());
void destroy_Blur2Tex();

void init_Blur2Tex()
{
    atexit_f(destroy_Blur2Tex);
}
}   // namespace f4m_142b50070

// @f4 0x142b50070
// `anonymous namespace'::`dynamic initializer for 'bDoHUDQuads''   imagespaceeffecthudglass.cpp:76
namespace f4m_142b50080 {
struct IniSetting;

struct SettingCollection
{
    virtual void Destroy();
    virtual void Add(IniSetting* setting);
};

extern __declspec(thread) int32_t etMemContextS;
extern SettingCollection* SettingT_pCollection;
extern IniSetting DAT_1438cbb00;

void SettingT_InitCollection();
void destroy_bDoHUDQuads();
int atexit_f(void (*cleanup)());

int init_bDoHUDQuads()
{
    int32_t* context = &etMemContextS;
    int32_t previous = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1438cbb00);
    *context = previous;

    return atexit_f(destroy_bDoHUDQuads);
}
}   // namespace f4m_142b50080

// @f4 0x142b500d0
// `anonymous namespace'::`dynamic initializer for 'bDoHUDQuadsMerge''   imagespaceeffecthudglass.cpp:77
namespace f4m_142b500e0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_1438cbb18;   // INISetting "bDoHUDQuadsMerge:Display"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bDoHUDQuadsMerge();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDoHUDQuadsMerge:Display": registers it with the INISettingCollection.
// src: STRING "bDoHUDQuadsMerge:Display" (the key of the setting at DAT_1438cbb18)
void InitINISetting_bDoHUDQuadsMerge_Display()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1438cbb18);
    etMemContextS = uiSaved;
    atexit_f(destroy_bDoHUDQuadsMerge);
}
}   // namespace f4m_142b500e0

// @f4 0x142c0ba70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142c0ba80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142c0ba80

// @f4 0x142c0ba80
// `anonymous namespace'::`dynamic atexit destructor for 'Blur1Tex''
namespace f4m_142c0ba90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438cbab0;
void ImageSpaceTexture_dtor(void *object);

void destroy_Blur1Tex() { ImageSpaceTexture_dtor(&DAT_1438cbab0); }
}   // namespace f4m_142c0ba90

// @f4 0x142c0ba90
// `anonymous namespace'::`dynamic atexit destructor for 'Blur2Tex''
namespace f4m_142c0baa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438cbad8;
void ImageSpaceTexture_dtor(void *object);

void destroy_Blur2Tex() { ImageSpaceTexture_dtor(&DAT_1438cbad8); }
}   // namespace f4m_142c0baa0

// @f4 0x142c0baa0
// `anonymous namespace'::`dynamic atexit destructor for 'bDoHUDQuads''
namespace f4m_142c0bab0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438cbb00;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bDoHUDQuads:Display" (the key of the setting at DAT_1438cbb00)
void DestroyINISetting_bDoHUDQuads_Display()
{
	DAT_1438cbb00 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438cbb00));
	Setting_dtor(&DAT_1438cbb00);
}
}   // namespace f4m_142c0bab0

// @f4 0x142c0bae0
// `anonymous namespace'::`dynamic atexit destructor for 'bDoHUDQuadsMerge''
namespace f4m_142c0baf0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438cbb18;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bDoHUDQuadsMerge:Display" (the key of the setting at DAT_1438cbb18)
void DestroyINISetting_bDoHUDQuadsMerge_Display()
{
	DAT_1438cbb18 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438cbb18));
	Setting_dtor(&DAT_1438cbb18);
}
}   // namespace f4m_142c0baf0

// @f4 0x142c0bb20
// `anonymous namespace'::`dynamic atexit destructor for 'fHUDQuadsOffset''
namespace f4m_142c0bb30 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438cbb30;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fHUDQuadsOffset:Display" (the key of the setting at DAT_1438cbb30)
void DestroyINISetting_fHUDQuadsOffset_Display()
{
	DAT_1438cbb30 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438cbb30));
	Setting_dtor(&DAT_1438cbb30);
}
}   // namespace f4m_142c0bb30
