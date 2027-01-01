#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include <cstring>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <math.h>
#include "Setting.h"
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x1412b5fc0
// UI3DSceneManager::UI3DSceneManager   ui3dscenemanager.cpp:571
namespace f4m_1412b5fd0 {
extern "C" void BSTArrayHeapAllocator_ctor(void*);
extern "C" void BSTArrayBase_ctor(void*);

uint8_t* InitializeFieldsFromArgumentAt18And0And8And10(uint8_t* ptr, uint8_t val);

class UI3DSceneManager;
extern UI3DSceneManager* DAT_145aa4730;

struct SpinLockInit : public BSSpinLock {
    SpinLockInit() {
        owningThread = 0;
        lockCount = 0;
    }
};

struct ArrWrap {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    ArrWrap() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

struct Sub100 {
    uint8_t data[0x20];
    Sub100() {
        InitializeFieldsFromArgumentAt18And0And8And10(data, 0);
    }
};

struct SingletonBase {
    SingletonBase() {
        DAT_145aa4730 = reinterpret_cast<UI3DSceneManager*>(this);
    }
    uint64_t pad00;
    uint64_t pad08;
};

class UI3DSceneManager : public SingletonBase {
public:
    UI3DSceneManager();
    uint64_t unk10;
    uint64_t unk18;
    SpinLockInit lock20;
    uint64_t pad28;
    uint64_t arr30[8];
    ArrWrap arr70;
    uint64_t pad88;
    ArrWrap arr90;
    ArrWrap arrA8;
    uint8_t padC0[0x40];
    Sub100 sub100;

protected:
    void InitLightingSchemes();
};

UI3DSceneManager::UI3DSceneManager()
    : SingletonBase()
    , unk10(0)
    , unk18(0)
    , lock20()
    , arr70()
    , arr90()
    , arrA8()
    , sub100()
{
    std::memset(arr30, 0, sizeof(arr30));
    InitLightingSchemes();
}
}   // namespace f4m_1412b5fd0

// @f4 0x1412b6680
// UI3DSceneManager::AttachChild   ui3dscenemanager.cpp:494
namespace f4m_1412b6690 {
extern const char DAT_142d8d2b0[];  // "LoadScreen01:0"

extern "C" void UI3DSceneManager_AttachChild(void* pManager, void* apChild, int eLightScheme);
extern "C" void* BSFixedString_ctor(void* pString, const char* pValue);
extern "C" void BSFixedString_dtor(void* pString);
extern "C" void BSShaderProperty_SetFlagRecurse(void* pObject, int flag, bool bEnable, bool bOther, unsigned int count);
extern "C" void BSShaderUtil_ClearRenderPasses(void* pObject);

// src: PDB 1.10.155
struct UI3DSceneManager {
    char pad[0x88];
    int eLightScheme;
};

struct NiAVObject {
    void** vtable;
};

typedef NiAVObject* (*GetObjectByNameFn)(NiAVObject*, void*);

void UI3DSceneManager_AttachChild_2(UI3DSceneManager* pManager, NiAVObject* apNewChild)  // src: PDB 1.10.155 UI3DSceneManager::AttachChild
{
    UI3DSceneManager_AttachChild(pManager, apNewChild, pManager->eLightScheme);

    void** vtable = apNewChild->vtable;
    BSFixedString name;
    void* pName = BSFixedString_ctor(&name, DAT_142d8d2b0);
    NiAVObject* foundChild = ((GetObjectByNameFn)vtable[0x170 / 8])(apNewChild, pName);
    BSFixedString_dtor(&name);

    if (foundChild != nullptr)
    {
        BSShaderProperty_SetFlagRecurse(foundChild, 0x37, true, false, 0x40);
        BSShaderUtil_ClearRenderPasses(foundChild);
    }
}
}   // namespace f4m_1412b6690

// @f4 0x1412b67d0
// UI3DSceneManager::DetachChild   ui3dscenemanager.cpp:542
namespace f4m_1412b67e0 {
// The spin-lock entry point at 0x1400244d0 takes the lock pointer and a thread id.
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t threadId);

// src: RTTI / shared symbol map.  BSGeometry::UpdateShaderProperty().
class BSGeometry {
public:
    unsigned int UpdateShaderProperty();
};

// A render object whose virtual method at vtable slot 0x1e8 applies a geometry.
class RenderObject {
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk40() = 0;
    virtual void Unk41() = 0;
    virtual void Unk42() = 0;
    virtual void Unk43() = 0;
    virtual void Unk44() = 0;
    virtual void Unk45() = 0;
    virtual void Unk46() = 0;
    virtual void Unk47() = 0;
    virtual void Unk48() = 0;
    virtual void Unk49() = 0;
    virtual void Unk50() = 0;
    virtual void Unk51() = 0;
    virtual void Unk52() = 0;
    virtual void Unk53() = 0;
    virtual void Unk54() = 0;
    virtual void Unk55() = 0;
    virtual void Unk56() = 0;
    virtual void Unk57() = 0;
    virtual void Unk58() = 0;
    virtual void Unk59() = 0;
    virtual void Unk60() = 0;
    virtual void ApplyGeometry(BSGeometry* geometry) = 0;
};

// src: modding community (BSTriShape-derived render state container layout).
struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSSpinLock lock;              // 0x20
    uint64_t unk28;
    RenderObject* objects[8];     // 0x30
};

void UI3DSceneManager_DetachChild(Owner* self, BSGeometry* geometry, int index)
{
    BSSpinLock* lock = &self->lock;
    BSSpinLock_Lock(lock, 0);

    geometry->UpdateShaderProperty();

    if (index >= 1 && index <= 7) {
        RenderObject* object = self->objects[index];
        object->ApplyGeometry(geometry);
    }

    if (lock) {
        long count = static_cast<long>(lock->lockCount);
        long newCount = count - 1;
        if (newCount == 0) {
            lock->owningThread = static_cast<uint32_t>(newCount);
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace f4m_1412b67e0

// @f4 0x1412b6860
// UI3DSceneManager::PushLightScheme   ui3dscenemanager.cpp:330
namespace f4m_1412b6870 {
// src: PC_PDB_2019 0x1412b6870
//
// UI3DSceneManager::PushLightScheme drops the current menu light scheme, refreshes the queued
// lights and pushes the requested scheme, which also stores its colour on the scheme's light.

extern "C" float NiPoint3_ZERO;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;

enum INTERFACE_LIGHT_SCHEME
{
    LIGHT_SCHEME_NONE = 0
};

class BSCullingProcess
{
};

class MenuLight
{
public:
    void ClearLights();

    unsigned char m_reserved[0x60];  // 0x00
    float m_color[3];                // 0x60
};

class ShadowSceneNode
{
public:
    void ProcessQueuedLights(BSCullingProcess* pculling);
};

// The stack of light schemes of the 3D scene; the element count and the heap block come from
// the shared array types.
class LightSchemeArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void push(INTERFACE_LIGHT_SCHEME scheme)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(INTERFACE_LIGHT_SCHEME));
        if (index != (uint32_t)-1)
        {
            INTERFACE_LIGHT_SCHEME* pitem = (INTERFACE_LIGHT_SCHEME*)data + index;
            if (pitem)
                *pitem = scheme;
        }
    }
};

class UI3DSceneManager
{
public:
    void PushLightScheme(INTERFACE_LIGHT_SCHEME aeScheme);

    unsigned char m_reserved0[8];           // 0x00
    BSCullingProcess* pCullingProcess;      // 0x08
    unsigned char m_reserved1[0x28 - 0x10]; // 0x10
    ShadowSceneNode* pShadowScene;          // 0x28
    MenuLight* Lights[8];                   // 0x30
    MenuLight** ppCurrentLights;            // 0x70
    unsigned char m_reserved2[0x88 - 0x78]; // 0x78
    unsigned int CurrentScheme;             // 0x88
    LightSchemeArray SchemeStack;           // 0x90
};

void UI3DSceneManager::PushLightScheme(INTERFACE_LIGHT_SCHEME aeScheme)
{
    if (CurrentScheme != 0)
    {
        MenuLight* pcurrent = ppCurrentLights[CurrentScheme];
        if (pcurrent)
            pcurrent->ClearLights();
    }

    pShadowScene->ProcessQueuedLights(pCullingProcess);

    MenuLight* plight = Lights[aeScheme];
    plight->m_color[0] = NiPoint3_ZERO;
    plight->m_color[1] = DAT_145c08da4;
    plight->m_color[2] = DAT_145c08da8;

    SchemeStack.push(aeScheme);
    CurrentScheme = aeScheme;
}
}   // namespace f4m_1412b6870

// @f4 0x1412b6930
// UI3DSceneManager::PopLightScheme   ui3dscenemanager.cpp:342
namespace f4m_1412b6940 {
enum INTERFACE_LIGHT_SCHEME {
    kLightScheme_None = 0
};

class BSCullingProcess;
struct BSShaderAccumulator;
struct NiCamera;
struct ShadowSceneNode {
    void ProcessQueuedLights(BSCullingProcess* apCullingProcess);
};
struct NiNode;
struct MenuLight {
    void ClearLights();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
struct BSTArray : Allocator, BSTArrayBase {
    T* data() { return static_cast<T*>(Allocator::data); }
    uint32_t size() const { return BSTArrayBase::size; }
    T& operator[](uint32_t index) { return data()[index]; }

    T* rbegin() {
        if (size() == 0) return 0;
        return &data()[size() - 1];
    }
    T* rend() {
        if (size() == 0) return 0;
        return data() - 1;
    }

    void erase(T* apItem) {
        T* pData = data();
        uint32_t idx = static_cast<uint32_t>(apItem - pData);
        if (BSTArrayBase::size == 1) {
            if (pData) {
                BSTArrayBase::size = 0;
            }
        } else {
            MoveItems(pData, idx, idx + 1, BSTArrayBase::size - idx - 1, sizeof(T));
            --BSTArrayBase::size;
        }
    }

    T& back() { return data()[size() - 1]; }
};

class UI3DSceneManager {
public:
    void PopLightScheme(INTERFACE_LIGHT_SCHEME aeScheme);

    uint64_t unk00;
    BSCullingProcess* p3dInterfaceCullingProcess;
    BSShaderAccumulator* sp3dInterfaceAccum;
    NiCamera* spUICamera;
    BSSpinLock ScenegraphLock;
    ShadowSceneNode* pShadowNode;
    NiNode* pSchemeParentNodesA[8];
    BSTArray<MenuLight*, BSTArrayHeapAllocator> LightingSchemes;
    INTERFACE_LIGHT_SCHEME eLightScheme;
    uint32_t pad8c;
    BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator> LightSchemeStackA;
};

// src: PC_PDB_2019 0x1412b6940
void UI3DSceneManager::PopLightScheme(INTERFACE_LIGHT_SCHEME aeScheme) {
    INTERFACE_LIGHT_SCHEME eNewScheme = kLightScheme_None;

    for (INTERFACE_LIGHT_SCHEME* it = LightSchemeStackA.rbegin(); it != LightSchemeStackA.rend(); --it) {
        if (*it == aeScheme) {
            LightSchemeStackA.erase(it);
            break;
        }
    }

    if (LightSchemeStackA.size() > 0) {
        eNewScheme = LightSchemeStackA.back();
    }

    if (eLightScheme != kLightScheme_None) {
        MenuLight* pLight = LightingSchemes[eLightScheme];
        if (pLight) {
            pLight->ClearLights();
        }
    }

    pShadowNode->ProcessQueuedLights(p3dInterfaceCullingProcess);
    eLightScheme = eNewScheme;
}
}   // namespace f4m_1412b6940

// @f4 0x1412b6bb0
// UI3DSceneManager::RestoreCamera   ui3dscenemanager.cpp:383
namespace f4m_1412b6bc0 {
// src: PC_PDB_2019 0x1412b6bc0 (declaration types; members are read and written at byte offsets)

extern __m128 DirectX_g_XMIdentityR0;
extern __m128 DirectX_g_XMIdentityR1;
extern __m128 DirectX_g_XMIdentityR2;
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
void NiAVObject_Update(uint8_t*, uint8_t*);
void NiCamera_SetViewFrustum(uint8_t*, uint8_t*);

void UI3DSceneManager_RestoreCamera(uint8_t* self)
{
    uint64_t l28[4];
    uint64_t t0;
    float t1;
    float t2;
    float t3;
    float t4;
    float t5;
    float t6;
    float t7;
    float t8;
    float t9;
    __m128 t10;
    __m128 t11;
    uint64_t t12;
    t0 = *(uint64_t*)(self + 0x18);
    if ((t0 != (uint64_t)0)) {
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x60) = *(uint32_t*)(self + 0xc0);
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x64) = *(uint32_t*)(self + 0xc4);
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x68) = *(uint32_t*)(self + 0xc8);
        t1 = *(float*)(self + 0xdc);
        t2 = *(float*)(self + 0xd8);
        t3 = *(float*)(self + 0xd4);
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x30) = *(uint32_t*)(self + 0xd0);
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x34) = t3;
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x38) = t2;
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x3c) = t1;
        t4 = *(float*)(self + 0xe4);
        t5 = *(float*)(self + 0xe8);
        t6 = *(float*)(self + 0xec);
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x40) = *(uint32_t*)(self + 0xe0);
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x44) = t4;
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x48) = t5;
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x4c) = t6;
        t7 = *(float*)(self + 0xf4);
        t8 = *(float*)(self + 0xf8);
        t9 = *(float*)(self + 0xfc);
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x50) = *(uint32_t*)(self + 0xf0);
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x54) = t7;
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x58) = t8;
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x5c) = t9;
        NiCamera_SetViewFrustum((uint8_t*)t0, (self + 0x100));
        *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)0;
        *(uint64_t*)((uint8_t*)l28 + 0x10) = (uint64_t)0;
        *(uint32_t*)((uint8_t*)l28 + 0x18) = 0;
        *(float*)(self + 0xc0) = NiPoint3_ZERO;
        *(float*)(self + 0xc4) = DAT_145c08da4;
        *(float*)(self + 0xc8) = DAT_145c08da8;
        t10 = DirectX_g_XMIdentityR1;
        t11 = DirectX_g_XMIdentityR2;
        *(__m128*)(self + 0xd0) = DirectX_g_XMIdentityR0;
        *(__m128*)(self + 0xe0) = t10;
        *(__m128*)(self + 0xf0) = t11;
        t12 = ((uint64_t*)(self + 0x18))[0];
        *(float*)((uint8_t*)l28) = 0.0f;
        NiAVObject_Update((uint8_t*)t12, ((uint8_t*)l28));
    }
}
}   // namespace f4m_1412b6bc0

// @f4 0x1412b6d10
// UI3DSceneManager::SetCameraPosition   ui3dscenemanager.cpp:400
namespace f4m_1412b6d20 {
struct Object;
struct Arg1;
struct Type2_18;
struct Localm28;

struct Object
{
	char pad00[0x18];
	Type2_18* p18;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Type2_18
{
	char pad00[0x60];
	unsigned int u60;
	unsigned int u64;
	unsigned int u68;
};

struct Localm28
{
	float f0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
};

void NiAVObject_Update(Type2_18*, void*);

void UI3DSceneManager_SetCameraPosition(Object* apThis, Arg1* apArg1)
{
	Localm28 kLocalm28;
	Type2_18* v0 = apThis->p18;
	if (v0)
	{
	v0->u60 = apArg1->u0;
	v0->u64 = apArg1->u4;
	unsigned int v1 = apArg1->u8;
	v0->u68 = v1;
	kLocalm28.u8 = 0;
	kLocalm28.u10 = 0;
	kLocalm28.u18 = 0;
	kLocalm28.f0 = 0.0f;
	NiAVObject_Update(v0, &kLocalm28);
	}
}
}   // namespace f4m_1412b6d20

// @f4 0x1412b6d60
// UI3DSceneManager::SetCameraLookAt   ui3dscenemanager.cpp:413
namespace f4m_1412b6d70 {
class NiPoint3
{
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

class NiUpdateData
{
public:
    float time;
    void* camera;
    void* unk;
    uint32_t flags;
    NiUpdateData() : time(0.0f), camera(0), unk(0), flags(0) {}
};

class NiAVObject
{
public:
    void Update(NiUpdateData& data);
};

class NiCamera : public NiAVObject
{
public:
    bool LookAtWorldPoint(const NiPoint3& akPoint, const NiPoint3& akUp);
};

class UI3DSceneManager
{
public:
    void SetCameraLookAt(const NiPoint3& akPos);

    char pad00[0x18];
    NiCamera* spUICamera;
};

// src: PC_PDB_2019 0x1412b6d70
void UI3DSceneManager::SetCameraLookAt(const NiPoint3& akPos)
{
    if (spUICamera)
    {
        NiPoint3 up(0.0f, 0.0f, 1.0f);
        spUICamera->LookAtWorldPoint(akPos, up);
        NiUpdateData data;
        spUICamera->Update(data);
    }
}
}   // namespace f4m_1412b6d70

// @f4 0x1412b6dd0
// UI3DSceneManager::SetCameraRotate   ui3dscenemanager.cpp:426
namespace f4m_1412b6de0 {
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiCamera;

class NiUpdateData
{
public:
    NiUpdateData(float afTime = 0.0f, unsigned int auiFlags = 0)
        : fTime(afTime), pCamera(0), Flags(auiFlags), RenderObjects(0), FadeNodeDepth(0)
    {
    }

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiObjectNET
{
public:
    virtual ~NiObjectNET();

    unsigned int m_uiRefCount;
    const char* m_kName;
    void* m_spControllers;
    void* m_spExtraDataList;
};

class NiAVObject : public NiObjectNET
{
public:
    void Update(NiUpdateData& arData);

    void* m_pkParent;
    NiTransform m_kLocal;
};

class NiCamera : public NiAVObject
{
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class UI3DSceneManager
{
public:
    void SetCameraRotate(const NiMatrix3& akRot);

    void* unk00;
    void* p3dInterfaceCullingProcess;
    void* sp3dInterfaceAccum;
    NiPointer<NiCamera> spUICamera;
};

// src: PC_PDB_2019 0x1412b6de0
void UI3DSceneManager::SetCameraRotate(const NiMatrix3& akRot)
{
    if (spUICamera)
    {
        spUICamera->m_kLocal.m_Rotate = akRot;
        NiUpdateData data;
        spUICamera->Update(data);
    }
}
}   // namespace f4m_1412b6de0

// @f4 0x1412b6e80
// UI3DSceneManager::SetCameraFOV   ui3dscenemanager.cpp:439
namespace f4m_1412b6e90 {
// Gamebryo NiFrustum: the constructor NiFrustum(bool) 0x141bae200 zeroes the six planes and stores bOrtho at 0x18;
// NiCamera::SetViewFrustum 0x141bac520 reads left, right, top, bottom (0x00-0x0C), near (0x10) and far (0x14).
class NiFrustum
{
public:
    NiFrustum(bool bOrtho);

    float fLeft;    // 0x00
    float fRight;   // 0x04
    float fTop;     // 0x08
    float fBottom;  // 0x0C
    float fNear;    // 0x10
    float fFar;     // 0x14
    bool bOrtho;    // 0x18
};

// Gamebryo NiCamera: only the members from the frustum on. SetViewFrustum copies the frustum to 0x160 and raises
// its near plane to fFar / fMaxFarNearRatio (0x180) when that is larger: the largest far/near ratio the camera takes.
class NiCamera
{
public:
    void SetViewFrustum(const NiFrustum& kFrustum);

    unsigned char unk00[0x160];    // NiAVObject and the rest of the camera state
    NiFrustum m_kFrustum;          // 0x160
    unsigned char unk17C[4];       // 0x17C
    float fMaxFarNearRatio;        // 0x180
};

// Gamebryo NiPointer<T>: a reference-counted pointer that converts to T*.
template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// The 3D scene the interface renders into (288 bytes). Layout from the PDB up to the camera; the base
// (BSTSingletonSDM<UI3DSceneManager, BSTSingletonSDMOpStaticBuffer>) keeps its size as an unnamed field until its
// type is in include/.
class UI3DSceneManager
{
public:
    void SetCameraFOV(float afFOV);

    void* unk00;                                 // 0x00  BSTSingletonSDM<UI3DSceneManager, BSTSingletonSDMOpStaticBuffer>
    void* unk08;                                 // 0x08  BSCullingProcess* p3dInterfaceCullingProcess
    void* unk10;                                 // 0x10  NiPointer<BSShaderAccumulator> sp3dInterfaceAccum
    NiPointer<NiCamera> spUICamera;              // 0x18
};

extern const float DAT_14377c708;    // 15.0: near plane of the interface camera
extern const float DAT_14377c720;    // 15000.0: far plane of the interface camera
extern unsigned int DAT_146541f68;   // the two values whose ratio scales top and bottom (height over width, as
extern unsigned int DAT_146541f6c;   // uPipboyTargetHeight / uPipboyTargetWidth do in SetCameraFrustumForPipboy)
extern const float DEG_TO_RAD_f;    // 0.017453292 (DEG_TO_RAD)

// src: PC_PDB_2019 0x1412b6e90
void UI3DSceneManager::SetCameraFOV(float afFOV)
{
    if (spUICamera)
    {
        NiFrustum fr(false);
        NiCamera* pCamera = spUICamera;   // read once: it stays in a register across the calls
        fr.fFar = DAT_14377c720;
        fr.fNear = DAT_14377c708;
        pCamera->fMaxFarNearRatio = fr.fFar / fr.fNear;
        const float fAspect = (float)DAT_146541f6c / (float)DAT_146541f68;
        const float fTan = tanf(afFOV * DEG_TO_RAD_f * 0.15f);
        fr.bOrtho = false;
        fr.fLeft = -(fTan * 0.75f);
        fr.fRight = fTan * 0.75f;
        fr.fBottom = -(fTan * fAspect * 0.75f);
        fr.fTop = fTan * fAspect * 0.75f;
        pCamera->SetViewFrustum(fr);
    }
}
}   // namespace f4m_1412b6e90

// @f4 0x1412b7060
// UI3DSceneManager::SetCameraFrustumForPipboy   ui3dscenemanager.cpp:468
namespace f4m_1412b7070 {
// src: Gamebryo NiFrustum (PC_PDB_2019 constructor NiFrustum::NiFrustum 0x141bae200)
class NiFrustum
{
public:
    NiFrustum(bool bOrtho = false);

    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    bool m_bOrtho;
};

// src: Gamebryo NiCamera (only the members used here; SetViewFrustum 0x141bac520)
class NiCamera
{
public:
    void SetViewFrustum(const NiFrustum& kFrustum);
    void SetMaxFarNearRatio(float fMaxFarNearRatio) { m_fMaxFarNearRatio = fMaxFarNearRatio; }

    unsigned char pad00[0x180];
    float m_fMaxFarNearRatio;   // 0x180
};

template <class T> class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (UI3DSceneManager, 288 bytes; only the members used here)
class UI3DSceneManager
{
public:
    void SetCameraFrustumForPipboy();

    unsigned char pad00[0x18];
    NiPointer<NiCamera> spUICamera;   // 0x18
};

extern SettingT<INISettingCollection> fUICameraNearDistance;
extern SettingT<INISettingCollection> fUICameraFarDistance;
extern SettingT<INISettingCollection> fDefaultFOV;
extern SettingT<INIPrefSettingCollection> uPipboyTargetHeight;
extern SettingT<INIPrefSettingCollection> uPipboyTargetWidth_f;   // src: reasoned name uPipboyTargetWidth (not in the map)
extern float DEG_TO_RAD_f;   // src: reasoned (the scale the game applies to the FOV setting; meaning unknown)

// src: PC_PDB_2019 0x1412b7070
void UI3DSceneManager::SetCameraFrustumForPipboy()
{
    if (spUICamera)
    {
        NiFrustum fr(false);
        fr.m_fFar = fUICameraFarDistance.uValue.f;   // Q14: far read before near (the game loads the far distance first)
        fr.m_fNear = fUICameraNearDistance.uValue.f;
        spUICamera->SetMaxFarNearRatio(fr.m_fFar / fr.m_fNear);
        const float fAspect = (float)uPipboyTargetHeight.uValue.u / (float)uPipboyTargetWidth_f.uValue.u;
        const float fTan = tanf(fDefaultFOV.uValue.f * DEG_TO_RAD_f * 0.15f);
        fr.m_bOrtho = false;
        fr.m_fLeft = -(fTan * 0.75f);
        fr.m_fRight = fTan * 0.75f;
        fr.m_fBottom = -(fTan * fAspect * 0.75f);
        fr.m_fTop = fTan * fAspect * 0.75f;
        spUICamera->SetViewFrustum(fr);
    }
}
}   // namespace f4m_1412b7070

// @f4 0x1412b7210
// UI3DSceneManager::GetRayFromScreenPoint   ui3dscenemanager.cpp:269
namespace f4m_1412b7220 {
struct SceneCamera;
struct WorldPosition;
struct WorldDirection;

struct ScreenPoint
{
    float x;
    float y;
};

struct CameraView
{
    void* dispatch;
    void* owner;
    void* viewport;
    SceneCamera* camera;
};

extern uint32_t DAT_146541f68;
extern uint32_t DAT_146541f6c;

bool NiCamera_WindowPointToRay(SceneCamera* camera, int32_t x, int32_t y, WorldDirection* direction,
                   WorldPosition* origin, float viewportWidth, float viewportHeight);

bool UI3DSceneManager_GetRayFromScreenPoint(CameraView* view, WorldPosition* origin, WorldDirection* direction, const ScreenPoint& point)
{
    return NiCamera_WindowPointToRay(view->camera, static_cast<int32_t>(point.x), static_cast<int32_t>(point.y),
                         direction, origin, static_cast<float>(DAT_146541f68), static_cast<float>(DAT_146541f6c));
}
}   // namespace f4m_1412b7220

// @f4 0x1412b7270
// UI3DSceneManager::GetScreenPointFromWorldPoint   ui3dscenemanager.cpp:274
namespace f4m_1412b7280 {
// The smoothing constant.  src: data in the executable
extern "C" float DAT_142c89518;

// Runs the interpolation with the two records and the constant.  src: traced callee
extern "C" void NiCamera_WorldPtToScreenPt3(void* pTarget, void* pSource, void* pRecord,
                              void* pField4, void* pField8, float fConstant);

// The three-word record.  src: reasoned name
struct Record {
    uint32_t m_uField0;   // +0x00
    uint32_t m_uField4;   // +0x04
    uint32_t m_uField8;   // +0x08
};

// The owner holding the target.  src: reasoned name
struct Owner {
    uint8_t m_pad00[0x18];
    void* m_pField18;   // +0x18
};

// Forwards the record to the interpolation routine.  src: reasoned name
void UI3DSceneManager_GetScreenPointFromWorldPoint(Owner* self, Record* pRecord, void* pSource)
{
    NiCamera_WorldPtToScreenPt3(self->m_pField18, pSource, pRecord,
                  (char*)pRecord + 4, (char*)pRecord + 8, DAT_142c89518);
}
}   // namespace f4m_1412b7280

// @f4 0x1412b72b0
// UI3DSceneManager::AddImageSpaceMod   ui3dscenemanager.cpp:283
namespace f4m_1412b72c0 {
struct PointerArray_1412b72c0
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10

    int Find(void* item) const
    {
        int index = -1;
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i)
        {
            if (index != -1)
                break;
            if (data[i] == item)
                index = i;
        }
        return index;
    }
};

struct Owner_1412b72c0
{
    char pad000[0xa8];
    PointerArray_1412b72c0 items;   // 0xA8
};

void BSTArray_Add(PointerArray_1412b72c0* array, void** item);

// Appends the item to the owner's list unless it is null or already present.
void UI3DSceneManager_AddImageSpaceMod(Owner_1412b72c0* owner, void** item)
{
    if (*item)
    {
        PointerArray_1412b72c0* items = &owner->items;
        if (items->Find(*item) == -1)
            BSTArray_Add(items, item);
    }
}
}   // namespace f4m_1412b72c0

// @f4 0x1412b73b0
// UI3DSceneManager::RefreshSchemeLights   ui3dscenemanager.cpp:307
namespace f4m_1412b73c0 {
// Runs the sub-object's update.  src: reasoned name
extern "C" void MenuLight_ClearLights(void* aSub);

// Runs the shared update.  src: reasoned name
extern "C" void ShadowSceneNode_ProcessQueuedLights(void* a28, void* a8);

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x08];
    void* m_p8;           // 0x08
    char pad010[0x18];
    void* m_p28;          // 0x28
    char pad030[0x40];
    void** m_p70;         // 0x70
    char pad078[0x10];
    unsigned int m_u88;   // 0x88
};

// Updates the active sub-object and runs the shared update.
// src: reasoned name
void UI3DSceneManager_RefreshSchemeLights(Self* self)
{
    unsigned int n = self->m_u88;
    if (n != 0)
    {
        void* sub = self->m_p70[n];
        if (sub != NULL)
            MenuLight_ClearLights(sub);
    }

    ShadowSceneNode_ProcessQueuedLights(self->m_p28, self->m_p8);
}
}   // namespace f4m_1412b73c0

// @f4 0x1412b73f0
// UI3DSceneManager::InitLightingSchemes   ui3dscenemanager.cpp:137
namespace f4m_1412b7400 {
extern __declspec(thread) int32_t etMemContextS;

struct MemoryContextGuard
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

extern "C" {
bool BSTArrayHeapAllocator_Allocate(void* alloc, uint32_t newCap, uint32_t elemSize);
bool BSTArrayHeapAllocator_Reallocate(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t growBy, uint32_t minCap, uint32_t elemSize);
}

class MenuLight;

class MenuLightArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Resize(uint32_t newSize)
    {
        if (size != newSize && capacity < newSize)
        {
            bool ok;
            if (capacity == 0)
            {
                ok = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(MenuLight*));
            }
            else
            {
                ok = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(MenuLight*));
            }
            if (!ok)
            {
                return;
            }
        }
        size = newSize;
    }

    MenuLight*& operator[](uint32_t idx)
    {
        return static_cast<MenuLight**>(data)[idx];
    }
};

class UI3DSceneManager
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t pSchemeParentNodesA[8];
    MenuLightArray LightingSchemes;

protected:
    void InitLightingSchemes();
};

// src: PC_PDB_2019 0x1412b7400
void UI3DSceneManager::InitLightingSchemes()
{
    MemoryContextGuard guard;
    guard.Enter(0x42);

    LightingSchemes.Resize(8);
    for (uint32_t i = 0; i < 8; ++i)
    {
        LightingSchemes[i] = 0;
    }

    guard.Leave();
}
}   // namespace f4m_1412b7400

// @f4 0x1412b7550
// MenuLight::ClearLights   ui3dscenemanager.cpp:615
namespace f4m_1412b7560 {
struct Handle_1412b7560
{
    virtual void unk00();
    virtual void unk08();

    long refCount;                  
    uint32_t unk0c;                 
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
    void* unkb8;                    
};

struct Manager_1412b7560
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8(void* arg);
};

struct Object_1412b7560
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    Handle_1412b7560* unk20;         
    Object_1412b7560* unk28;         
    Manager_1412b7560* unk30;        
    uint8_t unk38;                   
};

struct Global_1412b7560
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    Manager_1412b7560* unk28;        
};

extern Global_1412b7560* DAT_145aa4730;

void ShadowSceneNode_RemoveLight(Manager_1412b7560* manager, Handle_1412b7560** handle);

void MenuLight_ClearLights(Object_1412b7560* object)
{
    if (object->unk28)
        MenuLight_ClearLights(object->unk28);

    if (object->unk20)
    {
        Global_1412b7560* global = DAT_145aa4730;
        ShadowSceneNode_RemoveLight(global->unk28, &object->unk20);

        Manager_1412b7560* manager;
        if (object->unk38 && object->unk30)
            manager = object->unk30;
        else
            manager = DAT_145aa4730->unk28;

        manager->unk1e8(object->unk20->unkb8);

        (&object->unk30)[0] = 0;

        Handle_1412b7560* handle = object->unk20;
        if (handle)
        {
            object->unk20 = 0;
            long count0 = _InterlockedDecrement(&handle->refCount);
            if (count0 == 0)
                handle->unk08();
        }

        object->unk38 = 0;
    }
}
}   // namespace f4m_1412b7560

// @f4 0x1412b7600
// MenuLight::AttachLightsToNode   ui3dscenemanager.cpp:698
namespace f4m_1412b7610 {
// src: PC_PDB_2019 0x1412b7610

template <class T> struct NiPointer
{
    T* pObject;
};

struct NiColor
{
    float r, g, b;
};

class NiAVObject;
class NiNode;
class NiLight;

// NiAVObject's interface as the image lays out its vtable: the 58 slots a node inherits.
class NiAVObject
{
public:
    virtual void Destroy();                              // 0
    virtual void DeleteThis();                           // 1
    virtual const void* GetRTTI() const;                 // 2
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual int ReturnZero11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual int ReturnZero21();
    virtual void Unused22();
    virtual int ReturnZero23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void LoadBinary();                           // 27
    virtual void LinkObject();                           // 28
    virtual bool RegisterStreamables();                  // 29
    virtual void SaveBinary();                           // 30
    virtual bool IsEqual(NiAVObject* pObject);           // 31
    virtual void ProcessClone();                         // 32
    virtual void PostLinkObject();                       // 33
    virtual void Unused34();
    virtual const void* GetStreamableRTTI() const;       // 35
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Unused41();
    virtual void Unused42();
    virtual void Unused43();
    virtual void Unused44();
    virtual void SetAppCulled(bool bCulled);             // 45
    virtual void Unused46();
    virtual void SetSelectiveUpdateFlags(bool& a, bool b, bool c);   // 47
    virtual void Unused48();
    virtual void UpdateSelectedDownwardPass();           // 49
    virtual void Unused50();
    virtual void Unused51();
    virtual void UpdateWorldData();                      // 52
    virtual void Unused53();
    virtual void UpdateTransforms();                     // 54
    virtual void Unused55();
    virtual void Unused56();
    virtual void OnVisible();                            // 57
};

// The node interface proper: the children operations follow NiAVObject's slots.
class NiNode : public NiAVObject
{
public:
    virtual void AttachChild(NiAVObject* pkChild, bool bUseFirstFreeIndex);      // 58
    virtual void Unused59();
    virtual void DetachChild(NiAVObject* pkChild);                                // 60
    virtual void DetachChild(NiAVObject* pkChild, NiPointer<NiAVObject>& spObject);   // 61
    virtual void DetachChildAt(unsigned int uiIndex, NiPointer<NiAVObject>& spObject);  // 62
    virtual void Unused63();
    virtual void SetAt(unsigned int uiIndex, NiAVObject* pkChild, NiPointer<NiAVObject>& spObject);  // 64
    virtual void Unused65();
    virtual void Unused66();

    uint8_t pad0[0x120];
    void* m_kChildren;        // 0x120
    uint8_t pad128[0x14];
    float fMeshLODFadeAmount; // 0x13c
};

class NiLight : public NiAVObject
{
};

class ShadowSceneNode : public NiNode
{
};

class NiCamera;
class BSShaderAccumulator;

struct UI3DSceneManager
{
    void* pUnused0;                                   // 0x00
    void* p3dInterfaceCullingProcess;                 // 0x08
    NiPointer<BSShaderAccumulator> sp3dInterfaceAccum;  // 0x10
    NiPointer<NiCamera> spUICamera;                   // 0x18
    BSSpinLock ScenegraphLock;                        // 0x20
    ShadowSceneNode* pShadowNode;                     // 0x28
};

extern UI3DSceneManager* DAT_145aa4730;

struct BSLight
{
    void* pVtable;                    // 0x00
    volatile long uiRefCount;         // 0x08
    uint32_t uiPad0c;                 // 0x0c
    float fLODDimmer;                 // 0x10
    float fLuminance;                 // 0x14
    uint32_t usFrustumCull;           // 0x18
    uint32_t uiPad1c;                 // 0x1c
    float kGoboProjection[16];        // 0x20
    float kShapeRotation[9];          // 0x60
    uint32_t uiPad84[3];              // 0x84
    float bPointPosition[3];          // 0x90
    uint32_t uiPad9c;                 // 0x9c
    float fCenterAndHalfExtents[6];   // 0xa0
    NiPointer<NiLight> spLight;       // 0xb8
};

class MenuLight
{
public:
    NiColor Color;             // 0x00
    NiPoint3 Location;         // 0x0c
    float fRadius;             // 0x18
    float fDimmerValue;        // 0x1c
    NiPointer<BSLight> spLight;   // 0x20
    MenuLight* pNext;          // 0x28
    NiNode* pNode;             // 0x30
    bool bAttachedToNode;      // 0x38

    void AttachLightsToNode(NiNode* apNode);
};

void MenuLight::AttachLightsToNode(NiNode* apNode)
{
    if (pNext)
        pNext->AttachLightsToNode(apNode);

    if (spLight.pObject && apNode)
    {
        NiNode* pParent;
        if (bAttachedToNode && pNode)
            pParent = pNode;
        else
            pParent = DAT_145aa4730->pShadowNode;

        pParent->DetachChild(spLight.pObject->spLight.pObject);
        apNode->AttachChild(spLight.pObject->spLight.pObject, true);
        pNode = apNode;
        bAttachedToNode = true;
    }
}
}   // namespace f4m_1412b7610

// @f4 0x1412b7690
// MenuLight::DeleteChildren   ui3dscenemanager.cpp:731
namespace f4m_1412b76a0 {
// src: PC_PDB_2019 0x1412b76a0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
void MenuLight_DeleteChildren(uint8_t*);
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

void MenuLight_DeleteChildren(uint8_t* self)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    if ((*(uint64_t*)(self + 0x28) != (uint64_t)0)) {
        MenuLight_DeleteChildren((uint8_t*)*(uint64_t*)(self + 0x28));
    }
    t0 = *(uint64_t*)(self + 0x28);
    if ((t0 != (uint64_t)0)) {
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x20);
        if ((t1 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            if ((r2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))();
            }
        }
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, (uint8_t*)t0, false);
        v0 = t0;
    } else {
        v0 = (uint64_t)0;
    }
    *(uint64_t*)(self + 0x28) = (uint64_t)0;
}
}   // namespace f4m_1412b76a0

// @f4 0x1412b7710
// MenuLight::SetLast   ui3dscenemanager.cpp:720
namespace f4m_1412b7720 {
struct Owner
{
    uint8_t unknown000[0x28];
    void* child;
};

void MenuLight_SetLast(Owner* object, void* child)
{
    void* previous = object->child;
    if (previous)
        MenuLight_SetLast((Owner*)previous, child);
    object->child = child;
}
}   // namespace f4m_1412b7720

// @f4 0x1412b77c0
// Find<NiPointer<ImageSpaceModifierInstance>,ArrayEqualFunctor<NiPointer<ImageSpaceModifierInstance>,NiPointer<ImageSpaceModifierInstance> >,BSTArrayHeapAllocator,NiPointer<ImageSpaceModifierInstance> >   bstarrayalg.h:197
namespace f4m_1412b77d0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1412b77d0

// @f4 0x1412b7810
// Find<NiPointer<ImageSpaceModifierInstance>,BSTArrayHeapAllocator,NiPointer<ImageSpaceModifierInstance> >   bstarrayalg.h:220
namespace f4m_1412b7820 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1412b7820

// @f4 0x1412b7860
// BSTArray<MenuLight *,BSTArrayHeapAllocator>::BSTArray<MenuLight *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1412b7870 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1412b7870

// @f4 0x1412b7880
// BSTArray<NiPointer<ImageSpaceModifierInstance>,BSTArrayHeapAllocator>::BSTArray<NiPointer<ImageSpaceModifierInstance>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1412b7890 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1412b7890

// @f4 0x1412b78a0
// BSTArray<enum INTERFACE_LIGHT_SCHEME,BSTArrayHeapAllocator>::BSTArray<enum INTERFACE_LIGHT_SCHEME,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1412b78b0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_3(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1412b78b0

// @f4 0x1412b7930
// BSTArray<MenuLight *,BSTArrayHeapAllocator>::~BSTArray<MenuLight *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1412b7940 {
struct MenuLight;  // MenuLight
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<MenuLight*, BSTArrayHeapAllocator>
struct MenuLightPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void MenuLightPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1412b7940

// @f4 0x1412b7970
// BSTArray<NiPointer<ImageSpaceModifierInstance>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<ImageSpaceModifierInstance>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1412b7980 {
struct RefBase_1412b7980 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1412b7980 { RefBase_1412b7980* obj; };

struct ScrapArr_1412b7980 {
    Elem_1412b7980* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_2();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1412b7980::BSTArray_dtor_2() {
    Elem_1412b7980* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_1412b7980

// @f4 0x1412b79e0
// BSTArray<enum INTERFACE_LIGHT_SCHEME,BSTArrayHeapAllocator>::~BSTArray<enum INTERFACE_LIGHT_SCHEME,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1412b79f0 {
struct INTERFACE_LIGHT_SCHEME;  // INTERFACE_LIGHT_SCHEME
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>
struct INTERFACE_LIGHT_SCHEMEArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void INTERFACE_LIGHT_SCHEMEArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1412b79f0

// @f4 0x1412b7b00
// NiPointer<ImageSpaceModifierInstance>::`scalar deleting destructor'
namespace f4m_1412b7b10 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiPointer_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1412b7b10

// @f4 0x1412b7b70
// MenuLight::`scalar deleting destructor'
namespace f4m_1412b7b80 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x20];
	NiRefObject* p20;
};


Object* MenuLight_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p20 = apThis->p20)
	{
		if (_InterlockedDecrement(&p20->m_uiRefCount) == 0)
			p20->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1412b7b80

// @f4 0x1412b7be0
// BSTArray<NiPointer<ImageSpaceModifierInstance>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1412b7bf0 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class ImageSpaceModifierInstance : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        T* pointer = other.object;
        if (pointer) {
            pointer->IncRefCount();
        }
        object = pointer;
    }

    T* object;
};

// BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>
struct ImageSpaceModifierInstanceNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<ImageSpaceModifierInstance>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t ImageSpaceModifierInstanceNiPtrArray::Add(const NiPointer<ImageSpaceModifierInstance>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<ImageSpaceModifierInstance>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<ImageSpaceModifierInstance>*>(data)[index]) NiPointer<ImageSpaceModifierInstance>(item);
    }
    return index;
}
}   // namespace f4m_1412b7bf0

// @f4 0x1412b7c50
// BSTArray<enum INTERFACE_LIGHT_SCHEME,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1412b7c60 {
struct UInt32Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t PushBack(const uint32_t& item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
		if (index != 0xFFFFFFFF)
			new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
		return index;
	}
};

// Appends one value to the array, growing it through the heap allocator when needed; returns the new index.
uint32_t BSTArray_Add_2(UInt32Array* array, const uint32_t* value)
{
	return array->PushBack(*value);
}
}   // namespace f4m_1412b7c60

// @f4 0x1412b7cb0
// BSTArray<NiPointer<ImageSpaceModifierInstance>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1412b7cc0 {
struct NiPointerImageSpaceModifierInstance;  // NiPointer<ImageSpaceModifierInstance>

// BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>
struct NiPointerImageSpaceModifierInstanceArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerImageSpaceModifierInstanceArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<ImageSpaceModifierInstance>) */);
}
}   // namespace f4m_1412b7cc0

// @f4 0x1412b7cf0
// BSTArray<enum INTERFACE_LIGHT_SCHEME,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1412b7d00 {
struct INTERFACE_LIGHT_SCHEME;  // INTERFACE_LIGHT_SCHEME

// BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>
struct INTERFACE_LIGHT_SCHEMEArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t INTERFACE_LIGHT_SCHEMEArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(INTERFACE_LIGHT_SCHEME) */);
}
}   // namespace f4m_1412b7d00

// @f4 0x1412b7d30
// BSTArray<MenuLight *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1412b7d40 {
struct MenuLight;  // MenuLight

// BSTArray<MenuLight*, BSTArrayHeapAllocator>
struct MenuLightPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void MenuLightPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1412b7d40

// @f4 0x1412b7d60
// BSTArray<NiPointer<ImageSpaceModifierInstance>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1412b7d70 {
struct RefBase_1412b7d70 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_1412b7d70 {
    RefBase_1412b7d70* obj;
};
struct Elem16_1412b7d70 {
    RefBase_1412b7d70* obj;
    uint64_t unk08;
};

struct ScrapArr_1412b7d70 {
    Elem8_1412b7d70* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1412b7d70::BSTArray_Clear(bool freeMem) {
    Elem8_1412b7d70* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1412b7d70

// @f4 0x1412b7de0
// BSTArray<enum INTERFACE_LIGHT_SCHEME,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1412b7df0 {
struct INTERFACE_LIGHT_SCHEME;  // INTERFACE_LIGHT_SCHEME

// BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>
struct INTERFACE_LIGHT_SCHEMEArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void INTERFACE_LIGHT_SCHEMEArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1412b7df0

// @f4 0x1412b7e30
// BSTArray<NiPointer<ImageSpaceModifierInstance>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1412b7e40 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1412b7e40

// @f4 0x1412b7ee0
// BSTArray<NiPointer<ImageSpaceModifierInstance>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1412b7ef0 {
struct NiPointerImageSpaceModifierInstance;  // NiPointer<ImageSpaceModifierInstance>

// BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>
struct NiPointerImageSpaceModifierInstanceArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerImageSpaceModifierInstanceArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<ImageSpaceModifierInstance>) */);
}
}   // namespace f4m_1412b7ef0

// @f4 0x1412b7f10
// BSTArray<enum INTERFACE_LIGHT_SCHEME,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1412b7f20 {
struct INTERFACE_LIGHT_SCHEME;  // INTERFACE_LIGHT_SCHEME

// BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>
struct INTERFACE_LIGHT_SCHEMEArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void INTERFACE_LIGHT_SCHEMEArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 4  /* sizeof(INTERFACE_LIGHT_SCHEME) */);
}
}   // namespace f4m_1412b7f20

// @f4 0x1412b7f90
// BSTArray<NiPointer<ImageSpaceModifierInstance>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1412b7fa0 {
extern "C" long _InterlockedDecrement(long volatile* value);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        const unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }

private:
    long refCount;
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

class ImageSpaceModifierInstance : public NiRefObject {};
template <class T, class Allocator> class BSTArray;
template <> class BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Remove(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x1412b7fa0
void BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>::Remove(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef NiPointer<ImageSpaceModifierInstance> Item;
    if (aiHowMany == size) {
        Item* item = static_cast<Item*>(data);
        if (item) {
            const unsigned total = size;
            for (unsigned i = 0; i < total; ++i)
                item[i].~Item();
            size = 0;
        }
    } else {
        Item* item = static_cast<Item*>(data) + aiIndex;
        if (aiHowMany) {
            size_t count = aiHowMany;
            do {
                item->~Item();
                ++item;
            } while (--count);
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(Item));
        size -= aiHowMany;
    }
}
}   // namespace f4m_1412b7fa0

// @f4 0x1412b8070
// BSTArray<enum INTERFACE_LIGHT_SCHEME,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1412b8080 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 4);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1412b8080

// @f4 0x1412b80d0
// BSTArray<enum INTERFACE_LIGHT_SCHEME,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1412b80e0 {
// Stand-in: its values are not used here.
enum INTERFACE_LIGHT_SCHEME {
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1412b80e0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<INTERFACE_LIGHT_SCHEME> BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<INTERFACE_LIGHT_SCHEME>);
}   // namespace f4m_1412b80e0

// @f4 0x1412b8170
// BSTArray<MenuLight *,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1412b8180 {
struct PointerStorage
{
    void** entries;
    uint32_t capacity;
};

bool BSTArrayHeapAllocator_Allocate(PointerStorage* storage, uint32_t capacity, uint32_t entrySize);
bool BSTArrayHeapAllocator_Reallocate(PointerStorage* storage, uint32_t capacity, uint32_t count,
                   uint32_t firstMovedEntry, uint32_t firstNewEntry, uint32_t entrySize);

struct PointerArray
{
    PointerStorage storage;
    uint32_t count;

    void Clear()
    {
        if (storage.entries)
            count = 0;
    }

    bool BSTArray_SetSize(uint32_t newCount);
};

bool PointerArray::BSTArray_SetSize(uint32_t newCount)
{
    bool resized = true;
    if (newCount == 0)
    {
        Clear();
    }
    else if (newCount == count)
    {
        resized = newCount == count;
    }
    else if (newCount > storage.capacity)
    {
        resized = storage.capacity == 0
            ? BSTArrayHeapAllocator_Allocate(&storage, newCount, sizeof(void*))
            : BSTArrayHeapAllocator_Reallocate(&storage, newCount, count, 0, 0, sizeof(void*));
    }

    if (resized)
        count = newCount;
    return resized;
}
}   // namespace f4m_1412b8180

// @f4 0x142acf9c0
// `dynamic initializer for 'UI3DSceneManager::fBookLightDimmerValue''   ui3dscenemanager.cpp:40
namespace f4m_142acf9d0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting UI3DSceneManager_fBookLightDimmerValue;
void DestroyINISetting_fBookLightDimmerValue_Interface();
int atexit_f(void (*apFunc)());

// src: STRING "fBookLightDimmerValue:Interface"
void InitINISetting_fBookLightDimmerValue_Interface()
{
    INISettingCollection::Register(&UI3DSceneManager_fBookLightDimmerValue, 1.75f);
    atexit_f(DestroyINISetting_fBookLightDimmerValue_Interface);
}
}   // namespace f4m_142acf9d0

// @f4 0x142acfa30
// `dynamic initializer for 'UI3DSceneManager::fBookLightRadius''   ui3dscenemanager.cpp:39
namespace f4m_142acfa40 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting UI3DSceneManager_fBookLightRadius;
void DestroyINISetting_fBookLightRadius_Interface();
int atexit_f(void (*apFunc)());

// src: STRING "fBookLightRadius:Interface"
void InitINISetting_fBookLightRadius_Interface()
{
    INISettingCollection::Register(&UI3DSceneManager_fBookLightRadius, 400.0f);
    atexit_f(DestroyINISetting_fBookLightRadius_Interface);
}
}   // namespace f4m_142acfa40

// @f4 0x142acfaa0
// `dynamic initializer for 'UI3DSceneManager::fBookLightX''   ui3dscenemanager.cpp:33
namespace f4m_142acfab0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting UI3DSceneManager_fBookLightX;
void DestroyINISetting_fBookLightX_Interface();
int atexit_f(void (*apFunc)());

// src: STRING "fBookLightX:Interface"
void InitINISetting_fBookLightX_Interface()
{
    INISettingCollection::Register(&UI3DSceneManager_fBookLightX, 100.0f);
    atexit_f(DestroyINISetting_fBookLightX_Interface);
}
}   // namespace f4m_142acfab0

// @f4 0x142acfb10
// `dynamic initializer for 'UI3DSceneManager::fBookLightY''   ui3dscenemanager.cpp:34
namespace f4m_142acfb20 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting UI3DSceneManager_fBookLightY;
void DestroyINISetting_fBookLightY_Interface();
int atexit_f(void (*apFunc)());

// src: STRING "fBookLightY:Interface"
void InitINISetting_fBookLightY_Interface()
{
    INISettingCollection::Register(&UI3DSceneManager_fBookLightY, 350.0f);
    atexit_f(DestroyINISetting_fBookLightY_Interface);
}
}   // namespace f4m_142acfb20

// @f4 0x142acfb80
// `dynamic initializer for 'UI3DSceneManager::fBookLightZ''   ui3dscenemanager.cpp:35
namespace f4m_142acfb90 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting UI3DSceneManager_fBookLightZ;
void DestroyINISetting_fBookLightZ_Interface();
int atexit_f(void (*apFunc)());

// src: STRING "fBookLightZ:Interface"
void InitINISetting_fBookLightZ_Interface()
{
    INISettingCollection::Register(&UI3DSceneManager_fBookLightZ, 100.0f);
    atexit_f(DestroyINISetting_fBookLightZ_Interface);
}
}   // namespace f4m_142acfb90

// @f4 0x142bf57b0
// `dynamic atexit destructor for 'UI3DSceneManager::fBookLight2DiffuseColorB''
namespace f4m_142bf57c0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* UI3DSceneManager_fBookLight2DiffuseColorB;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLight2DiffuseColorB:Interface" (the key of the setting at UI3DSceneManager_fBookLight2DiffuseColorB)
void DestroyINISetting_fBookLight2DiffuseColorB_Interface()
{
	UI3DSceneManager_fBookLight2DiffuseColorB = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLight2DiffuseColorB));
	Setting_dtor(&UI3DSceneManager_fBookLight2DiffuseColorB);
}
}   // namespace f4m_142bf57c0

// @f4 0x142bf57f0
// `dynamic atexit destructor for 'UI3DSceneManager::fBookLight2DiffuseColorG''
namespace f4m_142bf5800 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* UI3DSceneManager_fBookLight2DiffuseColorG;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLight2DiffuseColorG:Interface" (the key of the setting at UI3DSceneManager_fBookLight2DiffuseColorG)
void DestroyINISetting_fBookLight2DiffuseColorG_Interface()
{
	UI3DSceneManager_fBookLight2DiffuseColorG = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLight2DiffuseColorG));
	Setting_dtor(&UI3DSceneManager_fBookLight2DiffuseColorG);
}
}   // namespace f4m_142bf5800

// @f4 0x142bf5830
// `dynamic atexit destructor for 'UI3DSceneManager::fBookLight2DiffuseColorR''
namespace f4m_142bf5840 {
extern "C" {
extern uint64_t UI3DSceneManager_fBookLight2DiffuseColorR;
extern void** SettingT_pCollection;
void SettingT_InitCollection();
void Setting_dtor(void* obj);
}

class INISettingCollection {};
template <class T> class SettingT {
public:
    virtual void Unk0() {}
};
template class SettingT<INISettingCollection>;

// destroy_fBookLight2DiffuseColorR: initialize the global INI setting object.
void destroy_fBookLight2DiffuseColorR()
{
    SettingT<INISettingCollection> obj;
    UI3DSceneManager_fBookLight2DiffuseColorR = *(uint64_t*)&obj;
    SettingT_InitCollection();
    void** reg = (void**)SettingT_pCollection;
    void** vt = (void**)reg[0];
    ((void(__fastcall*)(void*, void*))vt[2])(reg, &UI3DSceneManager_fBookLight2DiffuseColorR);
    Setting_dtor(&UI3DSceneManager_fBookLight2DiffuseColorR);
}
}   // namespace f4m_142bf5840

// @f4 0x142bf5870
// `dynamic atexit destructor for 'UI3DSceneManager::fBookLight2DimmerValue''
namespace f4m_142bf5880 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* UI3DSceneManager_fBookLight2DimmerValue;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLight2DimmerValue:Interface" (the key of the setting at UI3DSceneManager_fBookLight2DimmerValue)
void DestroyINISetting_fBookLight2DimmerValue_Interface()
{
	UI3DSceneManager_fBookLight2DimmerValue = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLight2DimmerValue));
	Setting_dtor(&UI3DSceneManager_fBookLight2DimmerValue);
}
}   // namespace f4m_142bf5880

// @f4 0x142bf58b0
// `dynamic atexit destructor for 'UI3DSceneManager::fBookLight2Radius''
namespace f4m_142bf58c0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* UI3DSceneManager_fBookLight2Radius;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLight2Radius:Interface" (the key of the setting at UI3DSceneManager_fBookLight2Radius)
void DestroyINISetting_fBookLight2Radius_Interface()
{
	UI3DSceneManager_fBookLight2Radius = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLight2Radius));
	Setting_dtor(&UI3DSceneManager_fBookLight2Radius);
}
}   // namespace f4m_142bf58c0

// @f4 0x142bf58f0
// `dynamic atexit destructor for 'UI3DSceneManager::fBookLight2X''
namespace f4m_142bf5900 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* UI3DSceneManager_fBookLight2X;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLight2X:Interface" (the key of the setting at UI3DSceneManager_fBookLight2X)
void DestroyINISetting_fBookLight2X_Interface()
{
	UI3DSceneManager_fBookLight2X = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLight2X));
	Setting_dtor(&UI3DSceneManager_fBookLight2X);
}
}   // namespace f4m_142bf5900

// @f4 0x142bf5930
// `dynamic atexit destructor for 'UI3DSceneManager::fBookLight2Y''
namespace f4m_142bf5940 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* UI3DSceneManager_fBookLight2Y;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLight2Y:Interface" (the key of the setting at UI3DSceneManager_fBookLight2Y)
void DestroyINISetting_fBookLight2Y_Interface()
{
	UI3DSceneManager_fBookLight2Y = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLight2Y));
	Setting_dtor(&UI3DSceneManager_fBookLight2Y);
}
}   // namespace f4m_142bf5940

// @f4 0x142bf5970
// `dynamic atexit destructor for 'UI3DSceneManager::fBookLight2Z''
namespace f4m_142bf5980 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* UI3DSceneManager_fBookLight2Z;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLight2Z:Interface" (the key of the setting at UI3DSceneManager_fBookLight2Z)
void DestroyINISetting_fBookLight2Z_Interface()
{
	UI3DSceneManager_fBookLight2Z = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLight2Z));
	Setting_dtor(&UI3DSceneManager_fBookLight2Z);
}
}   // namespace f4m_142bf5980

// @f4 0x142bf59b0
// `dynamic atexit destructor for 'UI3DSceneManager::fBookLightDiffuseColorB''
namespace f4m_142bf59c0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* UI3DSceneManager_fBookLightDiffuseColorB;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightDiffuseColorB:Interface" (the key of the setting at UI3DSceneManager_fBookLightDiffuseColorB)
void DestroyINISetting_fBookLightDiffuseColorB_Interface()
{
	UI3DSceneManager_fBookLightDiffuseColorB = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightDiffuseColorB));
	Setting_dtor(&UI3DSceneManager_fBookLightDiffuseColorB);
}
}   // namespace f4m_142bf59c0

// @f4 0x142bf59f0
// `dynamic atexit destructor for 'UI3DSceneManager::fBookLightDiffuseColorG''
namespace f4m_142bf5a00 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* UI3DSceneManager_fBookLightDiffuseColorG;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightDiffuseColorG:Interface" (the key of the setting at UI3DSceneManager_fBookLightDiffuseColorG)
void DestroyINISetting_fBookLightDiffuseColorG_Interface()
{
	UI3DSceneManager_fBookLightDiffuseColorG = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightDiffuseColorG));
	Setting_dtor(&UI3DSceneManager_fBookLightDiffuseColorG);
}
}   // namespace f4m_142bf5a00

// @f4 0x142bf5a30
// `dynamic atexit destructor for 'UI3DSceneManager::fBookLightDiffuseColorR''
namespace f4m_142bf5a40 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* UI3DSceneManager_fBookLightDiffuseColorR;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightDiffuseColorR:Interface" (the key of the setting at UI3DSceneManager_fBookLightDiffuseColorR)
void DestroyINISetting_fBookLightDiffuseColorR_Interface()
{
	UI3DSceneManager_fBookLightDiffuseColorR = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightDiffuseColorR));
	Setting_dtor(&UI3DSceneManager_fBookLightDiffuseColorR);
}
}   // namespace f4m_142bf5a40

// @f4 0x142bf5a70
// `dynamic atexit destructor for 'UI3DSceneManager::fBookLightDimmerValue''
namespace f4m_142bf5a80 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* UI3DSceneManager_fBookLightDimmerValue;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightDimmerValue:Interface" (the key of the setting at UI3DSceneManager_fBookLightDimmerValue)
void DestroyINISetting_fBookLightDimmerValue_Interface()
{
	UI3DSceneManager_fBookLightDimmerValue = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightDimmerValue));
	Setting_dtor(&UI3DSceneManager_fBookLightDimmerValue);
}
}   // namespace f4m_142bf5a80

// @f4 0x142bf5ab0
// `dynamic atexit destructor for 'UI3DSceneManager::fBookLightRadius''
namespace f4m_142bf5ac0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* UI3DSceneManager_fBookLightRadius;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightRadius:Interface" (the key of the setting at UI3DSceneManager_fBookLightRadius)
void DestroyINISetting_fBookLightRadius_Interface()
{
	UI3DSceneManager_fBookLightRadius = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightRadius));
	Setting_dtor(&UI3DSceneManager_fBookLightRadius);
}
}   // namespace f4m_142bf5ac0

// @f4 0x142bf5af0
// `dynamic atexit destructor for 'UI3DSceneManager::fBookLightX''
namespace f4m_142bf5b00 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* UI3DSceneManager_fBookLightX;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightX:Interface" (the key of the setting at UI3DSceneManager_fBookLightX)
void DestroyINISetting_fBookLightX_Interface()
{
	UI3DSceneManager_fBookLightX = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightX));
	Setting_dtor(&UI3DSceneManager_fBookLightX);
}
}   // namespace f4m_142bf5b00

// @f4 0x142bf5b30
// `dynamic atexit destructor for 'UI3DSceneManager::fBookLightY''
namespace f4m_142bf5b40 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* UI3DSceneManager_fBookLightY;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightY:Interface" (the key of the setting at UI3DSceneManager_fBookLightY)
void DestroyINISetting_fBookLightY_Interface()
{
	UI3DSceneManager_fBookLightY = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightY));
	Setting_dtor(&UI3DSceneManager_fBookLightY);
}
}   // namespace f4m_142bf5b40

// @f4 0x142bf5b70
// `dynamic atexit destructor for 'UI3DSceneManager::fBookLightZ''
namespace f4m_142bf5b80 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* UI3DSceneManager_fBookLightZ;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightZ:Interface" (the key of the setting at UI3DSceneManager_fBookLightZ)
void DestroyINISetting_fBookLightZ_Interface()
{
	UI3DSceneManager_fBookLightZ = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightZ));
	Setting_dtor(&UI3DSceneManager_fBookLightZ);
}
}   // namespace f4m_142bf5b80
