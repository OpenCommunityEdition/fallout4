#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1428c8140
// BSImagespaceShader::BSImagespaceShader   bsimagespaceshader.cpp:73
namespace f4m_1428c8150 {
// src: PDB 1.10.155

extern "C" char DAT_14309dab8[];
extern "C" char DAT_14309dac8[];

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a);
void BSTArrayBase_ctor(BSTArrayBase* b);

template <class T>
struct ShaderList_1428c8150 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline ShaderList_1428c8150() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
    __forceinline void Push(const T& val) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(T));
        if (idx != (uint32_t)-1) {
            T* slot = &static_cast<T*>(alloc.data)[idx];
            if (slot) {
                *slot = val;
            }
        }
    }
};

class __declspec(novtable) NiRefObject {
public:
    virtual ~NiRefObject();
    uint32_t refCount;
    uint32_t pad0c;
};

class __declspec(novtable) BSReloadShaderI {
public:
    virtual void ReloadShaders(void*);
};

class __declspec(novtable) BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint32_t shaderType;
    uint8_t unk1c[0xfc];
    BSShader(const char* name);
};

class __declspec(novtable) ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk08[0xa8];
    ImageSpaceEffect();
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name1;
    const char* name2;
    uint32_t field1d8;
    uint8_t field1dc;
    uint8_t unk1dd[3];
    ShaderList_1428c8150<const char*> arr1e0;
    ShaderList_1428c8150<const char*> arr1f8;
    ShaderList_1428c8150<const char*> arr210;
    ShaderList_1428c8150<const char*> arr228;

    BSImagespaceShader(const char* name);
};

BSImagespaceShader::BSImagespaceShader(const char* name)
    : BSShader(name)
    , ImageSpaceEffect()
{
    shaderType = 12;
    name2 = 0;
    arr1e0.Push(DAT_14309dab8);
    name1 = DAT_14309dac8;
    field1d8 = 0;
    field1dc = 0;
}
}   // namespace f4m_1428c8150

// @f4 0x1428c8b20
// BSImagespaceShader::Render   bsimagespaceshader.cpp:402
namespace f4m_1428c8b30 {
class BSShaderProperty;
class BSGeometry;
class BSLight;
class ImageSpaceTexture;
class ImageSpaceEffect;

namespace BSGraphics {
enum SetRenderTargetMode {
    ClearTarget = 0,
    KeepTarget = 3
}; // src: inferred from the clear-color and unbind paths.

class Renderer {
public:
    void SetClearColor(float red, float green, float blue, float alpha);
    void RestorePreviousClearColor();
};

class RenderTargetManager {
public:
    void SetCurrentRenderTarget(int index, int target, SetRenderTargetMode mode);
    void SetCurrentViewportDefault();
    void SetCurrentViewportForceToRenderTargetDimensions();
};
}

// src: RTTI and reference-counted geometry lifetime.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&refCount);
    }

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

class BSGeometry : public NiRefObject {};
class BSTriShape : public BSGeometry {};

// src: RTTI and the temporary geometry reference.
template <class T>
class NiPointer {
public:
    NiPointer(T* pointer) : object(pointer)
    {
        if (pointer)
            pointer->IncRefCount();
    }

    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    operator T*() const { return object; }

private:
    T* object;
};

// src: RTTI and the image-space effect array constructors.
template <class T>
class NiTPrimitiveArray {
public:
    virtual ~NiTPrimitiveArray();

    T* elements;
    unsigned short capacity;
    unsigned short size;
    unsigned short count;
    unsigned short growBy;
};

class ImageSpaceEffectParam {
public:
    virtual ~ImageSpaceEffectParam();
};

// src: RTTI for the class and the renderer's use of the clear color.
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
    unsigned int passIndex;
    bool useClearColor;
    float clearRed;
    float clearGreen;
    float clearBlue;
    float clearAlpha;
};

// src: RTTI for the class and the geometry selected for each viewport.
class ImageSpaceManager {
public:
    ImageSpaceEffect** effects;
    ImageSpaceTexture* sourceTexture;
    ImageSpaceTexture* destinationTexture;
    BSTriShape* screenTriangle;
    NiPointer<BSTriShape> viewportTriangle;
    BSTriShape* screenQuad;
    NiPointer<BSTriShape> screenGeometry;
    BSTriShape* dynamicGeometry;
    NiPointer<BSTriShape> GetDynamicGeometry() const { return dynamicGeometry; }
};

// src: RTTI for the interface and the shader reload entry points.
class BSReloadShaderI {
public:
    virtual void ReloadShaders(bool force);
    virtual void ReloadShaders(class BSIStream* stream);
};

// src: RTTI for the base classes and shader setup and restore entry points.
class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    virtual bool SetupTechnique(unsigned int technique);
    virtual void RestoreTechnique();
    virtual void SetupMaterial();
    virtual void RestoreMaterial();
    virtual void SetupGeometry();
    virtual void RestoreGeometry();
    virtual void SetupAlphaTest();
    virtual void RestoreAlphaTest();
    virtual void SetupAlphaBlend();
    virtual void RestoreAlphaBlend();
    virtual void SetupDepthState();
    virtual void RestoreDepthState();
    virtual void PreRender();
    virtual void PostRender();

private:
    struct TechniqueTable {
        void* entries;
        void* allocator;
        void* sentinel;
        unsigned int capacity;
        unsigned int freeEntries;
        unsigned int lastFreeEntry;
        unsigned int entryCount;
    };

    TechniqueTable vertexTechniques;
    TechniqueTable pixelTechniques;
    TechniqueTable computeTechniques;
    TechniqueTable vertexTechniqueNames;
    TechniqueTable pixelTechniqueNames;
    TechniqueTable computeTechniqueNames;
    const char* shaderName;
    unsigned int shaderType;
};
static_assert(sizeof(BSShader) == 0x118, "BSShader layout");

// src: RTTI and the effect input, output, and viewport fields.
class ImageSpaceEffect {
public:
    class EffectInput;
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);

protected:
    const char* effectName;
    NiTPrimitiveArray<ImageSpaceEffect*> effects;
    NiTPrimitiveArray<ImageSpaceEffectParam*> effectParams;
    NiTPrimitiveArray<EffectInput*> renderTargets;
    NiTPrimitiveArray<ImageSpaceTexture*> effectTextures;
    NiTPrimitiveArray<int> textureIndices;
    NiTPrimitiveArray<int> textureFilters;
    unsigned int effectCount;
    unsigned int renderTargetCount;
    bool useDefaultViewport;
};
static_assert(sizeof(ImageSpaceEffect) == 0xB0, "ImageSpaceEffect layout");

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);
};

// src: PC_PDB_2019 constructor signature and the render-pass state.
class BSRenderPass {
private:
    BSShader* shader;
    BSShaderProperty* shaderProperty;
    BSGeometry* geometry;
    unsigned int technique;
    unsigned char lightCount;
    unsigned char maxLights;
    BSLight** lights;
    BSRenderPass* next;
    BSRenderPass* nextInGroup;
    void* commandBuffer;
    void* vertexConstants;
    void* pixelConstants;
    unsigned int flags;
};

void BSRenderPass_ctor(BSRenderPass* pass, BSShader* shader, BSShaderProperty* property,
                   BSGeometry* geometry, unsigned int technique, unsigned char lightCount, BSLight** lights);
void BSRenderPass_dtor(BSRenderPass* pass);

class BSBatchRenderer {
public:
    static bool RenderPassImmediately(BSRenderPass* pass, unsigned int flags, bool alphaTest);
    static void EndPass();
};

extern ImageSpaceShaderParam* DAT_146733330;
extern ImageSpaceShaderParam BSImagespaceShader_DefaultParam;
extern bool DAT_146541f91;
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern const float DAT_142c48d60;

int ImageSpaceTexture_GetRenderTarget(ImageSpaceEffect::EffectInput* input);

// src: PC_PDB_2019 0x1428c8b30
void BSImagespaceShader::Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam)
{
    DAT_146733330 = apParam ? static_cast<ImageSpaceShaderParam*>(apParam) : &BSImagespaceShader_DefaultParam;

    const bool backBuffer = ImageSpaceTexture_GetRenderTarget(renderTargets.elements[0]) == 0;
    bool clearColor = DAT_146733330->useClearColor;
    if (backBuffer && DAT_146541f91) {
        const float alpha = DAT_142c48d60;
        clearColor = true;
        BSGraphics_gRenderer.SetClearColor(0.0f, 0.0f, 0.0f, alpha);
    } else if (clearColor) {
        BSGraphics_gRenderer.SetClearColor(DAT_146733330->clearRed, DAT_146733330->clearGreen,
                                    DAT_146733330->clearBlue, DAT_146733330->clearAlpha);
    }

    for (unsigned int index = 0; index < renderTargetCount; ++index) {
        const int target = ImageSpaceTexture_GetRenderTarget(renderTargets.elements[index]);
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(static_cast<int>(index), target,
                                             clearColor ? BSGraphics::ClearTarget : BSGraphics::KeepTarget);
    }

    if (useDefaultViewport)
        BSGraphics_gRenderTargetManager.SetCurrentViewportDefault();
    else
        BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();

    if (!useDefaultViewport && apGeometry == ImageSpaceManager_pInstance->GetDynamicGeometry())
        apGeometry = ImageSpaceManager_pInstance->screenQuad;

    PreRender();
    BSRenderPass pass;
    BSRenderPass_ctor(&pass, this, 0, apGeometry, 0, 0, 0);
    BSBatchRenderer::RenderPassImmediately(&pass, 0, false);
    PostRender();

    for (unsigned int index = 1; index < renderTargetCount; ++index)
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(static_cast<int>(index), -1, BSGraphics::KeepTarget);

    if (clearColor || DAT_146733330->useClearColor)
        BSGraphics_gRenderer.RestorePreviousClearColor();

    DAT_146733330 = 0;
    BSBatchRenderer::EndPass();
    BSRenderPass_dtor(&pass);
}
}   // namespace f4m_1428c8b30
