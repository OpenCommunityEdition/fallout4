#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x1401dcb00
// LocalMapCamera::Reset   localmap.cpp:273
namespace f4m_1401dcb10 {
// LocalMapCamera_Reset: calls virtual function 9 of the object held at +0x28.
// src: reasoned (name unknown)
class Inner_1401dcb10 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();  // 48
};

struct Object_1401dcb10 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Inner_1401dcb10* inner;  // 28

    void LocalMapCamera_Reset();
};

void Object_1401dcb10::LocalMapCamera_Reset()
{
    inner->Unk09();
}
}   // namespace f4m_1401dcb10

// @f4 0x1401dcb20
// LocalMapCamera::SetInitialPosition   localmap.cpp:237
namespace f4m_1401dcb30 {
// Height offset added to the stored z coordinate.
extern float DAT_1436da5c8;

struct Point3
{
    float x;
    float y;
    float z;
};

struct WorldPoint
{
    char pad00[0x28];
    float x;
    float y;
    float z;
};

struct PointHolder
{
    char pad00[0x50];
    WorldPoint* point;
};

// Copies a position onto the holder's point, lifting z by the stored offset.
void LocalMapCamera_SetInitialPosition(PointHolder* holder, const Point3* source)
{
    WorldPoint* point = holder->point;
    __m128 x = _mm_load_ss(&source->x);
    float z = DAT_1436da5c8 + source->z;
    float y = source->y;
    _mm_store_ss(&point->x, x);
    point->z = z;
    point->y = y;
}
}   // namespace f4m_1401dcb30

// @f4 0x1401dcb50
// LocalMapCamera::FocusOnPosition   localmap.cpp:246
namespace f4m_1401dcb60 {
struct Vector3
{
    float x;
    float y;
    float z;
};

struct Offset010
{
    uint8_t unknown000[0x28];
    Vector3 position;
    Vector3 delta;
};

struct Object
{
    uint8_t unknown000[0x50];
    Offset010* offset010;
};

void LocalMapCamera_FocusOnPosition(Object* object, const Vector3* source)
{
    Offset010* offset010 = object->offset010;
    float dz = source->z - offset010->position.z;
    float dx = source->x - offset010->position.x;
    float dy = source->y - offset010->position.y;
    offset010->delta.z = dz;
    offset010->delta.x = dx;
    offset010->delta.y = dy;
}
}   // namespace f4m_1401dcb60

// @f4 0x1401dcb90
// LocalMapCamera::SetZRotation   localmap.cpp:252
namespace f4m_1401dcba0 {
extern const __m128 DirectX_g_XMIdentityR2;
extern const __m128 DirectX_g_XMNegateX;

class NiCamera;
class NiExtraDataContainer;
class NiNode;
class NiTimeController;
class TESCameraState;
class NiUpdateData;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;

    void Update(NiUpdateData& arData);
};

class NiNode : public NiAVObject
{
};

template <class T>
class BSTPointDefaultOps;

template <class T, class Ops>
class BSTPoint2
{
public:
    T x;
    T y;
};

template <class T, class Ops>
class BSTPoint3
{
public:
    T x;
    T y;
    T z;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class TESCamera
{
public:
    virtual ~TESCamera();

    BSTPoint2<float, BSTPointDefaultOps<float> > RotationInput;
    BSTPoint3<float, BSTPointDefaultOps<float> > TranslationInput;
    float fZoomInput;
    NiPointer<NiNode> spCameraRoot;
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> spCurrentState;
    bool bEnabled;
};

class LocalMapCamera : public TESCamera
{
public:
    void SetZRotation(float afRot);

    class DefaultState;
    NiPoint3 MaxExtent;
    NiPoint3 MinExtent;
    BSTSmartPointer<DefaultState, BSTSmartPointerIntrusiveRefCount> spDefaultState;
    NiPointer<NiCamera> spCamera;
    float fZRotation;
};

class NiUpdateData
{
public:
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

namespace DirectX
{
    void XMScalarSinCos(float* pSin, float* pCos, float Value);
}

static inline void MakeZRotationMatrix(NiMatrix3& arOut, float afAngle)
{
    float fSin;
    float fCos;
    DirectX::XMScalarSinCos(&fSin, &fCos, -afAngle);
    __m128 vSin = _mm_set_ss(fSin);
    __m128 vCos = _mm_set_ss(fCos);
    vCos = _mm_unpacklo_ps(vCos, vSin);
    _mm_store_ps(arOut.m_pEntry[0].m_pt, vCos);
    vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 2, 0, 1));
    vCos = _mm_mul_ps(vCos, DirectX_g_XMNegateX);
    _mm_store_ps(arOut.m_pEntry[1].m_pt, vCos);
    _mm_store_ps(arOut.m_pEntry[2].m_pt, DirectX_g_XMIdentityR2);
}

// src: PC_PDB_2019 0x1401dcba0
void LocalMapCamera::SetZRotation(float afRot)
{
    fZRotation = afRot;

    // Q14: camRotation and updateData share stack slot [rbp-0x50] in the original binary.
    union
    {
        NiMatrix3 camRotation;
        NiUpdateData updateData;
    };

    __m128 zero = _mm_setzero_ps();
    _mm_store_ps(camRotation.m_pEntry[0].m_pt, zero);
    _mm_store_ps(camRotation.m_pEntry[1].m_pt, zero);
    _mm_store_ps(camRotation.m_pEntry[2].m_pt, zero);
    camRotation.m_pEntry[0].v.x = 0.0f;
    camRotation.m_pEntry[1].v.x = 0.0f;
    camRotation.m_pEntry[2].v.x = 1.0f;
    camRotation.m_pEntry[0].v.y = 0.0f;
    camRotation.m_pEntry[1].v.y = 1.0f;
    camRotation.m_pEntry[2].v.y = 0.0f;
    camRotation.m_pEntry[0].v.z = -1.0f;
    camRotation.m_pEntry[1].v.z = 0.0f;
    camRotation.m_pEntry[2].v.z = 0.0f;

    NiMatrix3 zRot;
    MakeZRotationMatrix(zRot, afRot);
    __m128 rot0 = _mm_load_ps(zRot.m_pEntry[0].m_pt);
    __m128 rot1 = _mm_load_ps(zRot.m_pEntry[1].m_pt);
    __m128 rot2 = _mm_load_ps(zRot.m_pEntry[2].m_pt);

    // Q14: match the inlined NiMatrix3::operator* SIMD schedule and NiMatrix3::operator= lane stores.
    __m128 col0 = _mm_load_ps(camRotation.m_pEntry[0].m_pt);
    __m128 col1 = _mm_load_ps(camRotation.m_pEntry[1].m_pt);
    NiPoint4 col0X;
    _mm_store_ps(col0X.m_pt, _mm_mul_ps(_mm_shuffle_ps(col0, col0, 0x00), rot0));
    __m128 out0 = _mm_add_ps(
        _mm_add_ps(_mm_load_ps(col0X.m_pt), _mm_mul_ps(_mm_shuffle_ps(col0, col0, 0x55), rot1)),
        _mm_mul_ps(_mm_shuffle_ps(col0, col0, 0xaa), rot2));
    __m128 out1 = _mm_add_ps(
        _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(col1, col1, 0x00), rot0), _mm_mul_ps(_mm_shuffle_ps(col1, col1, 0x55), rot1)),
        _mm_mul_ps(_mm_shuffle_ps(col1, col1, 0xaa), rot2));
    __m128 col2 = _mm_load_ps(camRotation.m_pEntry[2].m_pt);
    __m128 out2 = _mm_add_ps(
        _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(col2, col2, 0x00), rot0), _mm_mul_ps(_mm_shuffle_ps(col2, col2, 0x55), rot1)),
        _mm_mul_ps(_mm_shuffle_ps(col2, col2, 0xaa), rot2));

    NiMatrix3& localRotate = spCameraRoot.m_pObject->m_kLocal.m_Rotate;
    _mm_store_ss(&localRotate.m_pEntry[0].v.x, out0);
    _mm_store_ss(&localRotate.m_pEntry[1].v.x, out1);
    _mm_store_ss(&localRotate.m_pEntry[0].v.y, _mm_shuffle_ps(out0, out0, 0x55));
    _mm_store_ss(&localRotate.m_pEntry[0].v.z, _mm_shuffle_ps(out0, out0, 0xaa));
    _mm_store_ss(&localRotate.m_pEntry[0].v.w, _mm_shuffle_ps(out0, out0, 0xff));
    _mm_store_ss(&localRotate.m_pEntry[1].v.y, _mm_shuffle_ps(out1, out1, 0x55));
    _mm_store_ss(&localRotate.m_pEntry[1].v.z, _mm_shuffle_ps(out1, out1, 0xaa));
    _mm_store_ss(&localRotate.m_pEntry[1].v.w, _mm_shuffle_ps(out1, out1, 0xff));
    _mm_store_ss(&localRotate.m_pEntry[2].v.x, out2);
    _mm_store_ss(&localRotate.m_pEntry[2].v.y, _mm_shuffle_ps(out2, out2, 0x55));
    _mm_store_ss(&localRotate.m_pEntry[2].v.z, _mm_shuffle_ps(out2, out2, 0xaa));
    _mm_store_ss(&localRotate.m_pEntry[2].v.w, _mm_shuffle_ps(out2, out2, 0xff));

    updateData.fTime = 0.0f;
    updateData.pCamera = 0;
    updateData.Flags = 0;
    updateData.RenderObjects = 0;
    updateData.FadeNodeDepth = 0;
    spCameraRoot.m_pObject->Update(updateData);
}
}   // namespace f4m_1401dcba0

// @f4 0x1401dcd50
// LocalMapCamera::SetExtents   localmap.cpp:279
namespace f4m_1401dcd60 {
extern float DAT_1436da5c8;

uint32_t LocalMapCamera_SetExtents(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x40) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg3);
    *reinterpret_cast<uint32_t*>(arg1 + 0x44) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg3 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x48) = value9;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg3 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4c) = value11;
    const float value13 = DAT_1436da5c8;
    const float value14 = *reinterpret_cast<const float*>(arg1 + 0x40);
    *reinterpret_cast<float*>(arg1 + 0x40) = (value13 + value14);
    return value11;
}
}   // namespace f4m_1401dcd60

// @f4 0x1401dcd90
// LocalMapCamera::SetMinFrustum   localmap.cpp:287
namespace f4m_1401dcda0 {
struct Object;
struct Type1_50;

struct Object
{
	char pad00[0x50];
	Type1_50* p50;
};

struct Type1_50
{
	char pad00[0x44];
	float f44;
	float f48;
};



void LocalMapCamera_SetMinFrustum(Object* apThis, float afArg1, float afArg2)
{
	Type1_50* v0 = apThis->p50;
	apThis->p50->f44 = afArg1 * 0.5f;
	v0->f48 = afArg2 * 0.5f;
}
}   // namespace f4m_1401dcda0

// @f4 0x1401dcdc0
// LocalMapCamera::SetZoom   localmap.cpp:294
namespace f4m_1401dcdd0 {
// LocalMapCamera_SetZoom: sets the float at +0x40 of the object held at +0x50.
// src: reasoned (name unknown)
struct Inner_1401dcdd0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    float    value;  // 40
};

struct Object_1401dcdd0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    Inner_1401dcdd0* inner;  // 50

    void LocalMapCamera_SetZoom(float a_value);
};

void Object_1401dcdd0::LocalMapCamera_SetZoom(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_1401dcdd0

// @f4 0x1401ddea0
// `anonymous namespace'::NearestCellSort   localmap.cpp:76
namespace f4m_1401ddeb0 {
// The cell.  src: PC_PDB_2019
class TESObjectCELL
{
public:
    float GetDistanceFromPoint(const NiPoint3& point);
};

// The reference point holder.  src: reasoned
struct PointHolder
{
    char pad000[0x8b8];
    NiPoint3 m_point;   // 0x8b8
};
extern "C" PointHolder* pPlayer;

// src: reasoned 0x1401ddeb0
int NearestCellSort_f(TESObjectCELL* apCell1, TESObjectCELL* apCell2)
{
    PointHolder* holder = pPlayer;
    float d1 = apCell1->GetDistanceFromPoint(holder->m_point);
    float d2 = apCell2->GetDistanceFromPoint(holder->m_point);
    return (d2 > d1) ? 1 : -1;
}
}   // namespace f4m_1401ddeb0

// @f4 0x1401de6b0
// LocalMapCamera::DefaultState::Begin   localmap.cpp:127
namespace f4m_1401de6c0 {
extern "C" {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
}

// LocalMapCamera's default local-map view state.  src: RTTI (virtual function slot 9)
class LocalMapCamera {
public:
    void DefaultState();

private:
    uint64_t unk00; // 0x00
    uint64_t unk08; // 0x08
    uint64_t unk10; // 0x10
    uint64_t unk18; // 0x18
    uint64_t unk20; // 0x20
    uint64_t unk28; // 0x28
    uint32_t unk30; // 0x30
    float zoom;     // 0x34
    float yaw;      // 0x38
    float pitch;    // 0x3c
    float blend;    // 0x40
};

void LocalMapCamera::DefaultState() {
    zoom = NiPoint3_ZERO;
    yaw = DAT_145c08da4;
    pitch = DAT_145c08da8;
    float& blendRef = blend;
    blendRef = 0.5f;
}
}   // namespace f4m_1401de6c0

// @f4 0x1401de6f0
// RenderLocalMapScene   localmap.cpp:375
namespace f4m_1401de700 {
// src: PC_PDB_2019 0x1401de700
class NiCamera;

namespace BSGraphics
{
    enum SetRenderTargetMode
    {
        SRTM_CLEAR = 0,
        SRTM_RESTORE = 5
    };

    class RenderTargetManager
    {
    public:
        void SetCurrentDepthStencilTarget(int aDepthStencilTarget, SetRenderTargetMode aMode, int aSlice, bool abReadOnly);
        void SetCurrentRenderTarget(int aIndex, int aRenderTarget, SetRenderTargetMode aMode);
        void SetCurrentViewportForceToRenderTargetDimensions();
    };

    class Renderer
    {
    public:
        void Flush();
        void SetClearColor(float afRed, float afGreen, float afBlue, float afAlpha);
        void ClearColor();
        void DoZPrePass(NiCamera* apFirstPersonCamera, NiCamera* apWorldCamera, float afFPNear, float afFPFar,
                        float afNear, float afFar);
    };

    class State
    {
    public:
        void SetCameraData(const NiCamera* apCamera, bool abUseJitter, float afNear, float afFar);
    };

    // Per-context render state shadow; a dirty bit is raised when a mode changes.
    struct RendererShadowState
    {
        uint32_t uiStateUpdateFlags; // 0x00
        char pad04[0xbc];
        uint32_t uiDepthStencilStencilMode; // 0xc0
        char padc4[0xc];
        uint32_t uiDepthStencilDepthMode; // 0xd0
    };

    struct Context
    {
        char pad0000[0x1b70];
        RendererShadowState kShadowState; // 0x1b70
    };
}

extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSGraphics::State BSGraphics_gState;
extern bool DAT_146721bc6;
extern float BSShaderManager_kBackgroundColor;
extern float DAT_146722014;
extern float DAT_146722018;
extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;

namespace BSGraphics
{
    inline RendererShadowState* GetRendererShadowState()
    {
        Context* pContext = BSGraphics_pCurContext;
        return pContext ? &pContext->kShadowState : &BSGraphics_pDefaultContext->kShadowState;
    }

    inline void SetDepthStencilDepthMode(uint32_t aMode)
    {
        RendererShadowState* pState = GetRendererShadowState();
        if (pState->uiDepthStencilDepthMode != aMode)
        {
            pState->uiStateUpdateFlags |= 0x10;
            pState->uiDepthStencilDepthMode = aMode;
        }
    }

    inline void SetDepthStencilStencilMode(uint32_t aMode)
    {
        RendererShadowState* pState = GetRendererShadowState();
        if (pState->uiDepthStencilStencilMode != aMode)
        {
            pState->uiStateUpdateFlags |= 8;
            pState->uiDepthStencilStencilMode = aMode;
        }
    }
}

class BSShaderAccumulator
{
public:
    void RenderOpaqueDecals();
    void RenderBlendedDecals();
    void ClearEffectPasses();
    void RenderBatches(int aGroup, bool abAlpha, int aSubGroup);
    void ClearActivePasses(bool abDrawDecals);
};

void RenderLocalMapScene(NiCamera* apCamera, BSShaderAccumulator* apAccumulator, int aAlbedoSpecRenderTarget,
                         int aNormalRenderTarget, int aDepthStencil)
{
    BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(aDepthStencil, BSGraphics::SRTM_RESTORE, 0, false);
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, aAlbedoSpecRenderTarget, BSGraphics::SRTM_CLEAR);
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(1, aNormalRenderTarget, BSGraphics::SRTM_CLEAR);
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(2, -1, BSGraphics::SRTM_CLEAR);
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(3, -1, BSGraphics::SRTM_CLEAR);
    if (DAT_146721bc6)
    {
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(4, -1, BSGraphics::SRTM_CLEAR);
    }
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(5, -1, BSGraphics::SRTM_CLEAR);
    BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();
    BSGraphics_gRenderer.SetClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    BSGraphics_gRenderer.ClearColor();
    BSGraphics_gRenderer.Flush();
    BSGraphics::SetDepthStencilDepthMode(0);
    BSGraphics_gState.SetCameraData(apCamera, false, 0.0f, 1.0f);
    BSGraphics_gRenderer.DoZPrePass(0, 0, 0.0f, 1.0f, 0.0f, 1.0f);
    apAccumulator->RenderOpaqueDecals();
    apAccumulator->RenderBatches(4, false, -1);
    apAccumulator->RenderBlendedDecals();
    BSGraphics::SetDepthStencilDepthMode(1);
    BSGraphics::SetDepthStencilStencilMode(0);
    BSGraphics_gRenderer.Flush();
    BSGraphics_gRenderer.SetClearColor(BSShaderManager_kBackgroundColor, DAT_146722014, DAT_146722018, 1.0f);
    BSGraphics::SetDepthStencilDepthMode(1);
    apAccumulator->ClearEffectPasses();
    apAccumulator->ClearActivePasses(false);
}
}   // namespace f4m_1401de700

// @f4 0x1401de9d0
// <lambda_74ce9d00abd68d954279d61887a28760>::operator()   localmap.cpp:518
namespace f4m_1401de9e0 {
extern const unsigned char DAT_142c4a948[];  // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155

uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);  // BSTArrayBase::AddUninitialized  // src: PDB 1.10.155

// BSTArray<unsigned __int64, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct LocalMapArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// A local-map cell holds a pointer to its data-component array.  // src: PDB 1.10.155
struct LocalMapCell {
    LocalMapArray* mapArray;  // +0x00
};

// The allocator callback value passed to BSTArrayBase::AddUninitialized.  // src: PDB 1.10.155
struct AllocatorFunctor {
    const void* vftable;
    void* allocator;
};

// <lambda_74ce9d00abd68d954279d61887a28760>::operator()  // src: PDB 1.10.155
uint32_t lambda_74ce9d00_op_call(LocalMapCell* apCell, uint64_t a2)
{
    LocalMapArray* array = apCell->mapArray;
    uint64_t value = a2;
    const void* vtable = DAT_142c4a948;
    uint32_t capacity = array->allocator.capacity;
    AllocatorFunctor functorStorage;
    BSTArrayBase::IAllocatorFunctor* functor = reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functorStorage);
    BSTArrayBase* arrayBase = &array->base;
    uint32_t itemSize = 8;
    functorStorage.vftable = vtable;
    functorStorage.allocator = array;
    uint32_t index = BSTArrayBase_AddUninitialized(arrayBase, *functor, capacity, itemSize);
    if (index != 0xFFFFFFFFu) {
        uint64_t* slot = reinterpret_cast<uint64_t*>(array->allocator.data) + index;
        if (slot != nullptr) {
            *slot = value;
        }
    }
    return 1;
}
}   // namespace f4m_1401de9e0

// @f4 0x1401deef0
// BSTObjectArena<TESObjectCELL *,BSTObjectArenaScrapAlloc,32>::ForEach<<lambda_596895a10f6501c361eb5fcbe5ef314b> >   bstobjectarena.h:401
namespace f4m_1401def00 {
// BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::ForEach
// src: PDB 1.10.155

struct TESObjectCELL;

struct SceneBlock {
    TESObjectCELL* cells[32];
    SceneBlock* next;
};

struct SceneArena {
    void* owner;
    SceneBlock* currentBlock;
    void* heap;
    void* scrap;
    void* ring;
    void* freeList;
    TESObjectCELL** cursor;
    unsigned int remaining;
};

struct AccumulateSceneFunctor {
    int operator()(TESObjectCELL* cell);
};

int AccumulateSceneFunctor_op_call(AccumulateSceneFunctor* self, TESObjectCELL* cell);

inline int AccumulateSceneFunctor::operator()(TESObjectCELL* cell)
{
    return AccumulateSceneFunctor_op_call(this, cell);
}

int BSTObjectArena_ForEach(SceneArena* arena, AccumulateSceneFunctor* functor)
{
    SceneBlock* block = arena->currentBlock;
    unsigned int remaining = arena->remaining;
    TESObjectCELL** cursor = arena->cursor;
    TESObjectCELL** end = block->cells + 32;
    int keepGoing = 1;

    while (remaining != 0) {
        --remaining;
        if (keepGoing != 1)
            break;
        keepGoing = functor->operator()(*cursor);
        ++cursor;
        if (cursor >= end) {
            block = block->next;
            if (block) {
                cursor = block->cells;
                end = block->cells + 32;
            }
        }
    }
    return keepGoing;
}
}   // namespace f4m_1401def00

// @f4 0x1401def80
// BSTObjectArena<TESObjectCELL *,BSTObjectArenaScrapAlloc,32>::ForEach<<lambda_74ce9d00abd68d954279d61887a28760> >   bstobjectarena.h:401
namespace f4m_1401def90 {
class ScrapHeap;
class TESObjectCELL;

// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1401def90Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<TESObjectCELL*> on the heap allocator.
class Unknown1401def90Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(TESObjectCELL* const& item)
    {
        Unknown1401def90Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(TESObjectCELL*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<TESObjectCELL**>(data) + index) TESObjectCELL*(item);
        }
    }
};

// The lambda visited on every cell: collects the cells into an array.
struct Unknown1401def90Lambda {
    BSContainer::ForEachResult operator()(TESObjectCELL* const& apCell) const
    {
        TESObjectCELL* pCell = apCell;
        cells->Add(pCell);
        return BSContainer::kContinue;
    }

    Unknown1401def90Array* cells;
};

// The scrap-heap allocator of an object arena.  src: PC_PDB_2019 BSTObjectArenaScrapAllocBase
class BSTObjectArenaScrapAllocBase {
public:
    ScrapHeap* pScrapHeap;
};

// src: PC_PDB_2019 BSTObjectArenaScrapAlloc
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
};

// BSTObjectArena<TESObjectCELL*, BSTObjectArenaScrapAlloc, 32>: objects kept in pages of 32.
// src: PC_PDB_2019 0x1401def90
class Unknown1401def90Arena : public BSTObjectArenaScrapAlloc {
public:
    // src: PC_PDB_2019 (BSTObjectArena<...>::Page)
    struct Page {
        TESObjectCELL* cBuffer[32];
        Page* pNext;
    };

    // A position in the pages.
    struct Iterator {
        Iterator(Page* apPage, TESObjectCELL** apPos) : pPage(apPage), pPos(apPos), pEnd(apPage->cBuffer + 32) {}
        Iterator& operator++()
        {
            ++pPos;
            if (pPos >= pEnd) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = pPage->cBuffer;
                    pEnd = pPage->cBuffer + 32;
                }
            }
            return *this;
        }

        Page* pPage;
        TESObjectCELL** pPos;
        TESObjectCELL** pEnd;
    };

    // Visits every cell from the head on; stops when the functor does not continue.
    BSContainer::ForEachResult BSTObjectArena_ForEach_2(const Unknown1401def90Lambda& aFunctor) const;

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    TESObjectCELL** pCurrAddPos;
    TESObjectCELL** pCurrHeadPos;
    uint32_t Size;
};

BSContainer::ForEachResult Unknown1401def90Arena::BSTObjectArena_ForEach_2(const Unknown1401def90Lambda& aFunctor) const
{
    Iterator iter(pHead, pCurrHeadPos);
    uint32_t count = Size;
    while (count) {
        --count;
        aFunctor(*iter.pPos);
        ++iter;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1401def90

// @f4 0x1401df440
// `anonymous namespace'::AccumulateSceneFunctor::AccumulateSceneFunctor   localmap.cpp:328
namespace f4m_1401df450 {
extern uint64_t tes_f;
uint64_t TES_GetWorldSpace(uint64_t);

uint64_t * AccumulateSceneFunctor_ctor(uint64_t *argument1,uint64_t argument2)

{
  int64_t value1;
  
  *argument1 = argument2;
  *(uint8_t *)(argument1 + 1) = 1;
  value1 = TES_GetWorldSpace((uint64_t)(tes_f));
  if (value1 != 0) {
    value1 = TES_GetWorldSpace((uint64_t)(tes_f));
    if ((*(uint8_t *)(value1 + 0x88) & 0x40) != 0) {
      *(uint8_t *)(argument1 + 1) = 0;
      return argument1;
    }
  }
  *(uint8_t *)(argument1 + 1) = 1;
  return argument1;
}
}   // namespace f4m_1401df450

// @f4 0x1401df560
// `anonymous namespace'::ScopedCull::ScopedCull   localmap.cpp:60
namespace f4m_1401df570 {
struct SourceObject
{
    long refCount;
    uint8_t unknown00C[0xFC];
    uint8_t flagState;

    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168(uint8_t flag);
};

struct TargetObject
{
    uint8_t unknown000;
    uint8_t unknown001[7];
    SourceObject* unknown008;
};

TargetObject* ScopedCull_ctor(TargetObject* object, SourceObject* source, uint8_t flag)
{
    object->unknown008 = source;
    if (source != NULL)
        _InterlockedIncrement(&source->refCount);
    object->unknown000 = source->flagState & 1;
    source->unknown168(flag);
    return object;
}
}   // namespace f4m_1401df570

// @f4 0x1401df770
// `anonymous namespace'::ScopedCull::~ScopedCull   localmap.cpp:65
namespace f4m_1401df780 {
typedef uint64_t (*MemberCallback1401df780_17)(uint64_t, uint32_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1401df780_4c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1401df780_37 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void ScopedCull_dtor(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value171 = *reinterpret_cast<const uint64_t*>(value131);
    const uint8_t value201 = *reinterpret_cast<const uint8_t*>(arg1);
    (*reinterpret_cast<const MemberCallback1401df780_17*>(value171 + 0x168))(value131, static_cast<uint32_t>(value201));
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value291 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
        const uint32_t atomicValue461 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value291)->value));
        if (!(atomicValue461 != 0)) {
            const uint64_t value521 = *reinterpret_cast<const uint64_t*>(value291);
            reinterpret_cast<DispatchInterface1401df780_37*>(value291)->Invoke();
        }
    }
    const uint64_t value581 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value581 == 0)) {
        const uint32_t atomicValue671 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value581)->value));
        if (!(atomicValue671 != 0)) {
            const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value581);
            reinterpret_cast<DispatchInterface1401df780_4c*>(value581)->Invoke();
        }
    }
}
}   // namespace f4m_1401df780

// @f4 0x1401df8f0
// NiPointer<BSShaderAccumulator>::operator BSShaderAccumulator *   nismartpointer.h:125
namespace f4m_1401df900 {
void *NiPointer_op_convert(void **self)
{
    return *self;
}
}   // namespace f4m_1401df900

// @f4 0x1401df930
// `anonymous namespace'::AccumulateSceneFunctor::operator()   localmap.cpp:337
namespace f4m_1401df940 {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class NiCamera;

// src: PC_PDB_2019 (NiAVObject, reduced)
class NiAVObject
{
public:
    virtual ~NiAVObject();

    bool GetAppCulled() const { return (uiFlags & 1) != 0; }

    // vtable slots 1..44 are not used here
    virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04(); virtual void Slot05();
    virtual void Slot06(); virtual void Slot07(); virtual void Slot08(); virtual void Slot09(); virtual void Slot10();
    virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19(); virtual void Slot20();
    virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24(); virtual void Slot25();
    virtual void Slot26(); virtual void Slot27(); virtual void Slot28(); virtual void Slot29(); virtual void Slot30();
    virtual void Slot31(); virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39(); virtual void Slot40();
    virtual void Slot41(); virtual void Slot42(); virtual void Slot43(); virtual void Slot44();
    virtual void SetAppCulled(bool abAppCulled);   // 45

    char unk08[0x108 - 0x08];
    unsigned long long uiFlags;   // 108
};

// src: PC_PDB_2019 (NiNode, reduced: its child array)
class NiNode : public NiAVObject
{
public:
    NiAVObject* GetAt(unsigned int uiIndex) const
    {
        if (uiIndex < usSize)
            return ppChildren[uiIndex];
        return 0;
    }

    char unk110[0x128 - 0x110];
    NiAVObject** ppChildren;   // 128
    unsigned short usMaxSize;  // 130
    unsigned short usSize;     // 132
};

// src: PC_PDB_2019 (BSCullingProcess, reduced)
class BSCullingProcess
{
public:
    char unk000[0x1f8];
    NiCamera* pCamera;   // 1f8
};

// src: PC_PDB_2019 (BSShaderUtil)
class BSShaderUtil
{
public:
    static void AccumulateScene(NiCamera* apCamera, NiAVObject* apScene, BSCullingProcess& arCuller, bool abFlag);
};

// src: PC_PDB_2019 (TESObjectCELL, reduced)
class TESObjectCELL
{
public:
    NiNode* Get3D() const;
};

namespace
{
// src: PC_PDB_2019 (`anonymous namespace'::AccumulateSceneFunctor, Shared/misc/LocalMap.cpp)
struct AccumulateSceneFunctor
{
    BSContainer::ForEachResult operator()(TESObjectCELL& arCell) const;

    BSCullingProcess* pCuller;   // 00
    bool bIncludeNode2;          // 08
};

// src: PC_PDB_2019 0x1401df940
BSContainer::ForEachResult AccumulateSceneFunctor::operator()(TESObjectCELL& arCell) const
{
    unsigned int renderNodes[4] = { 2, 3, 6, 7 };
    for (unsigned int i = 0; i < 4; ++i) {
        unsigned int uiNode = renderNodes[i];
        if (uiNode == 2 && !bIncludeNode2)
            continue;
        NiNode* pRoot = arCell.Get3D();
        if (!pRoot)
            continue;
        NiAVObject* pChild = pRoot->GetAt(uiNode);
        if (!pChild)
            continue;
        bool bAppCulled = pChild->GetAppCulled();
        pChild->SetAppCulled(false);
        BSShaderUtil::AccumulateScene(pCuller->pCamera, pChild, *pCuller, false);
        pChild->SetAppCulled(bAppCulled);
    }
    return BSContainer::kContinue;
}
}
}   // namespace f4m_1401df940

// @f4 0x1401e0140
// LocalMapCamera::`scalar deleting destructor'
namespace f4m_1401e0150 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    Object3* m50; // +0x50
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void* vf0(int);
    uint8_t pad8[0x8];
    int m10; // +0x10
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c5fc88[];
extern unsigned char DAT_1438cc980[];
void* TESCamera_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* LocalMapCamera_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142c5fc88;
    if (apArg1->m58 != 0)
    {
        Object2* value = apArg1->m58;
        long count0 = _InterlockedDecrement((long*)&apArg1->m58->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m50 != 0)
    {
        Object3* value3 = apArg1->m50;
        if (_InterlockedDecrement((long*)&apArg1->m50->m10) == 0)
        {
            value3->vf0(1);
        }
    }
    TESCamera_dtor(apArg1);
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
}   // namespace f4m_1401e0150

// @f4 0x1401e04c0
// BSTObjectArena<TESObjectCELL *,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1401e04d0 {
// BSTObjectArena_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_1401e04d0

// @f4 0x1401e0640
// ShadowSceneNode::GetDisableLightUpdate   shadowscenenode.h:389
namespace f4m_1401e0650 {
// Stand-in for the object this getter reads. Only the byte at 0x225 is known;
// the preceding region is modelled with named fields at their offsets.
struct Unk1401e0650 {
    uintptr_t unk000;
    uintptr_t unk008;
    uintptr_t unk010;
    uintptr_t unk018;
    uintptr_t unk020;
    uintptr_t unk028;
    uintptr_t unk030;
    uintptr_t unk038;
    uintptr_t unk040;
    uintptr_t unk048;
    uintptr_t unk050;
    uintptr_t unk058;
    uintptr_t unk060;
    uintptr_t unk068;
    uintptr_t unk070;
    uintptr_t unk078;
    uintptr_t unk080;
    uintptr_t unk088;
    uintptr_t unk090;
    uintptr_t unk098;
    uintptr_t unk0a0;
    uintptr_t unk0a8;
    uintptr_t unk0b0;
    uintptr_t unk0b8;
    uintptr_t unk0c0;
    uintptr_t unk0c8;
    uintptr_t unk0d0;
    uintptr_t unk0d8;
    uintptr_t unk0e0;
    uintptr_t unk0e8;
    uintptr_t unk0f0;
    uintptr_t unk0f8;
    uintptr_t unk100;
    uintptr_t unk108;
    uintptr_t unk110;
    uintptr_t unk118;
    uintptr_t unk120;
    uintptr_t unk128;
    uintptr_t unk130;
    uintptr_t unk138;
    uintptr_t unk140;
    uintptr_t unk148;
    uintptr_t unk150;
    uintptr_t unk158;
    uintptr_t unk160;
    uintptr_t unk168;
    uintptr_t unk170;
    uintptr_t unk178;
    uintptr_t unk180;
    uintptr_t unk188;
    uintptr_t unk190;
    uintptr_t unk198;
    uintptr_t unk1a0;
    uintptr_t unk1a8;
    uintptr_t unk1b0;
    uintptr_t unk1b8;
    uintptr_t unk1c0;
    uintptr_t unk1c8;
    uintptr_t unk1d0;
    uintptr_t unk1d8;
    uintptr_t unk1e0;
    uintptr_t unk1e8;
    uintptr_t unk1f0;
    uintptr_t unk1f8;
    uintptr_t unk200;
    uintptr_t unk208;
    uintptr_t unk210;
    uintptr_t unk218;
    uint32_t unk220;
    uint8_t unk224;
    uint8_t unk225;
};

static_assert(offsetof(Unk1401e0650, unk225) == 0x225, "byte field offset");

// Returns the byte flag stored at offset 0x225 of the object.
uint8_t ShadowSceneNode_GetDisableLightUpdate(const Unk1401e0650* obj)
{
    return obj->unk225;
}
}   // namespace f4m_1401e0650

// @f4 0x1401e0650
// ImageSpaceManager::GetEffect   imagespacemanager.h:417
namespace f4m_1401e0660 {
// ImageSpaceManager_GetEffect: returns entry a_index of the pointer array whose data is at +0x18.
// src: reasoned (name unknown)
struct Object_1401e0660 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void**   data;  // 18

    void* ImageSpaceManager_GetEffect(uint32_t a_index);
};

void* Object_1401e0660::ImageSpaceManager_GetEffect(uint32_t a_index)
{
    return data[a_index];
}
}   // namespace f4m_1401e0660

// @f4 0x1401e0990
// BSDistantObjectInstanceRenderer::QInstance   bsdistantobjectinstancerenderer.h:48
namespace f4m_1401e09a0 {
class EffectManager;
struct MemoryManager;

extern EffectManager* BSDistantObjectInstanceRenderer_pInstance;
extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

EffectManager* BSDistantObjectInstanceRenderer_ctor(void* memory);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateEffectManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, 0x80, 0, false);
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

EffectManager* BSDistantObjectInstanceRenderer_QInstance()
{
    AllocationContextScope scope;
    scope.Enter(0x54);

    EffectManager* manager = BSDistantObjectInstanceRenderer_pInstance;
    if (!manager)
    {
        void* memory = AllocateEffectManager();
        if (memory)
        {
            manager = BSDistantObjectInstanceRenderer_ctor(memory);
            scope.Leave();
            BSDistantObjectInstanceRenderer_pInstance = manager;
            return manager;
        }
        BSDistantObjectInstanceRenderer_pInstance = 0;
        scope.Leave();
        return 0;
    }

    scope.Leave();
    return manager;
}
}   // namespace f4m_1401e09a0

// @f4 0x1401e0c70
// ImageSpaceShaderParam::ResizeConstantGroup   imagespaceshaderparam.h:39
namespace f4m_1401e0c80 {
// Private stand-in for the part of this parameter class this function touches.
struct ImageSpaceShaderParam1401e0c80 {
    uint8_t unk00[0x30];
    float* pfVertexConstantGroup;   // +0x30
    int iVSize;                     // +0x38
    uint8_t unk3c[4];
    float* pfPixelConstantGroup;    // +0x40
    int iPSize;                     // +0x48
};

struct MemoryManager1401e0c80 { uint8_t unk00[0x100]; };
extern "C" MemoryManager1401e0c80 DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t etMemContextS;

extern "C" void MemoryManager_UpdateInitState(void* manager, void* initFence);
extern "C" void MemoryManager_Deallocate(void* manager, void* ptr, bool value);
extern "C" void* MemoryManager_Allocate(void* manager, size_t size, int alignment, bool value);

inline bool NeedsInitState1401e0c80() { return DAT_1438cce00 != 2; }
inline void UpdateInitState1401e0c80()
{
    if (NeedsInitState1401e0c80())
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
}
inline void Deallocate1401e0c80(void* ptr)
{
    MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
}
inline void* operator new[](size_t size)
{
    UpdateInitState1401e0c80();
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

struct TlsScope1401e0c80 {
    uint32_t saved;
    TlsScope1401e0c80() : saved(etMemContextS) { etMemContextS = 0x1f; }
    ~TlsScope1401e0c80() { etMemContextS = saved; }
};

// src: PC_PDB_2019 0x1401e0c80
void ImageSpaceShaderParam_ResizeConstantGroup(ImageSpaceShaderParam1401e0c80* param, int aiVSize, int aiPSize)
{
    TlsScope1401e0c80 scope;

    void* oldVertex = param->pfVertexConstantGroup;
    UpdateInitState1401e0c80();
    Deallocate1401e0c80(oldVertex);

    void* oldPixel = param->pfPixelConstantGroup;
    UpdateInitState1401e0c80();
    Deallocate1401e0c80(oldPixel);

    if (aiVSize > 0) {
        float* newPtr = new float[aiVSize * 4];
        param->iVSize = aiVSize;
        param->pfVertexConstantGroup = newPtr;
    }

    if (aiPSize > 0) {
        float* newPtr = new float[aiPSize * 4];
        param->iPSize = aiPSize;
        param->pfPixelConstantGroup = newPtr;
    }

}
}   // namespace f4m_1401e0c80

// @f4 0x1401e0e10
// BSEffectShaderProperty::SetBaseColor   bseffectshaderproperty.h:213
namespace f4m_1401e0e20 {
uint32_t BSEffectShaderProperty_SetBaseColor(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(value1 + 0x48) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(value4 + 0x4c) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(value7 + 0x50) = value8;
    return value8;
}
}   // namespace f4m_1401e0e20

// @f4 0x1401e0e50
// BSCullingProcess::SetCullMode   bscullingprocess.h:403
namespace f4m_1401e0e60 {
struct Obj {
    char m_pad[0x158];
    int m_value;
};

void BSCullingProcess_SetCullMode(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_1401e0e60

// @f4 0x1401e0e80
// ShadowSceneNode::SetDisableLightUpdate   shadowscenenode.h:390
namespace f4m_1401e0e90 {
struct Obj {
    char m_pad[0x225];
    unsigned char m_value;
};

void ShadowSceneNode_SetDisableLightUpdate(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1401e0e90

// @f4 0x1401e0f10
// LocalMapCamera::DefaultState::SetInitialPosition   localmap.cpp:102
namespace f4m_1401e0f20 {
// LocalMapCamera_DefaultState_SetInitialPosition: copies the given three floats (a point) into +0x28.
// src: reasoned (name unknown)
struct Point3_1401e0f20 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

struct Object_1401e0f20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Point3_1401e0f20 point;  // 28

    void LocalMapCamera_DefaultState_SetInitialPosition(const Point3_1401e0f20& a_point);
};

void Object_1401e0f20::LocalMapCamera_DefaultState_SetInitialPosition(const Point3_1401e0f20& a_point)
{
    point = a_point;
}
}   // namespace f4m_1401e0f20

// @f4 0x1401e0f30
// LocalMapCamera::DefaultState::SetMinFrustum   localmap.cpp:104
namespace f4m_1401e0f40 {
struct Object;

struct Object
{
	char pad00[0x44];
	float f44;
	float f48;
};



void LocalMapCamera_DefaultState_SetMinFrustum(Object* apThis, float afArg1, float afArg2)
{
	apThis->f44 = afArg1 * 0.5f;
	apThis->f48 = afArg2 * 0.5f;
}
}   // namespace f4m_1401e0f40

// @f4 0x1401e0fe0
// LocalMapCamera::DefaultState::SetTranslation   localmap.cpp:106
namespace f4m_1401e0ff0 {
// LocalMapCamera_DefaultState_SetTranslation: copies the given three floats (a point) into +0x34.
// src: reasoned (name unknown)
struct Point3_1401e0ff0 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

struct Object_1401e0ff0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint32_t unk30;  // 30
    Point3_1401e0ff0 point;  // 34

    void LocalMapCamera_DefaultState_SetTranslation(const Point3_1401e0ff0& a_point);
};

void Object_1401e0ff0::LocalMapCamera_DefaultState_SetTranslation(const Point3_1401e0ff0& a_point)
{
    point = a_point;
}
}   // namespace f4m_1401e0ff0

// @f4 0x1401e1010
// LocalMapCamera::DefaultState::SetZoom   localmap.cpp:105
namespace f4m_1401e1020 {
// LocalMapCamera_DefaultState_SetZoom: float setter at offset 0x40.
// src: reasoned â€” movss setter shape.
struct Self1401e1020 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    float value;
};
void LocalMapCamera_DefaultState_SetZoom(Self1401e1020* self, float v) { self->value = v; }
}   // namespace f4m_1401e1020

// @f4 0x1429b2b30
// `anonymous namespace'::`dynamic initializer for 'BackgroundColor''   localmap.cpp:54
namespace f4m_1429b2b40 {
float powf_f(float, float, uint64_t, uint64_t);

extern float DAT_142c5fdb4;
extern float DAT_142c4b1a0;
extern float BackgroundColor_f;
extern float DAT_1458de3dc;
extern float DAT_1458de3e0;

float init_BackgroundColor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const float value1 = DAT_142c5fdb4;
    const float value2 = DAT_142c4b1a0;
    const float value3 = powf_f(value2, value1, arg3, arg4);
    BackgroundColor_f = value3;
    DAT_1458de3dc = value3;
    DAT_1458de3e0 = value3;
    return value3;
}
}   // namespace f4m_1429b2b40

// @f4 0x1429b2c40
// `anonymous namespace'::`dynamic initializer for 'fLocalCameraFarPlane''   localmap.cpp:52
namespace f4m_1429b2c50 {
extern float DAT_1436da5c8;
extern float fLocalCameraFarPlane_f;

void init_fLocalCameraFarPlane()
{
    fLocalCameraFarPlane_f = DAT_1436da5c8;
}
}   // namespace f4m_1429b2c50
