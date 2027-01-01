#include "f4_common.h"
#include "Setting.h"

// @f4 0x1428735c0
// ImageSpaceEffectTemporalAA::ImageSpaceEffectTemporalAA   imagespaceeffecttemporalaa.cpp:33
namespace f4m_1428735d0 {
struct Object
{
	void** pVtable;
	unsigned char u8;
	char pad09[0xa7];
	unsigned int ub0;
	unsigned int ub4;
	unsigned int ub8;
	unsigned int ubc;
};
extern void* DAT_143098b88[];
void ImageSpaceEffect_ctor(Object* apThis);

Object* ImageSpaceEffectTemporalAA_ctor(Object* apThis)
{
	ImageSpaceEffect_ctor(apThis);
	apThis->pVtable = DAT_143098b88;
	apThis->ub0 = 0x3dcccccd;
	apThis->ub4 = 0x3dcccccd;
	apThis->ub8 = 0x3f800000;
	apThis->ubc = 0x3f800000;
	apThis->u8 = 1;
	return apThis;
}
}   // namespace f4m_1428735d0

// @f4 0x142873620
// ImageSpaceEffectTemporalAA::~ImageSpaceEffectTemporalAA   imagespaceeffecttemporalaa.cpp:39
namespace f4m_142873630 {
struct ImageSpaceEffectParam {
    virtual ~ImageSpaceEffectParam();
};

template <class T>
struct EffectPassArray {
    void* vtable;
    T** data;
    unsigned short capacity, extent, occupied, growBy;

    void setAt(unsigned short index, T* value) {
        if (index >= extent) {
            extent = index + 1;
            if (value) ++occupied;
        } else if (data[index]) {
            if (!value) --occupied;
        } else if (value) {
            ++occupied;
        }
        data[index] = value;
    }

};

struct ImageSpaceEffect;
struct ImageSpaceEffectTemporalAA;
extern void ImageSpaceEffect_dtor(ImageSpaceEffectTemporalAA*);

struct ImageSpaceEffectTemporalAA {
    virtual ~ImageSpaceEffectTemporalAA();
    bool isActive;
    bool paramsChanged;
    EffectPassArray<ImageSpaceEffect> effectList;
    EffectPassArray<ImageSpaceEffectParam> effectParamList;
};

// src: RTTI. Each owned pass releases its parameter block before the base effect is destroyed.
ImageSpaceEffectTemporalAA::~ImageSpaceEffectTemporalAA() {
    if (effectParamList.data[0]) {
        delete effectParamList.data[0];
        effectParamList.setAt(0, 0);
    }
    if (effectParamList.data[1]) {
        delete effectParamList.data[1];
        effectParamList.setAt(1, 0);
    }
    if (effectParamList.data[6]) {
        delete effectParamList.data[6];
        effectParamList.setAt(6, 0);
    }
    if (effectParamList.data[7]) {
        delete effectParamList.data[7];
        effectParamList.setAt(7, 0);
    }
    if (effectParamList.data[2]) {
        delete effectParamList.data[2];
        effectParamList.setAt(2, 0);
    }
    if (effectParamList.data[3]) {
        delete effectParamList.data[3];
        effectParamList.setAt(3, 0);
    }
    if (effectParamList.data[4]) {
        delete effectParamList.data[4];
        effectParamList.setAt(4, 0);
    }
    if (effectParamList.data[5]) {
        delete effectParamList.data[5];
        effectParamList.setAt(5, 0);
    }
    ImageSpaceEffect_dtor(this);
}
}   // namespace f4m_142873630

// @f4 0x142873870
// ImageSpaceEffectTemporalAA::Setup   imagespaceeffecttemporalaa.cpp:91
namespace f4m_142873880 {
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
    bool enabled;
    char textureState[0xcf];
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
struct RenderTarget;
struct RenderTargets {
    const void* dispatch;
    RenderTarget** entries;
    unsigned short capacity, size, occupied, growBy;
};
struct ImageEffect {
    char effectState[0x30];
    PassArray passes;
    RenderTargets targets;
};

ShaderPass* ImageSpaceShaderParam_ctor(void* storage);
void ImageSpaceShaderParam_ResizeConstantGroup(ShaderPass*, unsigned textures, unsigned targets);

void ImageSpaceEffect_SetEffectCount(ImageEffect*, unsigned passCount);
void NiTArray_SetSize(RenderTargets*, unsigned count);
void ImageSpaceEffect_SetEffect(ImageEffect*, unsigned index, ImageEffectBase& shader, ShaderPass* pass, unsigned flags);


static inline ShaderPass* NewShaderPass() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, 0x90, 0, false);
    return storage ? ImageSpaceShaderParam_ctor(storage) : 0;
}


struct RenderTarget {
    bool active;
    void* texture;
    int colorTarget, depthTarget, cubeTarget;
    unsigned filter, addressMode;
    bool external;
    static void* operator new(size_t size) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980,&DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980,size,0,false);
    }
    RenderTarget() : active(false), texture(0), colorTarget(-1), depthTarget(-1), cubeTarget(-1),
                     filter(0), addressMode(0), external(false) {}
};
void ImageSpaceEffect_SetTexture(ImageEffect*,unsigned,RenderTarget*,unsigned);
void ImageSpaceTexture_SetTextureRenderTarget(RenderTarget*,int);
void ImageSpaceTexture_SetTextureDepthBuffer(RenderTarget*,int);
void ImageSpaceTexture_SetClampMode(RenderTarget*,unsigned);
void ImageSpaceTexture_SetFilterMode(RenderTarget*,unsigned);
extern float DAT_1438c9be0, DAT_1438c9bf8, DAT_1438c9c10, DAT_1438c9c28, DAT_1438c9c40, ImageSpaceEffectTemporalAA_SharpnessS, ImageSpaceEffectTemporalAA_LowFreqS, ImageSpaceEffectTemporalAA_HighFreqS, ImageSpaceEffectTemporalAA_PostSharpenS, ImageSpaceEffectTemporalAA_PostOverlayS;
void ImageSpaceEffect_SetEffectInputs(ImageEffect*, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
void ImageSpaceEffect_SetEffect_2(ImageEffect*, unsigned, ImageEffectBase&, ShaderPass*, unsigned, unsigned);

void ImageSpaceEffectTemporalAA_Setup(ImageEffect* effect, ImageManager* manager) {
    ImageSpaceEffectTemporalAA_SharpnessS = DAT_1438c9be0;
    ImageSpaceEffectTemporalAA_LowFreqS = DAT_1438c9bf8;
    ImageSpaceEffectTemporalAA_HighFreqS = DAT_1438c9c10;
    ImageSpaceEffectTemporalAA_PostSharpenS = DAT_1438c9c28;
    ImageSpaceEffectTemporalAA_PostOverlayS = DAT_1438c9c40;
    ImageSpaceEffect_SetEffectCount(effect, 8);
    NiTArray_SetSize(&effect->targets, 7);
    {
        ImageSpaceEffect_SetTexture(effect, 2, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[2];
        ImageSpaceTexture_SetTextureRenderTarget(target, 58);
        ImageSpaceTexture_SetClampMode(target, 0);
    }
    {
        ImageSpaceEffect_SetTexture(effect, 3, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[3];
        ImageSpaceTexture_SetTextureRenderTarget(target, 59);
        ImageSpaceTexture_SetClampMode(target, 0);
    }
    {
        ImageSpaceEffect_SetTexture(effect, 4, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[4];
        ImageSpaceTexture_SetTextureRenderTarget(target, 32);
        ImageSpaceTexture_SetClampMode(target, 0);
    }
    {
        ImageSpaceEffect_SetTexture(effect, 5, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[5];
        ImageSpaceTexture_SetTextureDepthBuffer(target, 1);
        ImageSpaceTexture_SetClampMode(target, 0);
    }
    {
        ImageSpaceEffect_SetTexture(effect, 6, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[6];
        ImageSpaceTexture_SetTextureRenderTarget(target, 30);
        ImageSpaceTexture_SetClampMode(target, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[190]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(0, pass);
        ImageSpaceEffect_SetEffectInputs(effect, 0, 1, 2, 4, 5, 6, 0, 1, 0, 0, 0);
        ImageSpaceEffect_SetEffect_2(effect, 0, *shader, pass, 3, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[191]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(2, pass);
        ImageSpaceEffect_SetEffectInputs(effect, 2, 1, 2, 4, 5, 6, 0, 1, 0, 0, 0);
        ImageSpaceEffect_SetEffect_2(effect, 2, *shader, pass, 3, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[192]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(4, pass);
        ImageSpaceEffect_SetEffectInputs(effect, 4, 1, 2, 4, 5, 6, 0, 1, 0, 0, 0);
        ImageSpaceEffect_SetEffect_2(effect, 4, *shader, pass, 3, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[190]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(1, pass);
        ImageSpaceEffect_SetEffectInputs(effect, 1, 1, 3, 4, 5, 6, 0, 1, 0, 0, 0);
        ImageSpaceEffect_SetEffect_2(effect, 1, *shader, pass, 2, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[191]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(3, pass);
        ImageSpaceEffect_SetEffectInputs(effect, 3, 1, 3, 4, 5, 6, 0, 1, 0, 0, 0);
        ImageSpaceEffect_SetEffect_2(effect, 3, *shader, pass, 2, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[192]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(5, pass);
        ImageSpaceEffect_SetEffectInputs(effect, 5, 1, 3, 4, 5, 6, 0, 1, 0, 0, 0);
        ImageSpaceEffect_SetEffect_2(effect, 5, *shader, pass, 2, 0);
    }
}
}   // namespace f4m_142873880

// @f4 0x142874900
// ImageSpaceEffectTemporalAA::IsActive   imagespaceeffecttemporalaa.cpp:297
namespace f4m_142874910 {
extern int32_t DAT_146541f98;
extern int32_t DAT_146541f9c;
struct Object_142874910 {
    char pad00[8];
    bool enabled;  // 08
};

// True in mode 1 with the object enabled and the second global clear.
bool ImageSpaceEffectTemporalAA_IsActive(Object_142874910* object)
{
    return DAT_146541f98 == 1 && object->enabled && DAT_146541f9c == 0;
}
}   // namespace f4m_142874910

// @f4 0x142874930
// ImageSpaceEffectTemporalAA::Render   imagespaceeffecttemporalaa.cpp:302
namespace f4m_142874940 {
// Gamebryo's NiTArray (vtable, base, max, size, used count, grow-by).  src: PC_PDB_2019 (class name)
template <class T>
class NiTPrimitiveArray {
public:
    virtual ~NiTPrimitiveArray();

    T GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// The Direct3D 11 interfaces this unit calls through (vtable order of d3d11.h).
struct IUnknown {
    virtual long QueryInterface(const void* riid, void** ppvObject) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct ID3D11Resource : IUnknown {
};

struct ID3D11View : IUnknown {
    virtual void GetDevice(void** ppDevice) = 0;
    virtual long GetPrivateData(const void* guid, unsigned int* pDataSize, void* pData) = 0;
    virtual long SetPrivateData(const void* guid, unsigned int DataSize, const void* pData) = 0;
    virtual long SetPrivateDataInterface(const void* guid, const IUnknown* pData) = 0;
    virtual void GetResource(ID3D11Resource** ppResource) = 0;
};

// NVAPI (nvapi.h declarations, only what this unit uses)
struct NVDX_ObjectHandle__;
typedef NVDX_ObjectHandle__* NVDX_ObjectHandle;

struct NV_GET_CURRENT_SLI_STATE {
    unsigned int version;
    unsigned int maxNumAFRGroups;
    unsigned int numAFRGroups;
    unsigned int currentAFRIndex;
    unsigned int nextFrameAFRIndex;
    unsigned int previousFrameAFRIndex;
    unsigned int bIsCurAFRGroupNew;
};

extern "C" {
int NvAPI_D3D_GetCurrentSLIState(IUnknown* pDevice, NV_GET_CURRENT_SLI_STATE* pSliState);
int NvAPI_D3D_GetObjectHandleForResource(IUnknown* pDevice, IUnknown* pResource, NVDX_ObjectHandle* pHandle);
int NvAPI_D3D_BeginResourceRendering(IUnknown* pDeviceOrContext, NVDX_ObjectHandle obj, unsigned int Flags);
int NvAPI_D3D_EndResourceRendering(IUnknown* pDeviceOrContext, NVDX_ObjectHandle obj, unsigned int Flags);
}

namespace BSGraphics {
    // A depth-stencil target's platform objects (48 bytes).  Reasoned layout.
    struct DepthStencilTarget {
        ID3D11View* pView;
        uint8_t unk08[0x30 - 0x08];
    };

    // src: PC_PDB_2019 (class name)
    class RenderTargetManager;
}

extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;   // the render-target manager
// RenderTargetManager::GetPlatformTargetFromDepthStencilTarget (bound in the shared symbol map)
uint32_t BSGraphics_RenderTargetManager_GetPlatformTargetFromRenderTarget(BSGraphics::RenderTargetManager* apManager, uint32_t auiTarget);
extern BSGraphics::DepthStencilTarget DAT_1461e1378[];  // the renderer's depth-stencil targets
extern IUnknown* DAT_1461e0958;                         // the D3D device
extern bool DAT_1461e2ec8;                              // NVIDIA SLI is available
extern uint32_t ImageSpaceEffectTemporalAA_MaskS;                               // anti-aliasing mode
extern bool ImageSpaceEffectTemporalAA_HandleSceneChangeS;                              // reset the temporal history this frame
extern uint32_t DAT_146541efc;                               // temporal frame parity

class BSTriShape;

// src: PC_PDB_2019 (class name)
class ImageSpaceTexture;

// An ImageSpaceTexture target getter (bound in the shared symbol map)
uint32_t ImageSpaceTexture_GetRenderTarget(ImageSpaceTexture* texture);

// src: PC_PDB_2019 (class name)
class ImageSpaceEffectParam {
public:
    virtual ~ImageSpaceEffectParam();
};

// src: PC_PDB_2019 (class name)
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
};

// src: PC_PDB_2019 (class name).  Virtual slot names past Render are reasoned.
class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);
    virtual void Setup(void* apManager, ImageSpaceEffectParam* apParam);
    virtual void Shutdown();
    virtual void Unk04();
    virtual void BorrowTextures(ImageSpaceEffectParam* apParam);
    virtual void ReturnTextures();
    virtual void Unk07();
    virtual void Unk08();
    virtual void SetRenderStates(ImageSpaceEffectParam* apParam);
    virtual void SetShaderParam(ImageSpaceShaderParam* apParam);
    virtual void RestoreShaderParam(ImageSpaceShaderParam* apParam);

    void AcquireRenderTargets();
    void ReleaseRenderTargets();
    void ApplyEffectTextures(int aiIndex);

    uint8_t unk08[0x10 - 0x08];
    NiTPrimitiveArray<ImageSpaceEffect*> kEffects;
    NiTPrimitiveArray<ImageSpaceShaderParam*> kEffectParams;
    NiTPrimitiveArray<ImageSpaceTexture*> kTextures;
    uint8_t unk58[0x88 - 0x58];
    NiTPrimitiveArray<uint32_t*> kEffectInputs;      // per pass: the texture indices it reads
    uint8_t unkA0[0xb0 - 0xa0];
};

// src: PC_PDB_2019 (class layout)
class ImageSpaceEffectTemporalAA : public ImageSpaceEffect {
public:
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);

    float PreviousInvTexSizeX;
    float PreviousInvTexSizeY;
    float PreviousDynamicWidthRatio;
    float PreviousDynamicHeightRatio;
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

// src: PC_PDB_2019 0x142874940
void ImageSpaceEffectTemporalAA::Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam)
{
    {
    ScopedMemoryContext context(31);

    BorrowTextures(apParam);
    AcquireRenderTargets();

    // Each anti-aliasing mode has its own pair of passes; a history reset uses the last pair.
    uint32_t uiTechnique;
    switch (ImageSpaceEffectTemporalAA_MaskS) {
    case 0:
        uiTechnique = 0;
        break;
    case 1:
        uiTechnique = 2;
        break;
    case 2:
        uiTechnique = 2;
        break;
    case 3:
    case 4:
        uiTechnique = 4;
        break;
    default:
        uiTechnique = 0;
        break;
    }
    if (ImageSpaceEffectTemporalAA_HandleSceneChangeS == true) {
        uiTechnique = 4;
    }
    const uint32_t uiPass = DAT_146541efc + uiTechnique;

    ApplyEffectTextures(uiPass);
    SetRenderStates(apParam);
    ImageSpaceShaderParam* param = kEffectParams.m_pBase[uiPass];
    SetShaderParam(param);
    ImageSpaceEffect* shader = kEffects.m_pBase[uiPass];

    // Under SLI, tell the driver the depth target is rendered this frame.
    NVDX_ObjectHandle hDepth = nullptr;
    ID3D11Resource* pDepthResource = nullptr;
    if (DAT_1461e2ec8) {
        NV_GET_CURRENT_SLI_STATE sliState;
        sliState.version = 0x1001c;
        NvAPI_D3D_GetCurrentSLIState(DAT_1461e0958, &sliState);
        if (sliState.numAFRGroups > 1) {
            const uint32_t uiTarget = ImageSpaceTexture_GetRenderTarget(kTextures.GetAt(*kEffectInputs.GetAt(uiPass)));
            const uint32_t uiPlatform = BSGraphics_RenderTargetManager_GetPlatformTargetFromRenderTarget(&BSGraphics_gRenderTargetManager, uiTarget);
            DAT_1461e1378[uiPlatform].pView->GetResource(&pDepthResource);
            NvAPI_D3D_GetObjectHandleForResource(DAT_1461e0958, pDepthResource, &hDepth);
            NvAPI_D3D_BeginResourceRendering(DAT_1461e0958, hDepth, 1);
        }
    }

    shader->Render(apGeometry, param);

    if (hDepth) {
        NvAPI_D3D_EndResourceRendering(DAT_1461e0958, hDepth, 0);
        pDepthResource->Release();
    }

    RestoreShaderParam(param);
    ReleaseRenderTargets();
    ReturnTextures();

    }
    ImageSpaceEffectTemporalAA_HandleSceneChangeS = false;
}
}   // namespace f4m_142874940

// @f4 0x142874c10
// ImageSpaceEffectTemporalAA::`scalar deleting destructor'
namespace f4m_142874c20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectTemporalAA_dtor(void*, int);

void* ImageSpaceEffectTemporalAA_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ImageSpaceEffectTemporalAA_dtor(apArg1, apArg2);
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
}   // namespace f4m_142874c20

// @f4 0x142b4d5e0
// `dynamic initializer for 'fTAAHighFreq''   imagespaceeffecttemporalaa.cpp:13
namespace f4m_142b4d5f0 {
// src: PC_PDB_2019 0x142b4d5f0: fTAAHighFreq. One definition, two functions: its dynamic initializer 0x142b4d5f0 and its atexit
// destructor 0x142c0a6f0.
SettingT<INISettingCollection> fTAAHighFreq("fTAAHighFreq:Display", 0.8f);
}   // namespace f4m_142b4d5f0

// @f4 0x142b4d650
// `dynamic initializer for 'fTAALowFreq''   imagespaceeffecttemporalaa.cpp:12
namespace f4m_142b4d660 {
// src: PC_PDB_2019 0x142b4d660: fTAALowFreq. One definition, two functions: its dynamic initializer 0x142b4d660 and its atexit
// destructor 0x142c0a730.
SettingT<INISettingCollection> fTAALowFreq("fTAALowFreq:Display", 0.5f);
}   // namespace f4m_142b4d660

// @f4 0x142b4d6c0
// `dynamic initializer for 'fTAAPostOverlay''   imagespaceeffecttemporalaa.cpp:15
namespace f4m_142b4d6d0 {
// src: PC_PDB_2019 0x142b4d6d0: fTAAPostOverlay. One definition, two functions: its dynamic initializer 0x142b4d6d0 and its atexit
// destructor 0x142c0a770.
SettingT<INISettingCollection> fTAAPostOverlay("fTAAPostOverlay:Display", 0.21f);
}   // namespace f4m_142b4d6d0

// @f4 0x142b4d730
// `dynamic initializer for 'fTAAPostSharpen''   imagespaceeffecttemporalaa.cpp:14
namespace f4m_142b4d740 {
// src: PC_PDB_2019 0x142b4d740: fTAAPostSharpen. One definition, two functions: its dynamic initializer 0x142b4d740 and its atexit
// destructor 0x142c0a7b0.
SettingT<INISettingCollection> fTAAPostSharpen("fTAAPostSharpen:Display", 0.21f);
}   // namespace f4m_142b4d740

// @f4 0x142b4d7a0
// `dynamic initializer for 'fTAASharpness''   imagespaceeffecttemporalaa.cpp:11
namespace f4m_142b4d7b0 {
// src: PC_PDB_2019 0x142b4d7b0: fTAASharpness. One definition, two functions: its dynamic initializer 0x142b4d7b0 and its atexit
// destructor 0x142c0a7f0.
SettingT<INISettingCollection> fTAASharpness("fTAASharpen:Display", 1.0f);
}   // namespace f4m_142b4d7b0

// @f4 0x142c0a6e0
// `dynamic atexit destructor for 'fTAAHighFreq''
namespace f4m_142c0a6f0 {
// src: PC_PDB_2019 0x142b4d5f0: fTAAHighFreq. One definition, two functions: its dynamic initializer 0x142b4d5f0 and its atexit
// destructor 0x142c0a6f0.
SettingT<INISettingCollection> fTAAHighFreq("fTAAHighFreq:Display", 0.8f);
}   // namespace f4m_142c0a6f0

// @f4 0x142c0a720
// `dynamic atexit destructor for 'fTAALowFreq''
namespace f4m_142c0a730 {
// src: PC_PDB_2019 0x142b4d660: fTAALowFreq. One definition, two functions: its dynamic initializer 0x142b4d660 and its atexit
// destructor 0x142c0a730.
SettingT<INISettingCollection> fTAALowFreq("fTAALowFreq:Display", 0.5f);
}   // namespace f4m_142c0a730

// @f4 0x142c0a760
// `dynamic atexit destructor for 'fTAAPostOverlay''
namespace f4m_142c0a770 {
// src: PC_PDB_2019 0x142b4d6d0: fTAAPostOverlay. One definition, two functions: its dynamic initializer 0x142b4d6d0 and its atexit
// destructor 0x142c0a770.
SettingT<INISettingCollection> fTAAPostOverlay("fTAAPostOverlay:Display", 0.21f);
}   // namespace f4m_142c0a770

// @f4 0x142c0a7a0
// `dynamic atexit destructor for 'fTAAPostSharpen''
namespace f4m_142c0a7b0 {
// src: PC_PDB_2019 0x142b4d740: fTAAPostSharpen. One definition, two functions: its dynamic initializer 0x142b4d740 and its atexit
// destructor 0x142c0a7b0.
SettingT<INISettingCollection> fTAAPostSharpen("fTAAPostSharpen:Display", 0.21f);
}   // namespace f4m_142c0a7b0

// @f4 0x142c0a7e0
// `dynamic atexit destructor for 'fTAASharpness''
namespace f4m_142c0a7f0 {
// src: PC_PDB_2019 0x142b4d7b0: fTAASharpness. One definition, two functions: its dynamic initializer 0x142b4d7b0 and its atexit
// destructor 0x142c0a7f0.
SettingT<INISettingCollection> fTAASharpness("fTAASharpen:Display", 1.0f);
}   // namespace f4m_142c0a7f0
