#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include "Setting.h"
#include <new>

// @f4 0x1428d0740
// ImageSpaceEffectDepthOfField::ImageSpaceEffectDepthOfField   imagespaceeffectdepthoffield.cpp:42
namespace f4m_1428d0750 {
template <class T>
class NiTMallocInterface
{
public:
    static T* Allocate(unsigned int uiNumElements);
    static void Deallocate(T* pArray);
};

template <class T, class TAlloc>
class NiTArray
{
public:
    NiTArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1)
    {
        m_usMaxSize = (unsigned short)uiMaxSize;
        m_usGrowBy = (unsigned short)uiGrowBy;
        m_usSize = 0;
        m_usESize = 0;
        if (m_usMaxSize > 0)
            m_pBase = TAlloc::Allocate(m_usMaxSize);
        else
            m_pBase = 0;
    }
    virtual ~NiTArray();
    void SetSize(unsigned int uiSize);

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
public:
    NiTPrimitiveArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1)
        : NiTArray<T, NiTMallocInterface<T> >(uiMaxSize, uiGrowBy)
    {
    }
};

class ImageSpaceTexture
{
public:
    ImageSpaceTexture()
        : bAcquiredTarget(false), pTexture(0), iRenderTarget(-1), iDepthTarget(-1), iStencilTarget(-1),
          eFilterMode(0), eClampMode(0), bIsRenderTarget(false)
    {
    }

    bool bAcquiredTarget;
    void* pTexture;
    int iRenderTarget;
    int iDepthTarget;
    int iStencilTarget;
    int eFilterMode;
    int eClampMode;
    bool bIsRenderTarget;
};

class ImageSpaceEffect
{
public:
    ImageSpaceEffect();
    virtual ~ImageSpaceEffect();

    char cUnk08[0x38];
    NiTPrimitiveArray<ImageSpaceTexture*> kTextures;   // +0x40
    char cUnk58[0x58];
};

// src: RTTI (base class)
class ImageSpaceEffectOption : public ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffectOption();

    NiTPrimitiveArray<bool> kFlags;      // +0xb0
};

class ImageSpaceEffectDepthOfField : public ImageSpaceEffectOption
{
public:
    ImageSpaceEffectDepthOfField();
    virtual ~ImageSpaceEffectDepthOfField();
    void DoStandard();

    ImageSpaceTexture MaskBuffer;           // +0xc8
    ImageSpaceTexture pBufferA[3];          // +0xf0
    bool UseFog;                            // +0x168
};

// src: PC_PDB_2019 0x1428d0750
ImageSpaceEffectDepthOfField::ImageSpaceEffectDepthOfField() : UseFog(false)
{
    kTextures.SetSize(6);
    kFlags.SetSize(5);
    DoStandard();
}
}   // namespace f4m_1428d0750

// @f4 0x1428d0880
// ImageSpaceEffectDepthOfField::~ImageSpaceEffectDepthOfField   imagespaceeffectdepthoffield.cpp:53
namespace f4m_1428d0890 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0;
    uint8_t pad8[0x28];
    Object2* m30;
    uint8_t pad38[0x2];
    unsigned short m3a;
    unsigned short m3c;
    uint8_t pad3e[0x72];
    void* mb0;
    void* mb8;
    uint8_t padc0[0x8];
    unsigned char mc8;
    uint8_t padc9[0x9f];
    unsigned char m168;
};

struct Object2
{
    Object5* m0;
    Object4* m8;
    Object3* m10;
    Object6* m18;
};

struct Object3
{
    virtual void vf0(int);
};

struct Object4
{
    virtual void vf0(int);
};

struct Object5
{
    virtual void vf0(int);
};

struct Object6
{
    virtual void vf0(int);
};

extern unsigned char DAT_143098c78[];
extern unsigned char DAT_14309de88[];
void NiFree(void*);
void ImageSpaceTexture_dtor(void*);
void ImageSpaceEffect_dtor(void*);

void ImageSpaceEffectDepthOfField_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_14309de88;
    if (apArg1->m30->m10 != 0)
    {
        apArg1->m30->m10->vf0(1);
        if (((unsigned short)(1 + 1)) >= apArg1->m3a)
        {
            apArg1->m3a = 1 + 2;
        }
        else
        {
            if (apArg1->m30->m10 != 0)
            {
                apArg1->m3c += 0xffff;
            }
        }
        apArg1->m30->m10 = 0;
    }
    if (apArg1->m30->m8 != 0)
    {
        apArg1->m30->m8->vf0(1);
        if (1 >= apArg1->m3a)
        {
            apArg1->m3a = 1 + 1;
        }
        else
        {
            if (apArg1->m30->m8 != 0)
            {
                apArg1->m3c += 0xffff;
            }
        }
        apArg1->m30->m8 = 0;
    }
    if (apArg1->m30->m0 != 0)
    {
        apArg1->m30->m0->vf0(1);
        if (0 >= apArg1->m3a)
        {
            apArg1->m3a = 1;
        }
        else
        {
            if (apArg1->m30->m0 != 0)
            {
                apArg1->m3c += 0xffff;
            }
        }
        apArg1->m30->m0 = 0;
    }
    if (apArg1->m30->m0 != 0)
    {
        apArg1->m30->m0->vf0(1);
        if (0 >= apArg1->m3a)
        {
            apArg1->m3a = 1;
        }
        else
        {
            if (apArg1->m30->m0 != 0)
            {
                apArg1->m3c += 0xffff;
            }
        }
        apArg1->m30->m0 = 0;
    }
    if (apArg1->m30->m18 != 0)
    {
        apArg1->m30->m18->vf0(1);
        if (((unsigned short)(1 + 2)) >= apArg1->m3a)
        {
            apArg1->m3a = 4;
        }
        else
        {
            if (apArg1->m30->m18 != 0)
            {
                apArg1->m3c += 0xffff;
            }
        }
        apArg1->m30->m18 = 0;
    }
    void* cur = &apArg1->m168;
    int cur2 = 1 + 1;
    do
    {
        cur = (uint8_t*)cur - 0x28;
        ImageSpaceTexture_dtor(cur);
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    ImageSpaceTexture_dtor(&apArg1->mc8);
    void* value13 = apArg1->mb8;
    apArg1->mb0 = DAT_143098c78;
    NiFree(value13);
    ImageSpaceEffect_dtor(apArg1);
}
}   // namespace f4m_1428d0890

// @f4 0x1428d0a30
// ImageSpaceEffectDepthOfField::Setup   imagespaceeffectdepthoffield.cpp:88
namespace f4m_1428d0a40 {
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);

class ImageSpaceEffectParam {};
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
  char constantGroupState[0x90];
  ImageSpaceShaderParam();
  static void *operator new(size_t n) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(n, 0, false);
  }
};
void ImageSpaceShaderParam_ResizeConstantGroup(ImageSpaceShaderParam *, int, int);
template <class T> struct EffectArray {
  void *vtable;
  T *data;
  unsigned short capacity, size, used, growBy;

  void SetAt(unsigned short index, const T &value) {
    if (index >= size) {
      size = static_cast<unsigned short>(index + 1);
      if (value)
        ++used;
    } else if (value) {
      if (!data[index])
        ++used;
    } else if (data[index]) {
      --used;
    }
    data[index] = value;
  }
};

struct ImageSpaceTexture;
class ImageSpaceManager;
class ImageSpaceEffect {
public:
  void SetEffectCount(unsigned);
  virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
  bool bIsActive, bParamsChanged;
  EffectArray<ImageSpaceEffect *> pEffectList;
  EffectArray<ImageSpaceEffectParam *> pEffectParamList;
  EffectArray<ImageSpaceTexture *> pTextures;
  char textureAndOutputState[88];
};
struct ShaderBase {
  virtual void Bind();
  char shaderState[0x110];
};
struct ImageSpaceShader : ShaderBase, ImageSpaceEffect {
  char constantGroupState[0x1f0 - 0x118 - 176];
  int vertexConstants;
  char pixelGroupState[0x14];
  int pixelConstants;
};
class ImageSpaceManager {
public:
  int ScissorRect[4];
  EffectArray<ImageSpaceEffect *> pEffectList;
};

class ImageSpaceEffectOption : public ImageSpaceEffect {};
class ImageSpaceEffectDepthOfField : public ImageSpaceEffectOption {
public:
  virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
};
extern float fDownSample1024[];
extern void ImageSpaceShaderParam_SetBlurClearMode(ImageSpaceShaderParam *);
extern void ImageSpaceShaderParam_SetPixelConstant(ImageSpaceShaderParam *, int, float *, int);
extern void ImageSpaceEffect_SetEffect(ImageSpaceEffect *, int, ImageSpaceEffect *,
                          ImageSpaceEffectParam *, int);
extern void ImageSpaceEffect_SetEffectInputs(ImageSpaceEffect *, int, int, int);
extern void ImageSpaceEffect_SetEffectInputs_2(ImageSpaceEffect *, int, int, int, int, int);
extern void ImageSpaceEffect_SetEffectInputs_3(ImageSpaceEffect *, int, int, int, int, int, int,
                          int);
// src: PC_PDB_2019 0x1428d0a40
void ImageSpaceEffectDepthOfField::Setup(ImageSpaceManager *apManager,
                                         ImageSpaceEffectParam *__formal) {
  SetEffectCount(5);
  ImageSpaceShaderParam *param = new ImageSpaceShaderParam;
  ImageSpaceShaderParam_SetBlurClearMode(param);
  ImageSpaceShader *shader =
      static_cast<ImageSpaceShader *>(apManager->pEffectList.data[102]);
  ImageSpaceShaderParam_ResizeConstantGroup(param, shader->vertexConstants - 1, shader->pixelConstants);
  ImageSpaceShaderParam_SetPixelConstant(param, 2, fDownSample1024, 64);
  ImageSpaceEffect_SetEffect(this, 0, shader, param, 2);
  pEffectParamList.SetAt(0, param);
  ImageSpaceEffect_SetEffectInputs(this, 0, 1, 1);
  pEffectParamList.SetAt(1, 0);
  ImageSpaceEffect_SetEffectInputs_2(this, 1, 2, 3, 0, 0);
  ImageSpaceEffect_SetEffect(this, 1, apManager->pEffectList.data[25], 0, 2);
  param = new ImageSpaceShaderParam;
  shader = static_cast<ImageSpaceShader *>(apManager->pEffectList.data[86]);
  ImageSpaceShaderParam_ResizeConstantGroup(param, shader->vertexConstants - 1, shader->pixelConstants);
  pEffectParamList.SetAt(2, param);
  ImageSpaceEffect_SetEffectInputs_3(this, 2, 1, 2, 4, 0, 1, 0);
  ImageSpaceEffect_SetEffect(this, 2, shader, param, 0);
  param = new ImageSpaceShaderParam;
  shader = static_cast<ImageSpaceShader *>(apManager->pEffectList.data[87]);
  ImageSpaceShaderParam_ResizeConstantGroup(param, shader->vertexConstants - 1, shader->pixelConstants);
  pEffectParamList.SetAt(4, param);
  ImageSpaceEffect_SetEffectInputs_3(this, 4, 1, 2, 4, 3, 1, 0);
  ImageSpaceEffect_SetEffect(this, 4, shader, param, 0);
}
}   // namespace f4m_1428d0a40

// @f4 0x1428d0ea0
// ImageSpaceEffectDepthOfField::UpdateParams   imagespaceeffectdepthoffield.cpp:133
namespace f4m_1428d0eb0 {
struct Buffer;
struct Texture;
struct Shader { char shaderState[0xa8]; bool enabled; };
template<class T>
struct EffectList {
    T** entries;
    uint16_t capacity, size, occupied, growBy;
    void SetAt(uint16_t index, T* item) {
        if (index >= size) {
            size = index + 1;
            if (item) ++occupied;
        } else if (item) {
            if (!entries[index]) ++occupied;
        } else if (entries[index]) --occupied;
        entries[index] = item;
    }
};
struct Stage {
    char effectState[0x18];
    EffectList<Shader> shaders;
};
struct PassMode { uint32_t flags; bool masked; };
struct ImageEffect {
    char effectState[0x18];
    EffectList<Stage> stages;
    void* passAllocator;
    EffectList<Buffer> passes;
    void* textureAllocator;
    EffectList<Texture> textures;
    char additionalTargets[0x60];
    PassMode* mode;
};
struct Camera { char frustum[0x170]; float nearPlane, farPlane; };
struct FocusOverride {
    char imageSpaceValues[0x40];
    float strength, distance, range, mode;
};
struct ImageManager {
    char state[0x18];
    Stage** effects;
    char imageData[0x50];
    FocusOverride* overrideParams;
    char postProcessSettings[0x94];
    float strength, distance, range, fade, radius, mode;
};
extern ImageManager* ImageSpaceManager_pInstance;
extern Camera* BSShaderManager_spCamera;
extern uint32_t DAT_146721ccc;
extern float DAT_1438cb800, DAT_143850cb8, DAT_143850cbc;
struct Color { float r, g, b, a; };
extern Color BSWaterShader_kUnderwaterFogColor, BSWaterShaderProperty_WaterColorMult;
extern float BSWaterShader_kUnderwaterFogParams[3];
extern bool ImageSpaceEffectBlur_bForceBlurInComputeShaders;
extern float ImageSpaceEffectBlur_fBlurRadius;
void ImageSpaceShaderParam_SetPixelConstant_2(Buffer* buffer, uint32_t slot, float x, float y, float z, float w);
void ImageSpaceShaderParam_SetBlurClearMode(Buffer* buffer);
void ImageSpaceTexture_GetDimensions(Texture* texture, int32_t* width, int32_t* height);
void ImageSpaceEffect_SetEffect(ImageEffect* effect, uint32_t slot, Stage* stage, Buffer* setup, uint32_t flags);

struct ImageSpaceEffectParam;
bool ImageSpaceEffectDepthOfField_UpdateParams(ImageEffect* effect, const ImageSpaceEffectParam*) {
    ImageManager* manager = ImageSpaceManager_pInstance;
    const float nearPlane = BSShaderManager_spCamera->nearPlane;
    const float farPlane = BSShaderManager_spCamera->farPlane;
    float strength, distance, range;
    uint32_t settings;
    if (DAT_146721ccc == 3 && manager->overrideParams) {
        FocusOverride* params = manager->overrideParams;
        strength = params->strength; distance = params->distance; range = params->range;
        settings = static_cast<uint32_t>(params->mode);
    } else {
        distance = manager->distance; range = manager->range; strength = manager->strength;
        settings = static_cast<uint32_t>(manager->mode);
    }
    const float depthRange = farPlane - nearPlane;
    const float depthProduct = farPlane * nearPlane;
    const uint32_t mode = settings & 3;
    const float nearEnabled = mode > 1 ? 0.0f : 1.0f;
    const float farEnabled = (mode == 0 || mode == 2) ? 1.0f : 0.0f;
    const float useMask = (settings & 4) > 0 ? 1.0f : 0.0f;
    const float nearFocus = distance - range;
    const float farFocus = range + distance;
    Buffer* pass = effect->mode->masked ? effect->passes.entries[4] : effect->passes.entries[2];
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 0, distance - nearFocus, farFocus - distance, distance, DAT_1438cb800);
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 1, strength, nearEnabled, farEnabled, useMask);
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 2, -100000000.0f, nearPlane, depthRange, depthProduct);
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 3, DAT_143850cb8, DAT_143850cbc, 1.0f / DAT_143850cb8, 1.0f / DAT_143850cbc);
    if (effect->mode->masked) {
        const Color tint = {
            BSWaterShaderProperty_WaterColorMult.r * BSWaterShader_kUnderwaterFogColor.r, BSWaterShaderProperty_WaterColorMult.g * BSWaterShader_kUnderwaterFogColor.g,
            BSWaterShaderProperty_WaterColorMult.b * BSWaterShader_kUnderwaterFogColor.b, BSWaterShaderProperty_WaterColorMult.a * BSWaterShader_kUnderwaterFogColor.a
        };
        ImageSpaceShaderParam_SetPixelConstant_2(pass, 4, tint.r, tint.g, tint.b, tint.a);
        ImageSpaceShaderParam_SetPixelConstant_2(pass, 5, BSWaterShader_kUnderwaterFogParams[0], BSWaterShader_kUnderwaterFogParams[1], BSWaterShader_kUnderwaterFogParams[2], 0);
    }
    int32_t height, width;
    ImageSpaceTexture_GetDimensions(effect->textures.entries[1], &width, &height);
    const float pixelWidth = static_cast<float>(width);
    const float pixelHeight = static_cast<float>(height);
    pass = effect->passes.entries[0];
    ImageSpaceShaderParam_SetBlurClearMode(pass);
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 1, 1.0f / pixelWidth, 1.0f / pixelHeight, 0, 0);
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 0, DAT_143850cb8, DAT_143850cbc, 2.0f / (width * DAT_143850cb8), 2.0f / (height * DAT_143850cbc));
    uint32_t kernel = settings >> 3;
    if (!kernel) kernel = 3;
    ImageSpaceEffectBlur_fBlurRadius = static_cast<float>(kernel);
    const uint32_t variant = (ImageSpaceEffectBlur_bForceBlurInComputeShaders ? 47 : 23) - 1 + kernel;
    ImageSpaceEffect_SetEffect(effect, 1, ImageSpaceManager_pInstance->effects[variant], 0, 2);
    Stage* stage = effect->stages.entries[1];
    for (uint32_t i = 0; i < stage->shaders.size; ++i)
        stage->shaders.entries[i]->enabled = false;
    Stage* composite;
    if (effect->mode->masked)
        composite = mode == 2 ? ImageSpaceManager_pInstance->effects[95] : ImageSpaceManager_pInstance->effects[87];
    else
        composite = mode == 2 ? ImageSpaceManager_pInstance->effects[94] : ImageSpaceManager_pInstance->effects[86];
    effect->stages.SetAt(2, composite);
    return true;
}
}   // namespace f4m_1428d0eb0

// @f4 0x1428d1340
// ImageSpaceEffectDepthOfField::BorrowTextures   imagespaceeffectdepthoffield.cpp:222
namespace f4m_1428d1350 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48;
    uint8_t pad50[0x2];
    uint16_t m52;
    uint16_t m54;
    uint8_t pad56[0x62];
    Object3* mb8;
    uint8_t padb9[0xf];
    uint8_t mc8;
    uint8_t padc9[0x27];
    uint8_t mf0;
    uint8_t padf1[0x27];
    uint8_t m118;
    uint8_t pad119[0x27];
    uint8_t m140;
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};

struct Object3
{
    uint8_t pad0[0x3];
    uint8_t m3;
};

extern "C" void ImageSpaceTexture_SetTextureRenderTarget(void*, int);
extern "C" void ImageSpaceTexture_SetTextureDepthBuffer(void*, int);

void ImageSpaceEffectDepthOfField_BorrowTextures(Object* param)
{
    Object* value = param;
    Object* tex1 = (Object*)((uint8_t*)value + 0xf0);
    ImageSpaceTexture_SetTextureRenderTarget(tex1, 0x46);
    uint16_t index1 = 2;
    uint16_t next1 = (uint16_t)(index1 + 1);
    uint16_t minus1 = (uint16_t)-1;
    if (index1 >= value->m52)
    {
        value->m52 = next1;
        if (tex1 != 0)
        {
            value->m54++;
        }
    }
    else
    {
        Object2* obj = value->m48;
        if (tex1 != 0)
        {
            if (obj->m10 == 0)
            {
                value->m54++;
            }
        }
        else if (obj->m10 != 0)
        {
            value->m54 = (uint16_t)(value->m54 + minus1);
        }
    }
    (&value->m48->m10)[0] = tex1;
    Object* tex2 = (Object*)((uint8_t*)value + 0x118);
    ImageSpaceTexture_SetTextureRenderTarget(tex2, 0x44);
    uint16_t index2 = 4;
    if (next1 >= value->m52)
    {
        value->m52 = index2;
        if (tex2 != 0)
        {
            value->m54++;
        }
    }
    else
    {
        Object2* obj = value->m48;
        if (tex2 != 0)
        {
            if (obj->m18 == 0)
            {
                value->m54++;
            }
        }
        else if (obj->m18 != 0)
        {
            value->m54 = (uint16_t)(value->m54 + minus1);
        }
    }
    (&value->m48->m18)[0] = tex2;
    uint16_t index3 = 5;
    if (value->mb8->m3 != 0)
    {
        Object* tex3 = (Object*)((uint8_t*)value + 0xc8);
        if (index3 >= value->m52)
        {
            value->m52 = 6;
            if (tex3 != 0)
            {
                value->m54++;
            }
        }
        else
        {
            Object2* obj = value->m48;
            if (tex3 != 0)
            {
                if (obj->m28 == 0)
                {
                    value->m54++;
                }
            }
            else if (obj->m28 != 0)
            {
                value->m54 = (uint16_t)(value->m54 + minus1);
            }
        }
        (&value->m48->m28)[0] = tex3;
    }
    else
    {
        if (index3 >= value->m52)
        {
            value->m52 = 6;
        }
        else if (value->m48->m28 != 0)
        {
            value->m54 = (uint16_t)(value->m54 + minus1);
        }
        (&value->m48->m28)[0] = 0;
    }
    Object* tex4 = (Object*)((uint8_t*)value + 0x140);
    ImageSpaceTexture_SetTextureDepthBuffer(tex4, 1);
    if (index2 >= value->m52)
    {
        value->m52 = index3;
        if (tex4 != 0)
        {
            value->m54++;
        }
    }
    else
    {
        Object2* obj = value->m48;
        if (tex4 != 0)
        {
            if (obj->m20 == 0)
            {
                value->m54++;
            }
        }
        else if (obj->m20 != 0)
        {
            value->m54 = (uint16_t)(value->m54 + minus1);
        }
    }
    (&value->m48->m20)[0] = tex4;
}
}   // namespace f4m_1428d1350

// @f4 0x1428d1520
// ImageSpaceEffectDepthOfField::ReturnTextures   imagespaceeffectdepthoffield.cpp:254
namespace f4m_1428d1530 {
// src: PC_PDB_2019 (ImageSpaceTexture)
class ImageSpaceTexture
{
public:
    void ClearTexture();
};

// src: Gamebryo (NiTArray<T>: m_pBase, m_usMaxSize, m_usSize, m_usESize (count of non-null slots), m_usGrowBy)
template <class T>
class NiTPrimitiveArray
{
public:
    virtual ~NiTPrimitiveArray();

    T GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    void SetAt(unsigned int uiIndex, const T& element)
    {
        if (uiIndex >= m_usSize)
        {
            m_usSize = (unsigned short)(uiIndex + 1);
            if (element != T(0))
                m_usESize++;
        }
        else
        {
            if (element != T(0))
            {
                if (m_pBase[uiIndex] == T(0))
                    m_usESize++;
            }
            else
            {
                if (m_pBase[uiIndex] != T(0))
                    m_usESize--;
            }
        }
        m_pBase[uiIndex] = element;
    }

    T* m_pBase;                 // 08
    unsigned short m_usMaxSize; // 10
    unsigned short m_usSize;    // 12
    unsigned short m_usESize;   // 14
    unsigned short m_usGrowBy;  // 16
};

// src: PC_PDB_2019 (ImageSpaceEffect, reduced)
class ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffect();

    bool bIsActive;                                     // 08
    bool bParamsChanged;                                // 09
    void* pEffectList;                                  // 10
    uint64_t uiEffectListCapacity;                      // 18
    uint64_t uiEffectListSize;                          // 20
    void* pParent;                                      // 28
    void* pShaderInfo;                                  // 30
    void* pEffectParamList;                             // 38
    NiTPrimitiveArray<ImageSpaceTexture*> TextureA;     // 40
};

// src: PC_PDB_2019 (ImageSpaceEffectOption)
class ImageSpaceEffectOption : public ImageSpaceEffect
{
};

// src: PC_PDB_2019 0x1428d1530
class ImageSpaceEffectDepthOfField : public ImageSpaceEffectOption
{
public:
    virtual void ReturnTextures();
};

// src: PC_PDB_2019 0x1428d1530
void ImageSpaceEffectDepthOfField::ReturnTextures()
{
    TextureA.SetAt(2, 0);
    TextureA.SetAt(3, 0);
    TextureA.GetAt(4)->ClearTexture();
    TextureA.SetAt(4, 0);
    if (TextureA.GetAt(5))
        TextureA.SetAt(5, 0);
}
}   // namespace f4m_1428d1530

// @f4 0x1428d1610
// ImageSpaceEffectDepthOfField::`scalar deleting destructor'
namespace f4m_1428d1620 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectDepthOfField_dtor(void*, int);

void* ImageSpaceEffectDepthOfField_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ImageSpaceEffectDepthOfField_dtor(apArg1, apArg2);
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
}   // namespace f4m_1428d1620

// @f4 0x142b4ff60
// `dynamic initializer for 'bDoDepthOfField''   imagespaceeffectdepthoffield.cpp:31
namespace f4m_142b4ff70 {
// src: PC_PDB_2019 0x142b4ff70: bDoDepthOfField. One definition, two functions: its dynamic initializer 0x142b4ff70 and its atexit
// destructor 0x142c0b9f0.
SettingT<INIPrefSettingCollection> bDoDepthOfField("bDoDepthOfField:Imagespace", true);
}   // namespace f4m_142b4ff70

// @f4 0x142b4ffc0
// `dynamic initializer for 'fRenderDepthMaxDepth''   imagespaceeffectdepthoffield.cpp:32
namespace f4m_142b4ffd0 {
// src: PC_PDB_2019 0x142b4ffd0: fRenderDepthMaxDepth. One definition, two functions: its dynamic initializer 0x142b4ffd0 and its atexit
// destructor 0x142c0ba30.
SettingT<INISettingCollection> fRenderDepthMaxDepth("fRenderDepthMaxDepth:Imagespace", 10000.0f);
}   // namespace f4m_142b4ffd0

// @f4 0x142c0b9e0
// `dynamic atexit destructor for 'bDoDepthOfField''
namespace f4m_142c0b9f0 {
// src: PC_PDB_2019 0x142b4ff70: bDoDepthOfField. One definition, two functions: its dynamic initializer 0x142b4ff70 and its atexit
// destructor 0x142c0b9f0.
SettingT<INIPrefSettingCollection> bDoDepthOfField("bDoDepthOfField:Imagespace", true);
}   // namespace f4m_142c0b9f0

// @f4 0x142c0ba20
// `dynamic atexit destructor for 'fRenderDepthMaxDepth''
namespace f4m_142c0ba30 {
// src: PC_PDB_2019 0x142b4ffd0: fRenderDepthMaxDepth. One definition, two functions: its dynamic initializer 0x142b4ffd0 and its atexit
// destructor 0x142c0ba30.
SettingT<INISettingCollection> fRenderDepthMaxDepth("fRenderDepthMaxDepth:Imagespace", 10000.0f);
}   // namespace f4m_142c0ba30
