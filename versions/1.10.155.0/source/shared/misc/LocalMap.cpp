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

// @f4 0x1401dc710
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1401dc720 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1401dc720

// @f4 0x1401dc730
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1401dc740 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1401dc740

// @f4 0x1401dc770
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1401dc780 {
struct FormHandle {
    uint32_t id;

    FormHandle* lambda_3917b636_ctor(const FormHandle& source);
};

FormHandle* FormHandle::lambda_3917b636_ctor(const FormHandle& source)
{
    id = source.id;
    return this;
}
}   // namespace f4m_1401dc780

// @f4 0x1401dc780
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401dc790 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401dc790

// @f4 0x1401dc7d0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401dc7e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401dc7e0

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

// @f4 0x1401deab0
// <lambda_74f3a443dc0649fadcdc361726392fb4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401deac0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_74f3a443_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401deac0

// @f4 0x1401deb30
// <lambda_5f642e28365856b3afaa45492672a4a2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401deb40 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_5f642e28_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401deb40

// @f4 0x1401debc0
// <lambda_40adb58372e2605e02d65edb73c81ff2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401debd0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_40adb583_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401debd0

// @f4 0x1401debe0
// <lambda_40adb58372e2605e02d65edb73c81ff2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401debf0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_40adb583(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1401debf0

// @f4 0x1401dec30
// <lambda_6147eef87f903237ccafb47aa37e282d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401dec40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6147eef8_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401dec40

// @f4 0x1401dec80
// <lambda_6147eef87f903237ccafb47aa37e282d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401dec90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6147eef8(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401dec90

// @f4 0x1401ded40
// ArrayPartitionRecursive<TESObjectCELL *,int (__cdecl*)(TESObjectCELL *,TESObjectCELL *),BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_1401ded50 {
class TESObjectCELL;

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef TESObjectCELL* ItemPtr;
typedef int (*ItemOrder)(TESObjectCELL*, TESObjectCELL*);

// src: PC_PDB_2019 0x1401ded50
template <>
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSTArrayHeapAllocator>(
    BSTArray<ItemPtr,BSTArrayHeapAllocator>& arArray, const ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace f4m_1401ded50

// @f4 0x1401dee30
// ArrayQuickSortRecursive<TESObjectCELL *,int (__cdecl*)(TESObjectCELL *,TESObjectCELL *),BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_1401dee40 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_f(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_f(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_1401dee40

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

// @f4 0x1401df070
// GridCellArray::ForEachAttachedCell<`anonymous namespace'::AccumulateSceneFunctor>   gridcell.h:118
namespace f4m_1401df080 {
// GridCellArray_ForEachAttachedCell: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to AccumulateSceneFunctor_op_call
// with the visitor, as long as it answers 1. When a start occupant is given, the walk begins at it (the occupants
// before it are passed over). Returns the last answer, 1 when the grid is empty. The grid, its occupants and the
// visitor are private stand-ins in own words.

struct Occupant
{
    uint8_t unknown000[0x44];
    uint8_t kind;
};

struct Grid
{
    uint8_t unknown000[0x10];
    uint32_t dimension;
};

class Visitor;

Occupant** GridCellArray_Get(Grid* grid, uint32_t column, uint32_t row);
uint32_t AccumulateSceneFunctor_op_call(Visitor* visitor, Occupant* occupant);

uint32_t GridCellArray_ForEachAttachedCell(Grid* grid, Visitor* visitor, Occupant* start)
{
    uint32_t result = 1;
    for (uint32_t column = 0; column < grid->dimension && result == 1; ++column)
    {
        for (uint32_t row = 0; row < grid->dimension && result == 1; ++row)
        {
            Occupant* occupant = *GridCellArray_Get(grid, column, row);
            if (occupant && occupant->kind == 8)
            {
                if (start)
                {
                    if (start != occupant)
                        continue;
                    start = 0;
                }
                result = AccumulateSceneFunctor_op_call(visitor, occupant);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401df080

// @f4 0x1401df120
// GridCellArray::ForEachAttachedCell<BuildOverlayFunctor>   gridcell.h:118
namespace f4m_1401df130 {
// GridCellArray_ForEachAttachedCell_2: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to BuildOverlayFunctor_op_call
// with the visitor, as long as it answers 1. When a start occupant is given, the walk begins at it (the occupants
// before it are passed over). Returns the last answer, 1 when the grid is empty. The grid, its occupants and the
// visitor are private stand-ins in own words.

struct Occupant
{
    uint8_t unknown000[0x44];
    uint8_t kind;
};

struct Grid
{
    uint8_t unknown000[0x10];
    uint32_t dimension;
};

class Visitor;

Occupant** GridCellArray_Get(Grid* grid, uint32_t column, uint32_t row);
uint32_t BuildOverlayFunctor_op_call(Visitor* visitor, Occupant* occupant);

uint32_t GridCellArray_ForEachAttachedCell_2(Grid* grid, Visitor* visitor, Occupant* start)
{
    uint32_t result = 1;
    for (uint32_t column = 0; column < grid->dimension && result == 1; ++column)
    {
        for (uint32_t row = 0; row < grid->dimension && result == 1; ++row)
        {
            Occupant* occupant = *GridCellArray_Get(grid, column, row);
            if (occupant && occupant->kind == 8)
            {
                if (start)
                {
                    if (start != occupant)
                        continue;
                    start = 0;
                }
                result = BuildOverlayFunctor_op_call(visitor, occupant);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401df130

// @f4 0x1401df1d0
// TES::ForEachLoadedCell<`anonymous namespace'::AccumulateSceneFunctor>   tes.h:522
namespace f4m_1401df1e0 {
// addr: 0x140cf5760

namespace BSContainer
{
enum ForEachResult_140cf5760 { kStop = 0, kContinue = 1 };
}

struct LoadedCellLambda_140cf5760
{
    char data[8];
};

class TESObjectCELL_140cf5760
{
public:
    char pad00[0x44];
    uint8_t cCellState;
    bool IsAttached() const { return cCellState == 8; }
};

class GridCellArray_140cf5760;
BSContainer::ForEachResult_140cf5760 GridCellArray_ForEachAttachedCell(GridCellArray_140cf5760* apGrid, const LoadedCellLambda_140cf5760& arFunc);   // GridCellArray::ForEachAttachedCell
BSContainer::ForEachResult_140cf5760 AccumulateSceneFunctor_op_call(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apCell);   // lambda operator()

class TES_140cf5760
{
public:
    BSContainer::ForEachResult_140cf5760 TES_ForEachLoadedCell(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apStartCell) const;

    char pad00[0x18];
    GridCellArray_140cf5760* pGridCellA;
    char pad20[0x58 - 0x20];
    TESObjectCELL_140cf5760* pInteriorCell;
};

extern TES_140cf5760* tes_f;
TESObjectCELL_140cf5760* TES_GetSkyCell(const TES_140cf5760* apTES);   // TES::GetSkyCell

// src: public PC_PDB_2019 0x140cf5760 TES::ForEachLoadedCell
BSContainer::ForEachResult_140cf5760 TES_140cf5760::TES_ForEachLoadedCell(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apStartCell) const
{
    BSContainer::ForEachResult_140cf5760 result;
    TESObjectCELL_140cf5760* cell = tes_f->pInteriorCell;
    if (cell)
        result = AccumulateSceneFunctor_op_call(arFunc, cell);
    else
    {
        result = GridCellArray_ForEachAttachedCell(pGridCellA, arFunc);
        if (result == BSContainer::kContinue)
        {
            cell = TES_GetSkyCell(this);
            if (cell && cell->IsAttached())
                result = AccumulateSceneFunctor_op_call(arFunc, cell);
        }
    }
    return result;
}
}   // namespace f4m_1401df1e0

// @f4 0x1401df260
// TES::ForEachLoadedCell<BuildOverlayFunctor>   tes.h:522
namespace f4m_1401df270 {
// addr: 0x140cf5760

namespace BSContainer
{
enum ForEachResult_140cf5760 { kStop = 0, kContinue = 1 };
}

struct LoadedCellLambda_140cf5760
{
    char data[8];
};

class TESObjectCELL_140cf5760
{
public:
    char pad00[0x44];
    uint8_t cCellState;
    bool IsAttached() const { return cCellState == 8; }
};

class GridCellArray_140cf5760;
BSContainer::ForEachResult_140cf5760 GridCellArray_ForEachAttachedCell_2(GridCellArray_140cf5760* apGrid, const LoadedCellLambda_140cf5760& arFunc);   // GridCellArray::ForEachAttachedCell
BSContainer::ForEachResult_140cf5760 BuildOverlayFunctor_op_call(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apCell);   // lambda operator()

class TES_140cf5760
{
public:
    BSContainer::ForEachResult_140cf5760 TES_ForEachLoadedCell_2(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apStartCell) const;

    char pad00[0x18];
    GridCellArray_140cf5760* pGridCellA;
    char pad20[0x58 - 0x20];
    TESObjectCELL_140cf5760* pInteriorCell;
};

extern TES_140cf5760* tes_f;
TESObjectCELL_140cf5760* TES_GetSkyCell(const TES_140cf5760* apTES);   // TES::GetSkyCell

// src: public PC_PDB_2019 0x140cf5760 TES::ForEachLoadedCell
BSContainer::ForEachResult_140cf5760 TES_140cf5760::TES_ForEachLoadedCell_2(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apStartCell) const
{
    BSContainer::ForEachResult_140cf5760 result;
    TESObjectCELL_140cf5760* cell = tes_f->pInteriorCell;
    if (cell)
        result = BuildOverlayFunctor_op_call(arFunc, cell);
    else
    {
        result = GridCellArray_ForEachAttachedCell_2(pGridCellA, arFunc);
        if (result == BSContainer::kContinue)
        {
            cell = TES_GetSkyCell(this);
            if (cell && cell->IsAttached())
                result = BuildOverlayFunctor_op_call(arFunc, cell);
        }
    }
    return result;
}
}   // namespace f4m_1401df270

// @f4 0x1401df2f0
// QuickSort<TESObjectCELL *,int (__cdecl*)(TESObjectCELL *,TESObjectCELL *),BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_1401df300 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_f(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_f(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_f(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_f(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_1401df300

// @f4 0x1401df370
// BSTArray<TESObjectCELL *,BSTArrayHeapAllocator>::BSTArray<TESObjectCELL *,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_1401df380 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_ctor(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_1401df380

// @f4 0x1401df3d0
// BSTObjectArena<TESObjectCELL *,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<TESObjectCELL *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_1401df3e0 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1401df3e0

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

// @f4 0x1401df5d0
// BSTObjectArena<TESObjectCELL *,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<TESObjectCELL *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_1401df5e0 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace f4m_1401df5e0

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

// @f4 0x1401df7e0
// BSTSmartPointer<LocalMapCamera::DefaultState,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1401df7f0 {
struct RefObject
{
    virtual void unknown000(uint32_t decrement) = 0;
    uint8_t unknown008[0x8];
    long refCount;
};

struct RefPointerSlot
{
    RefObject* pointer;
};

RefPointerSlot* BSTSmartPointer_op_assign(RefPointerSlot* self, RefObject* source)
{
    RefObject* previous = self->pointer;
    if (source != previous)
    {
        if (source != NULL)
            _InterlockedIncrement(&source->refCount);
        self->pointer = source;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
                previous->unknown000(1);
        }
    }
    return self;
}
}   // namespace f4m_1401df7f0

// @f4 0x1401df820
// BSTSmartPointer<TESCameraState,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1401df830 {
struct RefObject
{
    virtual void unknown000(uint32_t decrement) = 0;
    uint8_t unknown008[0x8];
    long refCount;
};

struct RefPointerSlot
{
    RefObject* pointer;
};

RefPointerSlot* BSTSmartPointer_op_assign_2(RefPointerSlot* self, RefObject* source)
{
    RefObject* previous = self->pointer;
    if (source != previous)
    {
        if (source != NULL)
            _InterlockedIncrement(&source->refCount);
        self->pointer = source;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
                previous->unknown000(1);
        }
    }
    return self;
}
}   // namespace f4m_1401df830

// @f4 0x1401df860
// NiPointer<BSShaderAccumulator>::operator=   nismartpointer.h:155
namespace f4m_1401df870 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1401df870

// @f4 0x1401df8a0
// NiPointer<NiCamera>::operator=   nismartpointer.h:155
namespace f4m_1401df8b0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1401df8b0

// @f4 0x1401df8f0
// NiPointer<BSShaderAccumulator>::operator BSShaderAccumulator *   nismartpointer.h:125
namespace f4m_1401df900 {
void *NiPointer_op_convert(void **self)
{
    return *self;
}
}   // namespace f4m_1401df900

// @f4 0x1401df900
// BSTSmartPointer<LocalMapCamera::DefaultState,BSTSmartPointerIntrusiveRefCount>::operator->   bstsmartpointer.h:255
namespace f4m_1401df910 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1401df910 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTSmartPointer_op_arrow(Owner_1401df910* p) { return p->value; }
}   // namespace f4m_1401df910

// @f4 0x1401df910
// BSTSmartPointer<TESCameraState,BSTSmartPointerIntrusiveRefCount>::operator->   bstsmartpointer.h:255
namespace f4m_1401df920 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1401df920 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTSmartPointer_op_arrow_2(Owner_1401df920* p) { return p->value; }
}   // namespace f4m_1401df920

// @f4 0x1401df920
// NiPointer<BSShaderAccumulator>::operator->   nismartpointer.h:137
namespace f4m_1401df930 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1401df930 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_op_arrow(Owner_1401df930* p) { return p->value; }
}   // namespace f4m_1401df930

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

// @f4 0x1401e00a0
// BSInputEventUser::`scalar deleting destructor'
namespace f4m_1401e00b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5fba8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSInputEventUser_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5fba8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1401e00b0

// @f4 0x1401e00f0
// LocalMapCamera::DefaultState::`scalar deleting destructor'
namespace f4m_1401e0100 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5fba8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* LocalMapCamera_DefaultState_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5fba8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1401e0100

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

// @f4 0x1401e01e0
// TESCameraState::`scalar deleting destructor'
namespace f4m_1401e01f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5fba8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESCameraState_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5fba8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1401e01f0

// @f4 0x1401e0270
// BSTArray<TESObjectCELL *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1401e0280 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1401e0280

// @f4 0x1401e02d0
// BSTArray<TESObjectCELL *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401e02e0 {
struct TESObjectCELL;  // TESObjectCELL

// BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>
struct TESObjectCELLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESObjectCELLPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectCELL*));
}
}   // namespace f4m_1401e02e0

// @f4 0x1401e0310
// BSGraphics::Renderer::AlphaBlendStateSetWriteMode   bsgraphicsrenderer.inl:352
namespace f4m_1401e0320 {
// The thread-local object at .tls offset 0xb20.  src: reasoned name
extern "C" __declspec(thread) void* BSGraphics_pCurContext;

// The process-wide fallback object.  src: reasoned name
extern "C" void* BSGraphics_pDefaultContext;

// The settings sub-object.  src: reasoned name
struct Obj
{
    unsigned int m_uFlags;   // 0x00
    char pad004[0xcc];
    int m_iMode;             // 0xd0
};

// The settings of the current object.  src: reasoned name
__forceinline Obj* GetSettings()
{
    char* base = (char*)BSGraphics_pCurContext;
    if (base)
        return (Obj*)(base + 0x1b70);
    return (Obj*)((char*)BSGraphics_pDefaultContext + 0x1b70);
}

// Sets the mode on the current object, marking it dirty.
// src: reasoned name
void BSGraphics_Renderer_AlphaBlendStateSetWriteMode(void* self, int a2)
{
    Obj* s = GetSettings();
    if (s->m_iMode != a2)
    {
        s->m_uFlags |= 0x10;
        s->m_iMode = a2;
    }
}
}   // namespace f4m_1401e0320

// @f4 0x1401e0360
// TESCameraState::Begin   tescamerastate.h:36
namespace f4m_1401e0370 {
// Does nothing (an empty override or callback).
void TESCameraState_Begin()
{
}
}   // namespace f4m_1401e0370

// @f4 0x1401e0370
// BSTObjectArena<TESObjectCELL *,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_1401e0380 {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_Clear(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace f4m_1401e0380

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

// @f4 0x1401e05c0
// BSGraphics::Renderer::DepthStencilStateSetDepthMode   bsgraphicsrenderer.inl:374
namespace f4m_1401e05d0 {
struct Renderer;

struct RenderState
{
    uint32_t dirtyFlags;

    uint32_t& CachedMode()
    {
        const size_t modeOffset = 0xa8;
        return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(this) + modeOffset);
    }
};

struct RenderContext
{
    RenderState& State()
    {
        const size_t stateOffset = 0x1b70;
        return *reinterpret_cast<RenderState*>(reinterpret_cast<char*>(this) + stateOffset);
    }
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

void BSGraphics_Renderer_DepthStencilStateSetDepthMode(Renderer*, uint32_t mode)
{
    RenderContext* context = BSGraphics_pCurContext;
    RenderState& state = context ? context->State() : BSGraphics_pDefaultContext->State();
    if (state.CachedMode() != mode)
    {
        const uint32_t modeChanged = 4;
        state.dirtyFlags |= modeChanged;
        state.CachedMode() = mode;
    }
}
}   // namespace f4m_1401e05d0

// @f4 0x1401e0610
// BSDistantObjectInstanceRenderer::Enable   bsdistantobjectinstancerenderer.h:43
namespace f4m_1401e0620 {
struct ByteHolder
{
    uint64_t unk00;
    uint64_t unk08;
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
    uint8_t unk70;
};

void BSDistantObjectInstanceRenderer_Enable(ByteHolder *self, uint8_t value)
{
    self->unk70 = value;
}
}   // namespace f4m_1401e0620

// @f4 0x1401e0620
// TESCameraState::End   tescamerastate.h:37
namespace f4m_1401e0630 {
class TESCameraState;

// src: RTTI and CommonLibF4, TESCameraState::End, slot 0x0A.
extern "C" void TESCameraState_End(TESCameraState*)
{
}
}   // namespace f4m_1401e0630

// @f4 0x1401e0630
// NiTArray<ImageSpaceEffect *,NiTMallocInterface<ImageSpaceEffect *> >::GetAt   nitarray.inl:144
namespace f4m_1401e0640 {
void** NiTArray_GetAt(void** apThis, unsigned int auiIndex)
{
	return reinterpret_cast<void**>(apThis[1]) + auiIndex;
}
}   // namespace f4m_1401e0640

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

// @f4 0x1401e0660
// BSFadeNode::GetFadeEnabled   bsfadenode.h:172
namespace f4m_1401e0670 {
extern uint8_t BSFadeNode_bFadeEnabled;

uint32_t BSFadeNode_GetFadeEnabled()
{
    return BSFadeNode_bFadeEnabled;
}
}   // namespace f4m_1401e0670

// @f4 0x1401e0670
// BSTSmartPointer<LocalMapCamera::DefaultState,BSTSmartPointerIntrusiveRefCount>::GetPtr   bstsmartpointer.h:76
namespace f4m_1401e0680 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1401e0680 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTSmartPointer_GetPtr(Owner_1401e0680* p) { return p->value; }
}   // namespace f4m_1401e0680

// @f4 0x1401e0680
// BSGraphics::GetRendererShadowState   bsgraphicsrenderer.inl:61
namespace f4m_1401e0690 {
extern __declspec(thread) uint64_t BSGraphics_pCurContext;
extern uint64_t BSGraphics_pDefaultContext;

uint64_t BSGraphics_GetRendererShadowState()
{
    const uint64_t value241 = BSGraphics_pCurContext;
    if (value241 != 0) {
        return (value241 + 0x1b70);
    } else {
        const uint64_t value331 = BSGraphics_pDefaultContext;
        return (value331 + 0x1b70);
    }
}
}   // namespace f4m_1401e0690

// @f4 0x1401e06b0
// TESCameraState::GetRotation   tescamerastate.h:40
namespace f4m_1401e06c0 {
struct CameraRotation {
    uint32_t x;
    uint32_t y;
    uint32_t z;
    uint32_t w;
};

extern uint32_t NiQuaternion_ZERO;
extern uint32_t DAT_145c0a03c;
extern uint32_t DAT_145c0a040;
extern uint32_t DAT_145c0a044;

void TESCameraState_GetRotation(const void*, CameraRotation* rotation)
{
    rotation->x = NiQuaternion_ZERO;
    rotation->y = DAT_145c0a03c;
    rotation->z = DAT_145c0a040;
    rotation->w = DAT_145c0a044;
}
}   // namespace f4m_1401e06c0

// @f4 0x1401e06e0
// TESCameraState::GetTranslation   tescamerastate.h:41
namespace f4m_1401e06f0 {
// A camera state's translation: the zero point.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


extern NiPoint3 NiPoint3_ZERO;           // the zero point

// src: RTTI (TESCameraState); the target is its GetTranslation (src: CommonLibF4 TESCamera.h, slot 0D).
class TESCameraState
{
public:
    void TESCameraState_GetTranslation(NiPoint3& translation) const;
};

void TESCameraState::TESCameraState_GetTranslation(NiPoint3& translation) const
{
    translation.x = NiPoint3_ZERO.x;
    translation.y = NiPoint3_ZERO.y;
    translation.z = NiPoint3_ZERO.z;
}
}   // namespace f4m_1401e06f0

// @f4 0x1401e0710
// BSInputEventUser::HandleEvent   bsinputevent.h:403
namespace f4m_1401e0720 {
class InputEvent;
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 08: button events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 8 of BSInputEventUser
void BSInputEventUser::OnButtonEvent(const ButtonEvent*)
{
}
}   // namespace f4m_1401e0720

// @f4 0x1401e0720
// BSInputEventUser::HandleEvent   bsinputevent.h:404
namespace f4m_1401e0730 {
class InputEvent;
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 07: character (text input) events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 7 of BSInputEventUser
void BSInputEventUser::OnCharacterEvent(const CharacterEvent*)
{
}
}   // namespace f4m_1401e0730

// @f4 0x1401e0730
// BSInputEventUser::HandleEvent   bsinputevent.h:406
namespace f4m_1401e0740 {
class InputEvent;
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 05: cursor move events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 5 of BSInputEventUser
void BSInputEventUser::OnCursorMoveEvent(const CursorMoveEvent*)
{
}
}   // namespace f4m_1401e0740

// @f4 0x1401e0740
// BSInputEventUser::HandleEvent   bsinputevent.h:408
namespace f4m_1401e0750 {
class InputEvent;
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 08: button events are ignored unless a subclass overrides this.

// Vtable slot 03: device connect events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 3 of BSInputEventUser
void BSInputEventUser::OnDeviceConnectEvent(const DeviceConnectEvent*)
{
}
}   // namespace f4m_1401e0750

// @f4 0x1401e0750
// BSInputEventUser::HandleEvent   bsinputevent.h:409
namespace f4m_1401e0760 {
class InputEvent;
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 08: button events are ignored unless a subclass overrides this.

// Vtable slot 02: Kinect events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 2 of BSInputEventUser
void BSInputEventUser::OnKinectEvent(const KinectEvent*)
{
}
}   // namespace f4m_1401e0760

// @f4 0x1401e0760
// BSInputEventUser::HandleEvent   bsinputevent.h:405
namespace f4m_1401e0770 {
class InputEvent;
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 06: mouse move events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 6 of BSInputEventUser
void BSInputEventUser::OnMouseMoveEvent(const MouseMoveEvent*)
{
}
}   // namespace f4m_1401e0770

// @f4 0x1401e0770
// BSInputEventUser::HandleEvent   bsinputevent.h:407
namespace f4m_1401e0780 {
class InputEvent;
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 04: thumbstick events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 4 of BSInputEventUser
void BSInputEventUser::OnThumbstickEvent(const ThumbstickEvent*)
{
}
}   // namespace f4m_1401e0780

// @f4 0x1401e0780
// BSTArray<TESObjectCELL *,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1401e0790 {
// BSTArray_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 8-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1401e0790 {
    void BSTArray_InitialReserve(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array_1401e0790::BSTArray_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 8);
}
}   // namespace f4m_1401e0790

// @f4 0x1401e07c0
// NiColor::Linearize   nicolor.inl:150
namespace f4m_1401e07d0 {
float powf_f(float, float);

extern float DAT_142c5fdb4;

uint64_t NiColor_Linearize(uint64_t arg1, uint64_t arg2)
{
    const float value1 = DAT_142c5fdb4;
    const float value2 = *reinterpret_cast<const float*>(arg1);
    const float callResult1 = powf_f(value2, value1);
    const float value4 = DAT_142c5fdb4;
    *reinterpret_cast<float*>(arg2) = callResult1;
    const float value6 = *reinterpret_cast<const float*>(arg1 + 0x4);
    const float callResult2 = powf_f(value6, value4);
    const float value8 = DAT_142c5fdb4;
    *reinterpret_cast<float*>(arg2 + 0x4) = callResult2;
    const float value10 = *reinterpret_cast<const float*>(arg1 + 0x8);
    const float callResult3 = powf_f(value10, value8);
    *reinterpret_cast<float*>(arg2 + 0x8) = callResult3;
    return arg2;
}
}   // namespace f4m_1401e07d0

// @f4 0x1401e0830
// TESCameraState::LoadGame   tescamerastate.h:44
namespace f4m_1401e0840 {
// Does nothing (an empty override or callback).
void TESCameraState_LoadGame()
{
}
}   // namespace f4m_1401e0840

// @f4 0x1401e0840
// NiMatrix3::MultiplyTranspose   nimatrix3.inl:419
namespace f4m_1401e0850 {
// src: PC_PDB_2019 0x1401e0850 (NiMatrix3)
class NiMatrix3
{
public:
    float m_pEntry[12];

    void NiMatrix3_MultiplyTranspose(const NiPoint3& arSrc, NiPoint3& arDest) const;
};

// NiMatrix3::MultiplyTranspose  // src: PC_PDB_2019 0x1401e0850
void NiMatrix3::NiMatrix3_MultiplyTranspose(const NiPoint3& arSrc, NiPoint3& arDest) const
{
    float fResX = arSrc.x * m_pEntry[0] + arSrc.y * m_pEntry[1] + arSrc.z * m_pEntry[2];
    float fResY = arSrc.x * m_pEntry[4] + arSrc.y * m_pEntry[5] + arSrc.z * m_pEntry[6];
    float fResZ = arSrc.x * m_pEntry[8] + arSrc.y * m_pEntry[9] + arSrc.z * m_pEntry[10];

    arDest.x = fResX;
    arDest.y = fResY;
    arDest.z = fResZ;
}
}   // namespace f4m_1401e0850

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

// @f4 0x1401e0bf0
// BSTObjectArena<TESObjectCELL *,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1401e0c00 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_1401e0c00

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

// @f4 0x1401e0df0
// TESCameraState::Revert   tescamerastate.h:45
namespace f4m_1401e0e00 {
// Does nothing (an empty override or callback).
void TESCameraState_Revert()
{
}
}   // namespace f4m_1401e0e00

// @f4 0x1401e0e00
// TESCameraState::SaveGame   tescamerastate.h:43
namespace f4m_1401e0e10 {
class TESCameraState;
class BGSSaveFormBuffer;

// src: RTTI and CommonLibF4, TESCameraState::SaveGame, slot 0x0E.
extern "C" void TESCameraState_SaveGame(TESCameraState*, BGSSaveFormBuffer*)
{
}
}   // namespace f4m_1401e0e10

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

// @f4 0x1401e0e30
// NiCullingProcess::SetCamera   nicullingprocess.h:116
namespace f4m_1401e0e40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void NiCullingProcess_SetCamera(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_1401e0e40

// @f4 0x1401e0e40
// NiCullingProcess::SetCameraRelatedUpdates   nicullingprocess.h:125
namespace f4m_1401e0e50 {
struct Obj {
    char m_pad[0x11c];
    unsigned char m_value;
};

void NiCullingProcess_SetCameraRelatedUpdates(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1401e0e50

// @f4 0x1401e0e50
// BSCullingProcess::SetCullMode   bscullingprocess.h:403
namespace f4m_1401e0e60 {
struct Obj {
    char m_pad[0x158];
    int m_value;
};

void BSCullingProcess_SetCullMode(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_1401e0e60

// @f4 0x1401e0e60
// BSShaderManager::SetCurrentSceneGraph   bsshadermanager.h:600
namespace f4m_1401e0e70 {
extern "C" char DAT_146721c19;

// src: reasoned - stores a byte into a global
void BSShaderManager_SetCurrentSceneGraph(char value)
{
    DAT_146721c19 = value;
}
}   // namespace f4m_1401e0e70

// @f4 0x1401e0e70
// BSGraphics::RendererShadowState::SetDirty   bsgraphicsrenderer_win32.h:842
namespace f4m_1401e0e80 {
// src: reasoned - sets the indexed bit in a 32-bit flag word.
void SetIndexedFlag(unsigned int* flags, unsigned int index)
{
    *flags |= 1u << index;
}
}   // namespace f4m_1401e0e80

// @f4 0x1401e0e80
// ShadowSceneNode::SetDisableLightUpdate   shadowscenenode.h:390
namespace f4m_1401e0e90 {
struct Obj {
    char m_pad[0x225];
    unsigned char m_value;
};

void ShadowSceneNode_SetDisableLightUpdate(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1401e0e90

// @f4 0x1401e0e90
// ImageSpaceEffect::SetDynamicResolution   imagespaceeffect.h:105
namespace f4m_1401e0ea0 {
struct Obj {
    char m_pad[0xa8];
    unsigned char m_value;
};

void ImageSpaceEffect_SetDynamicResolution(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1401e0ea0

// @f4 0x1401e0ea0
// BuildOverlayFunctor::SetExtents   localmap.cpp:706
namespace f4m_1401e0eb0 {
struct Arg1;
struct Object;
struct Arg2;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Object
{
	char pad00[0xc];
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};



void BuildOverlayFunctor_SetExtents(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	apThis->uc = apArg1->u0;
	apThis->u10 = apArg1->u4;
	apThis->u14 = apArg1->u8;
	apThis->u18 = apArg2->u0;
	apThis->u1c = apArg2->u4;
	unsigned int v0 = apArg2->u8;
	apThis->u20 = v0;
}
}   // namespace f4m_1401e0eb0

// @f4 0x1401e0ed0
// BSShaderAccumulator::SetEyePosition   bsshaderaccumulator.h:368
namespace f4m_1401e0ee0 {
// BSShaderAccumulator_SetEyePosition: copies the given three floats (a point) into +0x570.
// src: reasoned (name unknown)
struct Point3_1401e0ee0 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

struct Object_1401e0ee0 {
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
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    Point3_1401e0ee0 point;  // 570

    void BSShaderAccumulator_SetEyePosition(const Point3_1401e0ee0& a_point);
};

void Object_1401e0ee0::BSShaderAccumulator_SetEyePosition(const Point3_1401e0ee0& a_point)
{
    point = a_point;
}
}   // namespace f4m_1401e0ee0

// @f4 0x1401e0ef0
// BSFadeNode::SetFadeEnabled   bsfadenode.h:167
namespace f4m_1401e0f00 {
// Stores the byte argument into two global flags and clears a third global.
extern uint8_t BSFadeNode_bFadeEnabled;
extern uint8_t BSFadeNode_bDrawFadingEnabled;
extern uint32_t BSFadeNode_iFadeEnableCounter;

void BSFadeNode_SetFadeEnabled(uint8_t value)
{
    BSFadeNode_bFadeEnabled = value;
    BSFadeNode_bDrawFadingEnabled = value;
    BSFadeNode_iFadeEnableCounter = 0;
}
}   // namespace f4m_1401e0f00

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

// @f4 0x1401e0f50
// BSShaderAccumulator::SetRenderMode   bsshaderaccumulator.h:216
namespace f4m_1401e0f60 {
struct Obj {
    char m_pad[0x560];
    int m_value;
};

void BSShaderAccumulator_SetRenderMode(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_1401e0f60

// @f4 0x1401e0f60
// NiTexture::SetRendererTexture   nitexture.h:138
namespace f4m_1401e0f70 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void NiTexture_SetRendererTexture(UnkObject* self, void* value) {
    self->unk38 = value;
}
}   // namespace f4m_1401e0f70

// @f4 0x1401e0f70
// BSShaderAccumulator::SetShadowSceneNode   bsshaderaccumulator.h:198
namespace f4m_1401e0f80 {
void BSShaderAccumulator_SetShadowSceneNode(void* record, uintptr_t value)
{
    char* data = static_cast<char*>(record);
    *reinterpret_cast<uintptr_t*>(data + 0x558) = value;
}
}   // namespace f4m_1401e0f80

// @f4 0x1401e0f80
// BSShaderAccumulator::SetSilhouetteColor   bsshaderaccumulator.h:226
namespace f4m_1401e0f90 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

struct Object
{
	char pad00[0xb4];
	unsigned int ub4;
	unsigned int ub8;
	unsigned int ubc;
	unsigned int uc0;
};



void BSShaderAccumulator_SetSilhouetteColor(Object* apThis, Arg1* apArg1)
{
	apThis->ub4 = apArg1->u0;
	apThis->ub8 = apArg1->u4;
	apThis->ubc = apArg1->u8;
	unsigned int v0 = apArg1->uc;
	apThis->uc0 = v0;
}
}   // namespace f4m_1401e0f90

// @f4 0x1401e0fb0
// BSShaderAccumulator::SetSimpleWaterMode   bsshaderaccumulator.h:229
namespace f4m_1401e0fc0 {
extern "C" char BSShaderAccumulator_bSimpleWaterMode;

// src: reasoned - stores a byte into a global
void BSShaderAccumulator_SetSimpleWaterMode(char value)
{
    BSShaderAccumulator_bSimpleWaterMode = value;
}
}   // namespace f4m_1401e0fc0

// @f4 0x1401e0fc0
// BSGraphics::RendererShadowState::SetTextureDirty   bsgraphicsrenderer_win32.h:851
namespace f4m_1401e0fd0 {
struct Object
{
    uint8_t unknown000[0x14];
    uint32_t flags;
};

void BSGraphics_RendererShadowState_SetTextureDirty(Object* object, uint32_t bit)
{
    object->flags |= 1u << bit;
}
}   // namespace f4m_1401e0fd0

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

// @f4 0x1401e1000
// BSShaderAccumulator::SetZPrePass   bsshaderaccumulator.h:150
namespace f4m_1401e1010 {
struct Obj {
    char m_pad[0xb1];
    unsigned char m_value;
};

void BSShaderAccumulator_SetZPrePass(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1401e1010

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

// @f4 0x1401e1020
// BSInputEventUser::ShouldHandleEvent   bsinputevent.h:401
namespace f4m_1401e1030 {
// BSInputEventUser_ShouldHandleEvent: virtual function slot 1 of BSInputEventUser (RTTI).
class BSInputEventUser {
public:
    virtual bool BSInputEventUser_ShouldHandleEvent();
};

bool BSInputEventUser::BSInputEventUser_ShouldHandleEvent()
{
    return false;
}
}   // namespace f4m_1401e1030

// @f4 0x1401e1030
// BSTArray<TESObjectCELL *,BSTArrayHeapAllocator>::Swap   bstarray.inl:1300
namespace f4m_1401e1040 {
// name: solver name, address-suffixed

// src: reasoned name (swaps two elements of a pointer array held by a container)
void SwapArrayElements_1401e1040(void* container, uint32_t indexA, uint32_t indexB)
{
    void** items = *static_cast<void***>(container);
    void** slotA = &items[indexA];
    void** slotB = &items[indexB];
    void* a = *slotA;
    void* b = *slotB;
    *slotA = b;
    *slotB = a;
}
}   // namespace f4m_1401e1040

// @f4 0x1401e1050
// BSTArrayInternal::SwapItems<TESObjectCELL *,8>::Swap   bstarray.inl:1286
namespace f4m_1401e1060 {
void BSTArrayInternal_SwapItems_Swap(void** a, void** b)
{
    void* temp = *a;
    *a = *b;
    *b = temp;
}
}   // namespace f4m_1401e1060

// @f4 0x1401e1060
// TESCameraState::Update   tescamerastate.h:38
namespace f4m_1401e1070 {
struct CameraState
{
    virtual ~CameraState();

    void* owningCamera;
    long referenceCount;
};

void TESCameraState_Update(CameraState*, CameraState** stateSlot)
{
    CameraState* state = *stateSlot;
    if (state)
    {
        *stateSlot = 0;
        if (_InterlockedDecrement(&state->referenceCount) == 0)
            delete state;
    }
}
}   // namespace f4m_1401e1070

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

// @f4 0x1429b2b70
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429b2b80 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429b2b80

// @f4 0x1429b2b90
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429b2ba0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429b2ba0

// @f4 0x1429b2bb0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429b2bc0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429b2bc0

// @f4 0x1429b2c20
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429b2c30 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429b2c30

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

// @f4 0x1429b2cd0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429b2ce0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429b2ce0

// @f4 0x1429b2cf0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429b2d00 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429b2d00

// @f4 0x1429b2d10
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429b2d20 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429b2d20

// @f4 0x1429b2d90
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429b2da0 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458de404;
extern "C" float DAT_1458de408;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458de404 = v;
    DAT_1458de408 = v;
}
}   // namespace f4m_1429b2da0

// @f4 0x1429b2dc0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429b2dd0 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458de3f4;
extern "C" float DAT_1458de3f8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458de3f4 = v;
    DAT_1458de3f8 = v;
}
}   // namespace f4m_1429b2dd0

// @f4 0x142b5adf0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b5ae00 {
class BSHandleRefObject142b5ae00 {
public:
    virtual ~BSHandleRefObject142b5ae00();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b5ae00 {
    BSHandleRefObject142b5ae00* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b5ae00 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b5ae00()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b5ae00* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b5ae00* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b5ae00
