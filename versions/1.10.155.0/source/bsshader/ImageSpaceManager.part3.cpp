#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include <new>

// @f4 0x1427d9aa0
// ImageSpaceManager::Initialize   imagespacemanager.cpp:170
namespace f4m_1427d9ab0 {
class ImageSpaceManager;
class BSTriShape;
class ImageSpaceEffectParam;
class ImageSpaceEffect {
public:
    struct EffectDesc;
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape*, ImageSpaceEffectParam*);
    virtual void Dispatch(ImageSpaceEffectParam*, bool, unsigned, EffectDesc*);
    virtual void Setup(ImageSpaceManager*, ImageSpaceEffectParam*);
};
template<class T> struct NiTPrimitiveArray {
    void* vtable;
    T* data;
    unsigned short capacity, end, count, growBy;
    T operator[](unsigned index) const { return data[index]; }
};
struct ImageSpaceBaseData {
    float fHDRDataA[9], fCinematicDataA[3], fTintDataA[4], fDOFDataA[6];
};
struct ImageSpaceLUTData {
    const char* pFilenameA[4];
    float fWeightA[4];
    void* spTextureA[4];
    void* pTextureA[4];
};
struct NiColorA { float r, g, b, a; };
class ImageSpaceManager {
    int ScissorRect[4];
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
    BSTriShape *spScreenTriShape, *spScreenTriShapeColors, *spDynamicScreenTriShape, *spPartialScreenTriShape;
    bool bEnablePartialRender;
    int iMainTarget;
    NiColorA kRefractionTint;
    const ImageSpaceBaseData* pBaseData;
    char overrideAndCurrentData[0xc8];
    ImageSpaceLUTData LUTData;
    void* pOverrideLUTData;
    float MotionBlurIntensity, MotionBlurMaxBlur;
    unsigned ForceNoBokehDepthOfField;
    bool bIsReady;
public:
    void Initialize();
};
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }
};
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned* apuiInitFence);
static inline void FreeMemory(void* p) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(p, false);
}
extern void ImageSpaceManager_InitEffects(ImageSpaceManager* self);
extern void ImageSpaceManager_InitGeometry(ImageSpaceManager* self);
extern void ImageSpaceManager_ResetToBaseData(ImageSpaceManager* self);
extern void *DAT_146733370, *DAT_146733380;
extern float DAT_142c48d60;
extern ImageSpaceBaseData ImageSpaceManager_kInitBaseData;
extern int ImageSpaceManager_iSwapTarget;

// src: PC_PDB_2019 0x1427d9ab0
void ImageSpaceManager::Initialize() {
    MemoryContext context(31);
    if (bIsReady)
        return;
    ImageSpaceManager_InitEffects(this);
    ImageSpaceManager_InitGeometry(this);
    bIsReady = true;
    for (int i = 0; i < 72; ++i) {
        ImageSpaceEffect* effect = pEffectList[i];
        if (effect)
            effect->Setup(this, 0);
    }
    {
        MemoryContext freeContext(31);
        FreeMemory(DAT_146733370);
        FreeMemory(DAT_146733380);
    }
    kRefractionTint.r = 0.0f;
    kRefractionTint.g = 0.0f;
    kRefractionTint.b = 0.0f;
    kRefractionTint.a = 0.3f;
    memset(&ImageSpaceManager_kInitBaseData, 0, sizeof(ImageSpaceManager_kInitBaseData));
    ImageSpaceManager_kInitBaseData.fHDRDataA[6] = DAT_142c48d60;
    pBaseData = &ImageSpaceManager_kInitBaseData;
    ImageSpaceManager_ResetToBaseData(this);
    for (int i = 0; i < 4; ++i) {
        LUTData.pTextureA[i] = 0;
        LUTData.fWeightA[i] = 0;
    }
    iMainTarget = 1;
    ImageSpaceManager_iSwapTarget = 2;
}
}   // namespace f4m_1427d9ab0

// @f4 0x1427d9e60
// ImageSpaceManager::RenderEffectRange   imagespacemanager.cpp:967
namespace f4m_1427d9e70 {
class ImageSpaceEffectParam;
class BSTriShape;
class ImageSpaceManager;
class ImageSpaceEffect {
  public:
    struct EffectDesc;
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    virtual void Dispatch(ImageSpaceEffectParam *, bool, unsigned, EffectDesc *);
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual void Shutdown();
    virtual void BorrowTextures(ImageSpaceEffectParam *);
    virtual void ReturnTextures();
    virtual void UpdateComputeShaderParam(unsigned);
    virtual bool IsActive();
};
class BSShader {
  public:
    virtual ~BSShader();
    char shaderState[0x110];
};
class BSImagespaceShaderCopy : public BSShader, public ImageSpaceEffect {};
extern void BSImagespaceShaderCopy_CopyRenderTarget(BSImagespaceShaderCopy *, int dest, int src);
namespace BSGraphics {
class RenderTargetManager;
}
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(BSGraphics::RenderTargetManager *, int, int, int, bool);
extern void ImageSpaceManager_PrepareEffectRange(ImageSpaceManager *, int, int);
extern void ImageSpaceManager_RenderEffect(ImageSpaceManager *, ImageSpaceEffect *, int, int, ImageSpaceEffectParam *);
extern unsigned ImageSpaceManager_iActiveEffectsCount;
extern int ImageSpaceManager_iLastEffect, ImageSpaceManager_iSwapTarget, ImageSpaceManager_iSaveTarget;
extern ImageSpaceManager *ImageSpaceManager_pInstance;
extern __declspec(thread) unsigned etMemContextS;
struct ImageSpaceContext {
    unsigned previous;
    ImageSpaceContext() : previous(etMemContextS) { etMemContextS = 31; }
    ~ImageSpaceContext() { etMemContextS = previous; }
};
template <class T> struct NiTPrimitiveArray {
    void *vtable;
    T *data;
    unsigned short capacity, end, count, growBy;
    T operator[](unsigned index) const { return data[index]; }
};
class ImageSpaceManager {
    char managerState[0x10];
    NiTPrimitiveArray<ImageSpaceEffect *> pEffectList;
    char renderState[0x18d];
    bool bSaveTarget;
    static void CopyTarget(int dest, int src) {
        BSImagespaceShaderCopy *copy = static_cast<BSImagespaceShaderCopy *>(ImageSpaceManager_pInstance->pEffectList[72]);
        if (copy)
            BSImagespaceShaderCopy_CopyRenderTarget(copy, dest, src);
    }

  public:
    void RenderEffectRange(int aiFirst, int aiLast, int aiSourceTarget, int aiDestTarget);
};

// src: PC_PDB_2019 0x1427d9e70
void ImageSpaceManager::RenderEffectRange(int aiFirst, int aiLast, int aiSourceTarget, int aiDestTarget) {
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 0, 3, 0, false);
    ImageSpaceManager_PrepareEffectRange(this, aiFirst, aiLast);
    bool oddSame = (ImageSpaceManager_iActiveEffectsCount & 1) && aiSourceTarget == aiDestTarget;
    bool same = aiSourceTarget == aiDestTarget;
    if (ImageSpaceManager_iLastEffect != -1) {
        int source = aiSourceTarget;
        int dest;
        if (ImageSpaceManager_iActiveEffectsCount == 1 && !oddSame) {
            if (bSaveTarget)
                ImageSpaceManager_iSaveTarget = dest = ImageSpaceManager_iSwapTarget;
            else
                dest = aiDestTarget;
        } else
            dest = ImageSpaceManager_iSwapTarget;
        for (int index = aiFirst; index <= ImageSpaceManager_iLastEffect; ++index) {
            if (index == ImageSpaceManager_iLastEffect && !oddSame && !same) {
                if (bSaveTarget)
                    ImageSpaceManager_iSaveTarget = dest;
                else
                    dest = aiDestTarget;
            }
            if (pEffectList[index] && pEffectList[index]->IsActive()) {
                {
                    ImageSpaceContext context;
                    ImageSpaceManager_RenderEffect(this, pEffectList[index], source, dest, 0);
                }
                if (index == ImageSpaceManager_iLastEffect && same && dest == ImageSpaceManager_iSwapTarget)
                    CopyTarget(aiDestTarget, ImageSpaceManager_iSwapTarget);
                int old = source;
                source = dest;
                dest = old;
            }
        }
    } else {
        CopyTarget(aiDestTarget, aiSourceTarget);
    }
}
}   // namespace f4m_1427d9e70

// @f4 0x1427da230
// ImageSpaceManager::RenderEffect   imagespacemanager.cpp:1140
namespace f4m_1427da240 {
extern __declspec(thread) unsigned etMemContextS;extern unsigned char DAT_143850cd7;struct Tag{unsigned old;Tag(unsigned t):old(etMemContextS){etMemContextS=t;}~Tag(){etMemContextS=old;}};struct Texture{bool flag;void* data;__int64 field10;int field18;unsigned field1c,field20;bool field24;Texture():flag(false),data(0),field10(-1),field18(-1),field1c(0),field20(0),field24(false){}void ImageSpaceTexture_dtor();~Texture(){ImageSpaceTexture_dtor();}void ImageSpaceTexture_SetTextureRenderTarget(unsigned);};struct Shader{virtual void v0();virtual void Render(void*,void*);void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;bool alternate;void ImageSpaceEffect_SetTexture(unsigned,Texture*,int);};struct Owner{void* field0;void* field8;void* field10;void* field18;void* field20;void* geometry;void* field30;void* alternateGeometry;void* forcedGeometry;bool force;void ImageSpaceManager_RenderEffect(Shader*,unsigned,unsigned,void*);};void Owner::ImageSpaceManager_RenderEffect(Shader* shader,unsigned source,unsigned dest,void* args){Tag tag(0x1f);Texture a;Texture b;a.ImageSpaceTexture_SetTextureRenderTarget(source);b.ImageSpaceTexture_SetTextureRenderTarget(dest);if(shader){shader->ImageSpaceEffect_SetTexture(0,&b,0);shader->ImageSpaceEffect_SetTexture(1,&a,0);void** geom;if(force)geom=&forcedGeometry;else if(shader->alternate&&DAT_143850cd7)geom=&alternateGeometry;else geom=&geometry;shader->Render(*geom,args);shader->ImageSpaceEffect_SetTexture(0,0,0);shader->ImageSpaceEffect_SetTexture(1,0,0);}}
}   // namespace f4m_1427da240

// @f4 0x1427da3a0
// ImageSpaceManager::RenderEffect   imagespacemanager.cpp:1277
namespace f4m_1427da3b0 {
extern __declspec(thread) unsigned etMemContextS;extern unsigned char DAT_143850cd7;struct Tag{unsigned old;Tag(unsigned t):old(etMemContextS){etMemContextS=t;}~Tag(){etMemContextS=old;}};struct ImageSpaceTexture{bool flag;void* data;__int64 field10;int field18;unsigned field1c,field20;bool field24;ImageSpaceTexture():flag(false),data(0),field10(-1),field18(-1),field1c(0),field20(0),field24(false){}void ImageSpaceTexture_dtor();~ImageSpaceTexture(){ImageSpaceTexture_dtor();}void ImageSpaceTexture_SetTextureRenderTarget(unsigned);void ImageSpaceTexture_SetTexture(void*);};struct ImageSpaceEffect{virtual void v0();virtual void Render(void*,class ImageSpaceEffectParam*);void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;bool alternate;void ImageSpaceEffect_SetTexture(unsigned,ImageSpaceTexture*,int);};struct ImageSpaceManager{void* field0;void* field8;void* field10;ImageSpaceEffect** effects;void* field20;void* geometry;void* field30;void* alternateGeometry;void* forcedGeometry;bool force;void RenderEffect(ImageSpaceEffect*,int,int,int,ImageSpaceEffectParam*);};// src: PC_PDB_2019 0x1427da3b0
void ImageSpaceManager::RenderEffect(ImageSpaceEffect*shader,int source1,int source2,int dest,ImageSpaceEffectParam*args){Tag tag(0x1f);ImageSpaceTexture a;ImageSpaceTexture b;ImageSpaceTexture c;a.ImageSpaceTexture_SetTextureRenderTarget(source1);b.ImageSpaceTexture_SetTextureRenderTarget(source2);c.ImageSpaceTexture_SetTextureRenderTarget(dest);if(shader){shader->ImageSpaceEffect_SetTexture(0,&c,0);shader->ImageSpaceEffect_SetTexture(1,&a,0);shader->ImageSpaceEffect_SetTexture(2,&b,0);void**geom;if(force)geom=&forcedGeometry;else if(shader->alternate)geom=&alternateGeometry;else geom=&geometry;shader->Render(*geom,args);shader->ImageSpaceEffect_SetTexture(0,0,0);shader->ImageSpaceEffect_SetTexture(1,0,0);shader->ImageSpaceEffect_SetTexture(2,0,0);}}
}   // namespace f4m_1427da3b0

// @f4 0x1427da5b0
// ImageSpaceManager::RenderEffect   imagespacemanager.cpp:1200
namespace f4m_1427da5c0 {
extern __declspec(thread) unsigned etMemContextS;extern unsigned char DAT_143850cd7;struct Tag{unsigned old;Tag(unsigned t):old(etMemContextS){etMemContextS=t;}~Tag(){etMemContextS=old;}};struct Texture{bool flag;void* data;__int64 field10;int field18;unsigned field1c,field20;bool field24;Texture():flag(false),data(0),field10(-1),field18(-1),field1c(0),field20(0),field24(false){}void ImageSpaceTexture_dtor();~Texture(){ImageSpaceTexture_dtor();}void ImageSpaceTexture_SetTextureRenderTarget(unsigned);void ImageSpaceTexture_SetTexture(void*);};struct Shader{virtual void v0();virtual void Render(void*,void*);void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;bool alternate;void ImageSpaceEffect_SetTexture(unsigned,Texture*,int);};struct Owner{void* field0;void* field8;void* field10;Shader** effects;void* field20;void* geometry;void* field30;void* alternateGeometry;void* forcedGeometry;bool force;void ImageSpaceManager_RenderEffect_2(unsigned,void*,void*,unsigned,void*);};// src: PC_PDB_2019 0x1427da5c0
void Owner::ImageSpaceManager_RenderEffect_2(unsigned effect,void* source1,void* source2,unsigned dest,void* args){Tag tag(0x1f);Shader* shader=effects[effect];Texture a;Texture b;Texture c;a.ImageSpaceTexture_SetTexture(source1);b.ImageSpaceTexture_SetTexture(source2);c.ImageSpaceTexture_SetTextureRenderTarget(dest);if(shader){shader->ImageSpaceEffect_SetTexture(0,&c,0);shader->ImageSpaceEffect_SetTexture(1,&a,0);shader->ImageSpaceEffect_SetTexture(2,&b,0);void** geom;if(force)geom=&forcedGeometry;else if(shader->alternate&&DAT_143850cd7)geom=&alternateGeometry;else geom=&geometry;shader->Render(*geom,args);shader->ImageSpaceEffect_SetTexture(0,0,0);shader->ImageSpaceEffect_SetTexture(1,0,0);shader->ImageSpaceEffect_SetTexture(2,0,0);}}
}   // namespace f4m_1427da5c0

// @f4 0x1427da770
// ImageSpaceManager::RenderEffect   imagespacemanager.cpp:1240
namespace f4m_1427da780 {
// src: FNV ImageSpaceTexture two-texture render lifecycle; target wrapper fields, geometry flags, TLS tag and Render ABI independently adapted.
extern __declspec(thread) unsigned etMemContextS;extern bool DAT_143850cd7;
struct TagScope{unsigned old;TagScope(unsigned tag):old(etMemContextS){etMemContextS=tag;}~TagScope(){etMemContextS=old;}};
struct Texture{bool active;void* texture;int index,field14,field18;unsigned field1c,field20;bool field24;Texture():active(false),texture(0),index(-1),field14(-1),field18(-1),field1c(0),field20(0),field24(false){}void ImageSpaceTexture_dtor();~Texture(){ImageSpaceTexture_dtor();}void ImageSpaceTexture_SetTexture(void*);void ImageSpaceTexture_SetTextureRenderTarget(unsigned);};
struct Shader{virtual void slot0();virtual void Render(void*,void*);
void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;bool alternate;void ImageSpaceEffect_SetTexture(unsigned,Texture*,unsigned);};
struct Owner{
void* field0;void* field8;void* field10;void* field18;void* field20;void* geometry;void* field30;void* specialGeometry;void* alternateGeometry;bool alternate;void ImageSpaceManager_RenderEffect_3(Shader*,void*,unsigned,void*);};
void Owner::ImageSpaceManager_RenderEffect_3(Shader* shader,void* source,unsigned destination,void* argument){TagScope tag(0x1f);Texture src;Texture dst;src.ImageSpaceTexture_SetTexture(source);dst.ImageSpaceTexture_SetTextureRenderTarget(destination);if(shader){shader->ImageSpaceEffect_SetTexture(0,&dst,0);shader->ImageSpaceEffect_SetTexture(1,&src,0);void** selected;if(alternate)selected=&alternateGeometry;else if(shader->alternate && DAT_143850cd7)selected=&specialGeometry;else selected=&geometry;shader->Render(*selected,argument);shader->ImageSpaceEffect_SetTexture(0,0,0);shader->ImageSpaceEffect_SetTexture(1,0,0);}}
}   // namespace f4m_1427da780

// @f4 0x1427da9a0
// ImageSpaceManager::UpdateDynamicGeometry   imagespacemanager.cpp:617
namespace f4m_1427da9b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void* vf11();
};

struct Object3
{
    int m0;
    unsigned short m4;
    unsigned short m6;
    unsigned short m8;
    unsigned short ma;
};

extern __declspec(thread) uint32_t etMemContextS;
extern float DAT_143850cb8;
extern float DAT_143850cbc;
unsigned short DirectX_PackedVector_XMConvertFloatToHalf(float);
Object3* BSDynamicTriShape_LockDynamicData(void*);
void BSDynamicTriShape_UnlockDynamicData(void*);

struct TLSGuard {
    uint32_t old;
    TLSGuard(uint32_t v) throw() { old = etMemContextS; etMemContextS = v; }
    ~TLSGuard() throw() { etMemContextS = old; }
};

void ImageSpaceManager_UpdateDynamicGeometry(Object* apArg1)
{
    TLSGuard guard(0x1f);
    void* result = apArg1->m38->vf11();
    Object3* result2 = BSDynamicTriShape_LockDynamicData(result);
    result2->m0 = 0;
    result2->m4 = 0;
    unsigned short result3 = DirectX_PackedVector_XMConvertFloatToHalf(DAT_143850cbc * 2.0f);
    result2->m6 = result3;
    unsigned short result4 = DirectX_PackedVector_XMConvertFloatToHalf(DAT_143850cb8 * 2.0f);
    result2->ma = 0;
    result2->m8 = result4;
    BSDynamicTriShape_UnlockDynamicData(result);
}
}   // namespace f4m_1427da9b0

// @f4 0x1427db000
// ImageSpaceManager::CreatePartialScreenGeometry   imagespacemanager.cpp:665
namespace f4m_1427db010 {
class BSFixedString;
class BSTriShape;
class NiColorA;
class NiObjectNET;
class NiPoint2;
class NiPoint3;
extern class BSTriShape *BSGraphics_Utility_CreateTriShape(
    unsigned int auiNumTriangles, unsigned short *apIndices,
    unsigned int auiNumVertices, class NiPoint3 *apPositions,
    class NiPoint2 *apTexCoords0, class NiColorA *apTexCoords1,
    class NiPoint3 *apNormals, class NiPoint3 *apBinormals,
    class NiPoint3 *apTangents, class NiColorA *apColors,
    class NiColorA *apSkinBoneWeights, unsigned char *apSkinBoneIndices,
    class NiColorA *apLandscapeData1, class NiColorA *apLandscapeData2,
    float *apEyeData, bool aGeneratePositionData);
extern void NiObjectNET_SetName(NiObjectNET *self, class BSFixedString &&amName);
class BSFixedString {
  const char *data;

public:
  BSFixedString(const char *);
  ~BSFixedString();
};
class NiObjectNET {};
class BSTriShape : public NiObjectNET {};
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
};
class NiPoint2 {
public:
  float x, y;
  NiPoint2(float x, float y) : x(x), y(y) {}
};
extern __declspec(thread) unsigned etMemContextS;
struct ScopedMemoryContext {
  unsigned previous;
  ScopedMemoryContext(unsigned context) : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~ScopedMemoryContext() { etMemContextS = previous; }
};
class ImageSpaceManager {
public:
  BSTriShape *CreatePartialScreenGeometry(float afWidthRatio,
                                          float afHeightRatio);
};

// src: PC_PDB_2019 0x1427db010
BSTriShape *
ImageSpaceManager::CreatePartialScreenGeometry(float afWidthRatio,
                                               float afHeightRatio) {
  ScopedMemoryContext context(31);

  NiPoint3 pos[] = {
      NiPoint3(-1, afHeightRatio * 2.0f - 1.0f, 0), NiPoint3(-1, -1, 0),
      NiPoint3(afWidthRatio * 2.0f - 1.0f, -1, 0),
      NiPoint3(afWidthRatio * 2.0f - 1.0f, afHeightRatio * 2.0f - 1.0f, 0)};
  NiPoint2 texcoord[] = {NiPoint2(0, 0), NiPoint2(0, 1), NiPoint2(1, 1),
                         NiPoint2(1, 0)};
  unsigned short pindices[] = {0, 1, 2, 0, 2, 3};
  BSTriShape *shape = BSGraphics_Utility_CreateTriShape(2, pindices, 4, pos, texcoord, 0, 0, 0, 0,
                                    0, 0, 0, 0, 0, 0, false);
  NiObjectNET_SetName(shape,
                BSFixedString("Interface Effect Partial Screen Trishape"));
  return shape;
}
}   // namespace f4m_1427db010

// @f4 0x1427e1cf0
// BSResource::EntryDB<BSTextureDB::DBTraits>::DemandUserCreate<<lambda_f7114b51f8b26f0013244308408362d7> >   bsresourceentrydb.h:1641
namespace f4m_1427e1d00 {
// src: PC_PDB_2019 0x1427e1d00
// BSResource::EntryDB<BSTextureDB::DBTraits>::DemandUserCreate<<lambda_f7114b51f8b26f0013244308408362d7> >
// (the lambda's operator() is lambda_f7114b51_op_call; the decorated name carries the lambda's hash, so FUN_ names stand in)

struct NiTextureRef
{
    virtual ~NiTextureRef();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~NiPointer()
    {
        if (m_pObject && _InterlockedDecrement(&m_pObject->m_uiRefCount) == 0)
            m_pObject->DeleteThis();
    }
    NiPointer& operator=(const NiPointer& arOther)
    {
        T* pOld = m_pObject;
        if (pOld != arOther.m_pObject)
        {
            if (arOther.m_pObject)
                _InterlockedIncrement(&arOther.m_pObject->m_uiRefCount);
            m_pObject = arOther.m_pObject;
            if (pOld)
            {
                long lCount = _InterlockedExchangeAdd(&pOld->m_uiRefCount, -1) - 1;
                if (lCount == 0)
                    pOld->DeleteThis();
            }
        }
        return *this;
    }
    T* m_pObject;
};

namespace BSResource
{
    struct EntryBase;
    enum RequestAction { RA_NONE = 0, RA_CREATE = 1 };
    struct EntryDBBaseUtil
    {
        static RequestAction DemandUserCreateAction(EntryBase* apEntry);
        static void PostDemandEntryAction(EntryBase* apEntry);
    };
    struct TextureEntry
    {
        uint8_t pad_00[0x20];
        NiPointer<NiTextureRef> data;   // 0x20
    };
    struct TextureHandle
    {
        TextureEntry* pEntry;
    };
}

struct TextureCreateLambda
{
    void* pCapture;
    // Q14: the lambda's operator() lives in the original unit, where the compiler sees that it only writes through
    // arData; the checker binds callees only by name, so it is declared here and noalias stands in for that knowledge.
    __declspec(noalias) void lambda_f7114b51_op_call(NiPointer<NiTextureRef>& arData) const;
    __forceinline void operator()(NiPointer<NiTextureRef>& arData) const { lambda_f7114b51_op_call(arData); }
};

struct TextureEntryDB
{
    bool BSResource_EntryDB_DemandUserCreate(const BSResource::TextureHandle& arHandle, const TextureCreateLambda& arCreate);
};

bool TextureEntryDB::BSResource_EntryDB_DemandUserCreate(const BSResource::TextureHandle& arHandle, const TextureCreateLambda& arCreate)
{
    bool bResult = false;
    if (arHandle.pEntry && BSResource::EntryDBBaseUtil::DemandUserCreateAction((BSResource::EntryBase*)arHandle.pEntry) == BSResource::RA_CREATE)
    {
        NiPointer<NiTextureRef> data;
        arCreate(data);
        arHandle.pEntry->data = data;
        BSResource::EntryDBBaseUtil::PostDemandEntryAction((BSResource::EntryBase*)arHandle.pEntry);
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_1427e1d00

// @f4 0x1427e7be0
// BSImagespaceShaderBokehDepthOfFieldPass1::BSImagespaceShaderBokehDepthOfFieldPass1   bsimagespaceshaderbokehdepthoffield.h:47
namespace f4m_1427e7bf0 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427e7bf0 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427e7bf0 vsParams;
    ConstCharArray_1427e7bf0 psParams;
    ConstCharArray_1427e7bf0 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderBokehDepthOfFieldPass1 : public BSImagespaceShader {
public:
    BSImagespaceShaderBokehDepthOfFieldPass1();
};

// src: PC_PDB_2019 0x1427e7bf0
BSImagespaceShaderBokehDepthOfFieldPass1::BSImagespaceShaderBokehDepthOfFieldPass1()
    : BSImagespaceShader("ISBokehBlur") {
    textures.SetSize(4);
    uint32_t needed = psParams.base.size + 4;
    fxName = "ISBokehBlur";
    name = "BSImagespaceShaderBokehDepthOfFieldPass1";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("params");
    psParams.PushBack("params2");
    psParams.PushBack("params3");
    psParams.PushBack("params4");
    uint32_t needed_8 = vsParams.base.size + 1;
    uint32_t cap_8 = vsParams.alloc.capacity;
    vsParams.ReserveTo(cap_8 > needed_8 ? cap_8 : needed_8);
    vsParams.PushBack("ScreenResolution");
    shaderTextures.PushBack("colorMap");
    shaderTextures.PushBack("colorMap2");
    shaderTextures.PushBack("depthMap");
    unk1d8 = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427e7bf0

// @f4 0x1427e8360
// BSImagespaceShaderBokehDepthOfFieldPass4::BSImagespaceShaderBokehDepthOfFieldPass4   bsimagespaceshaderbokehdepthoffield.h:151
namespace f4m_1427e8370 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427e8370 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427e8370 vsParams;
    ConstCharArray_1427e8370 psParams;
    ConstCharArray_1427e8370 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderBokehDepthOfFieldPass4 : public BSImagespaceShader {
public:
    BSImagespaceShaderBokehDepthOfFieldPass4();
};

// src: PC_PDB_2019 0x1427e8370
BSImagespaceShaderBokehDepthOfFieldPass4::BSImagespaceShaderBokehDepthOfFieldPass4()
    : BSImagespaceShader("ISBokehBlurComposite") {
    textures.SetSize(4);
    uint32_t needed = psParams.base.size + 4;
    name = "BSImagespaceShaderBokehDepthOfFieldPass4";
    fxName = "ISBokehBlur";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("params");
    psParams.PushBack("params2");
    psParams.PushBack("params3");
    psParams.PushBack("params4");
    uint32_t needed_8 = vsParams.base.size + 1;
    uint32_t cap_8 = vsParams.alloc.capacity;
    vsParams.ReserveTo(cap_8 > needed_8 ? cap_8 : needed_8);
    vsParams.PushBack("ScreenResolution");
    shaderTextures.PushBack("colorMap");
    shaderTextures.PushBack("colorMap2");
    shaderTextures.PushBack("depthMap");
    unk1d8 = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427e8370

// @f4 0x1427e8680
// BSImagespaceShaderBokehDepthOfFieldPass4Fogged::BSImagespaceShaderBokehDepthOfFieldPass4Fogged   bsimagespaceshaderbokehdepthoffield.h:189
namespace f4m_1427e8690 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427e8690 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427e8690 vsParams;
    ConstCharArray_1427e8690 psParams;
    ConstCharArray_1427e8690 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderBokehDepthOfFieldPass4Fogged : public BSImagespaceShader {
public:
    BSImagespaceShaderBokehDepthOfFieldPass4Fogged();
};

// src: PC_PDB_2019 0x1427e8690
BSImagespaceShaderBokehDepthOfFieldPass4Fogged::BSImagespaceShaderBokehDepthOfFieldPass4Fogged()
    : BSImagespaceShader("ISBokehBlurCompositeFogged") {
    textures.SetSize(4);
    uint32_t needed = psParams.base.size + 6;
    name = "BSImagespaceShaderBokehDepthOfFieldPass4";
    fxName = "ISBokehBlur";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("params");
    psParams.PushBack("params2");
    psParams.PushBack("params3");
    psParams.PushBack("params4");
    psParams.PushBack("params5");
    psParams.PushBack("params6");
    uint32_t needed_10 = vsParams.base.size + 1;
    uint32_t cap_10 = vsParams.alloc.capacity;
    vsParams.ReserveTo(cap_10 > needed_10 ? cap_10 : needed_10);
    vsParams.PushBack("ScreenResolution");
    shaderTextures.PushBack("colorMap");
    shaderTextures.PushBack("colorMap2");
    shaderTextures.PushBack("depthMap");
    unk1d8 = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427e8690

// @f4 0x1427ecbe0
// BSImagespaceShaderCopyScaleBias::BSImagespaceShaderCopyScaleBias   bsimagespaceshadercopy.h:94
namespace f4m_1427ecbf0 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427ecbf0 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427ecbf0 vsParams;
    ConstCharArray_1427ecbf0 psParams;
    ConstCharArray_1427ecbf0 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderCopyScaleBias : public BSImagespaceShader {
public:
    BSImagespaceShaderCopyScaleBias();
};

// src: PC_PDB_2019 0x1427ecbf0
BSImagespaceShaderCopyScaleBias::BSImagespaceShaderCopyScaleBias()
    : BSImagespaceShader("ISCopyScaleBias") {
    textures.SetSize(2);
    name = "BSImagespaceShaderCopyScaleBias";
    fxName = "ISCopy";
    shaderTextures.PushBack("Image");
    vsParams.PushBack("ScaleBias");
    unk1d8 = 2;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427ecbf0

// @f4 0x1427ecf70
// BSImagespaceShaderCopyVisAlpha::BSImagespaceShaderCopyVisAlpha   bsimagespaceshadercopy.h:126
namespace f4m_1427ecf80 {
// src: RTTI
class BSReloadShaderI
{
public:
    virtual void ReloadShaders(void* stream);
};

// src: RTTI
class BSShader : public NiRefObject, public BSReloadShaderI
{
public:
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
};

// src: RTTI (NiTArray<ImageSpaceTexture *, NiTMallocInterface<ImageSpaceTexture *> >)
template <class T> class NiTMallocInterface
{
};

// src: RTTI
template <class T, class TAlloc> class NiTArray
{
public:
    virtual ~NiTArray();

    // src: PC_PDB_2019 0x142805d00
    void SetSize(unsigned int maxSize);

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: RTTI
template <class T> class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
};

class ImageSpaceEffectParam;
class ImageSpaceTexture;

// src: RTTI
class ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffect();

    bool m_bIsActive;                                            // src: modding community
    bool m_bParamsChanged;                                       // src: modding community
    NiTPrimitiveArray<ImageSpaceEffect*> m_EffectList;           // src: modding community
    NiTPrimitiveArray<ImageSpaceEffectParam*> m_EffectParamList; // src: modding community
    NiTPrimitiveArray<ImageSpaceTexture*> m_Textures;            // src: modding community
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
};

// An array of string pointers on the heap.  src: RTTI (class key)
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void push_back(const T& value)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(this->data) + index) T(value);
        }
    }
};

// src: RTTI
class BSImagespaceShader : public BSShader, public ImageSpaceEffect
{
public:
    // src: PC_PDB_2019 0x1428c8150
    BSImagespaceShader(const char* name);

    const char* shaderName;     // 1C8  src: reasoned name
    const char* fileName;       // 1D0  src: reasoned name
    uint32_t unk1D8;
    uint32_t unk1DC;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    BSTArray<const char*, BSTArrayHeapAllocator> textureNames;  // 210  src: reasoned name
};

// Loads the shader's compiled programs.
void BSImagespaceShader_Initialize(BSImagespaceShader* shader);

// src: RTTI
class BSImagespaceShaderCopyVisAlpha : public BSImagespaceShader
{
public:
    BSImagespaceShaderCopyVisAlpha();
    virtual ~BSImagespaceShaderCopyVisAlpha();
};

// src: PC_PDB_2019 0x1427ecf80
BSImagespaceShaderCopyVisAlpha::BSImagespaceShaderCopyVisAlpha() : BSImagespaceShader("ISCopyVisAlpha")
{
    m_Textures.SetSize(2);
    shaderName = "BSImagespaceShaderCopyVisAlpha";
    fileName = "ISCopy";
    textureNames.push_back("Image");
    unk1D8 = 2;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427ecf80

// @f4 0x1427ed180
// BSImagespaceShaderDepthOfField::BSImagespaceShaderDepthOfField   bsimagespaceshaderdepthoffield.h:38
namespace f4m_1427ed190 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427ed190 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427ed190 vsParams;
    ConstCharArray_1427ed190 psParams;
    ConstCharArray_1427ed190 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderDepthOfField : public BSImagespaceShader {
public:
    BSImagespaceShaderDepthOfField();
};

// src: PC_PDB_2019 0x1427ed190
BSImagespaceShaderDepthOfField::BSImagespaceShaderDepthOfField()
    : BSImagespaceShader("ISDepthOfField") {
    textures.SetSize(4);
    uint32_t needed = psParams.base.size + 4;
    fxName = "ISDepthOfField";
    name = "BSImagespaceShaderDepthOfField";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("params");
    psParams.PushBack("params2");
    psParams.PushBack("params3");
    psParams.PushBack("dynamicResolutionParams");
    shaderTextures.PushBack("Image");
    shaderTextures.PushBack("Blurred");
    shaderTextures.PushBack("Depth");
    unk1d8 = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427ed190

// @f4 0x1427ee020
// BSImagespaceShaderDoubleVision::BSImagespaceShaderDoubleVision   bsimagespaceshaderdoublevision.h:34
namespace f4m_1427ee030 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427ee030 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427ee030 vsParams;
    ConstCharArray_1427ee030 psParams;
    ConstCharArray_1427ee030 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderDoubleVision : public BSImagespaceShader {
public:
    BSImagespaceShaderDoubleVision();
};

// src: PC_PDB_2019 0x1427ee030
BSImagespaceShaderDoubleVision::BSImagespaceShaderDoubleVision()
    : BSImagespaceShader("ISDoubleVision") {
    textures.SetSize(3);
    uint32_t needed = psParams.base.size + 2;
    fxName = "ISDoubleVision";
    name = "BSImagespaceShaderDoubleVision";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("blurParams");
    psParams.PushBack("doubleVisParams");
    shaderTextures.PushBack("Src0");
    shaderTextures.PushBack("Src1");
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427ee030

// @f4 0x1427ee590
// BSImagespaceShaderFullScreenColor::BSImagespaceShaderFullScreenColor   bsimagespaceshaderfullscreencolor.h:31
namespace f4m_1427ee5a0 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427ee5a0 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427ee5a0 vsParams;
    ConstCharArray_1427ee5a0 psParams;
    ConstCharArray_1427ee5a0 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderFullScreenColor : public BSImagespaceShader {
public:
    BSImagespaceShaderFullScreenColor();
};

// src: PC_PDB_2019 0x1427ee5a0
BSImagespaceShaderFullScreenColor::BSImagespaceShaderFullScreenColor()
    : BSImagespaceShader("ISFullScreenColor") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderFullScreenColor";
    uint32_t cap = psParams.alloc.capacity;
    fxName = "ISFullScreenColor";
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("FullScreenColor");
    shaderTextures.PushBack("Image");
    unk1d8 = 2;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427ee5a0

// @f4 0x1427ee700
// BSImagespaceShaderGammaCorrect::BSImagespaceShaderGammaCorrect   bsimagespaceshadergammacorrect.h:25
namespace f4m_1427ee710 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427ee710 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427ee710 vsParams;
    ConstCharArray_1427ee710 psParams;
    ConstCharArray_1427ee710 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderGammaCorrect : public BSImagespaceShader {
public:
    BSImagespaceShaderGammaCorrect();
};

// src: PC_PDB_2019 0x1427ee710
BSImagespaceShaderGammaCorrect::BSImagespaceShaderGammaCorrect()
    : BSImagespaceShader("ISGamma") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 0;
    fxName = "ISGamma";
    name = "BSImagespaceShaderGammaCorrect";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    shaderTextures.PushBack("Image");
    unk1dc = 4;
    unk1d8 = 1;
    unk120 = 0;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427ee710

// @f4 0x1427ee830
// BSImagespaceShaderGammaCorrectLUT::BSImagespaceShaderGammaCorrectLUT   bsimagespaceshadergammacorrect.h:127
namespace f4m_1427ee840 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    struct SubItem { uint8_t unk00[0xa8]; uint8_t flagA8; };
    uint8_t unk120;
    uint8_t unk121[0x0f];
    SubItem** subItems;
    uint16_t unk138;
    uint16_t subItemCount;
    uint8_t unk13c[0x1c];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427ee840 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427ee840 vsParams;
    ConstCharArray_1427ee840 psParams;
    ConstCharArray_1427ee840 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderGammaCorrectLUT : public BSImagespaceShader {
public:
    BSImagespaceShaderGammaCorrectLUT();
};

// src: PC_PDB_2019 0x1427ee840
BSImagespaceShaderGammaCorrectLUT::BSImagespaceShaderGammaCorrectLUT()
    : BSImagespaceShader("ISGammaLUT") {
    textures.SetSize(3);
    uint32_t needed = psParams.base.size + 2;
    name = "BSImagespaceShaderGammaCorrectLUT";
    fxName = "ISGamma";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("dynamicResolutionInfos");
    psParams.PushBack("LUTWeights");
    shaderTextures.PushBack("Image");
    unk1dc = 4;
    unk1d8 = 1;
    unk120 = 1;
    for (uint32_t i = 0; i < subItemCount; ++i) {
        subItems[i]->flagA8 = 1;
    }
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427ee840

// @f4 0x1427eea20
// BSImagespaceShaderGammaCorrectResize::BSImagespaceShaderGammaCorrectResize   bsimagespaceshadergammacorrect.h:51
namespace f4m_1427eea30 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427eea30 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427eea30 vsParams;
    ConstCharArray_1427eea30 psParams;
    ConstCharArray_1427eea30 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderGammaCorrectResize : public BSImagespaceShader {
public:
    BSImagespaceShaderGammaCorrectResize();
};

// src: PC_PDB_2019 0x1427eea30
BSImagespaceShaderGammaCorrectResize::BSImagespaceShaderGammaCorrectResize()
    : BSImagespaceShader("ISGamma") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderGammaCorrectResize";
    fxName = "ISGammaResize";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("dynamicResolutionInfos");
    shaderTextures.PushBack("Image");
    unk1dc = 4;
    unk1d8 = 1;
    unk1c0 = 0;
    unk120 = 0;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427eea30

// @f4 0x1427eeba0
// BSImagespaceShaderGammaLinearize::BSImagespaceShaderGammaLinearize   bsimagespaceshadergammacorrect.h:100
namespace f4m_1427eebb0 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427eebb0 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427eebb0 vsParams;
    ConstCharArray_1427eebb0 psParams;
    ConstCharArray_1427eebb0 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderGammaLinearize : public BSImagespaceShader {
public:
    BSImagespaceShaderGammaLinearize();
};

// src: PC_PDB_2019 0x1427eebb0
BSImagespaceShaderGammaLinearize::BSImagespaceShaderGammaLinearize()
    : BSImagespaceShader("ISGammaLinearize") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 0;
    name = "BSImagespaceShaderGammaLinearize";
    fxName = "ISGamma";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    shaderTextures.PushBack("Image");
    unk1dc = 4;
    unk1d8 = 1;
    unk120 = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427eebb0

// @f4 0x1427eecd0
// BSImagespaceShaderGreyScale::BSImagespaceShaderGreyScale   bsimagespaceshadercopy.h:183
namespace f4m_1427eece0 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427eece0 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427eece0 vsParams;
    ConstCharArray_1427eece0 psParams;
    ConstCharArray_1427eece0 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderGreyScale : public BSImagespaceShader {
public:
    BSImagespaceShaderGreyScale();
};

// src: PC_PDB_2019 0x1427eece0
BSImagespaceShaderGreyScale::BSImagespaceShaderGreyScale()
    : BSImagespaceShader("ISCopyGreyScale") {
    textures.SetSize(2);
    name = "BSImagespaceShaderGreyScale";
    fxName = "ISCopy";
    shaderTextures.PushBack("Image");
    psParams.PushBack("ColorSelect");
    unk1d8 = 2;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427eece0

// @f4 0x1427f1ed0
// BSImagespaceShaderHDRTonemapBlendCinematic::BSImagespaceShaderHDRTonemapBlendCinematic   bsimagespaceshaderhdr.h:421
namespace f4m_1427f1ee0 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f1ee0 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f1ee0 vsParams;
    ConstCharArray_1427f1ee0 psParams;
    ConstCharArray_1427f1ee0 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderHDRTonemapBlendCinematic : public BSImagespaceShader {
public:
    BSImagespaceShaderHDRTonemapBlendCinematic();
};

// src: PC_PDB_2019 0x1427f1ee0
BSImagespaceShaderHDRTonemapBlendCinematic::BSImagespaceShaderHDRTonemapBlendCinematic()
    : BSImagespaceShader("ISHDRTonemapBlendCinematic") {
    textures.SetSize(4);
    uint32_t needed = psParams.base.size + 4;
    name = "BSImagespaceShaderHDRTonemapBlendCinematic";
    fxName = "ISHDR";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("Param");
    psParams.PushBack("Cinematic");
    psParams.PushBack("Tint");
    psParams.PushBack("DynamicResolutionParam");
    shaderTextures.PushBack("Image");
    shaderTextures.PushBack("Blend");
    shaderTextures.PushBack("Avg");
    unk1d8 = 3;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f1ee0

// @f4 0x1427f2170
// BSImagespaceShaderHDRTonemapBlendCinematicFade::BSImagespaceShaderHDRTonemapBlendCinematicFade   bsimagespaceshaderhdr.h:453
namespace f4m_1427f2180 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f2180 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f2180 vsParams;
    ConstCharArray_1427f2180 psParams;
    ConstCharArray_1427f2180 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderHDRTonemapBlendCinematicFade : public BSImagespaceShader {
public:
    BSImagespaceShaderHDRTonemapBlendCinematicFade();
};

// src: PC_PDB_2019 0x1427f2180
BSImagespaceShaderHDRTonemapBlendCinematicFade::BSImagespaceShaderHDRTonemapBlendCinematicFade()
    : BSImagespaceShader("ISHDRTonemapBlendCinematicFade") {
    textures.SetSize(4);
    uint32_t needed = psParams.base.size + 5;
    name = "BSImagespaceShaderHDRTonemapBlendCinematicFade";
    fxName = "ISHDR";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("Param");
    psParams.PushBack("Cinematic");
    psParams.PushBack("Tint");
    psParams.PushBack("DynamicResolutionParam");
    psParams.PushBack("Fade");
    shaderTextures.PushBack("Image");
    shaderTextures.PushBack("Blend");
    shaderTextures.PushBack("Avg");
    unk1d8 = 0;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f2180

// @f4 0x1427f2450
// BSImagespaceShaderHUDGlass::BSImagespaceShaderHUDGlass   bsimagespaceshaderhudglass.h:30
namespace f4m_1427f2460 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f2460 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f2460 vsParams;
    ConstCharArray_1427f2460 psParams;
    ConstCharArray_1427f2460 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderHUDGlass : public BSImagespaceShader {
public:
    BSImagespaceShaderHUDGlass();
};

// src: PC_PDB_2019 0x1427f2460
BSImagespaceShaderHUDGlass::BSImagespaceShaderHUDGlass()
    : BSImagespaceShader("ISHUDGlass") {
    textures.SetSize(3);
    fxName = "ISHUDGlass";
    name = "BSImagespaceShaderHUDGlass";
    uint32_t needed_3 = psParams.base.size + 2;
    psParams.ReserveTo(needed_3);
    psParams.PushBack("TexelSize");
    psParams.PushBack("Params0");
    shaderTextures.PushBack("Image");
    shaderTextures.PushBack("Blur");
    unk1dc = 13;
    unk1d8 = 0;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f2460

// @f4 0x1427f2630
// BSImagespaceShaderHUDGlassBlurX::BSImagespaceShaderHUDGlassBlurX   bsimagespaceshaderhudglass.h:105
namespace f4m_1427f2640 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f2640 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f2640 vsParams;
    ConstCharArray_1427f2640 psParams;
    ConstCharArray_1427f2640 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderHUDGlassBlurX : public BSImagespaceShader {
public:
    BSImagespaceShaderHUDGlassBlurX();
};

// src: PC_PDB_2019 0x1427f2640
BSImagespaceShaderHUDGlassBlurX::BSImagespaceShaderHUDGlassBlurX()
    : BSImagespaceShader("ISHUDGlassBX") {
    textures.SetSize(2);
    name = "BSImagespaceShaderHUDGlassBlurX";
    fxName = "ISHUDGlass";
    shaderTextures.PushBack("Image");
    unk1d8 = 0;
    uint32_t needed_5 = psParams.base.size + 1;
    psParams.ReserveTo(needed_5);
    psParams.PushBack("TexelSize");
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f2640

// @f4 0x1427f2790
// BSImagespaceShaderHUDGlassBlurY::BSImagespaceShaderHUDGlassBlurY   bsimagespaceshaderhudglass.h:80
namespace f4m_1427f27a0 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f27a0 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f27a0 vsParams;
    ConstCharArray_1427f27a0 psParams;
    ConstCharArray_1427f27a0 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderHUDGlassBlurY : public BSImagespaceShader {
public:
    BSImagespaceShaderHUDGlassBlurY();
};

// src: PC_PDB_2019 0x1427f27a0
BSImagespaceShaderHUDGlassBlurY::BSImagespaceShaderHUDGlassBlurY()
    : BSImagespaceShader("ISHUDGlassBY") {
    textures.SetSize(2);
    name = "BSImagespaceShaderHUDGlassBlurY";
    fxName = "ISHUDGlass";
    shaderTextures.PushBack("Image");
    unk1d8 = 0;
    uint32_t needed_5 = psParams.base.size + 1;
    psParams.ReserveTo(needed_5);
    psParams.PushBack("TexelSize");
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f27a0

// @f4 0x1427f2970
// BSImagespaceShaderHUDGlassCopy::BSImagespaceShaderHUDGlassCopy   bsimagespaceshaderhudglass.h:211
namespace f4m_1427f2980 {
class BSIStream;
class BSTriShape;
class ImageSpaceEffectParam;
class ImageSpaceTexture;

template <class T>
class NiTMallocInterface;

template <class T, class Allocator = NiTMallocInterface<T>>
class NiTArray {
public:
    virtual ~NiTArray();
    void SetSize(unsigned capacity);

private:
    T* data;
    unsigned short capacity;
    unsigned short firstFree;
    unsigned short size;
    unsigned short growBy;
};

template <class T>
class BSTArray {
public:
    void PushBack(const T& value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&storage);
        unsigned index = array.AddUninitialized(allocator, storage.capacity, sizeof(T));
        if (index != static_cast<unsigned>(-1))
            new (static_cast<T*>(storage.data) + index) T(value);
    }

private:
    BSTArrayHeapAllocator storage;
    BSTArrayBase array;
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders(BSIStream* stream) = 0;
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    void ReloadShaders(BSIStream* stream) override;

private:
    unsigned char shaderState[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape* geometry, ImageSpaceEffectParam* params);

protected:
    unsigned char effectState[0x38];
    NiTArray<ImageSpaceTexture*> textures;
    unsigned char effectData[0x58];
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    explicit BSImagespaceShader(const char* shaderName);
    ~BSImagespaceShader() override;
    void Render(BSTriShape* geometry, ImageSpaceEffectParam* params) override;

protected:
    const char* effectName;
    const char* shaderFileName;
    unsigned technique;
    bool usesComputeShader;
    BSTArray<const char*> vertexConstants;
    BSTArray<const char*> pixelConstants;
    BSTArray<const char*> textureNames;
    BSTArray<const char*> computeConstants;
};

extern "C" void BSImagespaceShader_Initialize(BSImagespaceShader* shader);

class BSImagespaceShaderHUDGlassCopy : public BSImagespaceShader {
public:
    BSImagespaceShaderHUDGlassCopy();
    void Render(BSTriShape* geometry, ImageSpaceEffectParam* params) override;

private:
    struct NiColorA {
        float red, green, blue, alpha;

        NiColorA(float r, float g, float b, float a) : red(r), green(g), blue(b), alpha(a) {}
    } color;
};

// src: PC_PDB_2019 0x1427f2980
BSImagespaceShaderHUDGlassCopy::BSImagespaceShaderHUDGlassCopy()
    : BSImagespaceShader("ISHUDGlassCopy"), color(0.0f, 0.0f, 0.0f, 0.0f)
{
    textures.SetSize(2);
    effectName = "BSImagespaceShaderHUDGlasslear";
    shaderFileName = "ISHUDGlass";
    textureNames.PushBack("Image");
    pixelConstants.PushBack("Color");
    technique = 0;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f2980

// @f4 0x1427f2ab0
// BSImagespaceShaderHUDGlassDropShadow::BSImagespaceShaderHUDGlassDropShadow   bsimagespaceshaderhudglass.h:57
namespace f4m_1427f2ac0 {
// src: RTTI
class BSReloadShaderI
{
public:
    virtual void ReloadShaders(void* stream);
};

// src: RTTI
class BSShader : public NiRefObject, public BSReloadShaderI
{
public:
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
};

// src: RTTI (NiTArray<ImageSpaceTexture *, NiTMallocInterface<ImageSpaceTexture *> >)
template <class T> class NiTMallocInterface
{
};

// src: RTTI
template <class T, class TAlloc> class NiTArray
{
public:
    virtual ~NiTArray();

    // src: PC_PDB_2019 0x142805d00
    void SetSize(unsigned int maxSize);

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: RTTI
template <class T> class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
};

class ImageSpaceEffectParam;
class ImageSpaceTexture;

// src: RTTI
class ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffect();

    bool m_bIsActive;                                            // src: modding community
    bool m_bParamsChanged;                                       // src: modding community
    NiTPrimitiveArray<ImageSpaceEffect*> m_EffectList;           // src: modding community
    NiTPrimitiveArray<ImageSpaceEffectParam*> m_EffectParamList; // src: modding community
    NiTPrimitiveArray<ImageSpaceTexture*> m_Textures;            // src: modding community
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
};

// An array of string pointers on the heap.  src: RTTI (class key)
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void push_back(const T& value)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(this->data) + index) T(value);
        }
    }
};

// src: RTTI
class BSImagespaceShader : public BSShader, public ImageSpaceEffect
{
public:
    // src: PC_PDB_2019 0x1428c8150
    BSImagespaceShader(const char* name);

    const char* shaderName;     // 1C8  src: reasoned name
    const char* fileName;       // 1D0  src: reasoned name
    uint32_t unk1D8;
    uint32_t unk1DC;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    BSTArray<const char*, BSTArrayHeapAllocator> textureNames;  // 210  src: reasoned name
};

// Loads the shader's compiled programs.
void BSImagespaceShader_Initialize(BSImagespaceShader* shader);

// src: RTTI
class BSImagespaceShaderHUDGlassDropShadow : public BSImagespaceShader
{
public:
    BSImagespaceShaderHUDGlassDropShadow();
    virtual ~BSImagespaceShaderHUDGlassDropShadow();
};

// src: PC_PDB_2019 0x1427f2ac0
BSImagespaceShaderHUDGlassDropShadow::BSImagespaceShaderHUDGlassDropShadow() : BSImagespaceShader("ISHUDGlassDS")
{
    m_Textures.SetSize(2);
    shaderName = "BSImagespaceShaderHUDGlassDropShadow";
    fileName = "ISHUDGlass";
    textureNames.push_back("Image");
    unk1D8 = 0;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f2ac0

// @f4 0x1427f2d10
// BSImagespaceShaderLocalMap::BSImagespaceShaderLocalMap   bsimagespaceshaderlocalmap.h:29
namespace f4m_1427f2d20 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f2d20 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f2d20 vsParams;
    ConstCharArray_1427f2d20 psParams;
    ConstCharArray_1427f2d20 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderLocalMap : public BSImagespaceShader {
public:
    BSImagespaceShaderLocalMap();
};

// src: PC_PDB_2019 0x1427f2d20
BSImagespaceShaderLocalMap::BSImagespaceShaderLocalMap()
    : BSImagespaceShader("ISLocalMap") {
    textures.SetSize(4);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderLocalMap";
    uint32_t cap = psParams.alloc.capacity;
    fxName = "ISLocalMap";
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("TexelSize");
    shaderTextures.PushBack("Image");
    shaderTextures.PushBack("Depth");
    shaderTextures.PushBack("Normals");
    unk1d8 = 3;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f2d20

// @f4 0x1427f2f00
// BSImagespaceShaderLocalMapCompanion::BSImagespaceShaderLocalMapCompanion   bsimagespaceshaderlocalmap.h:58
namespace f4m_1427f2f10 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f2f10 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f2f10 vsParams;
    ConstCharArray_1427f2f10 psParams;
    ConstCharArray_1427f2f10 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderLocalMapCompanion : public BSImagespaceShader {
public:
    BSImagespaceShaderLocalMapCompanion();
};

// src: PC_PDB_2019 0x1427f2f10
BSImagespaceShaderLocalMapCompanion::BSImagespaceShaderLocalMapCompanion()
    : BSImagespaceShader("ISLocalMapCompanion") {
    textures.SetSize(4);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderLocalMapCompanion";
    fxName = "ISLocalMap";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("TexelSize");
    shaderTextures.PushBack("Image");
    shaderTextures.PushBack("Depth");
    shaderTextures.PushBack("Normals");
    unk1d8 = 3;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f2f10

// @f4 0x1427f30f0
// BSImagespaceShaderMap::BSImagespaceShaderMap   bsimagespaceshadermap.h:33
namespace f4m_1427f3100 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f3100 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f3100 vsParams;
    ConstCharArray_1427f3100 psParams;
    ConstCharArray_1427f3100 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderMap : public BSImagespaceShader {
public:
    BSImagespaceShaderMap();
};

// src: PC_PDB_2019 0x1427f3100
BSImagespaceShaderMap::BSImagespaceShaderMap()
    : BSImagespaceShader("ISMap") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderMap";
    uint32_t cap = psParams.alloc.capacity;
    fxName = "ISMap";
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("CameraPos");
    shaderTextures.PushBack("Src0");
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f3100

// @f4 0x1427f3250
// BSImagespaceShaderModMenuEffect::BSImagespaceShaderModMenuEffect   bsimagespaceshadermodmenu.h:33
namespace f4m_1427f3260 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f3260 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f3260 vsParams;
    ConstCharArray_1427f3260 psParams;
    ConstCharArray_1427f3260 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderModMenuEffect : public BSImagespaceShader {
public:
    BSImagespaceShaderModMenuEffect();
};

// src: PC_PDB_2019 0x1427f3260
BSImagespaceShaderModMenuEffect::BSImagespaceShaderModMenuEffect()
    : BSImagespaceShader("ISModMenu") {
    textures.SetSize(5);
    uint32_t needed = psParams.base.size + 1;
    fxName = "ISModMenu";
    name = "BSImagespaceShaderModMenuEffect";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("Color");
    psParams.PushBack("HighlightColor");
    psParams.PushBack("Params0");
    psParams.PushBack("TexelSize");
    shaderTextures.PushBack("Albedo");
    shaderTextures.PushBack("Mask");
    shaderTextures.PushBack("Normals");
    shaderTextures.PushBack("Image");
    unk1dc = 5;
    unk1d8 = 5;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f3260

// @f4 0x1427f3530
// BSImagespaceShaderModMenuGlowComposite::BSImagespaceShaderModMenuGlowComposite   bsimagespaceshadermodmenu.h:65
namespace f4m_1427f3540 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f3540 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f3540 vsParams;
    ConstCharArray_1427f3540 psParams;
    ConstCharArray_1427f3540 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderModMenuGlowComposite : public BSImagespaceShader {
public:
    BSImagespaceShaderModMenuGlowComposite();
};

// src: PC_PDB_2019 0x1427f3540
BSImagespaceShaderModMenuGlowComposite::BSImagespaceShaderModMenuGlowComposite()
    : BSImagespaceShader("ISModMenuGlow") {
    textures.SetSize(6);
    uint32_t needed = psParams.base.size + 1;
    fxName = "ISModMenuGlow";
    name = "BSImagespaceShaderModMenuGlowComposite";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("Color");
    psParams.PushBack("HighlightColor");
    psParams.PushBack("Params0");
    psParams.PushBack("TexelSize");
    shaderTextures.PushBack("Albedo");
    shaderTextures.PushBack("Mask");
    shaderTextures.PushBack("Normals");
    shaderTextures.PushBack("Image");
    shaderTextures.PushBack("FX");
    unk1dc = 5;
    unk1d8 = 5;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f3540

// @f4 0x1427f3850
// BSImagespaceShaderMotionBlur::BSImagespaceShaderMotionBlur   bsimagespaceshadermotionblur.h:32
namespace f4m_1427f3860 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f3860 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f3860 vsParams;
    ConstCharArray_1427f3860 psParams;
    ConstCharArray_1427f3860 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderMotionBlur : public BSImagespaceShader {
public:
    BSImagespaceShaderMotionBlur();
};

// src: PC_PDB_2019 0x1427f3860
BSImagespaceShaderMotionBlur::BSImagespaceShaderMotionBlur()
    : BSImagespaceShader("ISMotionBlur") {
    textures.SetSize(3);
    uint32_t needed = psParams.base.size + 2;
    fxName = "ISMotionBlur";
    name = "BSImagespaceShaderMotionBlur";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("g_MotionBlurParam");
    psParams.PushBack("g_DynamicResolutionParam");
    shaderTextures.PushBack("source");
    shaderTextures.PushBack("MotionVectors");
    unk1dc = 4;
    unk1d8 = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f3860

// @f4 0x1427f3a40
// BSImagespaceShaderNoiseNormalmap::BSImagespaceShaderNoiseNormalmap   bsimagespaceshadernoise.h:89
namespace f4m_1427f3a50 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f3a50 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f3a50 vsParams;
    ConstCharArray_1427f3a50 psParams;
    ConstCharArray_1427f3a50 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderNoiseNormalmap : public BSImagespaceShader {
public:
    BSImagespaceShaderNoiseNormalmap();
};

// src: PC_PDB_2019 0x1427f3a50
BSImagespaceShaderNoiseNormalmap::BSImagespaceShaderNoiseNormalmap()
    : BSImagespaceShader("ISNoiseNormalmap") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 6;
    name = "BSImagespaceShaderNoiseNormalmap";
    fxName = "ISNoise";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("fTexScroll0");
    psParams.PushBack("fTexScroll1");
    psParams.PushBack("fTexScroll2");
    psParams.PushBack("fNoiseScale");
    psParams.PushBack("fTexScale");
    psParams.PushBack("fAmplitude");
    shaderTextures.PushBack("NoiseMap");
    unk1dc = 13;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f3a50

// @f4 0x1427f3ce0
// BSImagespaceShaderNoiseScrollAndBlend::BSImagespaceShaderNoiseScrollAndBlend   bsimagespaceshadernoise.h:48
namespace f4m_1427f3cf0 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f3cf0 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f3cf0 vsParams;
    ConstCharArray_1427f3cf0 psParams;
    ConstCharArray_1427f3cf0 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderNoiseScrollAndBlend : public BSImagespaceShader {
public:
    BSImagespaceShaderNoiseScrollAndBlend();
};

// src: PC_PDB_2019 0x1427f3cf0
BSImagespaceShaderNoiseScrollAndBlend::BSImagespaceShaderNoiseScrollAndBlend()
    : BSImagespaceShader("ISNoiseScrollAndBlend") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 6;
    name = "BSImagespaceShaderNoiseScrollAndBlend";
    fxName = "ISNoise";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("fTexScroll0");
    psParams.PushBack("fTexScroll1");
    psParams.PushBack("fTexScroll2");
    psParams.PushBack("fNoiseScale");
    psParams.PushBack("fTexScale");
    psParams.PushBack("fAmplitude");
    shaderTextures.PushBack("NoiseMap");
    unk1dc = 17;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f3cf0

// @f4 0x1427f5b40
// BSImagespaceShaderRadialBlur::BSImagespaceShaderRadialBlur   bsimagespaceshaderradialblur.h:34
namespace f4m_1427f5b50 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f5b50 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f5b50 vsParams;
    ConstCharArray_1427f5b50 psParams;
    ConstCharArray_1427f5b50 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderRadialBlur : public BSImagespaceShader {
public:
    BSImagespaceShaderRadialBlur();
};

// src: PC_PDB_2019 0x1427f5b50
BSImagespaceShaderRadialBlur::BSImagespaceShaderRadialBlur()
    : BSImagespaceShader("ISRadialBlur") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 2;
    fxName = "ISRadialBlur";
    name = "BSImagespaceShaderRadialBlur";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("Params");
    psParams.PushBack("Center");
    shaderTextures.PushBack("Image");
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f5b50

// @f4 0x1427f6040
// BSImagespaceShaderRainSplash::BSImagespaceShaderRainSplash   bsimagespaceshaderrainsplash.h:37
namespace f4m_1427f6050 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f6050 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f6050 vsParams;
    ConstCharArray_1427f6050 psParams;
    ConstCharArray_1427f6050 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderRainSplash : public BSImagespaceShader {
public:
    BSImagespaceShaderRainSplash();
};

// src: PC_PDB_2019 0x1427f6050
BSImagespaceShaderRainSplash::BSImagespaceShaderRainSplash()
    : BSImagespaceShader("RainSplash") {
    textures.SetSize(4);
    uint32_t needed = psParams.base.size + 6;
    fxName = "RainSplash";
    name = "BSImagespaceShaderRainSplash";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("RainDir");
    psParams.PushBack("DepthMod");
    psParams.PushBack("OccluTransform1");
    psParams.PushBack("OccluTransform2");
    psParams.PushBack("OccluTransform3");
    psParams.PushBack("OccluTransform4");
    shaderTextures.PushBack("Normal");
    shaderTextures.PushBack("Depth");
    shaderTextures.PushBack("OcclusionMap");
    unk1d8 = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f6050

// @f4 0x1427f65d0
// BSImagespaceShaderRainSplashUpdate::BSImagespaceShaderRainSplashUpdate   bsimagespaceshaderrainsplash.h:92
namespace f4m_1427f65e0 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f65e0 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f65e0 vsParams;
    ConstCharArray_1427f65e0 psParams;
    ConstCharArray_1427f65e0 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderRainSplashUpdate : public BSImagespaceShader {
public:
    BSImagespaceShaderRainSplashUpdate();
};

// src: PC_PDB_2019 0x1427f65e0
BSImagespaceShaderRainSplashUpdate::BSImagespaceShaderRainSplashUpdate()
    : BSImagespaceShader("RainSplashUpdate") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderRainSplashUpdate";
    uint32_t cap = psParams.alloc.capacity;
    fxName = "RainSplashUpdate";
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("GameSpeed");
    shaderTextures.PushBack("Source");
    unk1d8 = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f65e0

// @f4 0x1427f6740
// BSImagespaceShaderRefraction::BSImagespaceShaderRefraction   bsimagespaceshaderrefraction.h:33
namespace f4m_1427f6750 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f6750 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f6750 vsParams;
    ConstCharArray_1427f6750 psParams;
    ConstCharArray_1427f6750 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderRefraction : public BSImagespaceShader {
public:
    BSImagespaceShaderRefraction();
};

// src: PC_PDB_2019 0x1427f6750
BSImagespaceShaderRefraction::BSImagespaceShaderRefraction()
    : BSImagespaceShader("ISRefraction") {
    textures.SetSize(3);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderRefraction";
    uint32_t cap = psParams.alloc.capacity;
    fxName = "ISRefraction";
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("Tint");
    shaderTextures.PushBack("Src0");
    shaderTextures.PushBack("Src1");
    unk1dc = 6;
    unk1d8 = 3;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f6750

// @f4 0x1427f6a70
// BSImagespaceShaderSAOBlurHCS::BSImagespaceShaderSAOBlurHCS   bsimagespaceshadersaoblurcs.h:32
namespace f4m_1427f6a80 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f6a80 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f6a80 vsParams;
    ConstCharArray_1427f6a80 psParams;
    ConstCharArray_1427f6a80 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceComputeShader : public BSImagespaceShader {
public:
    BSImagespaceComputeShader(const char* shaderName);
};

class BSImagespaceShaderSAOBlurHCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderSAOBlurHCS();
};

// src: PC_PDB_2019 0x1427f6a80
BSImagespaceShaderSAOBlurHCS::BSImagespaceShaderSAOBlurHCS()
    : BSImagespaceComputeShader("ISSAOBlurHCS") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderSAOBlurHCS";
    fxName = "ISSAOBlurCS";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("g_ScreenInfos");
    shaderTextures.PushBack("source");
    unk1dc = 4;
    unk1d8 = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f6a80

// @f4 0x1427f6bf0
// BSImagespaceShaderSAOBlurV::BSImagespaceShaderSAOBlurV   bsimagespaceshadersaoblur.h:58
namespace f4m_1427f6c00 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f6c00 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f6c00 vsParams;
    ConstCharArray_1427f6c00 psParams;
    ConstCharArray_1427f6c00 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderSAOBlurV : public BSImagespaceShader {
public:
    BSImagespaceShaderSAOBlurV();
};

// src: PC_PDB_2019 0x1427f6c00
BSImagespaceShaderSAOBlurV::BSImagespaceShaderSAOBlurV()
    : BSImagespaceShader("ISSAOBlurV") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderSAOBlurV";
    fxName = "ISSAOBlur";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("g_ScreenInfos");
    shaderTextures.PushBack("source");
    unk1dc = 4;
    unk1d8 = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f6c00

// @f4 0x1427f6d70
// BSImagespaceShaderSAOBlurVCS::BSImagespaceShaderSAOBlurVCS   bsimagespaceshadersaoblurcs.h:60
namespace f4m_1427f6d80 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f6d80 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f6d80 vsParams;
    ConstCharArray_1427f6d80 psParams;
    ConstCharArray_1427f6d80 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceComputeShader : public BSImagespaceShader {
public:
    BSImagespaceComputeShader(const char* shaderName);
};

class BSImagespaceShaderSAOBlurVCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderSAOBlurVCS();
};

// src: PC_PDB_2019 0x1427f6d80
BSImagespaceShaderSAOBlurVCS::BSImagespaceShaderSAOBlurVCS()
    : BSImagespaceComputeShader("ISSAOBlurVCS") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderSAOBlurVCS";
    fxName = "ISSAOBlurCS";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("g_ScreenInfos");
    shaderTextures.PushBack("source");
    unk1dc = 4;
    unk1d8 = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f6d80

// @f4 0x1427f6ef0
// BSImagespaceShaderSAOCameraAndMipsZCS::BSImagespaceShaderSAOCameraAndMipsZCS   bsimagespaceshadersaocamerazandmipscs.h:31
namespace f4m_1427f6f00 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f6f00 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f6f00 vsParams;
    ConstCharArray_1427f6f00 psParams;
    ConstCharArray_1427f6f00 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceComputeShader : public BSImagespaceShader {
public:
    BSImagespaceComputeShader(const char* shaderName);
};

class BSImagespaceShaderSAOCameraAndMipsZCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderSAOCameraAndMipsZCS();
};

// src: PC_PDB_2019 0x1427f6f00
BSImagespaceShaderSAOCameraAndMipsZCS::BSImagespaceShaderSAOCameraAndMipsZCS()
    : BSImagespaceComputeShader("ISSAOCameraZAndMipsCS") {
    textures.SetSize(4);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderSAOCameraZAndMipsCS";
    uint32_t cap = psParams.alloc.capacity;
    fxName = "ISSAOCameraZAndMipsCS";
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("g_ClipInfos");
    shaderTextures.PushBack("Depth");
    unk1d8 = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f6f00

// @f4 0x1427f7060
// BSImagespaceShaderSAOCameraZ::BSImagespaceShaderSAOCameraZ   bsimagespaceshadersaocameraz.h:32
namespace f4m_1427f7070 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f7070 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f7070 vsParams;
    ConstCharArray_1427f7070 psParams;
    ConstCharArray_1427f7070 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderSAOCameraZ : public BSImagespaceShader {
public:
    BSImagespaceShaderSAOCameraZ();
};

// src: PC_PDB_2019 0x1427f7070
BSImagespaceShaderSAOCameraZ::BSImagespaceShaderSAOCameraZ()
    : BSImagespaceShader("ISSAOCameraZ") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 2;
    fxName = "ISSAOCameraZ";
    name = "BSImagespaceShaderSAOCameraZ";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("g_ClipInfos");
    psParams.PushBack("g_ScreenInfos");
    shaderTextures.PushBack("Depth");
    unk1d8 = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f7070

// @f4 0x1427f7210
// BSImagespaceShaderSAOCameraZCS::BSImagespaceShaderSAOCameraZCS   bsimagespaceshadersaocamerazcs.h:31
namespace f4m_1427f7220 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f7220 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f7220 vsParams;
    ConstCharArray_1427f7220 psParams;
    ConstCharArray_1427f7220 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceComputeShader : public BSImagespaceShader {
public:
    BSImagespaceComputeShader(const char* shaderName);
};

class BSImagespaceShaderSAOCameraZCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderSAOCameraZCS();
};

// src: PC_PDB_2019 0x1427f7220
BSImagespaceShaderSAOCameraZCS::BSImagespaceShaderSAOCameraZCS()
    : BSImagespaceComputeShader("ISSAOCameraZCS") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderSAOCameraZCS";
    uint32_t cap = psParams.alloc.capacity;
    fxName = "ISSAOCameraZCS";
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("g_ClipInfos");
    shaderTextures.PushBack("Depth");
    unk1d8 = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f7220

// @f4 0x1427f7380
// BSImagespaceShaderSAOMinify::BSImagespaceShaderSAOMinify   bsimagespaceshadersaominify.h:31
namespace f4m_1427f7390 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f7390 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f7390 vsParams;
    ConstCharArray_1427f7390 psParams;
    ConstCharArray_1427f7390 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderSAOMinify : public BSImagespaceShader {
public:
    BSImagespaceShaderSAOMinify();
};

// src: PC_PDB_2019 0x1427f7390
BSImagespaceShaderSAOMinify::BSImagespaceShaderSAOMinify()
    : BSImagespaceShader("ISSAOMinify") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderSAOMinify";
    uint32_t cap = psParams.alloc.capacity;
    fxName = "ISSAOMinify";
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("g_RenderTargetResolution");
    shaderTextures.PushBack("source");
    unk1d8 = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f7390

// @f4 0x1427f74f0
// BSImagespaceShaderSAOMinifyCS::BSImagespaceShaderSAOMinifyCS   bsimagespaceshadersaominifycs.h:26
namespace f4m_1427f7500 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f7500 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f7500 vsParams;
    ConstCharArray_1427f7500 psParams;
    ConstCharArray_1427f7500 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceComputeShader : public BSImagespaceShader {
public:
    BSImagespaceComputeShader(const char* shaderName);
};

class BSImagespaceShaderSAOMinifyCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderSAOMinifyCS();
};

// src: PC_PDB_2019 0x1427f7500
BSImagespaceShaderSAOMinifyCS::BSImagespaceShaderSAOMinifyCS()
    : BSImagespaceComputeShader("ISSAOMinifyCS") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderSAOMinifyCS";
    uint32_t cap = psParams.alloc.capacity;
    fxName = "ISSAOMinifyCS";
    psParams.ReserveTo(cap > needed ? cap : needed);
    shaderTextures.PushBack("source");
    unk1d8 = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f7500

// @f4 0x1427f7610
// BSImagespaceShaderSAOMipsZCS::BSImagespaceShaderSAOMipsZCS   bsimagespaceshadersaomipscs.h:31
namespace f4m_1427f7620 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f7620 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f7620 vsParams;
    ConstCharArray_1427f7620 psParams;
    ConstCharArray_1427f7620 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceComputeShader : public BSImagespaceShader {
public:
    BSImagespaceComputeShader(const char* shaderName);
};

class BSImagespaceShaderSAOMipsZCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderSAOMipsZCS();
};

// src: PC_PDB_2019 0x1427f7620
BSImagespaceShaderSAOMipsZCS::BSImagespaceShaderSAOMipsZCS()
    : BSImagespaceComputeShader("ISSAOMipsCS") {
    textures.SetSize(3);
    uint32_t needed = psParams.base.size + 2;
    name = "BSImagespaceShaderSAOMipsCS";
    uint32_t cap = psParams.alloc.capacity;
    fxName = "ISSAOMipsCS";
    psParams.ReserveTo(cap > needed ? cap : needed);
    shaderTextures.PushBack("source");
    unk1d8 = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f7620

// @f4 0x1427f7730
// BSImagespaceShaderSAORawAO::BSImagespaceShaderSAORawAO   bsimagespaceshadersaorawao.h:34
namespace f4m_1427f7740 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f7740 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f7740 vsParams;
    ConstCharArray_1427f7740 psParams;
    ConstCharArray_1427f7740 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderSAORawAO : public BSImagespaceShader {
public:
    BSImagespaceShaderSAORawAO();
};

// src: PC_PDB_2019 0x1427f7740
BSImagespaceShaderSAORawAO::BSImagespaceShaderSAORawAO()
    : BSImagespaceShader("ISSAORawAO") {
    textures.SetSize(5);
    uint32_t needed = psParams.base.size + 4;
    fxName = "ISSAORawAO";
    name = "BSImagespaceShaderSAORawAO";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("g_ProjInfos");
    psParams.PushBack("g_SSAOInfos");
    psParams.PushBack("g_ScreenInfos");
    psParams.PushBack("g_movement_base_toggle");
    shaderTextures.PushBack("CS_Z_Buffer");
    shaderTextures.PushBack("Normals");
    shaderTextures.PushBack("AccumAO");
    shaderTextures.PushBack("MotionVectors");
    unk1d8 = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f7740

// @f4 0x1427f7a10
// BSImagespaceShaderSAORawAOCS::BSImagespaceShaderSAORawAOCS   bsimagespaceshadersaorawaocs.h:33
namespace f4m_1427f7a20 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f7a20 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f7a20 vsParams;
    ConstCharArray_1427f7a20 psParams;
    ConstCharArray_1427f7a20 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceComputeShader : public BSImagespaceShader {
public:
    BSImagespaceComputeShader(const char* shaderName);
};

class BSImagespaceShaderSAORawAOCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderSAORawAOCS();
};

// src: PC_PDB_2019 0x1427f7a20
BSImagespaceShaderSAORawAOCS::BSImagespaceShaderSAORawAOCS()
    : BSImagespaceComputeShader("ISSAORawAOCS") {
    textures.SetSize(5);
    uint32_t needed = psParams.base.size + 3;
    fxName = "ISSAORawAOCS";
    name = "BSImagespaceShaderSAORawAOCS";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("g_ProjInfos");
    psParams.PushBack("g_SSAOInfos");
    psParams.PushBack("g_ScreenInfos");
    shaderTextures.PushBack("CS_Z_Buffer");
    shaderTextures.PushBack("Normals");
    shaderTextures.PushBack("AccumAO");
    shaderTextures.PushBack("MotionVectors");
    unk1d8 = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f7a20

// @f4 0x1427f7f20
// BSImagespaceShaderSSLRBlurH::BSImagespaceShaderSSLRBlurH   bsimagespaceshadersslrblur.h:53
namespace f4m_1427f7f30 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f7f30 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f7f30 vsParams;
    ConstCharArray_1427f7f30 psParams;
    ConstCharArray_1427f7f30 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderSSLRBlurH : public BSImagespaceShader {
public:
    BSImagespaceShaderSSLRBlurH();
};

// src: PC_PDB_2019 0x1427f7f30
BSImagespaceShaderSSLRBlurH::BSImagespaceShaderSSLRBlurH()
    : BSImagespaceShader("ISSSLRBlurH") {
    textures.SetSize(2);
    name = "BSImagespaceShaderSSLRBlurH";
    fxName = "ISSSLRBlur";
    shaderTextures.PushBack("SrcBuffer");
    shaderTextures.PushBack("SSRInfo");
    uint32_t needed_5 = vsParams.base.size + 2;
    uint32_t cap_5 = vsParams.alloc.capacity;
    vsParams.ReserveTo(cap_5 > needed_5 ? cap_5 : needed_5);
    vsParams.PushBack("ViewportSize");
    unk1d8 = 0;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f7f30

// @f4 0x1427f80d0
// BSImagespaceShaderSSLRBlurV::BSImagespaceShaderSSLRBlurV   bsimagespaceshadersslrblur.h:148
namespace f4m_1427f80e0 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f80e0 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f80e0 vsParams;
    ConstCharArray_1427f80e0 psParams;
    ConstCharArray_1427f80e0 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderSSLRBlurV : public BSImagespaceShader {
public:
    BSImagespaceShaderSSLRBlurV();
};

// src: PC_PDB_2019 0x1427f80e0
BSImagespaceShaderSSLRBlurV::BSImagespaceShaderSSLRBlurV()
    : BSImagespaceShader("ISSSLRBlurV") {
    textures.SetSize(2);
    name = "BSImagespaceShaderSSLRBlurV";
    fxName = "ISSSLRBlur";
    shaderTextures.PushBack("SrcBuffer");
    shaderTextures.PushBack("SSRInfo");
    unk1d8 = 0;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f80e0

// @f4 0x1427f8d10
// BSImagespaceShaderTemporalAAPipboy::BSImagespaceShaderTemporalAAPipboy   bsimagespaceshadertemporalaapipboy.h:28
namespace f4m_1427f8d20 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f8d20 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f8d20 vsParams;
    ConstCharArray_1427f8d20 psParams;
    ConstCharArray_1427f8d20 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderTemporalAAPipboy : public BSImagespaceShader {
public:
    BSImagespaceShaderTemporalAAPipboy();
};

// src: PC_PDB_2019 0x1427f8d20
BSImagespaceShaderTemporalAAPipboy::BSImagespaceShaderTemporalAAPipboy()
    : BSImagespaceShader("ISTemporalAAPipboy") {
    textures.SetSize(7);
    uint32_t needed = psParams.base.size + 7;
    name = "BSImagespaceShaderTemporalAAPipboy";
    fxName = "ISTemporalAA";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("InverseSize_MaxUV");
    psParams.PushBack("UVOffset_SampleWeight8_Zero");
    psParams.PushBack("SampleWeights0123");
    psParams.PushBack("SampleWeights4567");
    psParams.PushBack("LowFrequency_HighFrequency_Sharpen_Overlay");
    psParams.PushBack("PreviousInverseSize_PreviousMaxUV");
    shaderTextures.PushBack("source");
    shaderTextures.PushBack("accumulationBuffer");
    shaderTextures.PushBack("motionBuffer");
    shaderTextures.PushBack("depthBuffer");
    shaderTextures.PushBack("effectMask");
    unk1dc = 4;
    unk1d8 = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f8d20

// @f4 0x1427f9450
// BSImagespaceShaderTextureMask::BSImagespaceShaderTextureMask   bsimagespaceshadercopy.h:157
namespace f4m_1427f9460 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f9460 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f9460 vsParams;
    ConstCharArray_1427f9460 psParams;
    ConstCharArray_1427f9460 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderTextureMask : public BSImagespaceShader {
public:
    BSImagespaceShaderTextureMask();
};

// src: PC_PDB_2019 0x1427f9460
BSImagespaceShaderTextureMask::BSImagespaceShaderTextureMask()
    : BSImagespaceShader("ISCopyTextureMask") {
    textures.SetSize(2);
    name = "BSImagespaceShaderTextureMask";
    fxName = "ISCopy";
    shaderTextures.PushBack("Image");
    vsParams.PushBack("RotationMatrix");
    unk1d8 = 2;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f9460

// @f4 0x1427f9580
// BSImagespaceShaderUpsampleDynamicResolution::BSImagespaceShaderUpsampleDynamicResolution   bsimagespaceshaderupsampledynamicresolution.h:32
namespace f4m_1427f9590 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f9590 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f9590 vsParams;
    ConstCharArray_1427f9590 psParams;
    ConstCharArray_1427f9590 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderUpsampleDynamicResolution : public BSImagespaceShader {
public:
    BSImagespaceShaderUpsampleDynamicResolution();
};

// src: PC_PDB_2019 0x1427f9590
BSImagespaceShaderUpsampleDynamicResolution::BSImagespaceShaderUpsampleDynamicResolution()
    : BSImagespaceShader("ISUpsampleDynamicResolution") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 2;
    name = "BSImagespaceShaderUpsampleDynamicResolution";
    uint32_t cap = psParams.alloc.capacity;
    fxName = "ISUpsampleDynamicResolution";
    psParams.ReserveTo(cap > needed ? cap : needed);
    uint32_t needed_4 = vsParams.base.size + 1;
    uint32_t cap_4 = vsParams.alloc.capacity;
    vsParams.ReserveTo(cap_4 > needed_4 ? cap_4 : needed_4);
    psParams.PushBack("g_UpsampleParameters");
    shaderTextures.PushBack("source");
    unk1dc = 4;
    unk1d8 = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f9590

// @f4 0x1427f99b0
// BSImagespaceShaderVLSComposite::BSImagespaceShaderVLSComposite   bsimagespaceshadervls.h:1429
namespace f4m_1427f99c0 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427f99c0 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f99c0 vsParams;
    ConstCharArray_1427f99c0 psParams;
    ConstCharArray_1427f99c0 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderVLSComposite : public BSImagespaceShader {
public:
    BSImagespaceShaderVLSComposite();
};

// src: PC_PDB_2019 0x1427f99c0
BSImagespaceShaderVLSComposite::BSImagespaceShaderVLSComposite()
    : BSImagespaceShader("ISVLSComposite") {
    textures.SetSize(3);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderVLSComposite";
    fxName = "ISVLS";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("Param");
    shaderTextures.PushBack("Image");
    shaderTextures.PushBack("Depth");
    unk1d8 = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f99c0

// @f4 0x1427fa350
// BSImagespaceShaderVLSSliceInterp::BSImagespaceShaderVLSSliceInterp   bsimagespaceshadervls.h:160
namespace f4m_1427fa360 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427fa360 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427fa360 vsParams;
    ConstCharArray_1427fa360 psParams;
    ConstCharArray_1427fa360 shaderTextures;
    uint8_t unk228[0x18];

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderVLSSliceInterp : public BSImagespaceShader {
public:
    void* unk240;
    BSImagespaceShaderVLSSliceInterp();
};

// src: PC_PDB_2019 0x1427fa360
BSImagespaceShaderVLSSliceInterp::BSImagespaceShaderVLSSliceInterp()
    : BSImagespaceShader("ISVLSSliceInterp"), unk240(0) {
    textures.SetSize(3);
    uint32_t needed = psParams.base.size + 2;
    name = "BSImagespaceShaderVLSSliceInterp";
    fxName = "ISVLS";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("islightonscreen_znear_zfar");
    psParams.PushBack("lightscreenpos_numslice_numsampperslice");
    shaderTextures.PushBack("Image");
    shaderTextures.PushBack("slice_camz");
    unk1d8 = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427fa360

// @f4 0x1427fa550
// BSImagespaceShaderVLSSliceScatterInterp::BSImagespaceShaderVLSSliceScatterInterp   bsimagespaceshadervls.h:669
namespace f4m_1427fa560 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427fa560 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427fa560 vsParams;
    ConstCharArray_1427fa560 psParams;
    ConstCharArray_1427fa560 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderVLSSliceScatterInterp : public BSImagespaceShader {
public:
    BSImagespaceShaderVLSSliceScatterInterp();
};

// src: PC_PDB_2019 0x1427fa560
BSImagespaceShaderVLSSliceScatterInterp::BSImagespaceShaderVLSSliceScatterInterp()
    : BSImagespaceShader("ISVLSSliceScatterInterp") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderVLSSliceScatterInterp";
    fxName = "ISVLS_SliceScatterInterp";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("worldtolightr");
    shaderTextures.PushBack("Image");
    unk1d8 = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427fa560

// @f4 0x1427facb0
// BSImagespaceShaderVLSSliceStencil::BSImagespaceShaderVLSSliceStencil   bsimagespaceshadervls.h:261
namespace f4m_1427facc0 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427facc0 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427facc0 vsParams;
    ConstCharArray_1427facc0 psParams;
    ConstCharArray_1427facc0 shaderTextures;
    uint8_t unk228[0x18];

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderVLSSliceStencil : public BSImagespaceShader {
public:
    void* unk240;
    BSImagespaceShaderVLSSliceStencil();
};

// src: PC_PDB_2019 0x1427facc0
BSImagespaceShaderVLSSliceStencil::BSImagespaceShaderVLSSliceStencil()
    : BSImagespaceShader("ISVLSSliceStencil"), unk240(0) {
    textures.SetSize(3);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderVLSSliceStencil";
    fxName = "ISVLS_Stencil";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("lightscreenpos_numslice_numsampperslice");
    shaderTextures.PushBack("Image");
    shaderTextures.PushBack("slice_interp");
    unk1d8 = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427facc0

// @f4 0x1427fb3f0
// BSImagespaceShaderVatsTarget::BSImagespaceShaderVatsTarget   bsimagespaceshadervatstarget.h:70
namespace f4m_1427fb400 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427fb400 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427fb400 vsParams;
    ConstCharArray_1427fb400 psParams;
    ConstCharArray_1427fb400 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderVatsTarget : public BSImagespaceShader {
public:
    BSImagespaceShaderVatsTarget();
};

// src: PC_PDB_2019 0x1427fb400
BSImagespaceShaderVatsTarget::BSImagespaceShaderVatsTarget()
    : BSImagespaceShader("ISVatsTarget") {
    textures.SetSize(5);
    uint32_t needed = psParams.base.size + 1;
    fxName = "ISVatsTarget";
    name = "BSImagespaceShaderVatsTarget";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("TexelSize");
    psParams.PushBack("Params");
    psParams.PushBack("Color");
    shaderTextures.PushBack("Image");
    shaderTextures.PushBack("Mask");
    shaderTextures.PushBack("Effects");
    shaderTextures.PushBack("VScan");
    unk1dc = 5;
    unk1d8 = 5;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427fb400

// @f4 0x1427fb690
// BSImagespaceShaderVatsTargetDebug::BSImagespaceShaderVatsTargetDebug   bsimagespaceshadervatstarget.h:37
namespace f4m_1427fb6a0 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427fb6a0 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427fb6a0 vsParams;
    ConstCharArray_1427fb6a0 psParams;
    ConstCharArray_1427fb6a0 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderVatsTargetDebug : public BSImagespaceShader {
public:
    BSImagespaceShaderVatsTargetDebug();
};

// src: PC_PDB_2019 0x1427fb6a0
BSImagespaceShaderVatsTargetDebug::BSImagespaceShaderVatsTargetDebug()
    : BSImagespaceShader("ISVatsTargetDebug") {
    textures.SetSize(6);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderVatsTarget";
    fxName = "ISVatsTarget";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("TexelSize");
    psParams.PushBack("Params");
    psParams.PushBack("Color");
    shaderTextures.PushBack("Image");
    shaderTextures.PushBack("Mask");
    shaderTextures.PushBack("Normals");
    shaderTextures.PushBack("Effects");
    shaderTextures.PushBack("VScan");
    unk1dc = 5;
    unk1d8 = 5;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427fb6a0

// @f4 0x1427fb970
// BSImagespaceShaderWaterBlendHeightmaps::BSImagespaceShaderWaterBlendHeightmaps   bsimagespaceshaderwaterdisplacement.h:206
namespace f4m_1427fb980 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427fb980 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427fb980 vsParams;
    ConstCharArray_1427fb980 psParams;
    ConstCharArray_1427fb980 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderWaterBlendHeightmaps : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterBlendHeightmaps();
};

// src: PC_PDB_2019 0x1427fb980
BSImagespaceShaderWaterBlendHeightmaps::BSImagespaceShaderWaterBlendHeightmaps()
    : BSImagespaceShader("ISWaterBlendHeightmaps") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 6;
    name = "BSISWaterBlendHeightmaps";
    fxName = "ISWaterDisplacement";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("Time");
    psParams.PushBack("BlendAmount");
    psParams.PushBack("TextureOffset");
    psParams.PushBack("fDamp");
    psParams.PushBack("RainVars");
    psParams.PushBack("WadingVars");
    shaderTextures.PushBack("HeightMap01");
    shaderTextures.PushBack("HeightMap02");
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427fb980

// @f4 0x1427fc280
// BSImagespaceShaderWaterDisplacementWadingRipple::BSImagespaceShaderWaterDisplacementWadingRipple   bsimagespaceshaderwaterdisplacement.h:99
namespace f4m_1427fc290 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void BSImagespaceShader_Initialize(void* shader);
}

struct ConstCharArray_1427fc290 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427fc290 vsParams;
    ConstCharArray_1427fc290 psParams;
    ConstCharArray_1427fc290 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderWaterDisplacementWadingRipple : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterDisplacementWadingRipple();
};

// src: PC_PDB_2019 0x1427fc290
BSImagespaceShaderWaterDisplacementWadingRipple::BSImagespaceShaderWaterDisplacementWadingRipple()
    : BSImagespaceShader("ISWaterDisplacementWadingRipple") {
    textures.SetSize(1);
    uint32_t needed = vsParams.base.size + 2;
    name = "BSISWaterDisplacementWadingRipple";
    fxName = "ISWaterDisplacement";
    uint32_t cap = vsParams.alloc.capacity;
    vsParams.ReserveTo(cap > needed ? cap : needed);
    vsParams.PushBack("TranslationMatrix0");
    vsParams.PushBack("TranslationMatrix1");
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427fc290
