#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <math.h>
#include <DirectXMath.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include <functional>

// @f4 0x1428343b0
// NVFlex::DebrisInstanceNode::CreateClone   debrisinstancenode.cpp:37
namespace f4m_1428343c0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Allocates aligned memory from the game heap, setting the heap up first if needed.
inline void* GameHeapAllocateAligned(size_t size, uint32_t alignment)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, alignment, true);
}

class DebrisInstanceNode;
struct NodeSource;

DebrisInstanceNode* NVFlex_DebrisInstanceNode_ctor(void* memory);

class DebrisInstanceNode
{
public:
    DebrisInstanceNode* NVFlex_DebrisInstanceNode_CreateClone(NodeSource* source);
    void NVFlex_DebrisInstanceNode_CopyMembers(DebrisInstanceNode* clone, NodeSource* source);
};

// Creates a 16-byte aligned copy of this node and fills it from the source.
DebrisInstanceNode* DebrisInstanceNode::NVFlex_DebrisInstanceNode_CreateClone(NodeSource* source)
{
    void* memory = GameHeapAllocateAligned(0x1f0, 0x10);
    DebrisInstanceNode* clone = memory ? NVFlex_DebrisInstanceNode_ctor(memory) : 0;
    NVFlex_DebrisInstanceNode_CopyMembers(clone, source);
    return clone;
}
}   // namespace f4m_1428343c0

// @f4 0x142834960
// NVFlex::DebrisInstanceNode::UpdateWorldData   debrisinstancenode.cpp:195
namespace f4m_142834970 {
struct AffineTransform
{
    union
    {
        float rows[3][4];
        uint64_t packedRows[6];
    };
};

struct TransformTracker
{
    uint8_t trackingState[0x150];
    AffineTransform current;
    AffineTransform previous;

    void NVFlex_DebrisInstanceNode_UpdateWorldData();
};

void NiAVObject_UpdateWorldData(TransformTracker* tracker);
void NVFlex_DebrisInstanceNode_CacheWorldTransform(TransformTracker* tracker);

void TransformTracker::NVFlex_DebrisInstanceNode_UpdateWorldData()
{
    NiAVObject_UpdateWorldData(this);
    previous = current;
    NVFlex_DebrisInstanceNode_CacheWorldTransform(this);
}
}   // namespace f4m_142834970

// @f4 0x142834b20
// NVFlex::DebrisInstanceNode::CacheProperties   debrisinstancenode.cpp:229
namespace f4m_142834b30 {
struct NiPoint2
{
    float x;
    float y;
};

struct NiColor
{
    float r;
    float g;
    float b;
};

struct NiColorA
{
    float r;
    float g;
    float b;
    float a;

    NiColorA() {}
    NiColorA(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA) {}
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

class NiProperty
{
public:
    char unknown_00[0x28];
};

// Alpha property flags word; bit 9 enables the alpha test.
class NiAlphaProperty : public NiProperty
{
public:
    uint16_t m_uFlags;

    bool GetAlphaTesting() const { return (m_uFlags >> 9) & 1; }
    uint8_t m_ucAlphaTestRef;   // +0x2a
};

// Material parameter block of the lighting shader.
class BSLightingShaderMaterialBase
{
public:
    char unknown_00[0x0c];
    NiPoint2 m_texCoordOffset[2];   // +0x0c
    NiPoint2 m_texCoordScale[2];    // +0x1c
    char unknown_2c[0x5c];
    float m_specularR;              // +0x88
    float m_specularG;              // +0x8c
    char unknown_90[0x1c];
    float m_specularA;              // +0xac
    char unknown_b0[4];
    float m_specularB;              // +0xb4
};

class BSLightingShaderProperty : public NiProperty
{
public:
    char unknown_28[0x08];
    uint64_t ulFlags;                               // +0x30
    char unknown_38[0x20];
    BSLightingShaderMaterialBase* pMaterial;        // +0x58
    char unknown_60[0x58];
    NiColor* pEmitColor;                            // +0xb8
    char unknown_c0[0x08];
    float fEmitColorScale;                          // +0xc8

    NiColor GetEmitColor() const { return *pEmitColor; }
};

class BSGeometry
{
public:
    char unknown_00[0x130];
    NiPointer<NiProperty> spProperties[2];   // +0x130 alpha, +0x138 shader
};

namespace NVFlex
{
    struct DebrisData
    {
        float transform[12];
        float previousTransform[12];
        NiPoint2 uvOffset;      // +0x60
        NiPoint2 uvScale;       // +0x68
        NiColorA specular;      // +0x70
        NiColorA emissive;      // +0x80
    };

    class DebrisInstanceNode
    {
    public:
        char unknown_00[0x140];
        uint64_t m_key;                 // +0x140
        NiPointer<BSGeometry> m_geom;   // +0x148
        DebrisData m_data;              // +0x150
        bool m_initialUpdate;           // +0x1e0

    private:
        void CacheProperties();
    };
}

extern const float DAT_142c5fdb4;
extern const float DAT_142c5b73c;
extern const float DAT_142e36090;
extern uint32_t DAT_146721cc4;

// Converts a gamma-space color to linear space; alpha is kept.
inline NiColorA ToLinear(const NiColorA& color)
{
    return NiColorA(powf(color.r, DAT_142c5fdb4), powf(color.g, DAT_142c5fdb4), powf(color.b, DAT_142c5fdb4),
        color.a);
}

// src: PC_PDB_2019 0x142834b30
void NVFlex::DebrisInstanceNode::CacheProperties()
{
    BSGeometry* pGeometry = m_geom;
    BSLightingShaderProperty* pProperty = (BSLightingShaderProperty*)(NiProperty*)pGeometry->spProperties[1];
    BSLightingShaderMaterialBase* pMaterial = pProperty->pMaterial;

    m_data.uvOffset = pMaterial->m_texCoordOffset[DAT_146721cc4];
    m_data.uvScale = pMaterial->m_texCoordScale[DAT_146721cc4];
    m_data.specular.b = pMaterial->m_specularB;
    m_data.specular.a = pMaterial->m_specularA;
    m_data.specular.r = pMaterial->m_specularR;
    m_data.specular.g = (pProperty->ulFlags & 1) > 0 ? pMaterial->m_specularG : 0.0f;

    m_data.emissive.r = pProperty->GetEmitColor().r * pProperty->fEmitColorScale;
    m_data.emissive.g = pProperty->GetEmitColor().g * pProperty->fEmitColorScale;
    m_data.emissive.b = pProperty->GetEmitColor().b * pProperty->fEmitColorScale;
    m_data.emissive.a = 1.0f;

    m_data.emissive = ToLinear(m_data.emissive);

    NiAlphaProperty* pAlpha = (NiAlphaProperty*)(NiProperty*)pGeometry->spProperties[0];
    if (pAlpha != nullptr && pAlpha->GetAlphaTesting())
    {
        const float kAlphaScale = DAT_142c5b73c;
        m_data.emissive.a = pAlpha->m_ucAlphaTestRef * kAlphaScale + DAT_142e36090;
        if (pAlpha->m_ucAlphaTestRef == 4)
        {
            m_data.emissive.a += kAlphaScale;
        }
    }
}
}   // namespace f4m_142834b30

// @f4 0x142834ec0
// NVFlex::DebrisInstanceNode::CachePreviousWorldTransform   debrisinstancenode.inl:13
namespace f4m_142834ed0 {
// Note: NDEBUG states the unit's release build; the pack omits it (library L0787).
#ifndef NDEBUG
#define NDEBUG
#endif

// src: PC_PDB_2019 0x142834ed0
using namespace DirectX;

struct NiTransform {
    XMFLOAT4A r0, r1, r2, r3;
};
struct NiAVObject {
    char pad[0x70];
    NiTransform m_kWorld;
    char pad2[0x10];
    NiTransform m_kPreviousWorld;
};

extern "C" const XMVECTORI32 DirectX_g_XMMask3;
extern "C" const XMVECTORF32 DirectX_g_XMIdentityR3;

namespace NVFlex {
struct DebrisData {
    float transform[12];
    float previousTransform[12];
};
struct DebrisInstanceNode {
    char pad[0x148];
    NiAVObject* m_geom;
    DebrisData m_data;
    void CachePreviousWorldTransform();
};
}

static inline XMMATRIX GetXMFromNiNoAdjust(const NiTransform& kNi)
{
    XMVECTOR t = XMLoadFloat4A(&kNi.r3);
    XMVECTOR s = XMVectorSplatW(t);
    return XMMATRIX(XMVectorMultiply(XMLoadFloat4A(&kNi.r0), s), XMVectorMultiply(XMLoadFloat4A(&kNi.r1), s), XMVectorMultiply(XMLoadFloat4A(&kNi.r2), s), XMVectorOrInt(XMVectorAndInt(DirectX_g_XMMask3, t), DirectX_g_XMIdentityR3));
}

void NVFlex::DebrisInstanceNode::CachePreviousWorldTransform()
{
    XMFLOAT4X4A transform;
    XMStoreFloat4x4A(&transform, XMMatrixTranspose(GetXMFromNiNoAdjust(m_geom->m_kPreviousWorld)));
    const unsigned __int64* s = reinterpret_cast<const unsigned __int64*>(&transform);
    unsigned __int64* d = reinterpret_cast<unsigned __int64*>(m_data.previousTransform);
    int n = 6;
    while (n--)
        *d++ = *s++;
}
}   // namespace f4m_142834ed0

// @f4 0x142834f90
// NVFlex::DebrisInstanceNode::CacheWorldTransform   debrisinstancenode.inl:24
namespace f4m_142834fa0 {
// Note: NDEBUG states the unit's release build; the pack omits it (library L0787).
#ifndef NDEBUG
#define NDEBUG
#endif

// src: PC_PDB_2019 0x142834fa0
using namespace DirectX;

struct NiTransform {
    XMFLOAT4A r0, r1, r2, r3;
};
struct NiAVObject {
    char pad[0x70];
    NiTransform m_kWorld;
    char pad2[0x10];
    NiTransform m_kPreviousWorld;
};

extern "C" const XMVECTORI32 DirectX_g_XMMask3;
extern "C" const XMVECTORF32 DirectX_g_XMIdentityR3;

namespace NVFlex {
struct DebrisData {
    float transform[12];
    float previousTransform[12];
};
struct DebrisInstanceNode {
    char pad[0x148];
    NiAVObject* m_geom;
    DebrisData m_data;
    void CacheWorldTransform();
};
}

static inline XMMATRIX GetXMFromNiNoAdjust(const NiTransform& kNi)
{
    XMVECTOR t = XMLoadFloat4A(&kNi.r3);
    XMVECTOR s = XMVectorSplatW(t);
    return XMMATRIX(XMVectorMultiply(XMLoadFloat4A(&kNi.r0), s), XMVectorMultiply(XMLoadFloat4A(&kNi.r1), s), XMVectorMultiply(XMLoadFloat4A(&kNi.r2), s), XMVectorOrInt(XMVectorAndInt(DirectX_g_XMMask3, t), DirectX_g_XMIdentityR3));
}

void NVFlex::DebrisInstanceNode::CacheWorldTransform()
{
    XMFLOAT4X4A transform;
    XMStoreFloat4x4A(&transform, XMMatrixTranspose(GetXMFromNiNoAdjust(m_geom->m_kWorld)));
    const unsigned __int64* s = reinterpret_cast<const unsigned __int64*>(&transform);
    unsigned __int64* d = reinterpret_cast<unsigned __int64*>(m_data.transform);
    int n = 6;
    while (n--)
        *d++ = *s++;
}
}   // namespace f4m_142834fa0

// @f4 0x142835080
// BSShaderUtil::GetXMFromNiNoAdjust   bsshaderutil.h:277
namespace f4m_142835090 {
// Note: NDEBUG states the unit's release build; the pack omits it (library L0787).
#ifndef NDEBUG
#define NDEBUG
#endif
using namespace DirectX;
// src: PC_PDB_2019 0x142835090

struct NiTransform {
    XMFLOAT4A r0, r1, r2, r3;
};

extern "C" const XMVECTORI32 DirectX_g_XMMask3;
extern "C" const XMVECTORF32 DirectX_g_XMIdentityR3;
namespace BSShaderUtil {
XMMATRIX GetXMFromNiNoAdjust(const NiTransform& kNi);
}

XMMATRIX BSShaderUtil::GetXMFromNiNoAdjust(const NiTransform& kNi)
{
    XMVECTOR t = XMLoadFloat4A(&kNi.r3);
    XMVECTOR s = XMVectorSplatW(t);
    return XMMATRIX(XMVectorMultiply(XMLoadFloat4A(&kNi.r0), s), XMVectorMultiply(XMLoadFloat4A(&kNi.r1), s), XMVectorMultiply(XMLoadFloat4A(&kNi.r2), s), XMVectorOrInt(XMVectorAndInt(DirectX_g_XMMask3, t), DirectX_g_XMIdentityR3));
}
}   // namespace f4m_142835090

// @f4 0x142b4bd60
// `dynamic initializer for 'NVFlex::DebrisInstanceNode::ms_RTTI''   debrisinstancenode.cpp:31
namespace f4m_142b4bd70 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NVFlex_DebrisInstanceNode_ms_RTTI;
extern TypeInfo BSNiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the DebrisInstanceNode type by name.  src: STRING "DebrisInstanceNode"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NVFlex_DebrisInstanceNode_ms_RTTI, "DebrisInstanceNode", &BSNiNode_ms_RTTI);
}
}   // namespace f4m_142b4bd70
