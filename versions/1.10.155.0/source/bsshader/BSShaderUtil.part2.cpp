#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include <new>
#include <intrin.h>
#include "Setting.h"

// @f4 0x14281add0
// BSShaderUtil::AccumulateScene   bsshaderutil.cpp:1449
namespace f4m_14281ade0 {
class NiCamera;
class NiNode;
class NiBound;
class BSCuller;
class BSShaderAccumulator;
namespace CullingJob { struct SubGroup; }

struct NiRTTI;
extern NiRTTI BSParabolicCullingProcess_ms_RTTI;
extern NiRTTI BSShaderAccumulator_ms_RTTI;

class NiPlane {
public:
    NiPlane();
    NiPlane& operator=(const NiPlane& k) { m_kNormal[0]=k.m_kNormal[0]; m_kNormal[1]=k.m_kNormal[1]; m_kNormal[2]=k.m_kNormal[2]; m_fConstant=k.m_fConstant; return *this; }
    float m_kNormal[3];
    float m_fConstant;
};

class NiFrustumPlanes {
public:
    NiFrustumPlanes() : m_uiActivePlanes(0x3f), m_uiBasePlanes(0x3f) {}
    void Set(const NiCamera& kCam);
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes;
    unsigned int m_uiBasePlanes;
};

class NiAVObject {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual NiNode* IsNode();
    uint8_t pad08[0xa8];
    uint8_t m_kWorldBound[0x58];
    uint64_t m_uFlags;
    bool GetAppCulled() const { return (m_uFlags & 1) != 0; }
    const NiBound& GetWorldBound() const { return *(const NiBound*)m_kWorldBound; }
};

class NiNode : public NiAVObject {
public:
    uint8_t pad110[0x18];
    NiAVObject** m_pChildren;
    uint16_t m_usMax;
    uint16_t m_usSize;
    unsigned int GetArrayCount() const { return m_usSize; }
    NiAVObject* GetAt(unsigned int i) const { return m_pChildren[i]; }
};

class NiAccumulator {
public:
    virtual void v00();
    virtual void v01();
    virtual const NiRTTI* GetRTTI() const;
    uint32_t m_uiRefCount;
};

class BSShaderAccumulator : public NiAccumulator {
public:
    const NiCamera* m_pkCamera;
    uint8_t pad18[0x548];
    int eRenderMode;
};

class NiCullingProcess {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual void Process(NiCamera* apCamera, NiAVObject* apScene, void* apVisibleSet);
    void SetCustomCullPlanes(const NiFrustumPlanes& akPlanes);
    uint8_t pad08[0xa4];
    NiFrustumPlanes m_kCustomCullPlanes;
    uint8_t pad114[0xb];
    bool m_bCustomCullPlanes;
};

class BSCullingProcess : public NiCullingProcess {
public:
    uint8_t pad120[0x70];
    NiAccumulator* spAccumulator;
};

template <class T, class A, unsigned int N>
class BSTObjectArena {
public:
    BSTObjectArena() : pHead(0), ppTail(&pHead), pLast(0), pFree(0), pBegin(0), pCur(0), uiCount(0) {}
    ~BSTObjectArena();
    void* pHead;
    void** ppTail;
    void* pLast;
    void* pFree;
    void* pBegin;
    void* pCur;
    uint32_t uiCount;
};

class BSCullingGroup {
public:
    struct CullerArenaAlloc;
    BSCullingGroup(bool abFadeNodeOnVisible)
        : p0(0), p1(0), p2(0), p3(0), p4(0), b0(false), b2(false) { bFadeNodeOnVisible = abFadeNodeOnVisible; }
    ~BSCullingGroup() { Cleanup(true, true); }
    void StartAdding(const NiCamera* apCamera);
    void SetClipPlanes(const NiFrustumPlanes& akPlanes);
    void Add(NiAVObject* apObj, const NiBound& akBound, unsigned int auiFlags);
    void Process(bool abFirst);
    void AccumulatePasses(BSShaderAccumulator* apAccumulator) const;
    void Cleanup(bool a, bool b);

    uint8_t pad00[0x60];
    BSTObjectArena<CullingJob::SubGroup, CullerArenaAlloc, 16> kSubGroups;
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kCullers0;
    void* p0;
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kCullers1;
    void* p1;
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kCullers2;
    void* p2;
    void* p3;
    void* p4;
    bool b0;
    bool bFadeNodeOnVisible;
    bool b2;
};

class BSShaderUtil {
public:
    static void AccumulateScene(NiCamera* apCamera, NiAVObject* apScene, BSCullingProcess& aCuller, bool abFadeNodeOnVisible);
};

// src: PC_PDB_2019 0x14281ade0
void BSShaderUtil::AccumulateScene(NiCamera* apCamera, NiAVObject* apScene, BSCullingProcess& aCuller, bool abFadeNodeOnVisible)
{
    if (apCamera && apScene) {
        BSCullingProcess* pCuller = &aCuller;
        if (pCuller && pCuller->GetRTTI() == &BSParabolicCullingProcess_ms_RTTI) {
            aCuller.Process(apCamera, apScene, 0);
        } else {
        BSCullingGroup kculler(abFadeNodeOnVisible);
        kculler.StartAdding(apCamera);
        NiAccumulator* pAcc = aCuller.spAccumulator;
        BSShaderAccumulator* pShaderAcc = 0;
        if (pAcc && pAcc->GetRTTI() == &BSShaderAccumulator_ms_RTTI)
            pShaderAcc = (BSShaderAccumulator*)pAcc;
        if (pShaderAcc && pShaderAcc->eRenderMode == 0xe) {
            NiFrustumPlanes ktempplanes;
            ktempplanes.Set(*apCamera);
            ktempplanes.m_akCullingPlanes[0] = ktempplanes.m_akCullingPlanes[1];
            aCuller.SetCustomCullPlanes(ktempplanes);
            aCuller.m_bCustomCullPlanes = true;
            kculler.SetClipPlanes(ktempplanes);
        }
        if (aCuller.m_bCustomCullPlanes)
            kculler.SetClipPlanes(aCuller.m_kCustomCullPlanes);
        NiNode* pNode = apScene->IsNode();
        if (pNode) {
            for (unsigned int i = 0; i < pNode->GetArrayCount(); i++) {
                NiAVObject* pChild = pNode->GetAt(i);
                if (pChild && !pChild->GetAppCulled())
                    kculler.Add(pChild, pChild->GetWorldBound(), 0);
            }
        } else {
            kculler.Add(apScene, apScene->GetWorldBound(), 0);
        }
        kculler.Process(false);
        if (pShaderAcc) {
            pShaderAcc->m_pkCamera = apCamera;
            kculler.AccumulatePasses(pShaderAcc);
        }
        kculler.Cleanup(true, true);
        }
    }
}
}   // namespace f4m_14281ade0

// @f4 0x142820e50
// BSShaderUtil::CombineSortedObjects   bsshaderutil.cpp:3472
namespace f4m_142820e60 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// The engine routes every heap allocation through its memory manager.
inline void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
inline void* operator new[](size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
inline void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }
inline void operator delete[](void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

int FormatTextBuffer(char* apBuffer, uint64_t auiSize, const char* apFormat, ...);
void ProcessForwardableRequest(void* apObject, void* apData);

template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    BSTArray(uint32_t auiSize, uint32_t auiReserve)
    {
        // Count cleared and the functor named here, as the array template's constructor does
        size = 0;
        uint32_t uiReserve = auiReserve > auiSize ? auiReserve : auiSize;
        BSTArrayAllocatorFunctor<TAllocator> functor(this);
        if (InitialReserve(functor, uiReserve, sizeof(T)) && auiSize)
            size = auiSize;
    }
    ~BSTArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(uint32_t auiSize, uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiSize, auiReserve) {}
};

namespace BSGraphics
{
    class Texture;

    // Stand-in: the renderer's vertex and index data of one shape.
    class TriShape
    {
    public:
        uint64_t VertexDesc;
    };

    // Stand-in: the renderer.
    class Renderer
    {
    public:
        TriShape* CreateTriShape(const BSScrapArray<TriShape*>& arShapes);
        void BSGraphics_Renderer_Lock();
        void BSGraphics_Renderer_Unlock();
    };

    extern Renderer gRenderer;
}

// Stand-in: NiObject with its virtual slots.
class NiObject : public NiRefObject
{
public:
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void Virtual11();
    virtual void Virtual12();
    virtual void Virtual13();
    virtual void Virtual14();
    virtual void Virtual15();
    virtual void Virtual16();
    virtual void Virtual17();
    virtual void Virtual18();
    virtual void Virtual19();
    virtual void Virtual20();
    virtual void Virtual21();
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
    virtual void Virtual25();
    virtual void Virtual26();
    virtual void Virtual27();
    virtual void Virtual28();
    virtual void Virtual29();
    virtual void Virtual30();
    virtual void Virtual31();
    virtual void Virtual32();
    virtual void Virtual33();
    virtual void Virtual34();
    virtual void Virtual35();
    virtual void Virtual36();
    virtual void Virtual37();
    virtual void Virtual38();
    virtual void Virtual39();

protected:
    NiObject();
};

// Stand-in: a texture and its renderer texture.
class NiTexture : public NiObject
{
public:
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    BSGraphics::Texture* pRendererTexture;   // 0x38
};

// Stand-in: the texture set interface.
class BSTextureSet : public NiObject
{
public:
    virtual const BSFixedString* GetTextureFilenameFS(unsigned int aeType);   // slot 40
    virtual void Virtual41();
    virtual void Virtual42();
    virtual void Virtual43();
    virtual void SetTextureFilename(unsigned int aeType, const char* apName);   // slot 44
};

// Stand-in: the shader texture set (0x60 bytes).
class BSShaderTextureSet : public BSTextureSet
{
public:
    BSShaderTextureSet() {}

    BSFixedString Textures[10];   // 0x10
};

class BSLightingShaderMaterialEnvmap;

// Stand-in: the lighting material base (0xc0 bytes).
class BSLightingShaderMaterialBase
{
public:
    BSLightingShaderMaterialBase();
    virtual ~BSLightingShaderMaterialBase();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual BSLightingShaderMaterialEnvmap* GetEnvmapMaterial();   // slot 9

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    NiPointer<NiTexture> spDiffuseTexture;       // 0x48
    NiPointer<NiTexture> spNormalTexture;        // 0x50
    NiPointer<NiTexture> spRimSoftLightTexture;  // 0x58
    NiPointer<NiTexture> spSmoothSpecTexture;    // 0x60
    NiPointer<NiTexture> spLookupTexture;        // 0x68
    NiPointer<NiTexture> spWrinkleTexture;       // 0x70
    NiPointer<BSTextureSet> spTextureSet;        // 0x78
    uint64_t unk80;
    uint32_t uiParam88;
    uint32_t uiParam8c;
    uint32_t unk90;
    float fParam94;
    float fParam98;
    float fParam9c;
    float fParamA0;
    float fParamA4;
    float fParamA8;
    uint32_t uiParamAc;
    uint32_t unkb0;
    uint32_t uiParamB4;
    uint32_t uiParamB8;
    uint32_t unkbc;
};

class BSLightingShaderMaterial : public BSLightingShaderMaterialBase
{
};

// Stand-in: the glow-map material (0xd0 bytes).
class BSLightingShaderMaterialGlowmap : public BSLightingShaderMaterialBase
{
public:
    BSLightingShaderMaterialGlowmap();
    virtual ~BSLightingShaderMaterialGlowmap();

    NiPointer<NiTexture> spGlowTexture;   // 0xc0
    uint64_t unkc8;
};

// Stand-in: the environment-map material (0xe0 bytes).
class BSLightingShaderMaterialEnvmap : public BSLightingShaderMaterialBase
{
public:
    BSLightingShaderMaterialEnvmap();
    virtual ~BSLightingShaderMaterialEnvmap();

    NiPointer<NiTexture> spEnvTexture;       // 0xc0
    NiPointer<NiTexture> spEnvMaskTexture;   // 0xc8
    float fEnvmapScale;                      // 0xd0
    uint32_t unkd4;
    uint64_t unkd8;
};

class BSShaderMaterial;
class NiColor;

// Stand-in: the shader property.
class BSShaderProperty : public NiObject
{
public:
    void SetFlag(unsigned int auiFlag, bool abValue);
    void SetMaterial(BSShaderMaterial* apMaterial, bool abUnique);

    virtual void Virtual40();
    virtual void Virtual41();
    virtual void Virtual42();
    virtual void Virtual43();
    virtual void Virtual44();
    virtual void Virtual45();
    virtual void Virtual46();
    virtual void Virtual47();
    virtual void Virtual48();
    virtual void Virtual49();
    virtual void Virtual50();
    virtual void Virtual51();
    virtual void Virtual52();
    virtual void Virtual53();
    virtual unsigned int GetType() const;   // slot 54

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t Flags;                                  // 0x30
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    BSLightingShaderMaterialBase* pMaterial;         // 0x58
};

// Stand-in: the lighting shader property (0xe8 bytes).
class BSLightingShaderProperty : public BSShaderProperty
{
public:
    BSLightingShaderProperty();

    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    NiColor* pEmitColor;       // 0xb8
    uint64_t unkc0;
    float fEmitColorScale;     // 0xc8
    uint32_t unkcc;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
};

// Stand-in: the alpha property.
class NiAlphaProperty : public NiObject
{
public:
    bool GetAlphaTesting() const { return ((m_usFlags >> 9) & 1) != 0; }

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    unsigned short m_usFlags;         // 0x28
    unsigned char m_ucAlphaTestRef;   // 0x2a
};

// Stand-in: a bounding sphere.
class NiBound
{
public:
    // The copy goes through the centre-and-radius setter (radius read by value first)
    NiBound& operator=(const NiBound& arBound)
    {
        SetCenterAndRadius(arBound.m_kCenter, arBound.m_fRadius);
        return *this;
    }

    void SetCenterAndRadius(const NiPoint3& arCenter, float afRadius)
    {
        m_kCenter = arCenter;
        m_fRadius = afRadius;
    }

    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiNode;

// Stand-in: the scene-graph object (0x120 bytes).
class NiAVObject : public NiObject
{
public:
    virtual void Virtual40();
    virtual void Virtual41();
    virtual void Virtual42();
    virtual void Virtual43();
    virtual void Virtual44();
    virtual void SetAppCulled(bool abAppCulled);   // slot 45
    virtual void Virtual46();
    virtual void Virtual47();
    virtual void Virtual48();
    virtual void Virtual49();
    virtual void Virtual50();
    virtual void UpdateBound();   // slot 51

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    NiNode* m_pkParent;            // 0x28
    NiTransform m_kLocal;          // 0x30
    NiTransform m_kWorld;          // 0x70
    NiTransform m_kPreviousWorld;  // 0xb0
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
};

// Stand-in: NiNode's child management slots.
class NiNode : public NiAVObject
{
public:
    virtual void Virtual52();
    virtual void Virtual53();
    virtual void Virtual54();
    virtual void Virtual55();
    virtual void Virtual56();
    virtual void Virtual57();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // slot 58
    virtual void Virtual59();
    virtual void Virtual60();
    virtual void DetachChild(NiAVObject* apChild);   // slot 61
};

// Stand-in: the geometry members used here.
class BSGeometry : public NiAVObject
{
public:
    NiBound kModelBound;                           // 0x120
    NiPointer<NiAlphaProperty> spAlphaProperty;    // 0x130
    NiPointer<BSShaderProperty> spShaderProperty;  // 0x138
    uint64_t unk140;
    BSGraphics::TriShape* pRendererData;           // 0x148
    uint64_t unk150;
    uint64_t VertexDesc;                           // 0x158
};

class BSTriShape : public BSGeometry
{
public:
    unsigned int TriangleCount;     // 0x160
    unsigned short VertexCount;     // 0x164
    uint64_t unk168;
};

// Stand-in: the update parameters.
struct NiUpdateData
{
    NiUpdateData() : fTime(0.0f), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}

    float fTime;
    void* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

// Stand-in: a colour.
class NiColor
{
public:
    NiColor() {}
    // Member-wise assignment and a copy-then-scale product decide the colour registers
    NiColor& operator=(const NiColor& arColor) { r = arColor.r; g = arColor.g; b = arColor.b; return *this; }
    NiColor(float afR, float afG, float afB) : r(afR), g(afG), b(afB) {}
    NiColor operator*(float afScale) const
    {
        NiColor kResult = *this;
        kResult.r *= afScale;
        kResult.g *= afScale;
        kResult.b *= afScale;
        return kResult;
    }

    float r;
    float g;
    float b;
};

// Stand-in: an RGBA colour.
class NiColorA
{
public:
    NiColorA() {}
    NiColorA(const NiColor& arColor, float afA) : r(arColor.r), g(arColor.g), b(arColor.b), a(afA) {}
    NiColorA& operator=(const NiColorA& arColor) { r = arColor.r; g = arColor.g; b = arColor.b; a = arColor.a; return *this; }

    float r;
    float g;
    float b;
    float a;
};

// Stand-in: the per-shape input of a combined shape (0x5c bytes).
struct CombinedGeomData
{
    uint32_t uiParam00;
    uint32_t uiParam04;
    uint32_t uiParam08;
    uint32_t uiParam0c;
    NiColorA EmitColor;
    float fParam20;
    float fParam24;
    float fParam28;
    uint32_t unk2c;
    float fEnvParam30;
    float fEnvParam34;
    float fEnvParam38;
    uint32_t uiEnvParam3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t uiParam54;
    float fEnvmapScale;
};

// Stand-in: the per-shape data the combined shape keeps (0xf0 bytes).
struct CombinedSubGeomData
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8, unkc0, unkc8;
    NiBound kBound;      // 0xd0
    NiNode* pParent;     // 0xe0
    uint64_t unke8;
};

class BSCombinedTriShape : public BSTriShape
{
public:
    // Stand-in: the texture arrays of the combined shape (5 entries).
    struct TextureArrayInfo
    {
        struct Entry
        {
            Entry() : pBuffer(0), uiCount(0) {}
            ~Entry()
            {
                if (pBuffer)
                {
                    delete[] pBuffer;
                    pBuffer = 0;
                }
            }

            char* pBuffer;
            unsigned int uiCount;
            char* pNames;
            uint64_t unk18;
            uint64_t unk20;
        };

        void Initialize(unsigned int auiCount);

        Entry Entries[5];
    };

    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0x10, true); }
    static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, true); }

    BSCombinedTriShape(void* apTriShape, uint64_t auiVertexDesc, unsigned int auiNumVertices, unsigned int auiNumTriangles,
                       unsigned int auiNumSubGeoms, unsigned int auiDataStride, void* apData, BSGraphics::Texture** appEnvMapTextures);

    void SetTextureFileName(unsigned int auiSlot, unsigned int auiIndex, const BSFixedString& arName);
    void SetSubGeomLocalTransform(const NiTransform& arTransform, unsigned int auiIndex);
    void SetupCombinedData();
    void UpdateMaterialData(TextureArrayInfo& arInfo);
    void CheckModelBounds();

    uint64_t unk170, unk178, unk180, unk188, unk190;
    NiPointer<NiTexture> spDiffuseArray;      // 0x198
    NiPointer<NiTexture> spNormalArray;       // 0x1a0
    NiPointer<NiTexture> spSmoothSpecArray;   // 0x1a8
    NiPointer<NiTexture> spGlowArray;         // 0x1b0
    NiPointer<NiTexture> spLookupArray;       // 0x1b8
    CombinedSubGeomData* pSubGeomData;        // 0x1c0
    uint64_t unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210;
};

class lambda_b27fa9bdf2ab79b38a35d3cda3a059c4
{
public:
    void operator()(unsigned int auiSlot) const;

    BSCombinedTriShape::TextureArrayInfo& texarrayInfos;
    BSGraphics::Texture* (&aptextures)[5];
    unsigned int auiCount;
};

class lambda_2eb45f00d0c980f09e44b0a06e615034
{
public:
    void lambda_2eb45f00_op_call(unsigned int auiSlot) const;

    BSTextureSet* pTextureSet;
    BSCombinedTriShape::TextureArrayInfo& texarrayInfos;
    unsigned int (&uiShaderpropertyTexType)[5];
    BSGraphics::Texture* (&aptextures)[5];
    unsigned int uiIndex;
};

namespace BSResource
{
    class ModelEntryDBBase;
    class TextureEntryDBBase;

    class lambda_096f9708f2372f950351b726afc2777c
    {
    public:
        ModelEntryDBBase* pDB;
    };

    class lambda_8c53fafb9c5ce9214ccdb7c04be0709e
    {
    public:
        TextureEntryDBBase* pDB;
    };

    // Stand-in: the model database's bucket queue.
    class ModelEntryBucketQueue
    {
    public:
        void BSResource_EntryBucketQueue_Process(lambda_096f9708f2372f950351b726afc2777c& arFunctor);
    };

    // Stand-in: the texture database's bucket queue.
    class TextureEntryBucketQueue
    {
    public:
        void BSResource_EntryBucketQueue_Process_2(lambda_8c53fafb9c5ce9214ccdb7c04be0709e& arFunctor);
    };

    // Stand-in: the model database body.
    class ModelEntryDBBase
    {
    public:
        // The database's inline queue processing
        void ProcessQueue()
        {
            lambda_096f9708f2372f950351b726afc2777c kFunctor = { this };
            for (unsigned int i = 0; i < 512; ++i)
                kQueue.BSResource_EntryBucketQueue_Process(kFunctor);
        }

        uint64_t unk00[0x110c0];
        ModelEntryBucketQueue kQueue;   // 0x88600
    };

    // Stand-in: the texture database body.
    class TextureEntryDBBase
    {
    public:
        // The database's inline queue processing
        void ProcessQueue()
        {
            lambda_8c53fafb9c5ce9214ccdb7c04be0709e kFunctor = { this };
            for (unsigned int i = 0; i < 64; ++i)
                kQueue.BSResource_EntryBucketQueue_Process_2(kFunctor);
        }

        uint64_t unk00[0x44c0];
        TextureEntryBucketQueue kQueue;   // 0x22600
    };

    class ModelEntryDB
    {
    public:
        uint64_t unk00[0x20];
        ModelEntryDBBase kBase;   // 0x100
    };

    class TextureEntryDB
    {
    public:
        uint64_t unk00[0x20];
        TextureEntryDBBase kBase;   // 0x100
    };
}

extern BSResource::ModelEntryDB* DAT_1458cd0a0;
extern BSResource::TextureEntryDB* DAT_1458d0800;

class BSShaderUtil
{
public:
    static void CombineSortedObjects(NiNode* apParent, BSTriShape** apGeoms, unsigned int auiCount, bool aDetachGeometries);
};

// src: PC_PDB_2019 0x142820e60
void BSShaderUtil::CombineSortedObjects(NiNode* apParent, BSTriShape** apGeoms, unsigned int auiCount, bool aDetachGeometries)
{
    CombinedGeomData* pGeomData = new CombinedGeomData[auiCount];
    BSScrapArray<BSGraphics::TriShape*> ptrishapes(auiCount, auiCount);
    BSCombinedTriShape::TextureArrayInfo texarrayInfos;
    texarrayInfos.Initialize(auiCount);

    unsigned int uiNumVertices = 0;
    bool bTwoSided = false;
    bool bAlphaTest = false;
    bool bEnvMap = false;
    unsigned int uiNumTriangles = 0;
    unsigned int uiNumCombined = 0;
    unsigned int uiNumLighting = 0;
    bool bDecal = false;
    bool bGlowMap = false;
    bool bGrayscale = false;
    unsigned int uiShaderpropertyTexType[5] = { 0, 1, 7, 2, 3 };

    for (unsigned int i = 0; i < auiCount; ++i)
    {
        // The comparison added as a count gives the branch-free form
        uiNumLighting += apGeoms[i]->spShaderProperty->GetType() == 8;
    }

    BSGraphics::Texture* EnvMapTextures[512];
    for (unsigned int i = 0; i < auiCount; ++i)
    {
        BSTriShape* pGeom = apGeoms[i];
        BSShaderProperty* pProperty = pGeom->spShaderProperty;
        if (pProperty->GetType() != 8)
            continue;

        // Each flag test written as a greater-than-zero comparison
        uint64_t uiFlags = pProperty->Flags;
        bDecal |= (uiFlags & 0x4000000) > 0;
        bTwoSided |= (uiFlags & 0x1000000000) > 0;
        bGlowMap |= (uiFlags & 0x4000000000) > 0;
        bEnvMap |= (uiFlags & 0x80) > 0;
        bGrayscale |= (uiFlags & 0x10) > 0;

        ptrishapes[uiNumCombined] = pGeom->pRendererData;
        uiNumVertices += pGeom->VertexCount;
        NiAlphaProperty* pAlpha = pGeom->spAlphaProperty;
        uiNumTriangles += pGeom->TriangleCount;

        BSLightingShaderProperty* pLighting = static_cast<BSLightingShaderProperty*>(pProperty);
        BSLightingShaderMaterialBase* pMaterial = pProperty->pMaterial;
        // Each store indexes the buffer itself (no reference local), keeping the buffer in a saved register
        pGeomData[uiNumCombined].uiParam00 = pMaterial->uiParam88;
        pGeomData[uiNumCombined].uiParam04 = pMaterial->uiParam8c;
        pGeomData[uiNumCombined].uiParam08 = pMaterial->uiParamB4;
        pGeomData[uiNumCombined].uiParam0c = pMaterial->uiParamAc;
        pGeomData[uiNumCombined].EmitColor = NiColorA(*pLighting->pEmitColor * pLighting->fEmitColorScale, 0.0f);
        pGeomData[uiNumCombined].uiParam54 = pMaterial->uiParamB8;
        pGeomData[uiNumCombined].fParam20 = pMaterial->fParam94;
        pGeomData[uiNumCombined].fParam24 = pMaterial->fParam98;
        pGeomData[uiNumCombined].fParam28 = pMaterial->fParam9c;
        pGeomData[uiNumCombined].fParam28 = pMaterial->fParamA8;

        if (bEnvMap)
        {
            BSLightingShaderMaterialEnvmap* pEnvmap = pMaterial->GetEnvmapMaterial();
            pGeomData[uiNumCombined].fEnvmapScale = pEnvmap ? pEnvmap->fEnvmapScale : 0.0f;
            pGeomData[uiNumCombined].fEnvParam30 = pEnvmap ? pEnvmap->fParamA0 : 0.0f;
            pGeomData[uiNumCombined].fEnvParam34 = pEnvmap ? pEnvmap->fParamA4 : 0.0f;
            pGeomData[uiNumCombined].fEnvParam38 = pEnvmap ? pEnvmap->fParamA8 : 0.0f;
            pGeomData[uiNumCombined].uiEnvParam3c = 0;
            EnvMapTextures[i] = pEnvmap && pEnvmap->spEnvTexture ? pEnvmap->spEnvTexture->pRendererTexture : 0;
        }
        else
        {
            pGeomData[uiNumCombined].fEnvmapScale = 0.0f;
            pGeomData[uiNumCombined].fEnvParam30 = -1.0f;
            pGeomData[uiNumCombined].fEnvParam34 = 1.0f;
            pGeomData[uiNumCombined].fEnvParam38 = 0.0f;
            pGeomData[uiNumCombined].uiEnvParam3c = 0;
            EnvMapTextures[i] = 0;
        }

        if (pAlpha && pAlpha->GetAlphaTesting())
        {
            bAlphaTest = true;
            float fRef = pAlpha->m_ucAlphaTestRef * (1.0f / 255.0f) + 0.00392152928f;
            pGeomData[uiNumCombined].EmitColor.a = fRef;
            if (pAlpha->m_ucAlphaTestRef == 4)
                pGeomData[uiNumCombined].EmitColor.a = fRef + 1.0f / 255.0f;
        }

        if (uiNumLighting > 1)
        {
            NiTexture* pniTexA[5];
            pniTexA[0] = pMaterial->spDiffuseTexture;
            pniTexA[1] = pMaterial->spNormalTexture;
            pniTexA[2] = pMaterial->spSmoothSpecTexture;
            pniTexA[3] = bGlowMap ? static_cast<NiTexture*>(static_cast<BSLightingShaderMaterialGlowmap*>(pMaterial)->spGlowTexture) : 0;
            pniTexA[4] = bGrayscale ? static_cast<NiTexture*>(pMaterial->spLookupTexture) : 0;
            BSGraphics::Texture* aptextures[5];
            aptextures[0] = pniTexA[0]->pRendererTexture;
            aptextures[1] = pniTexA[1]->pRendererTexture;
            aptextures[2] = pniTexA[2]->pRendererTexture;
            aptextures[3] = bGlowMap ? pniTexA[3]->pRendererTexture : 0;
            aptextures[4] = bGrayscale ? pniTexA[4]->pRendererTexture : 0;

            if (uiNumCombined == 0)
            {
                lambda_b27fa9bdf2ab79b38a35d3cda3a059c4 addToLoadDescs = { texarrayInfos, aptextures, auiCount };
                addToLoadDescs(0);
                addToLoadDescs(1);
                addToLoadDescs(2);
                if (aptextures[3])
                    addToLoadDescs(3);
                if (aptextures[4])
                    addToLoadDescs(4);
            }

            lambda_2eb45f00d0c980f09e44b0a06e615034 initLoadDesc = { pMaterial->spTextureSet, texarrayInfos, uiShaderpropertyTexType, aptextures, uiNumCombined };
            initLoadDesc.lambda_2eb45f00_op_call(0);
            initLoadDesc.lambda_2eb45f00_op_call(1);
            initLoadDesc.lambda_2eb45f00_op_call(2);
            if (aptextures[3])
                initLoadDesc.lambda_2eb45f00_op_call(3);
            if (aptextures[4])
                initLoadDesc.lambda_2eb45f00_op_call(4);
        }
        ++uiNumCombined;
    }

    if (uiNumCombined == 1)
    {
        delete[] pGeomData;
    }
    else if (uiNumCombined > 1)
    {
        BSGraphics::TriShape* pTriShape = BSGraphics::gRenderer.CreateTriShape(ptrishapes);
        BSCombinedTriShape* pCombined = new BSCombinedTriShape(pTriShape, pTriShape->VertexDesc, uiNumVertices, uiNumTriangles, uiNumCombined, sizeof(CombinedGeomData), pGeomData, EnvMapTextures);
        delete[] pGeomData;

        BSLightingShaderProperty* pProperty = new BSLightingShaderProperty;
        pProperty->SetFlag(0x25, (pTriShape->VertexDesc & 0x802000000000000) != 0);
        pProperty->SetFlag(0x1a, bDecal);
        pProperty->SetFlag(0x24, bTwoSided);
        pProperty->SetFlag(0x26, bGlowMap);
        pProperty->SetFlag(0x39, bAlphaTest);
        pProperty->SetFlag(9, !bDecal);
        pProperty->SetFlag(7, bEnvMap);
        pProperty->SetFlag(4, bGrayscale);

        for (unsigned int i = 0; i < auiCount; ++i)
        {
            BSShaderProperty* pGeomProperty = apGeoms[i]->spShaderProperty;
            if (pGeomProperty->GetType() == 8)
            {
                BSTextureSet* pTextureSet = pGeomProperty->pMaterial->spTextureSet;
                for (unsigned int t = 0; t < 5; ++t)
                    pCombined->SetTextureFileName(t, i, *pTextureSet->GetTextureFilenameFS(uiShaderpropertyTexType[t]));
            }
            BSTriShape* pGeom = apGeoms[i];
            if (pCombined)
            {
                pCombined->SetSubGeomLocalTransform(pGeom->m_kLocal, i);
                pCombined->pSubGeomData[i].kBound.SetCenterAndRadius(pGeom->kModelBound.m_kCenter, pGeom->kModelBound.m_fRadius);
                pCombined->pSubGeomData[i].pParent = pGeom->m_pkParent;
            }
            if (aDetachGeometries)
            {
                pGeom->m_pkParent->DetachChild(pGeom);
                apGeoms[i] = 0;
            }
            else
            {
                pGeom->SetAppCulled(true);
            }
        }

        BSGraphics::gRenderer.BSGraphics_Renderer_Lock();
        pCombined->SetupCombinedData();
        BSGraphics::gRenderer.BSGraphics_Renderer_Unlock();
        pCombined->UpdateBound();

        BSLightingShaderMaterial newlmat;
        BSLightingShaderMaterialGlowmap newgmat;
        BSLightingShaderMaterialEnvmap newemat;
        BSLightingShaderMaterialBase* pMaterial = &newlmat;

        BSShaderTextureSet* pTextureSet = new BSShaderTextureSet;
        pCombined->UpdateMaterialData(texarrayInfos);
        for (unsigned int i = 0; i < 5; ++i)
        {
            delete[] texarrayInfos.Entries[i].pNames;
            texarrayInfos.Entries[i].pNames = 0;
        }

        char buf[256];
        NiTexture* pDiffuse = pCombined->spDiffuseArray;
        FormatTextBuffer(buf, sizeof(buf), "TextureArray%p", pDiffuse);
        pTextureSet->SetTextureFilename(0, buf);
        NiTexture* pNormal = pCombined->spNormalArray;
        FormatTextBuffer(buf, sizeof(buf), "TextureArray%p", pNormal);
        pTextureSet->SetTextureFilename(1, buf);
        NiTexture* pSmoothSpec = pCombined->spSmoothSpecArray;
        FormatTextBuffer(buf, sizeof(buf), "TextureArray%p", pSmoothSpec);
        pTextureSet->SetTextureFilename(7, buf);
        if (bGlowMap)
        {
            NiTexture* pGlow = pCombined->spGlowArray;
            FormatTextBuffer(buf, sizeof(buf), "TextureArray%p", pGlow);
            pTextureSet->SetTextureFilename(2, buf);
            newgmat.spGlowTexture = pGlow;
            pMaterial = &newgmat;
        }
        if (bGrayscale)
        {
            NiTexture* pLookup = pCombined->spLookupArray;
            FormatTextBuffer(buf, sizeof(buf), "TextureArray%p", pLookup);
            pTextureSet->SetTextureFilename(3, buf);
            pMaterial->spLookupTexture = pLookup;
        }
        pMaterial->spDiffuseTexture = pDiffuse;
        pMaterial->spNormalTexture = pNormal;
        pMaterial->spSmoothSpecTexture = pSmoothSpec;
        pMaterial->spTextureSet = pTextureSet;
        pProperty->SetMaterial(reinterpret_cast<BSShaderMaterial*>(pMaterial), false);
        pCombined->spShaderProperty = pProperty;
        pCombined->CheckModelBounds();
        apParent->AttachChild(pCombined, true);
        NiUpdateData ud;
        ProcessForwardableRequest(pCombined, &ud);

        DAT_1458cd0a0->kBase.ProcessQueue();
        DAT_1458d0800->kBase.ProcessQueue();
    }
}
}   // namespace f4m_142820e60

// @f4 0x142821d10
// BSShaderUtil::CombineObjectsTint   bsshaderutil.cpp:3936
namespace f4m_142821d20 {
class BSGeometry;
class BSShaderUtil;
class BSTriShape;
struct CanMergeStruct;
namespace BSCRC32 { void GenerateCRC(unsigned int &, void const *__restrict, unsigned int, unsigned int); }
namespace BSCRC32 { void GenerateCRC(unsigned int &, unsigned int, unsigned int); }
namespace BSGraphics { void FillCanMergeStruct(CanMergeStruct &, BSTriShape const &); }
void BSShaderUtil_CombineObjectsTint(uint8_t **apGeoms, uint32_t auiCount, bool abUndo);
class BSShaderUtil {
public:
    static void UndoTintGeometry(BSGeometry *);
};

struct NiColorA { float r, g, b, a; };

extern uint8_t DAT_1436cdad4;
extern NiColorA NiColorA_WHITE;
extern NiColorA NiColorA_RED;
extern NiColorA NiColorA_GREEN;
extern NiColorA NiColorA_BLUE;
extern NiColorA NiColorA_YELLOW;
extern NiColorA NiColorA_PURPLE;
extern NiColorA NiColorA_CYAN;

struct Entry { uint32_t key; uint32_t value; Entry *next; };
struct NoOp { };

void BSShaderUtil_TintGeometry(uint8_t *, const NiColorA &, bool);

void *ScatterAlloc(size_t);
void ScatterFree(void *);

struct BucketMap;
void BSTScatterTableBase_Rehash(BucketMap *m);
struct BucketMap {
    uint32_t pad08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry *pSentinel;
    uint64_t pad18;
    Entry *pTable;
};

static Entry *GetFreeEntry(BucketMap *m)
{
    if (m->uiFree == 0) return 0;
    for (;;) {
        m->uiLastFree = (m->uiLastFree + 1) & (m->uiCapacity - 1);
        Entry *e = &m->pTable[m->uiLastFree];
        if (!e->next) return e;
    }
}

bool BSTScatterTableKernel_SetAt(BucketMap *m, Entry *table, uint32_t hash, const uint32_t &key, const uint32_t &value, NoOp &op)
{
    __try {
    if (!table) return false;
    Entry *e = &table[hash & (m->uiCapacity - 1)];
    if (!e->next) {
        if (m->uiFree == 0) return false;
        --m->uiFree;
        e->key = key;
        e->value = value;
        e->next = m->pSentinel;
        return true;
    }
    Entry *p = e;
    do {
        if (p->key == key) { p->value = value; return true; }
        p = p->next;
    } while (p != m->pSentinel);
    Entry *f = GetFreeEntry(m);
    if (!f) return false;
    --m->uiFree;
    f->key = key;
    f->value = value;
    f->next = e->next;
    e->next = f;
    return true;
    } __finally { }
}

void BSTScatterTableBase_Rehash(BucketMap *m)
{
    __try {
    uint32_t oldCap = m->uiCapacity;
    Entry *oldTable = m->pTable;
    uint32_t newCap = oldCap ? oldCap * 2 : 8;
    Entry *t = (Entry *)ScatterAlloc(newCap * sizeof(Entry));
    for (uint32_t i = 0; i < newCap; i++) t[i].next = 0;
    m->pTable = t;
    m->uiCapacity = newCap;
    m->uiFree = newCap;
    m->uiLastFree = 0;
    if (oldTable) {
        for (uint32_t i = 0; i < oldCap; i++) {
            if (oldTable[i].next) {
                uint32_t h;
                NoOp op;
                BSCRC32::GenerateCRC(h, oldTable[i].key, 0);
                BSTScatterTableKernel_SetAt(m, m->pTable, h, oldTable[i].key, oldTable[i].value, op);
            }
        }
        ScatterFree(oldTable);
    }
    } __finally { }
}

void BSTScatterTableBase_dtor(BucketMap *m)
{
    if (m->pTable) {
        __try { ScatterFree(m->pTable); } __finally { }
        m->pTable = 0;
        m->uiCapacity = 0;
        m->uiFree = 0;
    }
}

struct BSTHashMap {
    uint64_t pad00;
    BucketMap kTable;
    BSTHashMap() { kTable.uiCapacity = 0; kTable.uiFree = 0; kTable.uiLastFree = 0; kTable.pSentinel = (Entry *)&DAT_1436cdad4; kTable.pTable = 0; }
    ~BSTHashMap() { BSTScatterTableBase_dtor(&kTable); }

    static uint32_t CalcHash(const uint32_t &key) { uint32_t h; BSCRC32::GenerateCRC(h, key, 0); return h; }
    Entry *Find(const uint32_t &key) const {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        Entry *result = 0;
        if (kTable.pTable) {
            Entry *e = &kTable.pTable[hash & (kTable.uiCapacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != kTable.pSentinel);
            }
        }
        return result;
    }
    bool GetAt(const uint32_t &key, uint32_t &value) const {
        Entry *e = Find(key);
        bool found = e != 0;
        if (found) { value = e->value; }
        return found;
    }
    void SetAt(const uint32_t &key, const uint32_t &value) {
        uint32_t hash = CalcHash(key);
        NoOp op;
        while (!BSTScatterTableKernel_SetAt(&kTable, kTable.pTable, hash, key, value, op)) {
            BSTScatterTableBase_Rehash(&kTable);
        }
    }
};

class BSShaderProperty {
public:
    virtual void f00(); virtual void f01(); virtual void f02(); virtual void f03(); virtual void f04(); virtual void f05(); virtual void f06(); virtual void f07();
    virtual void f08(); virtual void f09(); virtual void f0a(); virtual void f0b(); virtual void f0c(); virtual void f0d(); virtual void f0e(); virtual void f0f();
    virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17();
    virtual void f18(); virtual void f19(); virtual void f1a(); virtual void f1b(); virtual void f1c(); virtual void f1d(); virtual void f1e(); virtual void f1f();
    virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual void f24(); virtual void f25(); virtual void f26(); virtual void f27();
    virtual void f28(); virtual void f29(); virtual void f2a(); virtual void f2b(); virtual void f2c(); virtual void f2d(); virtual void f2e(); virtual void f2f();
    virtual void f30(); virtual void f31(); virtual void f32(); virtual void f33(); virtual void f34(); virtual void f35();
    virtual int GetType();
};

void BSShaderUtil_CombineObjectsTint(uint8_t **apGeoms, uint32_t auiCount, bool abUndo)
{
    uint32_t uicrc;
    uint32_t uinumBuckets = 1;
    BSTHashMap bucketmap;
    NiColorA TintColors[19] = {
        NiColorA_WHITE, NiColorA_RED, NiColorA_GREEN, NiColorA_BLUE,
        NiColorA_YELLOW, NiColorA_PURPLE, NiColorA_CYAN,
        {0.5f, 0.0f, 0.0f, 1.0f},
        {0.0f, 0.5f, 0.0f, 1.0f},
        {0.0f, 0.0f, 0.5f, 1.0f},
        {0.5f, 0.5f, 0.0f, 1.0f},
        {0.0f, 0.5f, 0.5f, 1.0f},
        {0.5f, 0.0f, 0.5f, 1.0f},
        {1.0f, 0.5f, 0.0f, 1.0f},
        {1.0f, 0.0f, 0.5f, 1.0f},
        {0.5f, 1.0f, 0.0f, 1.0f},
        {0.0f, 1.0f, 0.5f, 1.0f},
        {0.5f, 0.0f, 1.0f, 1.0f},
        {0.0f, 0.5f, 1.0f, 1.0f},
    };
    auto ApplyTint = [&](uint8_t *pG, const NiColorA &kColor) {
        if (abUndo)
            BSShaderUtil::UndoTintGeometry((BSGeometry *)(pG));
        else
            BSShaderUtil_TintGeometry(pG, kColor, true);
    };
    for (uint32_t i = 0; i < auiCount; i++) {
        uint8_t *pGeom = apGeoms[i];
        if (pGeom && (*(BSShaderProperty **)(pGeom + 0x138))->GetType() == 8) {
            uint8_t cm[80];
            BSGraphics::FillCanMergeStruct(*(CanMergeStruct *)(cm), *(BSTriShape const *)(pGeom));
            
            BSCRC32::GenerateCRC(uicrc, (void const *__restrict)(cm), 0x50, 0);
            uint32_t uiBucket;
            if (!bucketmap.GetAt(uicrc, uiBucket)) {
                bucketmap.SetAt(uicrc, uinumBuckets);
                uiBucket = uinumBuckets++;
            }
            ApplyTint(pGeom, TintColors[uiBucket]);
        } else {
            ApplyTint(pGeom, TintColors[0]);
        }
    }
    
}
}   // namespace f4m_142821d20

// @f4 0x142822020
// BSShaderUtil::TintGeometry   bsshaderutil.cpp:3845
namespace f4m_142822030 {
struct NiColor {
  float r, g, b;
};
class NiColorA {
public:
  float r, g, b, a;
  NiColor rgb() const {
    NiColor result = {r, g, b};
    return result;
  }
};
class BSFixedString {
public:
  const char *data;
  BSFixedString(const char *);
  BSFixedString &operator=(BSFixedString &&);
  ~BSFixedString();
};
class RefObject;
class BSShaderProperty;
struct ObjectMethods {
  void *destructor;
  void (*deleteThis)(RefObject *);
  const void *(*getRTTI)(RefObject *);
  void *objectMethods[54];
  RefObject *(*getTexture)(BSShaderProperty *);
};
class RefObject {
public:
  ObjectMethods *methods;
  long refCount;
  void inc() { _InterlockedIncrement(&refCount); }
  void dec() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (count == 0)
      methods->deleteThis(this);
  }
};
template <class T> struct NiPointer {
  T *ptr;
  NiPointer &operator=(const NiPointer &other) {
    T *old = ptr;
    T *value = other.ptr;
    if (old != value) {
      if (value)
        value->inc();
      ptr = value;
      if (old)
        old->dec();
    }
    return *this;
  }
  NiPointer &operator=(T *value) {
    if (ptr != value) {
      T *old = ptr;
      if (value)
        value->inc();
      ptr = value;
      if (old)
        old->dec();
    }
    return *this;
  }
};
struct BSShaderMaterial {
  virtual ~BSShaderMaterial();
  char materialState[0x28];
  unsigned uiUniqueCode;
};
struct BSLightingShaderMaterialBase : BSShaderMaterial {
  char textureState[0x48 - 0x38];
  NiPointer<RefObject> spDiffuseTexture, spNormalTexture;
  void *otherMap;
  NiPointer<RefObject> spSmoothnessSpecMaskTexture;
};
class BSShaderProperty : public RefObject {
public:
  char propertyState[0x58 - 0x10];
  BSLightingShaderMaterialBase *material;
  char shaderFlags[0x10];
};
class BSEffectShaderProperty : public BSShaderProperty {
public:
  char effectState[0x18];
  BSEffectShaderProperty();
};
class BSLightingShaderProperty : public BSShaderProperty {
public:
  char lightingState[0xb8 - 0x70];
  NiColor *pEmitColor;
  char lightingParameters[0xe8 - 0xc0];
  BSLightingShaderProperty();
};
class BSEffectShaderMaterial : public BSShaderMaterial {
public:
  char effectState[0x48 - 0x38];
  NiColorA kBaseColor;
  NiPointer<RefObject> spBaseTexture;
  char textureState[0x28];
  BSFixedString strTextureFilename;
  char parameters[0x28];
  BSEffectShaderMaterial();
  ~BSEffectShaderMaterial();
};
class BSGeometry {
public:
  char geometryState[0x138];
  NiPointer<BSShaderProperty> shader;
};
struct NiBinaryExtraData {
  const void *vtable;
  char namedObject[16];
  BSShaderProperty *m_pcBinaryData;
  unsigned m_uiSize;
  NiBinaryExtraData(BSShaderProperty *);
};
extern const char DAT_143095790[];
extern const char DAT_142e19808[], BSEffectShaderProperty_ms_RTTI[], BSLightingShaderProperty_ms_RTTI[];
extern BSFixedString DAT_146722d70;
extern NiPointer<RefObject> DAT_146541fa8, DAT_146541ff8;
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(void *, size_t, unsigned, bool);
extern void *op_new(size_t);
extern void NiExtraData_ctor(NiBinaryExtraData *);
extern NiBinaryExtraData *NiObjectNET_GetExtraData(BSGeometry *, const BSFixedString &);
extern bool NiObjectNET_AddExtraData(BSGeometry *, const BSFixedString &,
                          NiBinaryExtraData *);
extern void BSShaderProperty_SetFlag(BSShaderProperty *, unsigned, bool);
extern void BSShaderProperty_SetMaterial(BSShaderProperty *, BSShaderMaterial *, bool);
extern int BSsprintf(char *, size_t, const char *, ...);

__forceinline NiBinaryExtraData::NiBinaryExtraData(BSShaderProperty *property) {
  NiExtraData_ctor(this);
  m_uiSize = 0;
  m_pcBinaryData = property;
  vtable = DAT_142e19808;
}
static inline void *allocateObject(size_t size) {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
}
class BSShaderUtil {
public:
  static void TintGeometry(BSGeometry *apGeom, const NiColorA &arColor,
                           bool abKeepTexture);
};
// src: PC_PDB_2019 0x142822030
void BSShaderUtil::TintGeometry(BSGeometry *apGeom, const NiColorA &arColor,
                                bool abKeepTexture) {
  if (!apGeom)
    return;
  BSShaderProperty *shader = apGeom->shader.ptr;
  NiBinaryExtraData *extra = NiObjectNET_GetExtraData(apGeom, DAT_146722d70);
  if (!extra) {
    if (shader)
      shader->inc();
    extra = new (allocateObject(sizeof(NiBinaryExtraData)))
        NiBinaryExtraData(shader);
    NiObjectNET_AddExtraData(apGeom, DAT_146722d70, extra);
    BSShaderProperty *replacement;
    if (abKeepTexture && shader) {
      replacement = new (op_new(sizeof(BSEffectShaderProperty)))
          BSEffectShaderProperty;
      BSShaderProperty_SetFlag(replacement, 31, true);
      BSShaderProperty_SetFlag(replacement, 32, true);
      BSEffectShaderMaterial mat;
      mat.kBaseColor = arColor;
      mat.spBaseTexture = shader->methods->getTexture(shader);
      char buf[256];
      BSsprintf(buf, sizeof(buf), DAT_143095790, mat.spBaseTexture.ptr);
      mat.strTextureFilename = BSFixedString(buf);
      BSShaderProperty_SetMaterial(replacement, &mat, false);
    } else {
      replacement = new (allocateObject(sizeof(BSLightingShaderProperty)))
          BSLightingShaderProperty;
      if (!replacement->material->uiUniqueCode)
        BSShaderProperty_SetMaterial(replacement, replacement->material, true);
      BSLightingShaderMaterialBase *material = replacement->material;
      material->spDiffuseTexture = DAT_146541fa8;
      material->spNormalTexture = DAT_146541ff8;
      material->spSmoothnessSpecMaskTexture = DAT_146541ff8.ptr;
      *static_cast<BSLightingShaderProperty *>(replacement)->pEmitColor =
          arColor.rgb();
    }
    apGeom->shader = replacement;
  } else if (shader) {
    if (shader->methods->getRTTI(shader) == BSEffectShaderProperty_ms_RTTI) {
      BSShaderProperty *source = extra->m_pcBinaryData;
      BSEffectShaderMaterial mat;
      mat.kBaseColor = arColor;
      mat.spBaseTexture = source->methods->getTexture(source);
      char buf[256];
      BSsprintf(buf, sizeof(buf), DAT_143095790, mat.spBaseTexture.ptr);
      mat.strTextureFilename = BSFixedString(buf);
      BSShaderProperty_SetMaterial(shader, &mat, false);
    } else if (shader->methods->getRTTI(shader) == BSLightingShaderProperty_ms_RTTI)
      *static_cast<BSLightingShaderProperty *>(shader)->pEmitColor =
          arColor.rgb();
  }
}
}   // namespace f4m_142822030

// @f4 0x142822550
// BSShaderUtil::AddNoLightingPropertyRecurse   bsshaderutil.cpp:4073
namespace f4m_142822560 {
extern char DAT_1438cc980;   // cbuffer
extern int DAT_1438cce00;    // uiinitFence

void MemoryManager_UpdateInitState(void* manager, int* state);   // MemoryManager::UpdateInitState

class NiNode;
class BSGeometry;
class NiShadeProperty;

class BSEffectShaderProperty
{
public:
    BSEffectShaderProperty();
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};

class NiAVObject
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode* IsNode();               // 0x20
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BSGeometry* IsGeometry();       // 0x40
};

class BSGeometry : public NiAVObject
{
public:
    void AttachProperty(NiShadeProperty* apProperty);
    char pad[0x138 - 8];
    NiShadeProperty* shaderProperty;        // 0x138
};

class NiNode : public NiAVObject
{
public:
    char pad[0x128 - 8];
    NiAVObject** children;                  // 0x128
    uint16_t pad130;
    uint16_t childCount;                    // 0x132
};

class BSShaderUtil
{
public:
    static void AddNoLightingPropertyRecurse(NiAVObject* apObject);
};

// src: PC_PDB_2019 0x142822560
void BSShaderUtil::AddNoLightingPropertyRecurse(NiAVObject* apObject)
{
    BSGeometry* geometry = apObject->IsGeometry();
    if (geometry && !geometry->shaderProperty)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x88, 0, false);
        BSEffectShaderProperty* property = memory ? new (memory) BSEffectShaderProperty() : 0;
        geometry->AttachProperty((NiShadeProperty*)property);
    }
    NiNode* node = apObject->IsNode();
    if (node)
    {
        for (uint32_t i = 0; i < node->childCount; ++i)
        {
            NiAVObject* child = node->children[i];
            if (child)
                AddNoLightingPropertyRecurse(child);
        }
    }
}
}   // namespace f4m_142822560

// @f4 0x142c09150
// `dynamic atexit destructor for 'fDefaultFOV''
namespace f4m_142c09160 {
// src: PC_PDB_2019 0x142b4b7e0: fDefaultFOV. One definition, two functions: its dynamic initializer 0x142b4b7e0 and its atexit
// destructor 0x142c09160.
SettingT<INISettingCollection> fDefaultFOV("fDefaultFOV:Display", 80.0f);
}   // namespace f4m_142c09160
