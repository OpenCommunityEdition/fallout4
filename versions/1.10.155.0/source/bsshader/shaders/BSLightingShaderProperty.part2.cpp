#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x1427cc170
// BSLightingShaderProperty::CreateClone   bslightingshaderproperty.cpp:696
namespace f4m_1427cc180 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kLighting = 0x1c
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiCloningProcess;

class BSLightingShaderProperty : public NiObject
{
public:
    __declspec(nothrow) BSLightingShaderProperty();
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    void CopyMembers(BSLightingShaderProperty* clone, NiCloningProcess& arCloneData);

private:
    char shaderData[0xd8];
};

// src: PC_PDB_2019 0x1427cc180
NiObject* BSLightingShaderProperty::CreateClone(NiCloningProcess& arCloneData)
{
    AutoMemContext context(kLighting);
    BSLightingShaderProperty* clone = new BSLightingShaderProperty;
    CopyMembers(clone, arCloneData);
    return clone;
}
}   // namespace f4m_1427cc180

// @f4 0x1427cc9e0
// BSLightingShaderProperty::~BSLightingShaderProperty   bslightingshaderproperty.cpp:530
namespace f4m_1427cc9f0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct BSFixedString
{
    ~BSFixedString();

    const char* data;
};

struct BSRenderPass;
void BSRenderPass_dtor(BSRenderPass* pass);
void BSRenderPass_op_delete(BSRenderPass* pass, size_t size);

// Holds a list of render passes; its destructor is BSShaderProperty_RenderPassArray_Clear.
struct RenderPassList_FUN_1427bba60
{
    ~RenderPassList_FUN_1427bba60();

    BSRenderPass* head;
};

// src: RTTI (BSShaderProperty is the base of BSLightingShaderProperty); its destructor is BSShaderProperty_dtor.
class BSShaderProperty_FUN_1427bb9d0
{
public:
    virtual ~BSShaderProperty_FUN_1427bb9d0();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t flags;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
};

// src: RTTI
class BSLightingShaderProperty : public BSShaderProperty_FUN_1427bb9d0
{
public:
    virtual ~BSLightingShaderProperty();

    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    RenderPassList_FUN_1427bba60 passLists[3];
    BSRenderPass* depthPass;
    RenderPassList_FUN_1427bba60 passList;
    void* ownedData;
    BSFixedString rootName;
};

BSLightingShaderProperty::~BSLightingShaderProperty()
{
    if ((flags & 0x400000) > 0) {
        void* data = ownedData;
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(data, false);
    }
    BSRenderPass* pass = depthPass;
    if (pass) {
        BSRenderPass_dtor(pass);
        BSRenderPass_op_delete(pass, 0x58);
    }
}
}   // namespace f4m_1427cc9f0

// @f4 0x1427cef10
// BSLightingShaderProperty::GetRenderPasses_ShadowMapOrMask   bslightingshaderproperty.cpp:2261
namespace f4m_1427cef20 {
// Files this thread's allocations under one memory context for the scope and restores it on exit.
struct MemoryContextScope
{
    uint32_t uiPrevious;
    MemoryContextScope(uint32_t auiContext)
    {
        uiPrevious = etMemContextS;
        etMemContextS = auiContext;
    }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
};

void operator delete[](void* pMemory);

extern void* DAT_146721d28; // shadow-pass gate global

class BSLight;
class BSShader;
class BSGeometry;
class BSRenderPass;
class BSShaderAccumulator;
class BSMergeInstancedTriShape;

// src: PC_PDB_2019 class BSShaderMaterial (graphics fade factor at 0x80)
class BSShaderMaterial
{
public:
    char pad_0000[0x80];
    float fLODFade; // 0x80
};

// src: PC_PDB_2019 class BSShaderPropertyLightData (shadow accumulator flags at 0x4)
class BSShaderPropertyLightData
{
public:
    char pad_0000[0x4];
    uint32_t uiShadowAccumFlags; // 0x4
    char pad_0008[0x20];
};

// src: PC_PDB_2019 class BSFadeNode (light data at 0x140, current fade at 0x1a0)
class BSFadeNode
{
public:
    char pad_0000[0x11e];
    uint8_t ucRTTIFadeType; // 0x11e
    char pad_011f[0x21];
    BSShaderPropertyLightData kLightData; // 0x140
    char pad_0168[0x38];
    float fCurrentFade; // 0x1a0
};

// src: PC_PDB_2019 class BSEffectShaderData (pointer read at 0x20)
class BSEffectShaderData
{
public:
    char pad_0000[0x20];
    void* pPaletteTexture; // 0x20
};

// src: PC_PDB_2019 class BSShaderProperty field offsets and virtual slots used here, with nested RenderPassArray
class BSShaderProperty
{
public:
    class RenderPassArray
    {
    public:
        BSRenderPass* pPassList; // 0x0

        // src: PC_PDB_2019 BSShaderProperty::RenderPassArray::Add params
        BSRenderPass* Add(BSShader* apShader, BSShaderProperty* apShaderProperty, BSGeometry* apGeometry, uint32_t auiPassEnum,
            unsigned char aucNumLights, BSLight* apSceneLight, BSLight* apSceneLight1, BSLight* apSceneLight2, BSLight* apSceneLight3);
    };

    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04();
    virtual void Unk05(); virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14();
    virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19();
    virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24();
    virtual void Unk25(); virtual void Unk26(); virtual void Unk27(); virtual void Unk28(); virtual void Unk29();
    virtual void Unk30(); virtual void Unk31(); virtual void Unk32(); virtual void Unk33(); virtual void Unk34();
    virtual void Unk35(); virtual void Unk36(); virtual void Unk37(); virtual void Unk38(); virtual void Unk39();
    virtual void Unk40(); virtual void Unk41(); virtual void Unk42(); virtual void Unk43();
    virtual RenderPassArray* GetRenderPasses_ShadowMapOrMask(BSGeometry* apGeom, uint32_t auiRenderMode, BSShaderAccumulator* apAccumulator); // slot 44 (+0x160)
    virtual void Unk45(); virtual void Unk46(); virtual void Unk47(); virtual void Unk48(); virtual void Unk49();
    virtual void Unk50(); virtual void Unk51(); virtual void Unk52(); virtual void Unk53(); virtual void Unk54();
    virtual void Unk55(); virtual void Unk56(); virtual void Unk57(); virtual void Unk58(); virtual void Unk59();
    virtual void Unk60();
    virtual uint32_t DetermineUtilityShaderDecl() const; // slot 61 (+0x1e8)

    char pad_0008[0x20];                    // NiShadeProperty body
    float fAlpha;                          // 0x28
    int iLastRenderPassState;              // 0x2c
    uint64_t ulFlags;                      // 0x30
    RenderPassArray kRenderPassList;       // 0x38
    RenderPassArray kDebugRenderPassList;  // 0x40
    BSFadeNode* pFadeNode;                 // 0x48
    BSEffectShaderData* pEffectData;       // 0x50
    BSShaderMaterial* pMaterial;           // 0x58
};

// src: PC_PDB_2019 class BSLightingShaderProperty field offsets used here
class BSLightingShaderProperty : public BSShaderProperty
{
public:
    virtual RenderPassArray* GetRenderPasses_ShadowMapOrMask(BSGeometry* apGeom, uint32_t auiRenderMode, BSShaderAccumulator* apAccumulator);

    char pad_0060[0x30];                            // 0x60..0x90
    RenderPassArray kDepthMapRenderPassListA[3];    // 0x90
    BSRenderPass* pDepthRenderPass;                 // 0xa8
    RenderPassArray kForwardPassList;               // 0xb0
};

// src: PC_PDB_2019 class BSRenderPass offsets used here
class BSRenderPass
{
public:
    char* pCommandBuffer;      // 0x00
    char pad_0008[0x40];        // 0x08..0x48
    uint32_t uiPassEnum;       // 0x48
    uint8_t ucPassType;        // 0x4c
    char pad_004d[1];
    uint8_t ucShadowLightIndex; // 0x4e
};

// src: PC_PDB_2019 class NiAlphaProperty (m_uFlags at 0x28: bit 0 alpha blend, bit 9 alpha test)
class NiAlphaProperty
{
public:
    char pad_0000[0x28];
    uint16_t usFlags; // 0x28
};

// src: PC_PDB_2019 class BSGeometry offsets and virtual slots used here
// (NiAVObject::m_uFlags at 0x108, spProperties[0] at 0x130, ucType at 0x158, IsBSMergeInstancedTriShape slot 63 at +0x1f8)
class BSGeometry
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04();
    virtual void Unk05(); virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14();
    virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19();
    virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24();
    virtual void Unk25(); virtual void Unk26(); virtual void Unk27(); virtual void Unk28(); virtual void Unk29();
    virtual void Unk30(); virtual void Unk31(); virtual void Unk32(); virtual void Unk33(); virtual void Unk34();
    virtual void Unk35(); virtual void Unk36(); virtual void Unk37(); virtual void Unk38(); virtual void Unk39();
    virtual void Unk40(); virtual void Unk41(); virtual void Unk42(); virtual void Unk43(); virtual void Unk44();
    virtual void Unk45(); virtual void Unk46(); virtual void Unk47(); virtual void Unk48(); virtual void Unk49();
    virtual void Unk50(); virtual void Unk51(); virtual void Unk52(); virtual void Unk53(); virtual void Unk54();
    virtual void Unk55(); virtual void Unk56(); virtual void Unk57(); virtual void Unk58(); virtual void Unk59();
    virtual void Unk60(); virtual void Unk61(); virtual void Unk62();
    virtual BSMergeInstancedTriShape* IsBSMergeInstancedTriShape(); // slot 63 (+0x1f8)

    char pad_0008[0x100];          // 0x08..0x108
    union
    {
        uint64_t ulGeomFlags;      // 0x108
        struct
        {
            uint64_t ulLowBits : 12;
            uint64_t bFixedBound : 1; // bit 12 (0x1000)
        } kFlagBits;
    };
    char pad_0110[0x20];           // 0x110..0x130
    NiAlphaProperty* pAlphaProp;   // 0x130 (spProperties[0])
    char pad_0138[0x20];           // 0x138..0x158
    uint8_t ucType;                // 0x158
};

// src: PC_PDB_2019 class BSShaderAccumulator offsets used here
class BSShaderAccumulator
{
public:
    char pad_0000[0xb0];
    bool b1stPerson;             // 0xb0
    char pad_00b1[0x4cf];         // 0xb1..0x580
    uint32_t uiDepthPassIndex;   // 0x580
};

namespace BSGraphics
{
    struct Renderer
    {
        void CleanupCommandBuffer(char* pCmd);
    };
}
extern BSGraphics::Renderer BSGraphics_gRenderer; // ?gRenderer@BSGraphics@@3VRenderer@1@A

class BSShader
{
};

class BSUtilityShader : public BSShader
{
public:
    void* CreateCommandBuffer(BSRenderPass* pPass);
};
extern BSUtilityShader* BSUtilityShader_pInstance;

// src: PC_PDB_2019 BSLightingShaderProperty::GetRenderPasses_ShadowMapOrMask
BSShaderProperty::RenderPassArray* BSLightingShaderProperty::GetRenderPasses_ShadowMapOrMask(BSGeometry* apGeom, uint32_t auiRenderMode,
    BSShaderAccumulator* apAccumulator)
{
    MemoryContextScope kMemoryContextScope(0x1c);

    bool bFixedBound = apGeom->kFlagBits.bFixedBound;
    uint8_t ucShadowLight = 3;
    if (bFixedBound)
        ucShadowLight = this->pFadeNode->ucRTTIFadeType;
    BSShaderMaterial* pMaterial = this->pMaterial;
    BSFadeNode* pFadeNode = this->pFadeNode;
    NiAlphaProperty* pAlphaProp = apGeom->pAlphaProp;
    if (!(pMaterial->fLODFade * pFadeNode->fCurrentFade >= 1.0f))
    {
        return nullptr;
    }
    uint64_t ulFlags = this->ulFlags;
    if (ulFlags & 0xc008004ULL)
    {
        return nullptr;
    }
    if (pAlphaProp && (pAlphaProp->usFlags & 1))
    {
        return nullptr;
    }
    if (((ulFlags >> 9) & 1ULL) == 0 && ((ulFlags & 0x400000000ULL) == 0 || auiRenderMode != 0x10))
    {
        if (auiRenderMode != 0xd)
        {
            return nullptr;
        }
    }
    if (auiRenderMode == 0xd)
    {
        BSShaderPropertyLightData* pLightData = this->pFadeNode ? &this->pFadeNode->kLightData : nullptr;
        if (!((pLightData && pLightData->uiShadowAccumFlags > 0) || apAccumulator->b1stPerson))
        {
            return nullptr;
        }
    }

    uint32_t uiLightIndex = apAccumulator->uiDepthPassIndex;
    BSRenderPass* pPass = kDepthMapRenderPassListA[uiLightIndex].pPassList;
    if (pPass)
    {
        uint32_t uiPassEnum = pPass->uiPassEnum;
        pPass->ucShadowLightIndex = ucShadowLight;
        uiPassEnum &= 0xfffe1fff;
        if (auiRenderMode == 0xd)
        {
            uiPassEnum |= 0x2000;
        }
        else
        {
            uiPassEnum |= 0x4000;
            if (auiRenderMode == 0xe || auiRenderMode == 0x10)
                uiPassEnum |= 0x8000;
            else if (auiRenderMode == 0x11)
                uiPassEnum |= 0x10000;
            if ((this->ulFlags & 0x400000000ULL) && DAT_146721d28)
                uiPassEnum |= 0x100;
            if (this->pEffectData && this->pEffectData->pPaletteTexture)
            {
                uiPassEnum |= 0x10000000;
                if (pPass->pCommandBuffer)
                {
                    BSGraphics_gRenderer.CleanupCommandBuffer(pPass->pCommandBuffer);
                    delete[] pPass->pCommandBuffer;
                }
                pPass->pCommandBuffer = nullptr;
            }
        }
        if (this->ulFlags & 0x10000000000000ULL)
            pPass->ucPassType = 0x15;
        pPass->uiPassEnum = uiPassEnum;
    }
    else
    {
        uint32_t uiPassEnum;
        if (uiLightIndex != 0 && kDepthMapRenderPassListA[0].pPassList)
        {
            uiPassEnum = kDepthMapRenderPassListA[0].pPassList->uiPassEnum & 0xfffe7fff;
        }
        else
        {
            uiPassEnum = DetermineUtilityShaderDecl();
            if (apGeom->ucType == 0xf)
            {
                uiPassEnum |= 0x200040;
                if ((this->ulFlags & 0x200000000000000ULL) > 0)
                    uiPassEnum |= 0x80;
            }
            else if (apGeom->IsBSMergeInstancedTriShape())
            {
                uiPassEnum |= 0xa00000;
            }
            uiPassEnum |= (auiRenderMode == 0xd) ? 0x2000 : 0x4000;
            NiAlphaProperty* pGeomAlphaProp = apGeom->pAlphaProp;
            if (pGeomAlphaProp)
            {
                uint16_t usAlphaFlags = pGeomAlphaProp->usFlags;
                unsigned char ucShifted = (unsigned char)(usAlphaFlags >> 9);
                if (ucShifted & 1)
                    uiPassEnum |= 0x80;
            }
        }
        if (uiPassEnum != 0)
        {
            if (auiRenderMode == 0x10)
                uiPassEnum |= 0x8000;
            else if (auiRenderMode == 0x11)
                uiPassEnum |= 0x10000;
            if (this->pEffectData && this->pEffectData->pPaletteTexture)
                uiPassEnum |= 0x10000000;
            BSRenderPass* pNewPass = kDepthMapRenderPassListA[uiLightIndex].Add(BSUtilityShader_pInstance, this, apGeom, uiPassEnum, 0, nullptr,
                nullptr, nullptr, nullptr);
            if (pNewPass->pCommandBuffer)
            {
                BSGraphics_gRenderer.CleanupCommandBuffer(pNewPass->pCommandBuffer);
                delete[] pNewPass->pCommandBuffer;
            }
            pNewPass->pCommandBuffer = (char*)BSUtilityShader_pInstance->CreateCommandBuffer(pNewPass);
            pNewPass->ucShadowLightIndex = ucShadowLight;
            if (this->ulFlags & 0x2000000000000000ULL)
                pNewPass->ucPassType = 0xb;
            else if (this->ulFlags & 0x10000000000000ULL)
                pNewPass->ucPassType = 0x15;
        }
    }
    return &kDepthMapRenderPassListA[uiLightIndex];
}
}   // namespace f4m_1427cef20

// @f4 0x1427cf280
// BSLightingShaderProperty::GetRenderPasses_LocalMap   bslightingshaderproperty.cpp:2517
namespace f4m_1427cf290 {
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t etMemContextS;

extern const float DAT_142c48d60;
extern uint8_t BSGraphics_gRenderer;
extern void* BSUtilityShader_pInstance;

// Switches the thread's allocation context for one scope.  src: reasoned
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    int32_t saved;
};

// A property attached to the geometry.
struct GeometryProperty {
    bool GetFlag(uint32_t bit) const { return (flags >> bit) & 1; }

    uint8_t unknown00[0x28];
    uint16_t flags;
};

// The geometry being drawn.
struct Geometry {
    uint8_t unknown000[0x130];
    GeometryProperty* property;
};

// The node that fades the object in and out.
struct FadeNode {
    uint8_t unknown000[0x1a0];
    float currentFade;
};

// The material of the shader property.
struct LightingMaterial {
    uint8_t unknown00[0x80];
    float alpha;
};

// One render pass.
struct RenderPass {
    void* commands;
    uint8_t unknown08[0x44];
    uint8_t accumulationHint;
};

// The list of render passes a property builds.
struct RenderPassList {
    void* head;
};

void BSShaderProperty_RenderPassArray_Clear(RenderPassList* passes);
RenderPass* BSShaderProperty_RenderPassArray_Add(RenderPassList* passes, void* shader, void* property, Geometry* geometry, uint32_t technique,
                          uint8_t hint, void* light0, void* light1, void* light2, void* light3);
void BSGraphics_Renderer_CleanupCommandBuffer(void* renderer, void* commands);
void op_delete_array(void* commands);
void* BSUtilityShader_CreateCommandBuffer(void* shader, RenderPass* pass);

typedef uint32_t (*GetTechniqueCall)(void* property);

// A lighting shader property.  src: RTTI (BSLightingShaderProperty)
struct BSLightingShaderProperty {
    RenderPassList* BSLightingShaderProperty_GetRenderPasses_LocalMap(Geometry* geometry, uint32_t renderMode, void* accumulator);

    void** vtable;
    uint8_t unknown08[0x24];
    uint32_t lastRenderState;
    uint64_t flags;
    RenderPassList passes;
    uint64_t unknown40;
    FadeNode* fadeNode;
    uint64_t unknown50;
    LightingMaterial* material;
};

// Builds the property's render pass for one render mode, or returns none when the object is hidden.
RenderPassList* BSLightingShaderProperty::BSLightingShaderProperty_GetRenderPasses_LocalMap(Geometry* geometry, uint32_t renderMode, void* accumulator)
{
    MemoryContextScope context(28);
    RenderPassList* result = 0;
    GeometryProperty* property = geometry->property;
    float fade = fadeNode->currentFade * material->alpha;
    if (!(flags & 0x8002) && !(property && (property->flags & 1)) && fade >= DAT_142c48d60) {
        uint32_t state = renderMode << 8;
        if (lastRenderState != state) {
            lastRenderState = state;
            BSShaderProperty_RenderPassArray_Clear(&passes);
            uint32_t technique = reinterpret_cast<GetTechniqueCall>(vtable[0x1e8 / 8])(this);
            if (property && property->GetFlag(9)) {
                technique |= 0x80;
            }
            if (renderMode != 0x25 && (flags & 0x4000)) {
                technique |= 0x80000;
            } else {
                technique |= 0x2000000;
            }
            RenderPass* pass = BSShaderProperty_RenderPassArray_Add(&passes, BSUtilityShader_pInstance, this, geometry, technique, 0, 0, 0, 0, 0);
            pass->accumulationHint = 0;
            if (pass->commands) {
                BSGraphics_Renderer_CleanupCommandBuffer(&BSGraphics_gRenderer, pass->commands);
                op_delete_array(pass->commands);
            }
            pass->commands = BSUtilityShader_CreateCommandBuffer(BSUtilityShader_pInstance, pass);
        }
        result = &passes;
    }
    return result;
}
}   // namespace f4m_1427cf290

// @f4 0x1427cf420
// BSLightingShaderProperty::GetRenderDepthPass   bslightingshaderproperty.cpp:2886
namespace f4m_1427cf430 {
class BSGeometry;
class BSLight;
class BSLightingShaderProperty;
class BSRenderPass;
class BSShader;
class BSShaderProperty;
class BSUtilityShader;
namespace BSGraphics {
class Renderer;
}
namespace BSGraphics {
class Renderer {
public:
    void CleanupCommandBuffer(char *);
};
}
class BSLightingShaderProperty {
public:
    virtual BSRenderPass * GetRenderDepthPass(BSGeometry * apGeom);
};
class BSRenderPass {
public:
    void Set(BSShader *, BSShaderProperty *, BSGeometry *, unsigned int, unsigned char, BSLight **);
};
class BSUtilityShader {
public:
    void * CreateCommandBuffer(BSRenderPass *);
};

extern uint8_t BSGraphics_gRenderer;
extern uint8_t * BSUtilityShader_pInstance;
extern __declspec(thread) uint32_t etMemContextS;
void op_delete_array(uint8_t *);

uint64_t BSRenderPass_ctor(uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint32_t, uint8_t, uint8_t * *);

uint8_t * BSRenderPass_op_new(uint64_t);

inline bool bit_9(uint32_t f) { return (f >> 9) & 1; }

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x1427cf430
BSRenderPass * BSLightingShaderProperty::GetRenderDepthPass(BSGeometry * apGeom)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apGeom;
    uint64_t v2;
    uint8_t *this_00;
    uint8_t *v3;
    uint8_t *v4;
    uint32_t v5;

    v3 = (uint8_t *)0x0;
    MemoryContextScope ctx0(0x1c);
    v2 = *(uint64_t *)(self + 0x30);
    if ((((v2 & 0x8000) <= 0) && ((v2 & 4) <= 0)) && ((v2 & 0x100000000) > 0)) {
        v5 = 0x2002;
        if ((v2 & 0x1000) <= 0) {
            v5 = 0x201a;
        }
        if ((v2 & 2) > 0) {
            v5 = v5 | 4;
        }
        if ((v2 & 0x2000000000) > 0) {
            v5 = v5 | 1;
        }
        if ((*(int64_t *)(a1 + 0x130) != 0) && (bit_9(*(uint16_t *)(*(int64_t *)(a1 + 0x130) + 0x28)))) {
            v5 = v5 | 0x80;
        }
        if (((v2 & 0x4000) > 0) || ((v2 & 0x400000000000) > 0)) {
            v5 = v5 | 0x20;
        }
        if ((v2 & 0x20000) > 0) {
            v5 = v5 | 0x40;
        }
        if (((v2 & 0x2000000000000000) > 0) && ((v2 & 0x1000000000000000) <= 0)) {
            v5 = v5 | 0x4000000;
        }
        if (((v2 & 0x2000000000000000) != 0) && ((v2 & 0x1000000000000000) > 0)) {
            v5 = v5 | 0x40000000;
        }
        if ((v2 & 0x400000000) > 0) {
            v5 = v5 | 0x8000000;
        }
        if (*(uint8_t **)(self + 0xa8) == (uint8_t *)0x0) {
            this_00 = BSRenderPass_op_new(0x58);
            *(uint8_t **)(self + 0xa8) = (this_00 != (uint8_t *)0x0 ? (uint8_t *) BSRenderPass_ctor(this_00,BSUtilityShader_pInstance,(uint8_t *)self,a1,v5,'\0', (uint8_t **)0x0) : v3);
        }
        else {
            ((BSRenderPass *)(*(uint8_t **)(self + 0xa8)))->Set((BSShader *)(BSUtilityShader_pInstance), (BSShaderProperty *)((uint8_t *)self), (BSGeometry *)(a1), v5, '\0', (BSLight **)((uint8_t **)0x0));
        }
        if ((char *)**(uint64_t **)(self + 0xa8) != (char *)0x0) {
            ((BSGraphics::Renderer *)((uint8_t *)&BSGraphics_gRenderer))->CleanupCommandBuffer((char *)**(uint64_t **)(self + 0xa8));
            op_delete_array((uint8_t *)**(uint64_t **)(self + 0xa8));
        }
        v4 = ((uint8_t *)(((BSUtilityShader *)((uint8_t *)BSUtilityShader_pInstance))->CreateCommandBuffer((BSRenderPass *)(*(uint8_t **)(self + 0xa8)))));
        **(uint64_t **)(self + 0xa8) = (uint64_t)(v4);
        v3 = *(uint8_t **)(self + 0xa8);
    }
    return (BSRenderPass *)(v3);
}
}   // namespace f4m_1427cf430

// @f4 0x1427cf630
// BSLightingShaderProperty::CreateVatsMaskRenderPass   bslightingshaderproperty.cpp:2476
namespace f4m_1427cf640 {
// Thread's memory-context id.
extern __declspec(thread) int32_t etMemContextS;

// Sets the thread's memory context for the scope.
struct MemoryContextScope
{
    explicit MemoryContextScope(int32_t aiContext) : iPrevious(etMemContextS) { etMemContextS = aiContext; }
    ~MemoryContextScope() { etMemContextS = iPrevious; }
    int32_t iPrevious;
};

class BSShader;
class BSLight;

class NiAlphaProperty
{
public:
    bool GetAlphaTesting() const { return ((usFlags >> 9) & 1) != 0; }

    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint16_t usFlags;  // 28
};

class BSGeometry
{
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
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
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    NiAlphaProperty* spProperties[2];  // 130
};

class BSShaderProperty
{
public:
    virtual ~BSShaderProperty();

    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t Flags;  // 30
};

class BSRenderPass
{
public:
    static void* operator new(size_t uiSize);
    BSRenderPass(BSShader* apShader, BSShaderProperty* apShaderProperty, BSGeometry* apGeometry, uint32_t auiPassEnum,
        uint8_t ausNumLights, BSLight** appSceneLights);

    char* pCommandBuffer;                  // 00
    BSShader* pShader;                     // 08
    BSShaderProperty* pShaderProperty;     // 10
    BSGeometry* pGeometry;                 // 18
    void* pInstanceGroupPass;              // 20
    void* pDebrisInstanceGroupPass;        // 28
    BSLight** ppSceneLights;               // 30
    BSRenderPass* pNext;                   // 38
    BSRenderPass* pPassGroupNext;          // 40
    uint32_t uiPassEnum;                   // 48
    uint8_t eAccumulationHint;             // 4c
    uint8_t ucExtraParam;                  // 4d
    uint8_t ucLODMode;                     // 4e
    bool bFirstPerson;                     // 4f
    uint8_t ucNumLights;                   // 50
};

class BSLightingShaderProperty : public BSShaderProperty
{
public:
    virtual BSRenderPass* CreateVatsMaskRenderPass(BSGeometry* apGeom);
};

extern BSShader* BSUtilityShader_pInstance;

// src: PC_PDB_2019 0x1427cf640
BSRenderPass* BSLightingShaderProperty::CreateVatsMaskRenderPass(BSGeometry* apGeom)
{
    MemoryContextScope kContext(0x1c);
    uint64_t uiFlags = Flags;
    if ((uiFlags & 0x8000) > 0 || (uiFlags & 4) > 0)
        return 0;
    uint32_t uiPassEnum = (uiFlags & 0x1000) <= 0 ? 0x100001a : 0x1000002;
    if ((uiFlags & 2) > 0)
        uiPassEnum |= 4;
    if ((uiFlags & 0x2000000000ULL) > 0)
        uiPassEnum |= 1;
    NiAlphaProperty* pAlpha = apGeom->spProperties[0];
    if (pAlpha && pAlpha->GetAlphaTesting())
        uiPassEnum |= 0x80;
    if ((uiFlags & 0x4000) > 0 || (uiFlags & 0x400000000000ULL) > 0)
        uiPassEnum |= 0x20;
    if ((uiFlags & 0x20000) > 0)
        uiPassEnum |= 0x40;
    if ((uiFlags & 0x2000000000000000ULL) > 0 && (uiFlags & 0x1000000000000000ULL) <= 0)
        uiPassEnum |= 0x4000000;
    if ((uiFlags & 0x2000000000000000ULL) && (uiFlags & 0x1000000000000000ULL) > 0)
        uiPassEnum |= 0x40000000;
    if ((uiFlags & 0x400000000ULL) > 0)
        uiPassEnum |= 0x8000000;
    return new BSRenderPass(BSUtilityShader_pInstance, this, apGeom, uiPassEnum | 8, 0, 0);
}
}   // namespace f4m_1427cf640

// @f4 0x142b49cc0
// `dynamic initializer for 'bScreenSpaceReflections''   bslightingshaderproperty.cpp:64
namespace f4m_142b49cd0 {
// src: PC_PDB_2019 0x142b49cd0: bScreenSpaceReflections. One definition, two functions: its dynamic initializer 0x142b49cd0 and its atexit
// destructor 0x142c08070.
SettingT<INIPrefSettingCollection> bScreenSpaceReflections("bScreenSpaceReflections:LightingShader", true);
}   // namespace f4m_142b49cd0

// @f4 0x142b49d20
// `dynamic initializer for 'bScreenSpaceSubsurfaceScattering''   bslightingshaderproperty.cpp:65
namespace f4m_142b49d30 {
// src: PC_PDB_2019 0x142b49d30: bScreenSpaceSubsurfaceScattering. One definition, two functions: its dynamic initializer 0x142b49d30 and its atexit
// destructor 0x142c080b0.
SettingT<INIPrefSettingCollection> bScreenSpaceSubsurfaceScattering("bScreenSpaceSubsurfaceScattering:LightingShader", true);
}   // namespace f4m_142b49d30

// @f4 0x142c08060
// `dynamic atexit destructor for 'bScreenSpaceReflections''
namespace f4m_142c08070 {
// src: PC_PDB_2019 0x142b49cd0: bScreenSpaceReflections. One definition, two functions: its dynamic initializer 0x142b49cd0 and its atexit
// destructor 0x142c08070.
SettingT<INIPrefSettingCollection> bScreenSpaceReflections("bScreenSpaceReflections:LightingShader", true);
}   // namespace f4m_142c08070

// @f4 0x142c080a0
// `dynamic atexit destructor for 'bScreenSpaceSubsurfaceScattering''
namespace f4m_142c080b0 {
// src: PC_PDB_2019 0x142b49d30: bScreenSpaceSubsurfaceScattering. One definition, two functions: its dynamic initializer 0x142b49d30 and its atexit
// destructor 0x142c080b0.
SettingT<INIPrefSettingCollection> bScreenSpaceSubsurfaceScattering("bScreenSpaceSubsurfaceScattering:LightingShader", true);
}   // namespace f4m_142c080b0

// @f4 0x142c080e0
// `dynamic atexit destructor for 'fDefaultDecalLODFadeEnd''
namespace f4m_142c080f0 {
// src: PC_PDB_2019 0x142b49d90: fDefaultDecalLODFadeEnd. One definition, two functions: its dynamic initializer 0x142b49d90 and its atexit
// destructor 0x142c080f0.
SettingT<INISettingCollection> fDefaultDecalLODFadeEnd("fDecalLODFadeEnd:LightingShader", 0.06f);
}   // namespace f4m_142c080f0

// @f4 0x142c08120
// `dynamic atexit destructor for 'fDefaultDecalLODFadeStart''
namespace f4m_142c08130 {
// src: PC_PDB_2019 0x142b49e00: fDefaultDecalLODFadeStart. One definition, two functions: its dynamic initializer 0x142b49e00 and its atexit
// destructor 0x142c08130.
SettingT<INISettingCollection> fDefaultDecalLODFadeStart("fDecalLODFadeStart:LightingShader", 0.05f);
}   // namespace f4m_142c08130

// @f4 0x142c08160
// `dynamic atexit destructor for 'fDefaultEnvmapLODFadeEnd''
namespace f4m_142c08170 {
// src: PC_PDB_2019 0x142b49e70: fDefaultEnvmapLODFadeEnd. One definition, two functions: its dynamic initializer 0x142b49e70 and its atexit
// destructor 0x142c08170.
SettingT<INISettingCollection> fDefaultEnvmapLODFadeEnd("fEnvmapLODFadeEnd:LightingShader", 0.1f);
}   // namespace f4m_142c08170

// @f4 0x142c081a0
// `dynamic atexit destructor for 'fDefaultEnvmapLODFadeStart''
namespace f4m_142c081b0 {
// src: PC_PDB_2019 0x142b49ee0: fDefaultEnvmapLODFadeStart. One definition, two functions: its dynamic initializer 0x142b49ee0 and its atexit
// destructor 0x142c081b0.
SettingT<INISettingCollection> fDefaultEnvmapLODFadeStart("fEnvmapLODFadeStart:LightingShader", 0.09f);
}   // namespace f4m_142c081b0

// @f4 0x142c081e0
// `dynamic atexit destructor for 'fDefaultEyeEnvmapLODEnd''
namespace f4m_142c081f0 {
// src: PC_PDB_2019 0x142b49f50: fDefaultEyeEnvmapLODEnd. One definition, two functions: its dynamic initializer 0x142b49f50 and its atexit
// destructor 0x142c081f0.
SettingT<INISettingCollection> fDefaultEyeEnvmapLODEnd("fEyeEnvmapLODEnd:LightingShader", 0.05f);
}   // namespace f4m_142c081f0

// @f4 0x142c08220
// `dynamic atexit destructor for 'fDefaultRefractionLODFadeEnd''
namespace f4m_142c08230 {
// src: PC_PDB_2019 0x142b49fc0: fDefaultRefractionLODFadeEnd. One definition, two functions: its dynamic initializer 0x142b49fc0 and its atexit
// destructor 0x142c08230.
SettingT<INISettingCollection> fDefaultRefractionLODFadeEnd("fRefractionLODFadeEnd:LightingShader", 0.03f);
}   // namespace f4m_142c08230

// @f4 0x142c08260
// `dynamic atexit destructor for 'fDefaultRefractionLODFadeStart''
namespace f4m_142c08270 {
// src: PC_PDB_2019 0x142b4a030: fDefaultRefractionLODFadeStart. One definition, two functions: its dynamic initializer 0x142b4a030 and its atexit
// destructor 0x142c08270.
SettingT<INISettingCollection> fDefaultRefractionLODFadeStart("fRefractionLODFadeStart:LightingShader", 0.025f);
}   // namespace f4m_142c08270

// @f4 0x142c082a0
// `dynamic atexit destructor for 'fDefaultSpecularLODFadeEnd''
namespace f4m_142c082b0 {
// src: PC_PDB_2019 0x142b4a0a0: fDefaultSpecularLODFadeEnd. One definition, two functions: its dynamic initializer 0x142b4a0a0 and its atexit
// destructor 0x142c082b0.
SettingT<INISettingCollection> fDefaultSpecularLODFadeEnd("fSpecularLODFadeEnd:LightingShader", 0.1f);
}   // namespace f4m_142c082b0

// @f4 0x142c082e0
// `dynamic atexit destructor for 'fDefaultSpecularLODFadeStart''
namespace f4m_142c082f0 {
// src: PC_PDB_2019 0x142b4a110: fDefaultSpecularLODFadeStart. One definition, two functions: its dynamic initializer 0x142b4a110 and its atexit
// destructor 0x142c082f0.
SettingT<INISettingCollection> fDefaultSpecularLODFadeStart("fSpecularLODFadeStart:LightingShader", 0.09f);
}   // namespace f4m_142c082f0

// @f4 0x142c08320
// `dynamic atexit destructor for 'fDrySpeed''
namespace f4m_142c08330 {
// src: PC_PDB_2019 0x142b4a180: fDrySpeed. One definition, two functions: its dynamic initializer 0x142b4a180 and its atexit
// destructor 0x142c08330.
SettingT<INISettingCollection> fDrySpeed("fDrySpeed:LightingShader", 0.02f);
}   // namespace f4m_142c08330

// @f4 0x142c08360
// `dynamic atexit destructor for 'fHairPrimSpecPow''
namespace f4m_142c08370 {
// src: PC_PDB_2019 0x142b4a1f0: fHairPrimSpecPow. One definition, two functions: its dynamic initializer 0x142b4a1f0 and its atexit
// destructor 0x142c08370.
SettingT<INISettingCollection> fHairPrimSpecPow("fHairPrimSpecPow:HairLighting", 125.0f);
}   // namespace f4m_142c08370

// @f4 0x142c083a0
// `dynamic atexit destructor for 'fHairPrimSpecScale''
namespace f4m_142c083b0 {
// src: PC_PDB_2019 0x142b4a260: fHairPrimSpecScale. One definition, two functions: its dynamic initializer 0x142b4a260 and its atexit
// destructor 0x142c083b0.
SettingT<INISettingCollection> fHairPrimSpecScale("fHairPrimSpecScale:HairLighting", 0.02f);
}   // namespace f4m_142c083b0

// @f4 0x142c083e0
// `dynamic atexit destructor for 'fHairPrimSpecShift''
namespace f4m_142c083f0 {
// src: PC_PDB_2019 0x142b4a2d0: fHairPrimSpecShift. One definition, two functions: its dynamic initializer 0x142b4a2d0 and its atexit
// destructor 0x142c083f0.
SettingT<INISettingCollection> fHairPrimSpecShift("fHairPrimSpecShift:HairLighting", 0.36f);
}   // namespace f4m_142c083f0

// @f4 0x142c08420
// `dynamic atexit destructor for 'fHairSecSpecPow''
namespace f4m_142c08430 {
// src: PC_PDB_2019 0x142b4a340: fHairSecSpecPow. One definition, two functions: its dynamic initializer 0x142b4a340 and its atexit
// destructor 0x142c08430.
SettingT<INISettingCollection> fHairSecSpecPow("fHairSecSpecPow:HairLighting", 160.0f);
}   // namespace f4m_142c08430

// @f4 0x142c08460
// `dynamic atexit destructor for 'fHairSecSpecScale''
namespace f4m_142c08470 {
// src: PC_PDB_2019 0x142b4a3b0: fHairSecSpecScale. One definition, two functions: its dynamic initializer 0x142b4a3b0 and its atexit
// destructor 0x142c08470.
SettingT<INISettingCollection> fHairSecSpecScale("fHairSecSpecScale:HairLighting", 1.2f);
}   // namespace f4m_142c08470

// @f4 0x142c084a0
// `dynamic atexit destructor for 'fHairSecSpecShift''
namespace f4m_142c084b0 {
// src: PC_PDB_2019 0x142b4a420: fHairSecSpecShift. One definition, two functions: its dynamic initializer 0x142b4a420 and its atexit
// destructor 0x142c084b0.
SettingT<INISettingCollection> fHairSecSpecShift("fHairSecSpecShift:HairLighting", -0.4f);
}   // namespace f4m_142c084b0

// @f4 0x142c084e0
// `dynamic atexit destructor for 'fWetSpeed''
namespace f4m_142c084f0 {
// src: PC_PDB_2019 0x142b4a490: fWetSpeed. One definition, two functions: its dynamic initializer 0x142b4a490 and its atexit
// destructor 0x142c084f0.
SettingT<INISettingCollection> fWetSpeed("fWetSpeed:LightingShader", 0.03f);
}   // namespace f4m_142c084f0
