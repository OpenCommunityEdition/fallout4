#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1428ca5f0
// BSShadowDirectionalLight::~BSShadowDirectionalLight   bsshadowdirectionallight.cpp:115
namespace f4m_1428ca600 {
// src: PC_PDB_2019 0x1428ca600 (BSShadowDirectionalLight::~BSShadowDirectionalLight, BSShader/BSShadowDirectionalLight.cpp)
// Detaches and deletes the full-frustum culling process, drops the full-frustum camera, deletes the culling process of
// every shadow map, then the BSShadowLight part is destroyed.

// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        if (lCount == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;   // 08
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class NiCamera : public NiRefObject
{
};

// src: PC_PDB_2019 (BSCullingProcess, reduced: the destructor is virtual slot 24)
class BSCullingProcess
{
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
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual ~BSCullingProcess();
};

class BSGeometryListCullingProcess : public BSCullingProcess
{
public:
    char unk08[0x150 - 0x08];
    void* pGeometryList;   // 150
};

// src: PC_PDB_2019 (BSShadowLight shadow map entry, reduced)
struct ShadowMapData
{
    char unk00[0xe0];
    BSCullingProcess* pCullingProcess;   // e0
    char unke8[0xf0 - 0xe8];
};

// src: PC_PDB_2019 (BSShadowLight, reduced)
class BSShadowLight
{
public:
    virtual ~BSShadowLight();

    char unk08[0x190 - 0x08];
    unsigned int uiShadowMapCount;   // 190
    ShadowMapData* pShadowMaps;      // 198
    char unk1a0[0x200 - 0x1a0];
};

class BSShadowDirectionalLight : public BSShadowLight
{
public:
    virtual ~BSShadowDirectionalLight() throw();

    char unk200[0x2c0 - 0x200];
    NiPointer<NiCamera> spFullFrustumCamera;                  // 2c0
    BSGeometryListCullingProcess* pFullFrustumCullProc;       // 2c8
    bool bClipSpacePlanesReady;                               // 2d0
};

BSShadowDirectionalLight::~BSShadowDirectionalLight() throw()
{
    pFullFrustumCullProc->pGeometryList = 0;
    delete pFullFrustumCullProc;
    spFullFrustumCamera = 0;
    for (unsigned int i = 0; i < uiShadowMapCount; ++i)
    {
        delete pShadowMaps[i].pCullingProcess;
        pShadowMaps[i].pCullingProcess = 0;
    }
}
}   // namespace f4m_1428ca600

// @f4 0x1428ca6f0
// BSShadowDirectionalLight::Accumulate   bsshadowdirectionallight.cpp:954
namespace f4m_1428ca700 {
class BSShadowDirectionalLight;

void BSShadowDirectionalLight_Accumulate(BSShadowDirectionalLight*)
{
}
}   // namespace f4m_1428ca700

// @f4 0x1428ca700
// BSShadowDirectionalLight::Render   bsshadowdirectionallight.cpp:973
namespace f4m_1428ca710 {
// src: reasoned layout: one 0xF0-byte shadow cascade of the light
struct ShadowCascade {
    uint8_t unk00[0xf0];
};

// src: RTTI (.?AVBSShadowDirectionalLight@@, a BSShadowLight); fields from this function
struct BSShadowDirectionalLightView {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    uint32_t cascadeCount;     // 190
    uint32_t unk194;
    ShadowCascade* cascades;   // 198
};

bool CullingJob_QBatchEnabled();  // whether the shared shadow state needs a reset
void CullingJob_WaitBatch();  // resets it
void BSShadowLight_RenderShadowMap(BSShadowDirectionalLightView* light, ShadowCascade* cascade);  // renders one cascade

// src: RTTI (slot 10 of BSShadowDirectionalLight's vtable); the function's name is not known. Resets the shared shadow
// state when needed, then handles every cascade whose bit is set in the mask.
void BSShadowDirectionalLight_Render(BSShadowDirectionalLightView* light, uint32_t mask)
{
    if (CullingJob_QBatchEnabled()) {
        CullingJob_WaitBatch();
    }
    for (uint32_t i = 0; i < light->cascadeCount; ++i) {
        if (mask & (1 << i)) {
            BSShadowLight_RenderShadowMap(light, &light->cascades[i]);
        }
    }
}
}   // namespace f4m_1428ca710

// @f4 0x1428ca770
// BSShadowDirectionalLight::GetPassExtraParam   bsshadowdirectionallight.cpp:1009
namespace f4m_1428ca780 {
int BSShadowDirectionalLight_GetPassExtraParam(int handle, int value)
{
    (void)handle;
    return value;
}
}   // namespace f4m_1428ca780

// @f4 0x1428ca780
// BSShadowDirectionalLight::ResetShadowMapScale   bsshadowdirectionallight.cpp:1018
namespace f4m_1428ca790 {
struct Entry_1428ca790 {
    char pad00[0xc8];
    float value;  // C8
    char padcc[0x24];
};
struct Object_1428ca790 {
    char pad00[0x190];
    uint32_t count;            // 190
    char pad194[4];
    Entry_1428ca790* entries;  // 198
};

// Resets the value of every entry to 0.01.
void BSShadowDirectionalLight_ResetShadowMapScale(Object_1428ca790* object)
{
    for (uint32_t i = 0; i < object->count; ++i) {
        object->entries[i].value = 0.01f;
    }
}
}   // namespace f4m_1428ca790

// @f4 0x1428cd080
// <lambda_4c3908ae0f61b754a2215d8ff47edece>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1428cd090 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_4c3908ae_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1428cd090

// @f4 0x1428cd110
// <lambda_1a5743d27a555a5769ebc2dac664bd28>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1428cd120 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_1a5743d2_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428cd120

// @f4 0x1428cd130
// <lambda_1a5743d27a555a5769ebc2dac664bd28>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1428cd140 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_1a5743d2(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1428cd140

// @f4 0x1428cd180
// BSShadowDirectionalLight::operator delete   bsshadowdirectionallight.h:32
namespace f4m_1428cd190 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSShadowDirectionalLight_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_1428cd190

// @f4 0x1428cd1c0
// BSShadowDirectionalLight::`scalar deleting destructor'
namespace f4m_1428cd1d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSShadowDirectionalLight_dtor(void*, int);

void* BSShadowDirectionalLight_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSShadowDirectionalLight_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_1428cd1d0

// @f4 0x1428cd220
// BSShadowDirectionalLight::GetIsDirectionalLight   bsshadowdirectionallight.h:49
namespace f4m_1428cd230 {
class BSShadowDirectionalLight;

bool BSShadowDirectionalLight_GetIsDirectionalLight(const BSShadowDirectionalLight*)
{
    return true;
}
}   // namespace f4m_1428cd230

// @f4 0x1428cd230
// BSShadowDirectionalLight::GetNeedsClipPlanes   bsshadowdirectionallight.h:53
namespace f4m_1428cd240 {
class BSShadowDirectionalLight;

bool BSShadowDirectionalLight_GetNeedsClipPlanes(const BSShadowDirectionalLight*)
{
    return true;
}
}   // namespace f4m_1428cd240

// @f4 0x1428cd240
// BSShaderAccumulator::SetDepthPassIndex   bsshaderaccumulator.h:244
namespace f4m_1428cd250 {
struct Obj {
    char m_pad_0x0[0x580];
    int m_value;
};

void BSShaderAccumulator_SetDepthPassIndex(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_1428cd250

// @f4 0x1428cd250
// NiCullingProcess::SetIgnorePreprocess   nicullingprocess.h:113
namespace f4m_1428cd260 {
struct Obj {
    char m_pad_0x0[0x11e];
    unsigned char m_value;
};

void NiCullingProcess_SetIgnorePreprocess(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1428cd260

// @f4 0x1428cd260
// BSCullingProcess::SetRecurseToGeometry   bscullingprocess.h:450
namespace f4m_1428cd270 {
struct Obj {
    char m_pad_0x0[0x198];
    unsigned char m_value;
};

void BSCullingProcess_SetRecurseToGeometry(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1428cd270

// @f4 0x1428cd270
// DirectX::XMMatrixTransformation   directxmathmatrix.inl:1796
namespace f4m_1428cd280 {
struct XMVECTORF32 {
  union {
    float f[4];
    __m128 v;
  };
  operator __m128() const { return v; }
};
struct XMVECTORI32 {
  union {
    int i[4];
    __m128 v;
  };
  operator __m128() const { return v; }
};
namespace DirectX {
extern const XMVECTORF32 DirectX_g_XMIdentityR0, DirectX_g_XMIdentityR1, DirectX_g_XMIdentityR2,
    DirectX_g_XMIdentityR3, DAT_142c5af70;
extern const XMVECTORI32 DirectX_g_XMMask3, DirectX_g_XMSelect1110, DirectX_g_XMMaskX,
    DirectX_g_XMMaskY, DirectX_g_XMMaskZ;

typedef __m128 XMVECTOR;
typedef const XMVECTOR &FXMVECTOR;

struct XMMATRIX {
  XMVECTOR r[4];
  XMMATRIX() {}
  XMMATRIX(FXMVECTOR r0, FXMVECTOR r1, FXMVECTOR r2, FXMVECTOR r3) {
    r[0] = r0;
    r[1] = r1;
    r[2] = r2;
    r[3] = r3;
  }
  XMMATRIX &operator=(const XMMATRIX &M) {
    r[0] = M.r[0];
    r[1] = M.r[1];
    r[2] = M.r[2];
    r[3] = M.r[3];
    return *this;
  }
};

inline XMVECTOR XMVectorAdd(FXMVECTOR a, FXMVECTOR b) {
  return _mm_add_ps(a, b);
}
inline XMVECTOR XMVectorSubtract(FXMVECTOR a, FXMVECTOR b) {
  return _mm_sub_ps(a, b);
}
inline XMVECTOR XMVectorSelect(FXMVECTOR v1, FXMVECTOR v2, FXMVECTOR control) {
  XMVECTOR t1 = _mm_andnot_ps(control, v1);
  XMVECTOR t2 = _mm_and_ps(v2, control);
  return _mm_or_ps(t1, t2);
}
inline XMVECTOR XMVectorNegate(FXMVECTOR v) {
  XMVECTOR zero;
  zero = _mm_setzero_ps();
  return _mm_sub_ps(zero, v);
}
inline XMMATRIX XMMatrixTranslationFromVector(FXMVECTOR offset) {
  XMMATRIX m;
  m.r[0] = DirectX_g_XMIdentityR0.v;
  m.r[1] = DirectX_g_XMIdentityR1.v;
  m.r[2] = DirectX_g_XMIdentityR2.v;
  m.r[3] = XMVectorSelect(DirectX_g_XMIdentityR3.v, offset, DirectX_g_XMSelect1110.v);
  return m;
}
inline XMMATRIX XMMatrixScalingFromVector(FXMVECTOR scale) {
  XMMATRIX m;
  m.r[0] = _mm_and_ps(scale, DirectX_g_XMMaskX);
  m.r[1] = _mm_and_ps(scale, DirectX_g_XMMaskY);
  m.r[2] = _mm_and_ps(scale, DirectX_g_XMMaskZ);
  m.r[3] = DirectX_g_XMIdentityR3.v;
  return m;
}
inline XMMATRIX XMMatrixRotationQuaternion(FXMVECTOR quaternion) {
  XMVECTOR q0 = _mm_add_ps(quaternion, quaternion);
  XMVECTOR q1 = _mm_mul_ps(quaternion, q0);

  XMVECTOR v0 = _mm_shuffle_ps(q1, q1, _MM_SHUFFLE(3, 0, 0, 1));
  v0 = _mm_and_ps(v0, DirectX_g_XMMask3);
  XMVECTOR v1 = _mm_shuffle_ps(q1, q1, _MM_SHUFFLE(3, 1, 2, 2));
  v1 = _mm_and_ps(v1, DirectX_g_XMMask3);
  XMVECTOR r0 = _mm_sub_ps(DAT_142c5af70, v0);
  r0 = _mm_sub_ps(r0, v1);

  v0 = _mm_shuffle_ps(quaternion, quaternion, _MM_SHUFFLE(3, 1, 0, 0));
  v1 = _mm_shuffle_ps(q0, q0, _MM_SHUFFLE(3, 2, 1, 2));
  v0 = _mm_mul_ps(v0, v1);

  v1 = _mm_shuffle_ps(quaternion, quaternion, _MM_SHUFFLE(3, 3, 3, 3));
  XMVECTOR v2 = _mm_shuffle_ps(q0, q0, _MM_SHUFFLE(3, 0, 2, 1));
  v1 = _mm_mul_ps(v1, v2);

  XMVECTOR r1 = _mm_add_ps(v0, v1);
  XMVECTOR r2 = _mm_sub_ps(v0, v1);

  v0 = _mm_shuffle_ps(r1, r2, _MM_SHUFFLE(1, 0, 2, 1));
  v0 = _mm_shuffle_ps(v0, v0, _MM_SHUFFLE(1, 3, 2, 0));
  v1 = _mm_shuffle_ps(r1, r2, _MM_SHUFFLE(2, 2, 0, 0));
  v1 = _mm_shuffle_ps(v1, v1, _MM_SHUFFLE(2, 0, 2, 0));

  q1 = _mm_shuffle_ps(r0, v0, _MM_SHUFFLE(1, 0, 3, 0));
  q1 = _mm_shuffle_ps(q1, q1, _MM_SHUFFLE(1, 3, 2, 0));

  XMMATRIX m;
  m.r[0] = q1;

  q1 = _mm_shuffle_ps(r0, v0, _MM_SHUFFLE(3, 2, 3, 1));
  q1 = _mm_shuffle_ps(q1, q1, _MM_SHUFFLE(1, 3, 0, 2));
  m.r[1] = q1;

  q1 = _mm_shuffle_ps(v1, r0, _MM_SHUFFLE(3, 2, 1, 0));
  m.r[2] = q1;
  m.r[3] = DirectX_g_XMIdentityR3;
  return m;
}
inline XMMATRIX XMMatrixTranspose(const XMMATRIX &m) {
  XMVECTOR temp1 = _mm_shuffle_ps(m.r[0], m.r[1], _MM_SHUFFLE(1, 0, 1, 0));
  XMVECTOR temp3 = _mm_shuffle_ps(m.r[0], m.r[1], _MM_SHUFFLE(3, 2, 3, 2));
  XMVECTOR temp2 = _mm_shuffle_ps(m.r[2], m.r[3], _MM_SHUFFLE(1, 0, 1, 0));
  XMVECTOR temp4 = _mm_shuffle_ps(m.r[2], m.r[3], _MM_SHUFFLE(3, 2, 3, 2));
  XMMATRIX result;
  result.r[0] = _mm_shuffle_ps(temp1, temp2, _MM_SHUFFLE(2, 0, 2, 0));
  result.r[1] = _mm_shuffle_ps(temp1, temp2, _MM_SHUFFLE(3, 1, 3, 1));
  result.r[2] = _mm_shuffle_ps(temp3, temp4, _MM_SHUFFLE(2, 0, 2, 0));
  result.r[3] = _mm_shuffle_ps(temp3, temp4, _MM_SHUFFLE(3, 1, 3, 1));
  return result;
}
inline XMMATRIX XMMatrixMultiply(const XMMATRIX &M1, const XMMATRIX &M2) {
  XMMATRIX mResult;
  XMVECTOR vW = M1.r[0];
  XMVECTOR vX = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(0, 0, 0, 0));
  XMVECTOR vY = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(1, 1, 1, 1));
  XMVECTOR vZ = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(2, 2, 2, 2));
  vW = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(3, 3, 3, 3));
  vX = _mm_mul_ps(vX, M2.r[0]);
  vY = _mm_mul_ps(vY, M2.r[1]);
  vZ = _mm_mul_ps(vZ, M2.r[2]);
  vW = _mm_mul_ps(vW, M2.r[3]);
  vX = _mm_add_ps(vX, vZ);
  vY = _mm_add_ps(vY, vW);
  vX = _mm_add_ps(vX, vY);
  mResult.r[0] = vX;
  vW = M1.r[1];
  vX = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(0, 0, 0, 0));
  vY = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(1, 1, 1, 1));
  vZ = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(2, 2, 2, 2));
  vW = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(3, 3, 3, 3));
  vX = _mm_mul_ps(vX, M2.r[0]);
  vY = _mm_mul_ps(vY, M2.r[1]);
  vZ = _mm_mul_ps(vZ, M2.r[2]);
  vW = _mm_mul_ps(vW, M2.r[3]);
  vX = _mm_add_ps(vX, vZ);
  vY = _mm_add_ps(vY, vW);
  vX = _mm_add_ps(vX, vY);
  mResult.r[1] = vX;
  vW = M1.r[2];
  vX = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(0, 0, 0, 0));
  vY = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(1, 1, 1, 1));
  vZ = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(2, 2, 2, 2));
  vW = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(3, 3, 3, 3));
  vX = _mm_mul_ps(vX, M2.r[0]);
  vY = _mm_mul_ps(vY, M2.r[1]);
  vZ = _mm_mul_ps(vZ, M2.r[2]);
  vW = _mm_mul_ps(vW, M2.r[3]);
  vX = _mm_add_ps(vX, vZ);
  vY = _mm_add_ps(vY, vW);
  vX = _mm_add_ps(vX, vY);
  mResult.r[2] = vX;
  vW = M1.r[3];
  vX = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(0, 0, 0, 0));
  vY = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(1, 1, 1, 1));
  vZ = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(2, 2, 2, 2));
  vW = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(3, 3, 3, 3));
  vX = _mm_mul_ps(vX, M2.r[0]);
  vY = _mm_mul_ps(vY, M2.r[1]);
  vZ = _mm_mul_ps(vZ, M2.r[2]);
  vW = _mm_mul_ps(vW, M2.r[3]);
  vX = _mm_add_ps(vX, vZ);
  vY = _mm_add_ps(vY, vW);
  vX = _mm_add_ps(vX, vY);
  mResult.r[3] = vX;
  return mResult;
}

// src: PC_PDB_2019 0x1428cd280
XMMATRIX XMMatrixTransformation(FXMVECTOR ScalingOrigin,
                                FXMVECTOR ScalingOrientationQuaternion,
                                FXMVECTOR Scaling, FXMVECTOR RotationOrigin,
                                FXMVECTOR RotationQuaternion,
                                FXMVECTOR Translation) {
  XMVECTOR VScalingOrigin =
      XMVectorSelect(DirectX_g_XMSelect1110.v, ScalingOrigin, DirectX_g_XMSelect1110.v);
  XMVECTOR NegScalingOrigin = XMVectorNegate(ScalingOrigin);
  XMMATRIX MScalingOriginI = XMMatrixTranslationFromVector(NegScalingOrigin);
  XMMATRIX MScalingOrientation =
      XMMatrixRotationQuaternion(ScalingOrientationQuaternion);
  XMMATRIX MScalingOrientationT = XMMatrixTranspose(MScalingOrientation);
  XMMATRIX MScaling = XMMatrixScalingFromVector(Scaling);
  XMVECTOR VRotationOrigin =
      XMVectorSelect(DirectX_g_XMSelect1110.v, RotationOrigin, DirectX_g_XMSelect1110.v);
  XMMATRIX MRotation = XMMatrixRotationQuaternion(RotationQuaternion);
  XMVECTOR VTranslation =
      XMVectorSelect(DirectX_g_XMSelect1110.v, Translation, DirectX_g_XMSelect1110.v);

  XMMATRIX M;
  M = XMMatrixMultiply(MScalingOriginI, MScalingOrientationT);
  M = XMMatrixMultiply(M, MScaling);
  M = XMMatrixMultiply(M, MScalingOrientation);
  M.r[3] = XMVectorAdd(M.r[3], VScalingOrigin);
  M.r[3] = XMVectorSubtract(M.r[3], VRotationOrigin);
  M = XMMatrixMultiply(M, MRotation);
  M.r[3] = XMVectorAdd(M.r[3], VRotationOrigin);
  M.r[3] = XMVectorAdd(M.r[3], VTranslation);
  return M;
}

} // namespace DirectX
}   // namespace f4m_1428cd280

// @f4 0x142c0b920
// `dynamic atexit destructor for 'fShadowDistance''
namespace f4m_142c0b930 {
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
extern void* fShadowDistance_f;
extern unsigned char DAT_142c556f0[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fShadowDistance:Display" (the key of the setting at fShadowDistance_f)
void DestroyINIPrefSetting_fShadowDistance_Display()
{
	fShadowDistance_f = DAT_142c556f0;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&fShadowDistance_f));
	Setting_dtor(&fShadowDistance_f);
}
}   // namespace f4m_142c0b930

// @f4 0x142c0b9a0
// `dynamic atexit destructor for 'fSunUpdateThreshold''
namespace f4m_142c0b9b0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection_2;
extern void* fSunUpdateThreshold_f;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection_2();
void Setting_dtor(void* apSetting);

// src: STRING "fSunUpdateThreshold:Display" (the key of the setting at fSunUpdateThreshold_f)
void DestroyINISetting_fSunUpdateThreshold_Display()
{
	fSunUpdateThreshold_f = DAT_142c4a930;
	SettingT_InitCollection_2();
	SettingT_pCollection_2->Remove(reinterpret_cast<Setting*>(&fSunUpdateThreshold_f));
	Setting_dtor(&fSunUpdateThreshold_f);
}
}   // namespace f4m_142c0b9b0
