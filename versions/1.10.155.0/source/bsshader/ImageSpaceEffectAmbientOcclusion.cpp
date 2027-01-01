#include "f4_common.h"
#include <math.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x142869ee0
// ImageSpaceEffectAmbientOcclusion::ImageSpaceEffectAmbientOcclusion   imagespaceeffectambientocclusion.cpp:82
namespace f4m_142869ef0 {
// Stand-in for ImageSpaceEffect (src: RTTI); its constructor is ImageSpaceEffect_ctor.
class ImageSpaceEffect_FUN_1428ce0b0
{
public:
    ImageSpaceEffect_FUN_1428ce0b0();
    virtual ~ImageSpaceEffect_FUN_1428ce0b0();

    bool isActive;          // 0x08
};

// src: RTTI (class name)
class ImageSpaceEffectAmbientOcclusion : public ImageSpaceEffect_FUN_1428ce0b0
{
public:
    ImageSpaceEffectAmbientOcclusion();
    virtual ~ImageSpaceEffectAmbientOcclusion();
};

// Starts inactive.
ImageSpaceEffectAmbientOcclusion::ImageSpaceEffectAmbientOcclusion()
{
    isActive = false;
}
}   // namespace f4m_142869ef0

// @f4 0x142869f10
// ImageSpaceEffectAmbientOcclusion::~ImageSpaceEffectAmbientOcclusion   imagespaceeffectambientocclusion.cpp:88
namespace f4m_142869f20 {
// An object held in an image space effect's array, deleted through its virtual destructor.  src: reasoned
class ImageSpaceEffectItem {
public:
    virtual ~ImageSpaceEffectItem();
};

// NiTArray<ImageSpaceEffectItem*> (Gamebryo array: base, max size, size, used size, grow-by).  src: reasoned (layout)
struct ImageSpaceEffectItemArray {
    void SetAt(uint16_t index, ImageSpaceEffectItem* element)
    {
        if (index >= m_usSize) {
            m_usSize = index + 1;
            if (element) ++m_usESize;
        } else if (element) {
            if (!m_pBase[index]) ++m_usESize;
        } else if (m_pBase[index]) {
            --m_usESize;
        }
        m_pBase[index] = element;
    }

    const void* const* vtable;
    ImageSpaceEffectItem** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// ImageSpaceEffectAmbientOcclusion over its ImageSpaceEffect base.  src: RTTI
struct ImageSpaceEffectAmbientOcclusion_Object {
    const void* const* vtable;
    uint8_t base[0x20];
    ImageSpaceEffectItemArray items;
};

// vtable of ImageSpaceEffectAmbientOcclusion (src: RTTI)
extern const void* const DAT_143098628[];
// ImageSpaceEffect destructor
void ImageSpaceEffect_dtor(void* effect);

// src: RTTI (ImageSpaceEffectAmbientOcclusion vtable): its destructor
void DestroyImageSpaceEffectAmbientOcclusion(ImageSpaceEffectAmbientOcclusion_Object* effect)
{
    effect->vtable = DAT_143098628;
    if (ImageSpaceEffectItem* item = effect->items.m_pBase[0]) {
        delete item;
        effect->items.SetAt(0, nullptr);
    }
    ImageSpaceEffect_dtor(effect);
}
}   // namespace f4m_142869f20

// @f4 0x142869f80
// ImageSpaceEffectAmbientOcclusion::Setup   imagespaceeffectambientocclusion.cpp:98
namespace f4m_142869f90 {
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

void ComputeKernel(float radius);
void ImageSpaceEffect_SetEffectInputs(ImageEffect*, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
void ImageSpaceEffect_SetEffectInputs_2(ImageEffect*, unsigned, unsigned, unsigned, unsigned, unsigned);
extern float DAT_1438c98b8, DAT_1438c98d0, DAT_1438c98e8;
extern float ImageSpaceEffectAmbientOcclusion_fLightingStrength, ImageSpaceEffectAmbientOcclusion_fRadius, ImageSpaceEffectAmbientOcclusion_fBlurSigma;

void ImageSpaceEffectAmbientOcclusion_Setup(ImageEffect* effect, ImageManager* manager) {
    ComputeKernel(DAT_1438c98e8);
    ImageSpaceEffectAmbientOcclusion_fLightingStrength = DAT_1438c98b8;
    ImageSpaceEffectAmbientOcclusion_fRadius = DAT_1438c98d0;
    ImageSpaceEffectAmbientOcclusion_fBlurSigma = DAT_1438c98e8;
    ImageSpaceEffect_SetEffectCount(effect, 4);
    NiTArray_SetSize(&effect->targets, 7);
    {
        ImageSpaceEffect_SetTexture(effect, 3, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[3];
        ImageSpaceTexture_SetTextureRenderTarget(target, 38);
        ImageSpaceTexture_SetClampMode(target, 0);
        ImageSpaceTexture_SetFilterMode(target, 1);
    }
    {
        ImageSpaceEffect_SetTexture(effect, 4, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[4];
        ImageSpaceTexture_SetTextureRenderTarget(target, 37);
        ImageSpaceTexture_SetClampMode(target, 0);
        ImageSpaceTexture_SetFilterMode(target, 1);
    }
    {
        ImageSpaceEffect_SetTexture(effect, 5, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[5];
        ImageSpaceTexture_SetTextureRenderTarget(target, 62);
        ImageSpaceTexture_SetClampMode(target, 0);
        ImageSpaceTexture_SetFilterMode(target, 1);
    }
    {
        ImageSpaceEffect_SetTexture(effect, 2, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[2];
        ImageSpaceTexture_SetTextureDepthBuffer(target, 1);
        ImageSpaceTexture_SetClampMode(target, 0);
    }
    {
        ImageSpaceEffect_SetTexture(effect, 6, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[6];
        ImageSpaceTexture_SetTextureRenderTarget(target, 27);
        ImageSpaceTexture_SetClampMode(target, 0);
    }
    ImageShader* shader;
    ShaderPass* pass;
    pass = NewShaderPass();
    shader = static_cast<ImageShader*>(manager->effects[165]);
    shader->enabled = true;
    ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
    effect->passes.SetAt(0, pass);
    ImageSpaceEffect_SetEffectInputs(effect, 0, 1, 2, 6, 0, 0, 0);
    ImageSpaceEffect_SetEffect(effect, 0, *shader, pass, 3);
    shader = static_cast<ImageShader*>(manager->effects[72]);
    shader->enabled = true;
    pass = NewShaderPass();
    ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
    effect->passes.SetAt(1, pass);
    ImageSpaceEffect_SetEffectInputs_2(effect, 1, 3, 2, 0, 0);
    ImageSpaceEffect_SetEffect(effect, 1, *shader, pass, 4);
    shader = static_cast<ImageShader*>(manager->effects[166]);
    shader->enabled = true;
    pass = NewShaderPass();
    ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
    effect->passes.SetAt(2, pass);
    ImageSpaceEffect_SetEffectInputs(effect, 2, 4, 2, 6, 0, 0, 0);
    ImageSpaceEffect_SetEffect(effect, 2, *shader, pass, 5);
    pass = NewShaderPass();
    ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
    effect->passes.SetAt(3, pass);
    ImageSpaceEffect_SetEffectInputs(effect, 3, 5, 2, 6, 0, 0, 0);
    ImageSpaceEffect_SetEffect(effect, 3, *shader, pass, 0);
}
}   // namespace f4m_142869f90

// @f4 0x14286a710
// ImageSpaceEffectAmbientOcclusion::UpdateParams   imagespaceeffectambientocclusion.cpp:171
namespace f4m_14286a720 {
struct Camera {
    char transformAndFrustum[0x170];
    float nearPlane, farPlane;
};
struct TargetInfo {
    uint32_t width, height;
    uint32_t renderProperties[6];
};
struct TextureBinding;
struct ConstantBuffer;
struct ImageSpaceFilter {
    char effectState[0x30];
    ConstantBuffer** passes;
    void* resources;
    void* renderTargets;
    TextureBinding** textures;
};
extern Camera* BSShaderManager_spCamera;
extern bool ImageSpaceEffectAmbientOcclusion_bBlurEnabled;
extern TargetInfo BSGraphics_gRenderTargetManager[];
extern float DAT_143850cb8, DAT_143850cbc;
extern uint32_t DAT_1438501f0, DAT_1438501f4;
extern float ImageSpaceEffectAmbientOcclusion_fRadius;
extern uint32_t DAT_146723bd8;
extern const float* DAT_146723bc8;
void ImageSpaceTexture_SetFilterMode(TextureBinding* texture, uint32_t mode);
int32_t ImageSpaceTexture_GetRenderTarget(TextureBinding* texture);
void ImageSpaceShaderParam_SetPixelConstant(ConstantBuffer* constants, uint32_t slot, float x, float y, float z, float w);
void ImageSpaceShaderParam_SetPixelConstant_2(ConstantBuffer* constants, uint32_t slot, const float* data, uint32_t size);

bool ImageSpaceEffectAmbientOcclusion_UpdateParams(ImageSpaceFilter* effect) {
    const float nearPlane = BSShaderManager_spCamera->nearPlane;
    const float farPlane = BSShaderManager_spCamera->farPlane;
    const float depthRange = farPlane - nearPlane;
    const float depthProduct = farPlane * nearPlane;
    ImageSpaceTexture_SetFilterMode(effect->textures[3], ImageSpaceEffectAmbientOcclusion_bBlurEnabled ? 1 : 0);
    ImageSpaceTexture_SetFilterMode(effect->textures[4], ImageSpaceEffectAmbientOcclusion_bBlurEnabled ? 1 : 0);
    ImageSpaceTexture_SetFilterMode(effect->textures[5], ImageSpaceEffectAmbientOcclusion_bBlurEnabled ? 1 : 0);
    ImageSpaceShaderParam_SetPixelConstant(effect->passes[0], 1, -100000000.0f, nearPlane, depthRange, depthProduct);

    ConstantBuffer* pass = effect->passes[0];
    const int32_t targetIndex = ImageSpaceTexture_GetRenderTarget(effect->textures[0]);
    const float width = static_cast<float>(static_cast<uint32_t>(BSGraphics_gRenderTargetManager[targetIndex].width * DAT_143850cb8));
    const float height = static_cast<float>(static_cast<uint32_t>(BSGraphics_gRenderTargetManager[targetIndex].height * DAT_143850cbc));
    const float texelWidth = 1.0f / width, texelHeight = 1.0f / height;
    ImageSpaceShaderParam_SetPixelConstant(pass, 0, texelWidth, texelHeight, width, height);
    ImageSpaceShaderParam_SetPixelConstant(pass, 2, ImageSpaceEffectAmbientOcclusion_fRadius, 0, 0, 0);
    const float inverseWidth = 1.0f / DAT_1438501f0;
    const float inverseHeight = 1.0f / DAT_1438501f4;
    float unitWeight = 1.0f;
    pass = effect->passes[2];
    ImageSpaceShaderParam_SetPixelConstant(pass, 0, texelWidth, texelHeight, inverseWidth, inverseHeight);
    ImageSpaceShaderParam_SetPixelConstant(pass, 1, -100000000.0f, nearPlane, depthRange, depthProduct);
    ImageSpaceShaderParam_SetPixelConstant(pass, 2, 1, 0, 0, 0);
    ImageSpaceShaderParam_SetPixelConstant(pass, 3, static_cast<float>(DAT_146723bd8), 0, 0, 0);
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 4, DAT_146723bc8, DAT_146723bd8 * sizeof(float));
    if (ImageSpaceEffectAmbientOcclusion_bBlurEnabled) {
        ImageSpaceShaderParam_SetPixelConstant(pass, 3, static_cast<float>(DAT_146723bd8), 0, 0, 0);
        ImageSpaceShaderParam_SetPixelConstant_2(pass, 4, DAT_146723bc8, DAT_146723bd8 * sizeof(float));
    } else {
        ImageSpaceShaderParam_SetPixelConstant(pass, 3, 1, 0, 0, 0);
        ImageSpaceShaderParam_SetPixelConstant_2(pass, 4, &unitWeight, sizeof(unitWeight));
    }
    pass = effect->passes[3];
    ImageSpaceShaderParam_SetPixelConstant(pass, 0, texelWidth, texelHeight, inverseWidth, inverseHeight);
    ImageSpaceShaderParam_SetPixelConstant(pass, 1, -100000000.0f, nearPlane, depthRange, depthProduct);
    ImageSpaceShaderParam_SetPixelConstant(pass, 2, 0, 1, 0, 0);
    if (ImageSpaceEffectAmbientOcclusion_bBlurEnabled) {
        ImageSpaceShaderParam_SetPixelConstant(pass, 3, static_cast<float>(DAT_146723bd8), 0, 0, 0);
        ImageSpaceShaderParam_SetPixelConstant_2(pass, 4, DAT_146723bc8, DAT_146723bd8 * sizeof(float));
    } else {
        ImageSpaceShaderParam_SetPixelConstant(pass, 3, 1, 0, 0, 0);
        ImageSpaceShaderParam_SetPixelConstant_2(pass, 4, &unitWeight, sizeof(unitWeight));
    }
    return true;
}
}   // namespace f4m_14286a720

// @f4 0x14286ab40
// ImageSpaceEffectAmbientOcclusion::SetBlurSigma   imagespaceeffectambientocclusion.cpp:264
namespace f4m_14286ab50 {
extern "C" bool ComputeKernel();
extern "C" float ImageSpaceEffectAmbientOcclusion_fBlurSigma;

extern "C" bool ImageSpaceEffectAmbientOcclusion_SetBlurSigma(float value)
{
    float saved = ImageSpaceEffectAmbientOcclusion_fBlurSigma;
    ImageSpaceEffectAmbientOcclusion_fBlurSigma = value;
    if (!ComputeKernel()) {
        ImageSpaceEffectAmbientOcclusion_fBlurSigma = saved;
        return false;
    }
    return true;
}
}   // namespace f4m_14286ab50

// @f4 0x14286aed0
// <lambda_8799afb7df267f726c4c966621b01ad4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14286aee0 {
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
bool lambda_8799afb7_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_14286aee0

// @f4 0x14286af60
// <lambda_d3cb5cbc5691a196535a64fe96e6178c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14286af70 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_d3cb5cbc_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14286af70

// @f4 0x14286af80
// <lambda_d3cb5cbc5691a196535a64fe96e6178c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14286af90 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_d3cb5cbc(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_14286af90

// @f4 0x14286afb0
// ImageSpaceEffectAmbientOcclusion::`scalar deleting destructor'
namespace f4m_14286afc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectAmbientOcclusion_dtor(void*, int);

void* ImageSpaceEffectAmbientOcclusion_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ImageSpaceEffectAmbientOcclusion_dtor(apArg1, apArg2);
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
}   // namespace f4m_14286afc0

// @f4 0x142b4d000
// `anonymous namespace'::`dynamic initializer for 'BlurKernel''   imagespaceeffectambientocclusion.cpp:33
namespace f4m_142b4d010 {
extern unsigned char DAT_146723bc8[];
extern unsigned char DAT_146723bd8[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_BlurKernel();

void init_BlurKernel()
{
    BSTArrayHeapAllocator_ctor(DAT_146723bc8);
    BSTArrayBase_ctor(DAT_146723bd8);
    atexit_f(destroy_BlurKernel);
}
}   // namespace f4m_142b4d010

// @f4 0x142c0a2b0
// `anonymous namespace'::`dynamic atexit destructor for 'BlurKernel''
namespace f4m_142c0a2c0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_146723bc8;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void destroy_BlurKernel()
{
    if (DAT_146723bc8.heap.data) {
        BSTArray_DestructItems(&DAT_146723bc8, 0, DAT_146723bc8.base.size);
        DAT_146723bc8.heap.Deallocate();
        DAT_146723bc8.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_146723bc8.base);
    BSTArrayHeapAllocator_dtor(&DAT_146723bc8.heap);
}
}   // namespace f4m_142c0a2c0
