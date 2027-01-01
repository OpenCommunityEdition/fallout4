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

// @f4 0x142834440
// NVFlex::DebrisInstanceNode::CopyMembers   debrisinstancenode.cpp:47
namespace f4m_142834450 {
// A reference-counted engine object: the vtable comes first and the reference
// count is the second word; the second virtual entry deletes the object.
// src: Fallout 3 / New Vegas twin (Gamebryo NiRefObject)
struct NiRefObject {
    void** vtbl;    // 0x00
    long refCount;  // 0x08
};

// A smart pointer to a reference-counted object.  Copying one takes a
// reference on the new object and releases the old one.  src: Fallout 3 /
// New Vegas twin (Gamebryo NiPointer)
struct NiPointer {
    NiRefObject* object;  // 0x00

    NiPointer& operator=(const NiPointer& other)
    {
        NiRefObject* old = object;
        NiRefObject* src = other.object;
        if (old != src) {
            if (src != 0) {
                _InterlockedIncrement(&src->refCount);
            }
            object = src;
            if (old != 0) {
                long refs = _InterlockedDecrement(&old->refCount);
                if (refs == 0) {
                    void** vtbl = old->vtbl;
                    reinterpret_cast<void(__fastcall*)(NiRefObject*)>(vtbl[1])(old);
                }
            }
        }
        return *this;
    }
};

// The simulation state a debris instance carries.  src: reasoned name (the
// four trailing pointers are cleared by the node's constructor)
struct __declspec(align(16)) DebrisInstanceState {
    uint8_t unknown000[0x70];  // 0x00
    void* unknown070;          // 0x70
    void* unknown078;          // 0x78
    void* unknown080;          // 0x80
    void* unknown088;          // 0x88
};

// A Flex debris instance node.  src: RTTI (??_7DebrisInstanceNode@NVFlex@@6B@)
struct DebrisInstanceNode {
    uint8_t base000[0x140];      // 0x000  the node part the base copy routine owns
    uint64_t unknown140;         // 0x140
    NiPointer pointer148;        // 0x148
    DebrisInstanceState state;   // 0x150
    uint8_t unknown1E0[0x10];    // 0x1E0

    void CopyTo(DebrisInstanceNode* dest) const;
};

// Copy the node part shared with the base class from src into dest.
// src: reasoned name
extern "C" void BSNiNode_CopyMembers(const DebrisInstanceNode* src, DebrisInstanceNode* dest);

void DebrisInstanceNode::CopyTo(DebrisInstanceNode* dest) const
{
    BSNiNode_CopyMembers(this, dest);
    dest->unknown140 = unknown140;
    dest->pointer148 = pointer148;
    dest->state = state;
}
}   // namespace f4m_142834450

// @f4 0x1428345c0
// NVFlex::DebrisInstanceNode::~DebrisInstanceNode   debrisinstancenode.cpp:67
namespace f4m_1428345d0 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	void** pVtable;
	char pad08[0x140];
	NiRefObject* p148;
};
extern void* DAT_1430970e8[];
void BSNiNode_dtor(Object* apThis);

void NVFlex_DebrisInstanceNode_dtor(Object* apThis)
{
	apThis->pVtable = DAT_1430970e8;
	if (NiRefObject* p148 = apThis->p148)
	{
		if (_InterlockedDecrement(&p148->m_uiRefCount) == 0)
			p148->DeleteThis();
	}
	BSNiNode_dtor(apThis);
}
}   // namespace f4m_1428345d0

// @f4 0x142834870
// NVFlex::DebrisInstanceNode::UpdateDownwardPass   debrisinstancenode.cpp:159
namespace f4m_142834880 {
struct RenderUpdate
{
    unsigned char updateContext[0x10];
    uint8_t flags;
};

struct RenderState
{
    unsigned char sceneState[0x108];
    uint64_t flags;

    bool NeedsRefresh() const
    {
        return (static_cast<uint8_t>(flags >> 46) & 1) != 0;
    }
};

struct RenderObject
{
    unsigned char objectState[0x148];
    RenderState* state;

    void NVFlex_DebrisInstanceNode_UpdateDownwardPass(RenderUpdate* update, uint32_t phase);
};

void NiNode_UpdateDownwardPass(RenderObject* object, RenderUpdate* update, uint32_t phase);
void NVFlex_DebrisInstanceNode_CacheProperties(RenderObject* object);

void RenderObject::NVFlex_DebrisInstanceNode_UpdateDownwardPass(RenderUpdate* update, uint32_t phase)
{
    NiNode_UpdateDownwardPass(this, update, phase);
    if ((update->flags & 1) && state->NeedsRefresh())
        NVFlex_DebrisInstanceNode_CacheProperties(this);
}
}   // namespace f4m_142834880

// @f4 0x1428348c0
// NVFlex::DebrisInstanceNode::UpdateSelectedDownwardPass   debrisinstancenode.cpp:171
namespace f4m_1428348d0 {
class NiUpdateData {
public:
    float fTime;
    uint32_t pad04;
    void* pCamera;
    uint32_t Flags;
    uint32_t RenderObjects;
    uint32_t FadeNodeDepth;
    uint32_t pad1C;
};

class BSGeometry {
public:
    uint64_t unk00[33];
    uint64_t m_uFlags;
};

class NiNode {
public:
    virtual void UpdateSelectedDownwardPass(NiUpdateData& data, uint32_t flags);
    void NiNode_UpdateSelectedDownwardPass(NiUpdateData& data, uint32_t flags);

    uint64_t unk08[32];
    uint64_t m_uFlags;
    uint64_t unk110[7];
};

namespace NVFlex {

class DebrisInstanceNode : public NiNode {
public:
    virtual void UpdateSelectedDownwardPass(NiUpdateData& data, uint32_t flags);

private:
    void CacheProperties();

public:
    BSGeometry* m_geom;
};

// src: PC_PDB_2019 0x1428348d0
void DebrisInstanceNode::UpdateSelectedDownwardPass(NiUpdateData& data, uint32_t flags) {
    NiNode_UpdateSelectedDownwardPass(data, flags);
    if ((static_cast<uint8_t>(m_uFlags >> 3) & 1) != 0 &&
        (static_cast<uint8_t>(m_geom->m_uFlags >> 46) & 1) != 0) {
        CacheProperties();
    }
}

}
}   // namespace f4m_1428348d0

// @f4 0x142834910
// NVFlex::DebrisInstanceNode::UpdateRigidDownwardPass   debrisinstancenode.cpp:183
namespace f4m_142834920 {
class NiUpdateData
{
public:
    float fTime;
    void* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class BSNiNode
{
public:
    virtual ~BSNiNode();
};

void NiNode_UpdateRigidDownwardPass(BSNiNode* node, NiUpdateData& data, unsigned int flags);
void NVFlex_DebrisInstanceNode_CacheProperties(BSNiNode* node);

class NVFlexDebrisInstanceNode_142834920 : public BSNiNode
{
public:
    uint8_t pad008[0x100];
    unsigned __int64 m_flags;
    uint8_t pad110[0x38];
    void* m_geom;
};

// src: PC_PDB_2019 0x142834920
void UpdateRigidDownwardPass(NVFlexDebrisInstanceNode_142834920* node, NiUpdateData& data, unsigned int flags)
{
    NiNode_UpdateRigidDownwardPass(node, data, flags);
    if (((uint8_t)(node->m_flags >> 3) & 1) != 0) {
        unsigned __int64* geomFlags = (unsigned __int64*)node->m_geom;
        if (((uint8_t)(geomFlags[0x108 / 8] >> 0x2e) & 1) != 0) {
            NVFlex_DebrisInstanceNode_CacheProperties(node);
        }
    }
}
}   // namespace f4m_142834920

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

// @f4 0x1428349e0
// NVFlex::DebrisInstanceNode::DebrisInstanceNode   debrisinstancenode.cpp:206
namespace f4m_1428349f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x140];
    void* m148; // +0x148
    uint8_t pad150[0x70];
    void* m1c0; // +0x1c0
    void* m1c8; // +0x1c8
    void* m1d0; // +0x1d0
    void* m1d8; // +0x1d8
};

extern unsigned char DAT_1430970e8[];
void* BSFixedString_ctor(void*, const char*);
void BSFixedString_dtor(void*);
void NiObjectNET_SetName(void*, void*);
void BSNiNode_ctor(void*);

void* NVFlex_DebrisInstanceNode_ctor(Object* apArg1)
{
    __int64 tmp;
    BSNiNode_ctor(apArg1);
    apArg1->m0 = DAT_1430970e8;
    apArg1->m1c0 = 0;
    (&apArg1->m1c8)[0] = 0;
    apArg1->m1d0 = 0;
    apArg1->m1d8 = 0;
    apArg1->m148 = 0;
    void* result2 = BSFixedString_ctor(&tmp, "FLEX");
    NiObjectNET_SetName(apArg1, result2);
    BSFixedString_dtor(&tmp);
    return apArg1;
}
}   // namespace f4m_1428349f0

// @f4 0x142834a60
// NVFlex::DebrisInstanceNode::DebrisInstanceNode   debrisinstancenode.cpp:217
namespace f4m_142834a70 {
extern uint8_t DAT_142c677cc[];
extern uint8_t DAT_1430970e8[];
void BSNiNode_ctor();
uint64_t BSFixedString_ctor(uint64_t, uint64_t);
void NiObjectNET_SetName(uint64_t, uint64_t);
void BSFixedString_dtor(uint64_t);
void NVFlex_DebrisInstanceNode_CacheProperties(uint64_t);
void NVFlex_DebrisInstanceNode_CachePreviousWorldTransform(uint64_t);
void NVFlex_DebrisInstanceNode_CacheWorldTransform(uint64_t);

uint64_t * NVFlex_DebrisInstanceNode_ctor_2(uint64_t *argument1,uint64_t argument2,int64_t argument3)

{
  uint64_t value1;
  uint8_t auStackX_8 [8];
  
  BSNiNode_ctor();
  argument1[0x28] = argument2;
  *argument1 = (uint64_t)DAT_1430970e8;
  argument1[0x29] = argument3;
  if (argument3 != 0) {
        _InterlockedIncrement((long *)((int *)(argument3 + 8)));
  }
  argument1[0x38] = 0;
  argument1[0x39] = 0;
  argument1[0x3a] = 0;
  argument1[0x3b] = 0;
  value1 = BSFixedString_ctor((uint64_t)(auStackX_8),(uint64_t)((uint64_t)DAT_142c677cc));
  NiObjectNET_SetName((uint64_t)(argument1),(uint64_t)(value1));
  BSFixedString_dtor((uint64_t)(auStackX_8));
  NVFlex_DebrisInstanceNode_CacheProperties((uint64_t)(argument1));
  NVFlex_DebrisInstanceNode_CachePreviousWorldTransform((uint64_t)(argument1));
  NVFlex_DebrisInstanceNode_CacheWorldTransform((uint64_t)(argument1));
  return argument1;
}
}   // namespace f4m_142834a70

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

// @f4 0x142834d40
// <lambda_dde78b9c47f3038b7d6e5940b3fea5d9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_142834d50 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_dde78b9c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_142834d50

// @f4 0x142834dd0
// <lambda_78ff440d70fa2eda6725d89f0d8b464d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_142834de0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_78ff440d_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_142834de0

// @f4 0x142834df0
// <lambda_78ff440d70fa2eda6725d89f0d8b464d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_142834e00 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_78ff440d(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142834e00

// @f4 0x142834e40
// NVFlex::DebrisInstanceNode::`scalar deleting destructor'
namespace f4m_142834e50 {
struct RefCountedObject
{
    virtual ~RefCountedObject();
    virtual void DeleteThis();

    volatile long references;
};

struct SceneNode
{
    const void* dispatch;
    uint8_t sceneNodeState[0x140];
};

namespace NVFlex
{
    struct DebrisInstanceNode : SceneNode
    {
        RefCountedObject* instanceData;
    };
}

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_1430970e8[];

void BSNiNode_dtor(SceneNode* node);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

NVFlex::DebrisInstanceNode* NVFlex_DebrisInstanceNode_scalar_deleting_destructor(NVFlex::DebrisInstanceNode* node, uint32_t flags)
{
    node->dispatch = DAT_1430970e8;
    RefCountedObject* instance = node->instanceData;
    if (instance && !_InterlockedDecrement(&instance->references))
        instance->DeleteThis();

    BSNiNode_dtor(node);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, node, true);
    }
    return node;
}
}   // namespace f4m_142834e50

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

// @f4 0x142835070
// NVFlex::DebrisInstanceNode::GetRTTI   debrisinstancenode.h:29
namespace f4m_142835080 {
extern char NVFlex_DebrisInstanceNode_ms_RTTI;

class BGSProcedureRangeExecState
{
public:
    const void* NVFlex_DebrisInstanceNode_GetRTTI() const;
};

const void* BGSProcedureRangeExecState::NVFlex_DebrisInstanceNode_GetRTTI() const
{
    return &NVFlex_DebrisInstanceNode_ms_RTTI;
}
}   // namespace f4m_142835080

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

// @f4 0x1428350d0
// NiPointer<BSTextureSet>::getPtr   nismartpointer.h:191
namespace f4m_1428350e0 {
struct UnkObject {
    void* unk00;
};

void* NiPointer_getPtr(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_1428350e0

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
