#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"

// @f4 0x142818500
// BSLensFlareSpriteRenderData::StartTextureLoad   bsimagespaceshaderlensflare.cpp:75
namespace f4m_142818510 {
struct Object_142818510 {
    char pad00[0x38];
    char name[8];     // 38
    char target[8];   // 40
};
const char* BSFixedString_QString(void* name);
void BSTextureDB_Request(const char* name, void* target, bool a, void* b, uint32_t c, uint32_t d, bool e, bool f, bool g);

// Runs BSTextureDB_Request for the object's name and target.
void BSLensFlareSpriteRenderData_StartTextureLoad(Object_142818510* object)
{
    BSTextureDB_Request(BSFixedString_QString(object->name), object->target, true, 0, 0, 0, false, true, false);
}
}   // namespace f4m_142818510

// @f4 0x142818550
// BSLensFlareSpriteRenderData::FinishTextureLoad   bsimagespaceshaderlensflare.cpp:81
namespace f4m_142818560 {
// src: PC_PDB_2019 0x142818560

class NiTexture;

// Reference-counted engine base; the deleting destructor sits at vtable slot +8.
class NiRefObject
{
public:
    virtual void DestroyObject();
    virtual void DeleteThis();

    unsigned int m_uiRefCount;  // +0x08
};

class NiTexture : public NiRefObject
{
public:
    unsigned char name[8];  // +0x10
    unsigned int uiFlags;   // +0x18
};

// A counted pointer whose assignment adds a reference to the new object and
// releases the old one.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& other)
    {
        T* oldObject = m_pObject;
        if (oldObject != other.m_pObject)
        {
            if (other.m_pObject)
                _InterlockedIncrement((long*)&other.m_pObject->m_uiRefCount);
            m_pObject = other.m_pObject;
            if (oldObject && _InterlockedDecrement((long*)&oldObject->m_uiRefCount) == 0)
                oldObject->DeleteThis();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// The resource entry keeps the loaded texture in its Data member.
struct TextureEntry
{
    unsigned char nameId[0xC];      // +0x00
    unsigned int status;            // +0x0C
    void* stream;                   // +0x10
    TextureEntry* next;             // +0x18
    NiPointer<NiTexture> texture;   // +0x20
};

class BSLensFlareSpriteRenderData : public NiRefObject
{
public:
    void FinishTextureLoad();  // src: PC_PDB_2019 0x142818560

    unsigned char spriteData[0x28];        // +0x10
    unsigned char textureName[8];          // +0x38
    TextureEntry* volatile textureHandle;  // +0x40
    NiPointer<NiTexture> loadedTexture;    // +0x48
};

void BSLensFlareSpriteRenderData::FinishTextureLoad()
{
    TextureEntry* entry = textureHandle;
    unsigned int state = entry ? (entry->status & 0x70000000u) : 0;
    if (entry && (((state - 0x30000000u) & 0xEFFFFFFFu) == 0))
    {
        NiTexture* incoming = textureHandle->texture.m_pObject;
        NiTexture* outgoing = loadedTexture.m_pObject;
        if (outgoing != incoming)
        {
            if (incoming)
                _InterlockedIncrement((long*)&incoming->m_uiRefCount);
            loadedTexture.m_pObject = incoming;
            if (outgoing && _InterlockedDecrement((long*)&outgoing->m_uiRefCount) == 0)
                outgoing->DeleteThis();
        }
        loadedTexture.m_pObject->uiFlags &= ~0x40u;
    }
}
}   // namespace f4m_142818560

// @f4 0x142819440
// BSImagespaceShaderLensFlare::ShutdownLensFlare   bsimagespaceshaderlensflare.cpp:134
namespace f4m_142819450 {
extern "C" {
extern unsigned __int64 BSImagespaceShaderLensFlare_pSolarLensFlare_DO;
extern unsigned __int64 BSImagespaceShaderLensFlare_SceneLights;
extern unsigned DAT_146722c00;
extern unsigned __int64 DAT_146722c18;
void BSLensFlareRenderData_ClearTextures(unsigned __int64 p);
void BSTArrayHeapAllocator_Deallocate(void* p);
}

struct LensFlareRefObject {
    void* vtable;
    volatile long refCount;
};

// Releases the array, sprite handle and solar render data of the lens flare shader.
// BSImagespaceShaderLensFlare::ShutdownLensFlare  // src: PDB 1.10.155
void BSImagespaceShaderLensFlare_ShutdownLensFlare()
{
    unsigned __int64* pBuffer = (unsigned __int64*)BSImagespaceShaderLensFlare_SceneLights;
    if (pBuffer != nullptr)
    {
        unsigned int count = DAT_146722c00;
        if (count != 0)
        {
            long long iSize = count;
            do
            {
                LensFlareRefObject* item = (LensFlareRefObject*)*pBuffer;
                if (item != nullptr)
                {
                    unsigned int newRefCount = _InterlockedDecrement(&item->refCount);
                    if (newRefCount == 0)
                        ((void (**)(LensFlareRefObject*))item->vtable)[1](item);
                }
                ++pBuffer;
            } while (--iSize != 0);
        }
        BSTArrayHeapAllocator_Deallocate(&BSImagespaceShaderLensFlare_SceneLights);
        DAT_146722c00 = 0;
    }

    if (DAT_146722c18 != 0)
    {
        LensFlareRefObject* sprite = (LensFlareRefObject*)DAT_146722c18;
        DAT_146722c18 = 0;
        unsigned int newRefCount = _InterlockedDecrement(&sprite->refCount);
        if (newRefCount == 0)
            ((void (**)(LensFlareRefObject*))sprite->vtable)[1](sprite);
    }

    if (BSImagespaceShaderLensFlare_pSolarLensFlare_DO != 0)
    {
        BSLensFlareRenderData_ClearTextures(BSImagespaceShaderLensFlare_pSolarLensFlare_DO);
        BSImagespaceShaderLensFlare_pSolarLensFlare_DO = 0;
    }
}
}   // namespace f4m_142819450

// @f4 0x142819500
// BSImagespaceShaderLensFlare::SetupStaticParameters   bsimagespaceshaderlensflare.cpp:189
namespace f4m_142819510 {
extern "C" void ImageSpaceEffect_SetTexture(void* self, int a, void* b, int c);

extern "C" void BSImagespaceShaderLensFlare_SetupStaticParameters(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    ImageSpaceEffect_SetTexture(p + 0x118, 0, p + 0x2D0, 0);
    ImageSpaceEffect_SetTexture(p + 0x118, 2, p + 0x320, 0);
}
}   // namespace f4m_142819510

// @f4 0x142819dd0
// BSImagespaceShaderLensFlare::RenderLensFlareSprite   bsimagespaceshaderlensflare.cpp:386
namespace f4m_142819de0 {
// src: PC_PDB_2019 0x142819de0
// BSImagespaceShaderLensFlare::RenderLensFlareSprite

struct NiCamera;
struct BSLensFlareSpriteData;

struct NiTexture
{
    void* vtable;
    volatile long refCount; // +0x08
};

template <class T>
struct NiPointer
{
    T* m_pObject;

    NiPointer(const NiPointer& other)
    {
        T* object = other.m_pObject;
        if (object)
            _InterlockedIncrement(&object->refCount);
        m_pObject = object;
    }
};

struct BSLensFlareSpriteRenderData
{
    void* vtable;
    void* spriteDataOwner;
    uint8_t spriteData; // +0x10, start of BSLensFlareSpriteData

    NiPointer<NiTexture>& BSLensFlareSpriteRenderData_GetLoadedTexture(); // GetLoadedTexture

    const BSLensFlareSpriteData& GetSpriteData() const
    {
        return reinterpret_cast<const BSLensFlareSpriteData&>(spriteData);
    }
};

template <class T>
struct HeapAllocator
{
    T* data;
    uint32_t capacity;
};

template <class T>
struct SpriteArray
{
    HeapAllocator<T> allocator; // +0x08 of the render data
    uint32_t size;              // +0x18

    struct iterator
    {
        T* current;
        iterator(T* p = 0) : current(p) {}
        T& operator*() const { return *current; }
        iterator& operator++() { ++current; return *this; }
        bool operator!=(const iterator& other) const { return current != other.current; }
    };

    iterator begin()
    {
        T* p = 0;
        if (size) p = allocator.data;
        return iterator(p);
    }
    iterator end()
    {
        T* p = 0;
        if (size) p = allocator.data + size;
        return iterator(p);
    }
};

struct BSLensFlareRenderData
{
    void* vtable;
    SpriteArray<BSLensFlareSpriteRenderData*> sprites; // +0x08
};

struct BSLight
{
    uint8_t lightData[0x168];
    uint32_t LensFlareFrameCount;     // +0x168
    uint32_t LensFlareIndex;          // +0x16c
    uint8_t flagsAndShape[0x18];
    BSLensFlareRenderData* pLensFlare; // +0x188
};

struct ImageSpaceEffectParamSink
{
    virtual void v0();
    virtual void Render(void* geometry, void* params); // +0x08
};

extern BSLensFlareRenderData* BSImagespaceShaderLensFlare_pSolarLensFlare_DO; // lens flare used when no light is given
extern uint32_t DAT_146722bdc;               // its frame count
extern uint32_t DAT_146722be4;               // its index
extern void* DAT_146722c18;

struct BSImagespaceShaderLensFlare
{
    uint8_t shaderData[0x118];
    ImageSpaceEffectParamSink renderer; // +0x118
    uint8_t moreShaderData[0x120];
    uint8_t Param;                      // +0x240

    bool BSImagespaceShaderLensFlare_SetupLensFlare(const NiCamera& camera, const BSLight* light); // SetupLensFlare
    void BSImagespaceShaderLensFlare_SetupLensFlareSprite(const BSLensFlareSpriteData& sprite, NiPointer<NiTexture> texture, bool defaultFlare,
                       uint32_t frameCount, uint32_t index); // SetupLensFlareSprite
    static void BSImagespaceShaderLensFlare_RenderLensFlareSprite(const NiCamera& arCamera, BSImagespaceShaderLensFlare* pshader, const BSLight* apLight);
};

void BSImagespaceShaderLensFlare::BSImagespaceShaderLensFlare_RenderLensFlareSprite(const NiCamera& arCamera, BSImagespaceShaderLensFlare* pshader,
                                               const BSLight* apLight)
{
    if (!pshader->BSImagespaceShaderLensFlare_SetupLensFlare(arCamera, apLight))
        return;
    BSLensFlareRenderData* lensFlare = apLight ? apLight->pLensFlare : BSImagespaceShaderLensFlare_pSolarLensFlare_DO;
    if (!lensFlare)
        return;
    for (SpriteArray<BSLensFlareSpriteRenderData*>::iterator it = lensFlare->sprites.begin(), end = lensFlare->sprites.end(); it != end; ++it)
    {
        SpriteArray<BSLensFlareSpriteRenderData*>::iterator& spriteIter = it;
        BSLensFlareSpriteRenderData*& sprite = *spriteIter;
        if (!sprite->BSLensFlareSpriteRenderData_GetLoadedTexture().m_pObject)
            continue;
        uint32_t frameCount;
        uint32_t index;
        if (apLight)
        {
            index = apLight->LensFlareIndex;
            frameCount = apLight->LensFlareFrameCount;
        }
        else
        {
            index = DAT_146722be4;
            frameCount = DAT_146722bdc;
        }
        pshader->BSImagespaceShaderLensFlare_SetupLensFlareSprite(sprite->GetSpriteData(), sprite->BSLensFlareSpriteRenderData_GetLoadedTexture(),
                               lensFlare == BSImagespaceShaderLensFlare_pSolarLensFlare_DO, frameCount, index);
        pshader->renderer.Render(DAT_146722c18, &pshader->Param);
    }
}
}   // namespace f4m_142819de0

// @f4 0x142819f30
// BSImagespaceShaderLensFlare::SetupRenderState   bsimagespaceshaderlensflare.cpp:362
namespace f4m_142819f40 {
// Per-thread graphics state pointer (TLS offset 0xB20).  src: reasoned name
extern "C" __declspec(thread) void* g_146a8cb20;

// The process-wide state used when the calling thread has no state of its own.
// src: reasoned name
extern "C" void* BSGraphics_pDefaultContext;

// Read by the render-mode selection below.  src: reasoned name
extern "C" uint8_t DAT_1438c7a10;

// The settings block this routine refreshes.  src: reasoned name
struct RenderState
{
    uint32_t m_uFlags;         // 0x00
    uint8_t m_auGap04[0xb8];   // 0x04
    uint32_t m_uFieldBC;       // 0xbc
    uint32_t m_uGapC0;         // 0xc0
    uint32_t m_uGapC4;         // 0xc4
    uint32_t m_uFieldC8;       // 0xc8
    uint32_t m_uGapCC;         // 0xcc
    uint32_t m_uFieldD0;       // 0xd0
};

// The settings block of the calling thread, or of the process when the thread
// has none.  src: reasoned name
__forceinline RenderState* GetRenderState()
{
    void* base = g_146a8cb20;
    if (base != NULL)
        return (RenderState*)((char*)base + 0x1b70);
    return (RenderState*)((char*)BSGraphics_pDefaultContext + 0x1b70);
}

// Brings the per-thread settings block up to date with the current mode.
// src: reasoned name
void RefreshRenderState()
{
    RenderState* state = GetRenderState();
    if (state->m_uFieldD0 != 1)
    {
        state->m_uFlags |= 0x10;
        state->m_uFieldD0 = 1;
    }

    state = GetRenderState();
    if (state->m_uFieldBC != 0)
    {
        state->m_uFlags |= 8;
        state->m_uFieldBC = 0;
    }

    uint32_t mode = DAT_1438c7a10 != 0 ? 5 : 0;

    state = GetRenderState();
    if (state->m_uFieldC8 != mode)
    {
        state->m_uFlags |= 0x10;
        state->m_uFieldC8 = mode;
    }
}
}   // namespace f4m_142819f40

// @f4 0x14281a000
// BSImagespaceShaderLensFlare::RestoreRenderState   bsimagespaceshaderlensflare.cpp:372
namespace f4m_14281a010 {
namespace BSGraphics {
enum SetRenderTargetMode { kRestoreTarget = 3 };
enum AlphaBlendWriteMode { kDefaultColorWrites = 1 };
enum RasterStateCullMode { kDefaultCullMode = 1 };
enum AlphaBlendMode { kNoBlending = 0 };
enum ShadowStateDirtyFlags { kRasterStateDirty = 8, kAlphaBlendStateDirty = 16 };

class RenderTargetManager {
public:
    void SetCurrentRenderTarget(int slot, int target, SetRenderTargetMode mode);
    void SetCurrentViewportDefault();
};

struct RendererShadowState {
    unsigned int dirtyFlags;
    unsigned char stateBeforeCullMode[0xb8];
    RasterStateCullMode cullMode;
    unsigned char stateBeforeBlendMode[8];
    AlphaBlendMode blendMode;
    unsigned char stateBeforeColorWriteMode[4];
    AlphaBlendWriteMode colorWriteMode;
};

struct RendererContext {
    unsigned char stateBeforeShadowState[0x1b70];
    RendererShadowState shadowState;
};
}

extern "C" {
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern BSGraphics::RendererContext* BSGraphics_pDefaultContext;
extern __declspec(thread) BSGraphics::RendererContext* BSGraphics_pCurContext;
}

namespace BSGraphics {
inline RendererShadowState& GetShadowState()
{
    RendererContext* context = BSGraphics_pCurContext;
    return context ? context->shadowState : BSGraphics_pDefaultContext->shadowState;
}

class Renderer {
public:
    void AlphaBlendStateSetWriteMode(AlphaBlendWriteMode mode)
    {
        RendererShadowState& state = GetShadowState();
        if (state.colorWriteMode != mode) {
            state.dirtyFlags |= kAlphaBlendStateDirty;
            state.colorWriteMode = mode;
        }
    }

    void RasterStateSetCullMode(RasterStateCullMode mode)
    {
        RendererShadowState& state = GetShadowState();
        if (state.cullMode != mode) {
            state.dirtyFlags |= kRasterStateDirty;
            state.cullMode = mode;
        }
    }

    void AlphaBlendStateSetMode(AlphaBlendMode mode)
    {
        RendererShadowState& state = GetShadowState();
        if (state.blendMode != mode) {
            state.dirtyFlags |= kAlphaBlendStateDirty;
            state.blendMode = mode;
        }
    }
};
}

extern "C" BSGraphics::Renderer BSGraphics_gRenderer;

class BSImagespaceShaderLensFlare {
    static void RestoreRenderState();
};

// src: PC_PDB_2019 0x14281a010
void BSImagespaceShaderLensFlare::RestoreRenderState()
{
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, 1, BSGraphics::kRestoreTarget);
    BSGraphics_gRenderer.AlphaBlendStateSetWriteMode(BSGraphics::kDefaultColorWrites);
    BSGraphics_gRenderer.RasterStateSetCullMode(BSGraphics::kDefaultCullMode);
    BSGraphics_gRenderer.AlphaBlendStateSetMode(BSGraphics::kNoBlending);
    BSGraphics_gRenderTargetManager.SetCurrentViewportDefault();
}
}   // namespace f4m_14281a010

// @f4 0x14281a0f0
// BSImagespaceShaderLensFlareVisibility::BSImagespaceShaderLensFlareVisibility   bsimagespaceshaderlensflare.cpp:581
namespace f4m_14281a100 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0x100];
	void** pVtable118;
	char pad120[0xa8];
	char* p1c8;
	char* p1d0;
	unsigned int u1d8;
};

extern char DAT_1430956e8[];
extern char DAT_142c70ec8[];
extern char DAT_1430956d8[];
extern void* DAT_1430954f8[];
extern void* DAT_143095590[];
extern void* DAT_1430955a8[];
void BSImagespaceShader_ctor(Object*, void*);
void BSImagespaceShader_Initialize(Object*);

Object* BSImagespaceShaderLensFlareVisibility_ctor(Object* apThis)
{
	BSImagespaceShader_ctor(apThis, DAT_1430956d8);
	apThis->pVtable = DAT_1430954f8;
	apThis->u1d8 = 1;
	apThis->pVtable10 = DAT_143095590;
	apThis->pVtable118 = DAT_1430955a8;
	apThis->p1c8 = DAT_1430956e8;
	apThis->p1d0 = DAT_142c70ec8;
	BSImagespaceShader_Initialize(apThis);
	return apThis;
}
}   // namespace f4m_14281a100

// @f4 0x14281a170
// BSImagespaceShaderLensFlareVisibility::Render   bsimagespaceshaderlensflare.cpp:594
namespace f4m_14281a180 {
struct IUnknown {
  virtual long QueryInterface(const void *, void **) throw() = 0;
  virtual unsigned long AddRef() throw() = 0;
  virtual unsigned long Release() throw() = 0;
};
struct ID3D11Device : IUnknown {};
struct ID3D11DeviceChild : IUnknown {
  virtual void GetDevice(ID3D11Device **) throw() = 0;
  virtual long GetPrivateData(const void *, unsigned *, void *) throw() = 0;
  virtual long SetPrivateData(const void *, unsigned, const void *) throw() = 0;
  virtual long SetPrivateDataInterface(const void *,
                                       const IUnknown *) throw() = 0;
};
struct ID3D11Resource : ID3D11DeviceChild {
  void ReleaseReference() throw() { Release(); }
};
struct ID3D11Buffer : ID3D11Resource {};
struct ID3D11View : ID3D11DeviceChild {
  virtual void GetResource(ID3D11Resource **) throw() = 0;
};
struct ID3D11ShaderResourceView : ID3D11View {};
struct D3D11_MAPPED_SUBRESOURCE {
  void *pData;
  unsigned RowPitch, DepthPitch;
};
enum D3D11_MAP { D3D11_MAP_WRITE_DISCARD = 4 };
struct ID3D11DeviceContext : ID3D11DeviceChild {
  virtual void VSSetConstantBuffers(unsigned, unsigned,
                                    ID3D11Buffer *const *) throw() = 0;
  virtual void
  PSSetShaderResources(unsigned, unsigned,
                       ID3D11ShaderResourceView *const *) throw() = 0;
  virtual void PSSetShader(void *, void *const *, unsigned) throw() = 0;
  virtual void PSSetSamplers(unsigned, unsigned, void *const *) throw() = 0;
  virtual void VSSetShader(void *, void *const *, unsigned) throw() = 0;
  virtual void DrawIndexed(unsigned, unsigned, int) throw() = 0;
  virtual void Draw(unsigned, unsigned) throw() = 0;
  virtual long Map(ID3D11Resource *, unsigned, D3D11_MAP, unsigned,
                   D3D11_MAPPED_SUBRESOURCE *) throw() = 0;
  virtual void Unmap(ID3D11Resource *, unsigned) throw() = 0;
  virtual void PSSetConstantBuffers(unsigned, unsigned,
                                    ID3D11Buffer *const *) throw() = 0;
};
struct NV_GET_CURRENT_SLI_STATE {
  unsigned version, maxNumAFRGroups, numAFRGroups, currentAFRIndex,
      nextFrameAFRIndex, previousFrameAFRIndex, bIsCurAFRGroupNew;
};
typedef struct NvResourceHandle__ *NvResourceHandle;
extern "C" int NvAPI_D3D_GetCurrentSLIState(IUnknown *,
                                            NV_GET_CURRENT_SLI_STATE *) throw();
extern "C" int NvAPI_D3D_GetObjectHandleForResource(IUnknown *,
                                                    ID3D11Resource *,
                                                    NvResourceHandle *) throw();
extern "C" int NvAPI_D3D_BeginResourceRendering(IUnknown *, NvResourceHandle,
                                                unsigned) throw();
extern "C" int NvAPI_D3D_EndResourceRendering(IUnknown *, NvResourceHandle,
                                              unsigned) throw();
class BSShaderProperty;
class BSLight;
class BSGeometry {};
class BSTriShape : public BSGeometry {};
class ImageSpaceEffectParam;
class BSShader {
public:
  virtual ~BSShader();
  char shaderData[0x110];
};
class ImageSpaceEffect {
public:
  virtual ~ImageSpaceEffect();
  virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
};
class BSImagespaceShader : public BSShader, public ImageSpaceEffect {};
class BSImagespaceShaderLensFlareVisibility : public BSImagespaceShader {
public:
  virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
};
class BSRenderPass {
public:
  BSRenderPass(BSShader *, BSShaderProperty *, BSGeometry *, unsigned,
               unsigned char, BSLight **) throw();
  ~BSRenderPass() throw();
  char passData[96];
};
class BSBatchRenderer {
public:
  static bool RenderPassImmediately(BSRenderPass *, unsigned, bool) throw();
};
namespace BSGraphics {
enum SetRenderTargetMode { kRestore = 3 };
enum TextureAddressMode { kClamp = 0 };
class RenderTargetManager {
public:
  void SetCurrentRenderTarget(int, int, SetRenderTargetMode) throw();
  void SetCurrentDepthStencilTarget(int, SetRenderTargetMode, int,
                                    bool) throw();
  void SetTextureDepth(unsigned, int, TextureAddressMode) throw();
  void SetCurrentViewportForceToRenderTargetDimensions() throw();
};
void CheckCurrentThread() throw();
struct ShadowState {
  unsigned dirtyFlags;
  char rasterState[0x10];
  unsigned modifiedResources;
  char samplerState[0x10];
  unsigned char depthSlot;
  char buffersAndSamplers[0x3e0 - 0x29];
  ID3D11ShaderResourceView *depthView;
  char shaders[0x648 - 0x3e8];
  ID3D11Buffer *psConstantBuffer;
};
struct Context {
  char deviceState[0x88];
  ID3D11Buffer *lensBuffer;
  char resources[0x1b50 - 0x90];
  ID3D11Buffer *mappedBuffer;
  char constantGroups[0x18];
  ShadowState state;
};
} // namespace BSGraphics
extern unsigned BSGraphics_RenderTargetManager_GetPlatformTargetFromRenderTarget(BSGraphics::RenderTargetManager *, int) throw();
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern bool DAT_1461e2ec8;
extern ID3D11Device *DAT_1461e0958;
struct RenderTarget {
  ID3D11View *view;
  void *otherViews[5];
};
extern RenderTarget DAT_1461e1378[];
extern unsigned DAT_146722be8, BSImagespaceShader_kAlphaBlendWriteMode;
extern __declspec(thread) ID3D11DeviceContext *BSGraphics_pContext;
extern __declspec(thread) BSGraphics::Context *BSGraphics_pCurContext;
extern BSGraphics::Context *BSGraphics_pDefaultContext;
struct NiColorA {
  float r, g, b, a;
};
extern NiColorA DAT_146722c20[16];
// src: PC_PDB_2019 0x14281a180
void BSImagespaceShaderLensFlareVisibility::Render(BSTriShape *apGeometry,
                                                   ImageSpaceEffectParam *) {
  NvResourceHandle nvHandle = 0;
  ID3D11Resource *pLensFlareVisTexture = 0;
  if (DAT_1461e2ec8) {
    NV_GET_CURRENT_SLI_STATE sliState;
    sliState.version = 0x10000 | sizeof(sliState);
    NvAPI_D3D_GetCurrentSLIState(DAT_1461e0958, &sliState);
    if (sliState.numAFRGroups > 1) {
      unsigned index = BSGraphics_RenderTargetManager_GetPlatformTargetFromRenderTarget(&BSGraphics_gRenderTargetManager, 65);
      DAT_1461e1378[index].view->GetResource(&pLensFlareVisTexture);
      NvAPI_D3D_GetObjectHandleForResource(DAT_1461e0958, pLensFlareVisTexture,
                                           &nvHandle);
      NvAPI_D3D_BeginResourceRendering(DAT_1461e0958, nvHandle, 2);
    }
  }
  if (!DAT_146722be8)
    BSImagespaceShader_kAlphaBlendWriteMode = 5;
  else if (DAT_146722be8 == 1)
    BSImagespaceShader_kAlphaBlendWriteMode = 6;
  else if (DAT_146722be8 == 2)
    BSImagespaceShader_kAlphaBlendWriteMode = 7;
  else
    BSImagespaceShader_kAlphaBlendWriteMode = 8;
  using namespace BSGraphics;
  BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, 65, kRestore);
  BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(0, kRestore, 0, false);
  BSGraphics_gRenderTargetManager.SetTextureDepth(0, 1, kClamp);
  BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();
  CheckCurrentThread();
  ID3D11Buffer *&buffer = BSGraphics_pCurContext->mappedBuffer;
  buffer = BSGraphics_pCurContext->lensBuffer;
  {
    D3D11_MAPPED_SUBRESOURCE mapped;
    BSGraphics_pContext->Map(buffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
    memcpy_s(mapped.pData, sizeof(DAT_146722c20), DAT_146722c20,
             sizeof(DAT_146722c20));
  }
  CheckCurrentThread();
  if (buffer)
    BSGraphics_pContext->Unmap(buffer, 0);
  CheckCurrentThread();
  ShadowState &state =
      (BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state);
  if (buffer != state.psConstantBuffer) {
    BSGraphics_pContext->PSSetConstantBuffers(2, 1, &buffer);
    state.psConstantBuffer = buffer;
  }
  BSRenderPass pass(this, 0, apGeometry, 0, 0, 0);
  BSBatchRenderer::RenderPassImmediately(&pass, 0, false);
  BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(1, kRestore, 0, false);
  ShadowState &after =
      (BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state);
  if (after.depthView) {
    after.modifiedResources |= 1;
    after.dirtyFlags |= 1;
    after.depthView = 0;
    after.depthSlot = 0;
  }
  BSImagespaceShader_kAlphaBlendWriteMode = 2;
  if (nvHandle) {
    NvAPI_D3D_EndResourceRendering(DAT_1461e0958, nvHandle, 0);
    pLensFlareVisTexture->ReleaseReference();
  }
}
}   // namespace f4m_14281a180

// @f4 0x14281a480
// BSImagespaceShaderLensFlareVisibility::SetupGeometry   bsimagespaceshaderlensflare.cpp:656
namespace f4m_14281a490 {
class BSImagespaceShaderLensFlareVisibility;

void BSImagespaceShaderLensFlareVisibility_SetupGeometry(BSImagespaceShaderLensFlareVisibility*)
{
}
}   // namespace f4m_14281a490

// @f4 0x14281a490
// BSImagespaceShaderLensFlareVisibility::RestoreGeometry   bsimagespaceshaderlensflare.cpp:661
namespace f4m_14281a4a0 {
class BSRenderPass;

class BSImagespaceShaderLensFlareVisibility {
public:
    virtual void RestoreGeometry(BSRenderPass* currentPass);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSImagespaceShaderLensFlareVisibility::RestoreGeometry(BSRenderPass* currentPass)
{
}
}   // namespace f4m_14281a4a0

// @f4 0x14281a4a0
// <lambda_350172397d96f18c2ed4025254eb3e78>::<lambda_350172397d96f18c2ed4025254eb3e78>   bsqueuedresourcecollection.h:216
namespace f4m_14281a4b0 {
uint32_t *lambda_35017239_ctor(uint32_t *destination, const uint32_t *source) {
  *destination = *source;
  return destination;
}
}   // namespace f4m_14281a4b0

// @f4 0x14281a4b0
// <lambda_350172397d96f18c2ed4025254eb3e78>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14281a4c0 {
extern unsigned __int64 DAT_1458d0800;

void BSResource_Streamer_RescheduleEntry(__int64 aStreamer, __int64 aEntry, int aEntryId);  // src: PDB 1.10.155 (BSResource::Streamer<...>::RescheduleEntry)

// src: PDB 1.10.155 (<lambda_350172397d96f18c2ed4025254eb3e78>::operator())
bool lambda_35017239_op_call(void* aHandle, void** aEntryOut)
{
    void* entry = *aEntryOut;
    if (entry != nullptr) {
        BSResource_Streamer_RescheduleEntry(
            (__int64)DAT_1458d0800 + 0x200,
            (__int64)entry,
            *(int*)aHandle);
    }
    return false;
}
}   // namespace f4m_14281a4c0

// @f4 0x14281a540
// <lambda_5e9e5dc81fa8ee99ac409eac24c895c6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14281a550 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_5e9e5dc8_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14281a550

// @f4 0x14281a560
// <lambda_5e9e5dc81fa8ee99ac409eac24c895c6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14281a570 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_5e9e5dc8(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_14281a570

// @f4 0x14281a590
// BSImagespaceShaderLensFlare::~BSImagespaceShaderLensFlare
namespace f4m_14281a5a0 {
struct Member240
{
	char data[0x90];
};

struct Member2d0
{
	char data[0x28];
};

struct Member2f8
{
	char data[0x28];
};

struct Member320
{
	char data[0x8];
};

struct Object
{
	char pad00[0x240];
	Member240 k240;
	Member2d0 k2d0;
	Member2f8 k2f8;
	Member320 k320;
};
void ImageSpaceTexture_dtor(void* apThis);
void ImageSpaceShaderParam_dtor(void* apThis);
void BSImagespaceShader_dtor(Object* apThis);

void BSImagespaceShaderLensFlare_dtor(Object* apThis)
{
	ImageSpaceTexture_dtor(&apThis->k320);
	ImageSpaceTexture_dtor(&apThis->k2f8);
	ImageSpaceTexture_dtor(&apThis->k2d0);
	ImageSpaceShaderParam_dtor(&apThis->k240);
	BSImagespaceShader_dtor(apThis);
}
}   // namespace f4m_14281a5a0

// @f4 0x14281a640
// BSImagespaceShaderLensFlare::`scalar deleting destructor'
namespace f4m_14281a650 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// A render target slot held by the shader (0x28 bytes).
struct RenderTargetSlot
{
    uint8_t data[0x28];
};

// The shader's parameter table.
struct ShaderParameters
{
    uint8_t data[0x90];
};

// Image-space lens flare shader.
struct BSImagespaceShaderLensFlare
{
    uint8_t base[0x240];
    ShaderParameters parameters;   // 0x240
    RenderTargetSlot target0;  // 0x2d0
    RenderTargetSlot target1;  // 0x2f8
    RenderTargetSlot target2;   // 0x320

    BSImagespaceShaderLensFlare* BSImagespaceShaderLensFlare_scalar_deleting_destructor(uint32_t flags);
};

void ImageSpaceTexture_dtor(RenderTargetSlot* slot);
void ImageSpaceShaderParam_dtor(ShaderParameters* parameters);
void BSImagespaceShader_dtor(BSImagespaceShaderLensFlare* shader);

// Deleting destructor: destroys the members in reverse order, then the base, and frees the object when asked to.
BSImagespaceShaderLensFlare* BSImagespaceShaderLensFlare::BSImagespaceShaderLensFlare_scalar_deleting_destructor(uint32_t flags)
{
    ImageSpaceTexture_dtor(&target2);
    ImageSpaceTexture_dtor(&target1);
    ImageSpaceTexture_dtor(&target0);
    ImageSpaceShaderParam_dtor(&parameters);
    BSImagespaceShader_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_14281a650

// @f4 0x14281a6d0
// BSImagespaceShaderLensFlareVisibility::`scalar deleting destructor'
namespace f4m_14281a6e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderLensFlareVisibility_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace f4m_14281a6e0

// @f4 0x14281a730
// BSImagespaceShaderLensFlareVisibility::GetImagespaceFXMacros   bsimagespaceshaderlensflare.h:263
namespace f4m_14281a740 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "VISIBILITY" entry.  src: STRING "VISIBILITY"
Descriptor* BSImagespaceShaderLensFlareVisibility_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "VISIBILITY";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_14281a740

// @f4 0x14281a760
// BSLensFlareSpriteRenderData::GetLoadedTexture   bsimagespaceshaderlensflare.h:83
namespace f4m_14281a770 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    bool pad0[0x40];
    Object2* m40;
    Object4* m48;
};

struct Object2
{
    uint8_t pad0[0xc];
    volatile int mc;
    uint8_t pad10[0x10];
    Object3* m20;
};

struct Object3
{
    bool pad0[0x8];
    int m8;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1(void*);
    int32_t m8;
    uint8_t padc[0xc];
    int m18;
};

void* BSLensFlareSpriteRenderData_GetLoadedTexture(Object* apArg1)
{
    if (apArg1->m40 != 0)
    {
        int hoist0 = apArg1->m40->mc & 0x70000000;
        hoist0 = hoist0 + 0xd0000000;
        if ((hoist0 & 0xefffffff) == 0)
        {
            Object3* hoist1 = apArg1->m40->m20;
            if ((void*)apArg1->m48 != (void*)hoist1)
            {
                void* value4 = hoist1;
                __declspec(align(16)) Object4* value5 = apArg1->m48;
                if (hoist1 != 0)
                {
                    void* value2 = (&apArg1->m48)[0];
                    void* value3 = (&apArg1->m40->m20)[0];
                    _InterlockedIncrement((long*)&apArg1->m40->m20->m8);
                    value5 = (Object4*)value2;
                    value4 = value3;
                }
                (&apArg1->m48)[0] = (Object4*)value4;
                if (value5 != 0)
                {
                    if (_InterlockedDecrement((long*)&value5->m8) == 0)
                    {
                        value5->vf1(value4);
                    }
                }
            }
            (apArg1->m48->m18) &= -0x41;
            goto tail_p2;
        }
    }
    tail_p2:
    return &apArg1->m48;
}
}   // namespace f4m_14281a770

// @f4 0x142b4b640
// `dynamic initializer for 'BSImagespaceShaderLensFlare::SceneLights''   bsimagespaceshaderlensflare.cpp:39
namespace f4m_142b4b650 {
extern unsigned char BSImagespaceShaderLensFlare_SceneLights[];
extern unsigned char DAT_146722c00[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_SceneLights();

void init_SceneLights()
{
    BSTArrayHeapAllocator_ctor(BSImagespaceShaderLensFlare_SceneLights);
    BSTArrayBase_ctor(DAT_146722c00);
    atexit_f(destroy_SceneLights);
}
}   // namespace f4m_142b4b650

// @f4 0x142b4b670
// `anonymous namespace'::`dynamic initializer for 'LightPosData''   bsimagespaceshaderlensflare.cpp:53
namespace f4m_142b4b680 {
extern uint64_t DAT_146722c28;

void init_LightPosData()
{
    int i = 15;
    uint64_t* p = &DAT_146722c28;
    for (; i >= 0; --i)
    {
        p[-1] = 0;
        p[0] = 0;
        p += 2;
    }
}
}   // namespace f4m_142b4b680

// @f4 0x142b4b6a0
// `dynamic initializer for 'bLensFlare''   bsimagespaceshaderlensflare.cpp:35
namespace f4m_142b4b6b0 {
// The thread-local memory-context id the CRT guards around collection updates.
extern __declspec(thread) unsigned int etMemContextS;

// The preference-setting collection: its ensure-singleton helper, the singleton pointer,
// the setting object being registered, and the setting's atexit destructor.
void SettingT_InitCollection();
extern void* SettingT_pCollection;
extern unsigned char bLensFlare_f[];
void destroy_bLensFlare();
int atexit_f(void (*fp)());

// The collection stand-in: the second dispatch-table slot adds a setting object.
struct PrefCollection {
    virtual void v0();
    virtual void Add(void* setting);
};

// Registers the static preference setting: the thread's memory context is guarded while the
// collection ensures its singleton and takes the setting, then the destructor is handed to
// atexit so the registration survives until the module unloads.
// src: STRING "bLensFlare:ImageSpace" (the setting's key, read from the object this registers)
int InitINIPrefSetting_bLensFlare_ImageSpace() {
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((PrefCollection*)SettingT_pCollection)->Add(bLensFlare_f);
    etMemContextS = uiSaved;
    return atexit_f(destroy_bLensFlare);
}
}   // namespace f4m_142b4b6b0

// @f4 0x142b4b770
// `anonymous namespace'::`dynamic initializer for 'spLensFlareSprite''   bsimagespaceshaderlensflare.cpp:46
namespace f4m_142b4b780 {
void atexit_f(void (*)());
void destroy_spLensFlareSprite();

void init_spLensFlareSprite()
{
    atexit_f(destroy_spLensFlareSprite);
}
}   // namespace f4m_142b4b780

// @f4 0x142c09000
// `dynamic atexit destructor for 'BSImagespaceShaderLensFlare::SceneLights''
namespace f4m_142c09010 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_146722c00;
extern void* BSImagespaceShaderLensFlare_SceneLights;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void destroy_SceneLights()
{
    Object* value7 = (Object*)BSImagespaceShaderLensFlare_SceneLights;
    if (BSImagespaceShaderLensFlare_SceneLights != 0)
    {
        Object* value6 = (Object*)BSImagespaceShaderLensFlare_SceneLights;
        if (DAT_146722c00 != 0)
        {
            void* value = BSImagespaceShaderLensFlare_SceneLights;
            int value2 = DAT_146722c00;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object2* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&BSImagespaceShaderLensFlare_SceneLights);
        DAT_146722c00 = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&DAT_146722c00);
    BSTArrayHeapAllocator_dtor(&BSImagespaceShaderLensFlare_SceneLights);
}
}   // namespace f4m_142c09010

// @f4 0x142c09080
// `dynamic atexit destructor for 'bLensFlare''
namespace f4m_142c09090 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INIPrefSettingCollection
{
public:
	virtual ~INIPrefSettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INIPrefSettingCollection* SettingT_pCollection;
extern void* bLensFlare_f;
extern unsigned char DAT_142c556f0[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bLensFlare:ImageSpace" (the key of the setting at bLensFlare_f)
void DestroyINIPrefSetting_bLensFlare_ImageSpace()
{
	bLensFlare_f = DAT_142c556f0;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&bLensFlare_f));
	Setting_dtor(&bLensFlare_f);
}
}   // namespace f4m_142c09090

// @f4 0x142c09100
// `anonymous namespace'::`dynamic atexit destructor for 'spLensFlareSprite''
namespace f4m_142c09110 {
struct RefObject_142c09110
{
    virtual ~RefObject_142c09110();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c09110* DAT_146722c18;

void destroy_spLensFlareSprite()
{
    RefObject_142c09110* object = DAT_146722c18;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c09110
