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
