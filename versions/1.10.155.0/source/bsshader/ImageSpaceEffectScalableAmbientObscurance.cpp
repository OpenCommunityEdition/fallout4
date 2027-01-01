#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"
#include <new>

// @f4 0x142871990
// ImageSpaceEffectScalableAmbientObscurance::ImageSpaceEffectScalableAmbientObscurance   imagespaceeffectscalableambientobscurance.cpp:35
namespace f4m_1428719a0 {
struct Object
{
	void** pVtable;
	unsigned char u8;
	char pad09[0xa7];
	unsigned int ub0;
	unsigned char ub4;
};
extern void* DAT_143098ab8[];
void ImageSpaceEffect_ctor(Object* apThis);

Object* ImageSpaceEffectScalableAmbientObscurance_ctor(Object* apThis)
{
	ImageSpaceEffect_ctor(apThis);
	apThis->pVtable = DAT_143098ab8;
	apThis->u8 = 0;
	apThis->ub4 = 0;
	apThis->ub0 = 0;
	return apThis;
}
}   // namespace f4m_1428719a0

// @f4 0x1428719d0
// ImageSpaceEffectScalableAmbientObscurance::~ImageSpaceEffectScalableAmbientObscurance   imagespaceeffectscalableambientobscurance.cpp:43
namespace f4m_1428719e0 {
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
struct ImageSpaceEffectScalableAmbientObscurance;
extern void ImageSpaceEffect_dtor(ImageSpaceEffectScalableAmbientObscurance*);

struct ImageSpaceEffectScalableAmbientObscurance {
    virtual ~ImageSpaceEffectScalableAmbientObscurance();
    bool isActive;
    bool paramsChanged;
    EffectPassArray<ImageSpaceEffect> effectList;
    EffectPassArray<ImageSpaceEffectParam> effectParamList;
};


// src: RTTI. Each owned pass releases its parameter block before the base effect is destroyed.
ImageSpaceEffectScalableAmbientObscurance::~ImageSpaceEffectScalableAmbientObscurance() {
    if (effectParamList.data[0]) {
        delete effectParamList.data[0];
        effectParamList.setAt(0, 0);
    }
    if (effectParamList.data[1]) {
        delete effectParamList.data[1];
        effectParamList.setAt(1, 0);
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
    if (effectParamList.data[7]) {
        delete effectParamList.data[7];
        effectParamList.setAt(7, 0);
    }
    if (effectParamList.data[8]) {
        delete effectParamList.data[8];
        effectParamList.setAt(8, 0);
    }
    if (effectParamList.data[9]) {
        delete effectParamList.data[9];
        effectParamList.setAt(9, 0);
    }
    ImageSpaceEffect_dtor(this);
}
}   // namespace f4m_1428719e0

// @f4 0x142871c60
// ImageSpaceEffectScalableAmbientObscurance::Setup   imagespaceeffectscalableambientobscurance.cpp:129
namespace f4m_142871c70 {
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
void ImageSpaceEffect_SetEffectInputs(ImageEffect*,unsigned,unsigned,unsigned);
void ImageSpaceEffect_SetEffectInputs_2(ImageEffect*,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned);
extern float DAT_1438c9b40,DAT_1438c9b58,DAT_1438c9b70;
extern float ImageSpaceEffectScalableAmbientObscurance_fIntensity,ImageSpaceEffectScalableAmbientObscurance_fRadius,ImageSpaceEffectScalableAmbientObscurance_fBias;
// Configure the render targets and connect the image-processing passes.
void ImageSpaceEffectScalableAmbientObscurance_Setup(ImageEffect* effect, ImageManager* manager) {
    ImageSpaceEffectScalableAmbientObscurance_fIntensity = DAT_1438c9b40;
    ImageSpaceEffectScalableAmbientObscurance_fRadius = DAT_1438c9b58;
    ImageSpaceEffectScalableAmbientObscurance_fBias = DAT_1438c9b70;
    ImageSpaceEffect_SetEffectCount(effect,10);
    NiTArray_SetSize(&effect->targets,14);
    {
        ImageSpaceEffect_SetTexture(effect,5,new RenderTarget,0);
        RenderTarget* target = effect->targets.entries[5];
        ImageSpaceTexture_SetTextureRenderTarget(target,40);
        ImageSpaceTexture_SetClampMode(target,0);
        ImageSpaceTexture_SetFilterMode(target,0);
    }
    {
        ImageSpaceEffect_SetTexture(effect,6,new RenderTarget,0);
        RenderTarget* target = effect->targets.entries[6];
        ImageSpaceTexture_SetTextureRenderTarget(target,41);
        ImageSpaceTexture_SetClampMode(target,0);
        ImageSpaceTexture_SetFilterMode(target,0);
    }
    {
        ImageSpaceEffect_SetTexture(effect,7,new RenderTarget,0);
        RenderTarget* target = effect->targets.entries[7];
        ImageSpaceTexture_SetTextureRenderTarget(target,42);
        ImageSpaceTexture_SetClampMode(target,0);
        ImageSpaceTexture_SetFilterMode(target,0);
    }
    {
        ImageSpaceEffect_SetTexture(effect,8,new RenderTarget,0);
        RenderTarget* target = effect->targets.entries[8];
        ImageSpaceTexture_SetTextureRenderTarget(target,43);
        ImageSpaceTexture_SetClampMode(target,0);
        ImageSpaceTexture_SetFilterMode(target,0);
    }
    {
        ImageSpaceEffect_SetTexture(effect,9,new RenderTarget,0);
        RenderTarget* target = effect->targets.entries[9];
        ImageSpaceTexture_SetTextureRenderTarget(target,44);
        ImageSpaceTexture_SetClampMode(target,0);
        ImageSpaceTexture_SetFilterMode(target,0);
    }
    {
        ImageSpaceEffect_SetTexture(effect,10,new RenderTarget,0);
        RenderTarget* target = effect->targets.entries[10];
        ImageSpaceTexture_SetTextureRenderTarget(target,45);
        ImageSpaceTexture_SetClampMode(target,0);
        ImageSpaceTexture_SetFilterMode(target,0);
    }
    {
        ImageSpaceEffect_SetTexture(effect,11,new RenderTarget,0);
        RenderTarget* target = effect->targets.entries[11];
        ImageSpaceTexture_SetTextureRenderTarget(target,52);
        ImageSpaceTexture_SetClampMode(target,0);
        ImageSpaceTexture_SetFilterMode(target,0);
    }
    {
        ImageSpaceEffect_SetTexture(effect,12,new RenderTarget,0);
        RenderTarget* target = effect->targets.entries[12];
        ImageSpaceTexture_SetTextureRenderTarget(target,53);
        ImageSpaceTexture_SetClampMode(target,0);
        ImageSpaceTexture_SetFilterMode(target,0);
    }
    {
        ImageSpaceEffect_SetTexture(effect,13,new RenderTarget,0);
        RenderTarget* target = effect->targets.entries[13];
        ImageSpaceTexture_SetTextureRenderTarget(target,54);
        ImageSpaceTexture_SetClampMode(target,0);
        ImageSpaceTexture_SetFilterMode(target,0);
    }
    {
        ImageSpaceEffect_SetTexture(effect,2,new RenderTarget,0);
        RenderTarget* target = effect->targets.entries[2];
        ImageSpaceTexture_SetTextureDepthBuffer(target,1);
        ImageSpaceTexture_SetClampMode(target,0);
    }
    {
        ImageSpaceEffect_SetTexture(effect,3,new RenderTarget,0);
        RenderTarget* target = effect->targets.entries[3];
        ImageSpaceTexture_SetTextureRenderTarget(target,27);
        ImageSpaceTexture_SetClampMode(target,0);
    }
    {
        ImageSpaceEffect_SetTexture(effect,4,new RenderTarget,0);
        RenderTarget* target = effect->targets.entries[4];
        ImageSpaceTexture_SetTextureRenderTarget(target,32);
        ImageSpaceTexture_SetClampMode(target,0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[176]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(0,pass);
        ImageSpaceEffect_SetEffectInputs(effect,0,2,0);
        ImageSpaceEffect_SetEffect(effect,0,*shader,pass,5);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[177]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(1,pass);
        ImageSpaceEffect_SetEffectInputs(effect,1,6,0);
        ImageSpaceEffect_SetEffect(effect,1,*shader,pass,7);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[177]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(2,pass);
        ImageSpaceEffect_SetEffectInputs(effect,2,7,0);
        ImageSpaceEffect_SetEffect(effect,2,*shader,pass,8);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[177]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(3,pass);
        ImageSpaceEffect_SetEffectInputs(effect,3,8,0);
        ImageSpaceEffect_SetEffect(effect,3,*shader,pass,9);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[177]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(4,pass);
        ImageSpaceEffect_SetEffectInputs(effect,4,9,0);
        ImageSpaceEffect_SetEffect(effect,4,*shader,pass,10);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[178]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(5,pass);
        ImageSpaceEffect_SetEffectInputs_2(effect,5,5,3,12,4,2,0,0,0);
        ImageSpaceEffect_SetEffect(effect,5,*shader,pass,11);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(6,pass);
        ImageSpaceEffect_SetEffectInputs_2(effect,6,5,3,11,4,2,0,0,0);
        ImageSpaceEffect_SetEffect(effect,6,*shader,pass,12);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[179]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(7,pass);
        ImageSpaceEffect_SetEffectInputs(effect,7,11,0);
        ImageSpaceEffect_SetEffect(effect,7,*shader,pass,13);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[179]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(8,pass);
        ImageSpaceEffect_SetEffectInputs(effect,8,12,0);
        ImageSpaceEffect_SetEffect(effect,8,*shader,pass,13);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[180]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(9,pass);
        ImageSpaceEffect_SetEffectInputs(effect,9,13,0);
        ImageSpaceEffect_SetEffect(effect,9,*shader,pass,0);
    }
}
}   // namespace f4m_142871c70

// @f4 0x142872d90
// ImageSpaceEffectScalableAmbientObscurance::UpdateParams   imagespaceeffectscalableambientobscurance.cpp:329
namespace f4m_142872da0 {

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

class ImageSpaceEffectScalableAmbientObscurance : public ImageSpaceEffect {
public:
    virtual bool UpdateParams(ImageSpaceEffectParam*);
    uint32_t mode;
};

struct CameraFrustum {
    float left, right, top, bottom, nearPlane, farPlane;
};
struct SceneCamera {
    uint8_t beforeFrustum[0x160];
    CameraFrustum frustum;
};
extern SceneCamera* BSShaderManager_spCamera;
extern uint32_t DAT_14384fd50, DAT_14384fd54;
extern float DAT_143850cb8, DAT_143850cbc;
extern float ImageSpaceEffectScalableAmbientObscurance_fRadius, ImageSpaceEffectScalableAmbientObscurance_fIntensity, ImageSpaceEffectScalableAmbientObscurance_fBias;

void ImageSpaceShaderParam_SetPixelConstant(ImageSpaceEffectParam*, int index, float x, float y, float z, float w);
float BSRandom_Float(float minimum, float maximum);

static inline void SetDimensions(ImageSpaceEffectParam* pass, int index, uint32_t width, uint32_t height)
{
    ImageSpaceShaderParam_SetPixelConstant(pass, index, float(width), float(height), 1.0f / width, 1.0f / height);
}

// src: ImageSpaceEffectScalableAmbientObscurance RTTI, UpdateParams virtual slot.
// Supply the depth reconstruction, mip dimensions, and projection constants to the AO passes.
bool ImageSpaceEffectScalableAmbientObscurance::UpdateParams(ImageSpaceEffectParam*)
{
    const CameraFrustum& frustum = BSShaderManager_spCamera->frustum;
    const float nearPlane = frustum.nearPlane, farPlane = frustum.farPlane;
    const uint32_t width = uint32_t(DAT_14384fd50 * DAT_143850cb8);
    const uint32_t height = uint32_t(DAT_14384fd54 * DAT_143850cbc);
    const uint32_t halfWidth = width >> 1, halfHeight = height >> 1;
    const uint32_t quarterWidth = width >> 2, quarterHeight = height >> 2;
    const uint32_t eighthWidth = width >> 3, eighthHeight = height >> 3;
    const uint32_t sixteenthWidth = width >> 4, sixteenthHeight = height >> 4;
    const float xScale = 2.0f / (frustum.right - frustum.left);
    const float yScale = 2.0f / (frustum.top - frustum.bottom);

    ImageSpaceEffectParam* pass = effectParamList.data[0];
    ImageSpaceShaderParam_SetPixelConstant(pass, 0, farPlane * nearPlane, nearPlane - farPlane,
                  farPlane, 0);
    ImageSpaceShaderParam_SetPixelConstant(pass, 1, float(width), float(height), 0, 0);
    SetDimensions(effectParamList.data[1], 0, halfWidth, halfHeight);
    SetDimensions(effectParamList.data[2], 0, quarterWidth, quarterHeight);
    SetDimensions(effectParamList.data[3], 0, eighthWidth, eighthHeight);
    SetDimensions(effectParamList.data[4], 0, sixteenthWidth, sixteenthHeight);

    const float angle = BSRandom_Float(0, 3.14159265358979323846f);
    pass = effectParamList.data[5 + (mode != 0)];
    ImageSpaceShaderParam_SetPixelConstant(pass, 0, -2.0f / (float(width) * xScale), -2.0f / (float(height) * yScale),
                  1.0f / xScale, 1.0f / yScale);
    ImageSpaceShaderParam_SetPixelConstant(pass, 1, angle, ImageSpaceEffectScalableAmbientObscurance_fRadius, ImageSpaceEffectScalableAmbientObscurance_fBias, ImageSpaceEffectScalableAmbientObscurance_fIntensity);
    SetDimensions(pass, 2, width, height);
    SetDimensions(effectParamList.data[7 + (mode != 0)], 0, width, height);
    SetDimensions(effectParamList.data[9], 0, width, height);
    return true;
}
}   // namespace f4m_142872da0

// @f4 0x142873180
// ImageSpaceEffectScalableAmbientObscurance::IsActive   imagespaceeffectscalableambientobscurance.cpp:406
namespace f4m_142873190 {
extern bool DAT_1438c9b28;
struct Object_142873190 {
    char pad00[8];
    bool enabled;  // 08
};

// True when both the global flag at 0x1438c9b28 and the object's flag are set.
bool ImageSpaceEffectScalableAmbientObscurance_IsActive(Object_142873190* object)
{
    return DAT_1438c9b28 && object->enabled;
}
}   // namespace f4m_142873190

// @f4 0x1428731a0
// ImageSpaceEffectScalableAmbientObscurance::Render   imagespaceeffectscalableambientobscurance.cpp:413
namespace f4m_1428731b0 {
// Gamebryo's NiTArray (vtable, base, max, size, used count, grow-by).  src: PC_PDB_2019 (class name)
template <class T>
class NiTPrimitiveArray {
public:
    virtual ~NiTPrimitiveArray();

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class BSTriShape;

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
    uint8_t unk40[0xb0 - 0x40];
};

// src: PC_PDB_2019 (class layout)
class ImageSpaceEffectScalableAmbientObscurance : public ImageSpaceEffect {
public:
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);

    int m_CurrentFrame;
    bool EditorMode;
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

// src: PC_PDB_2019 0x1428731b0
void ImageSpaceEffectScalableAmbientObscurance::Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam)
{
    ScopedMemoryContext context(31);

    // The obscurance passes alternate between two frames.
    ++m_CurrentFrame;
    if (m_CurrentFrame >= 2) {
        m_CurrentFrame = 0;
    }

    BorrowTextures(apParam);
    AcquireRenderTargets();
    for (unsigned int i = 0; i < kEffects.m_usSize; ++i) {
        if ((i == 6 || i == 8) && m_CurrentFrame == 0) {
            continue;
        }
        if ((i == 5 || i == 7) && m_CurrentFrame == 1) {
            continue;
        }
        ApplyEffectTextures(i);
        SetRenderStates(apParam);
        ImageSpaceShaderParam* param = kEffectParams.m_pBase[i];
        SetShaderParam(param);
        kEffects.m_pBase[i]->Render(apGeometry, param);
        RestoreShaderParam(param);
    }
    ReleaseRenderTargets();
    ReturnTextures();
}
}   // namespace f4m_1428731b0

// @f4 0x1428732f0
// ImageSpaceEffectScalableAmbientObscurance::ActivateEditorMode   imagespaceeffectscalableambientobscurance.cpp:101
namespace f4m_142873300 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char*, unsigned*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class ImageSpaceEffectParam {};
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
    char constantsAndTextures[0x90];
public:
    ImageSpaceShaderParam();
    void ResizeConstantGroup(int aiVSize, int aiPSize);
    static void* operator new(size_t size) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(DAT_1438cc980), size, 0, false);
    }
};

template<class T> struct NiTPrimitiveArray {
    virtual ~NiTPrimitiveArray();
    T* data;
    unsigned short capacity, end, count, growBy;
    void SetAt(unsigned short index, T value) {
        if (index >= end) {
            end = index + 1;
            if (value) ++count;
        } else if (value) {
            if (!data[index]) ++count;
        } else if (data[index]) {
            --count;
        }
        data[index] = value;
    }
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    bool bIsActive, bParamsChanged;
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
    NiTPrimitiveArray<ImageSpaceEffectParam*> pEffectParamList;
    char textureAndOutputState[0x70];
};
class BSShader { public: virtual ~BSShader(); char shaderState[0x110]; };
struct ConstantNames : BSTArrayHeapAllocator, BSTArrayBase {};
class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    char technique[0x18];
    ConstantNames VertexConstantNamesA, PixelConstantNamesA;
};
struct ImageSpaceManager {
    int ScissorRect[4];
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
};
extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern float ImageSpaceEffectScalableAmbientObscurance_fBias;
extern void ImageSpaceEffect_SetEffectInputs_2(ImageSpaceEffect*, int, int, int, int, int, int, int, int, int);
extern void ImageSpaceEffect_SetEffect(ImageSpaceEffect*, int, ImageSpaceEffect*, ImageSpaceEffectParam*, int);

class ImageSpaceEffectScalableAmbientObscurance : public ImageSpaceEffect {
public:
    int m_CurrentFrame;
    bool EditorMode;
    void ActivateEditorMode();
};

// src: PC_PDB_2019 0x142873300
void ImageSpaceEffectScalableAmbientObscurance::ActivateEditorMode() {
    if (EditorMode) return;
    ImageSpaceShaderParam* param = new ImageSpaceShaderParam;
    BSImagespaceShader* shader = static_cast<BSImagespaceShader*>(ImageSpaceManager_pInstance->pEffectList.data[181]);
    shader->bIsActive = true;
    param->ResizeConstantGroup(shader->VertexConstantNamesA.size - 1, shader->PixelConstantNamesA.size);
    pEffectParamList.SetAt(5, param);
    ImageSpaceEffect_SetEffectInputs_2(this, 5, 5, 3, 12, 4, 2, 0, 0, 0);
    ImageSpaceEffect_SetEffect(this, 5, shader, param, 11);
    shader->bIsActive = true;
    param->ResizeConstantGroup(shader->VertexConstantNamesA.size - 1, shader->PixelConstantNamesA.size);
    pEffectParamList.SetAt(6, param);
    ImageSpaceEffect_SetEffectInputs_2(this, 6, 5, 3, 11, 4, 2, 0, 0, 0);
    ImageSpaceEffect_SetEffect(this, 6, shader, param, 12);
    ImageSpaceEffectScalableAmbientObscurance_fBias = 5.0f;
    EditorMode = true;
}
}   // namespace f4m_142873300

// @f4 0x142873560
// ImageSpaceEffectScalableAmbientObscurance::`scalar deleting destructor'
namespace f4m_142873570 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectScalableAmbientObscurance_dtor(void*, int);

void* ImageSpaceEffectScalableAmbientObscurance_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ImageSpaceEffectScalableAmbientObscurance_dtor(apArg1, apArg2);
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
}   // namespace f4m_142873570

// @f4 0x142b4d430
// `dynamic initializer for 'bSAOEnable''   imagespaceeffectscalableambientobscurance.cpp:22
namespace f4m_142b4d440 {
// src: PC_PDB_2019 0x142b4d440: bSAOEnable. One definition, two functions: its dynamic initializer 0x142b4d440 and its atexit
// destructor 0x142c0a5f0.
SettingT<INIPrefSettingCollection> bSAOEnable("bSAOEnable:Display", true);
}   // namespace f4m_142b4d440

// @f4 0x142b4d490
// `dynamic initializer for 'fSAOBias''   imagespaceeffectscalableambientobscurance.cpp:25
namespace f4m_142b4d4a0 {
// src: PC_PDB_2019 0x142b4d4a0: fSAOBias. One definition, two functions: its dynamic initializer 0x142b4d4a0 and its atexit
// destructor 0x142c0a630.
SettingT<INISettingCollection> fSAOBias("fSAOBias:Display", 0.6f);
}   // namespace f4m_142b4d4a0

// @f4 0x142b4d500
// `dynamic initializer for 'fSAOIntensity''   imagespaceeffectscalableambientobscurance.cpp:23
namespace f4m_142b4d510 {
// src: PC_PDB_2019 0x142b4d510: fSAOIntensity. One definition, two functions: its dynamic initializer 0x142b4d510 and its atexit
// destructor 0x142c0a670.
SettingT<INISettingCollection> fSAOIntensity("fSAOIntensity:Display", 7.1f);
}   // namespace f4m_142b4d510

// @f4 0x142b4d570
// `dynamic initializer for 'fSAORadius''   imagespaceeffectscalableambientobscurance.cpp:24
namespace f4m_142b4d580 {
// src: PC_PDB_2019 0x142b4d580: fSAORadius. One definition, two functions: its dynamic initializer 0x142b4d580 and its atexit
// destructor 0x142c0a6b0.
SettingT<INISettingCollection> fSAORadius("fSAORadius:Display", 108.2f);
}   // namespace f4m_142b4d580

// @f4 0x142c0a5e0
// `dynamic atexit destructor for 'bSAOEnable''
namespace f4m_142c0a5f0 {
// src: PC_PDB_2019 0x142b4d440: bSAOEnable. One definition, two functions: its dynamic initializer 0x142b4d440 and its atexit
// destructor 0x142c0a5f0.
SettingT<INIPrefSettingCollection> bSAOEnable("bSAOEnable:Display", true);
}   // namespace f4m_142c0a5f0

// @f4 0x142c0a620
// `dynamic atexit destructor for 'fSAOBias''
namespace f4m_142c0a630 {
// src: PC_PDB_2019 0x142b4d4a0: fSAOBias. One definition, two functions: its dynamic initializer 0x142b4d4a0 and its atexit
// destructor 0x142c0a630.
SettingT<INISettingCollection> fSAOBias("fSAOBias:Display", 0.6f);
}   // namespace f4m_142c0a630

// @f4 0x142c0a660
// `dynamic atexit destructor for 'fSAOIntensity''
namespace f4m_142c0a670 {
// src: PC_PDB_2019 0x142b4d510: fSAOIntensity. One definition, two functions: its dynamic initializer 0x142b4d510 and its atexit
// destructor 0x142c0a670.
SettingT<INISettingCollection> fSAOIntensity("fSAOIntensity:Display", 7.1f);
}   // namespace f4m_142c0a670

// @f4 0x142c0a6a0
// `dynamic atexit destructor for 'fSAORadius''
namespace f4m_142c0a6b0 {
// src: PC_PDB_2019 0x142b4d580: fSAORadius. One definition, two functions: its dynamic initializer 0x142b4d580 and its atexit
// destructor 0x142c0a6b0.
SettingT<INISettingCollection> fSAORadius("fSAORadius:Display", 108.2f);
}   // namespace f4m_142c0a6b0
