#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include <limits.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x1407c1fd0
// BGSTerrainManager::SetNeedsImmediateUpdate   bgsterrainmanager.cpp:797
namespace f4m_1407c1fe0 {
extern const float CELL_WIDTH_FLOAT;
extern const float DAT_142c4b1a0;

struct CellObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t flags;
};

struct CellGrid
{
    CellObject* BGSTerrainNode_GetNodeForPoint(const NiPoint3& point, uint32_t mode);
};

struct CellObjectArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);

struct CellTracker
{
    uint64_t unk00;
    uint64_t unk08;
    CellGrid* grid;
    uint32_t unk18;
    uint32_t mode;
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
    CellObjectArray objects;
    BSSpinLock lock;

    void BGSTerrainManager_SetNeedsImmediateUpdate(const int32_t& cellX, const int32_t& cellY);
};

void CellTracker::BGSTerrainManager_SetNeedsImmediateUpdate(const int32_t& cellX, const int32_t& cellY)
{
    float half = DAT_142c4b1a0 * CELL_WIDTH_FLOAT;
    NiPoint3 point;
    point.x = static_cast<float>(cellX << 12) + half;
    point.y = static_cast<float>(cellY << 12) + half;
    point.z = 0.0f;
    if (!grid)
        return;
    CellObject* object = grid->BGSTerrainNode_GetNodeForPoint(point, mode);
    if (!object)
        return;
    BSSpinLock* spinLock = &lock;
    BSSpinLock_Lock(spinLock, 0);
    bool found = false;
    for (uint32_t i = 0; i < objects.size; ++i)
    {
        if (static_cast<CellObject**>(objects.data)[i] == object)
            found = true;
    }
    if (!found)
    {
        CellObjectArray& array = objects;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array);
        uint32_t index = array.AddUninitialized(functor, array.capacity, sizeof(CellObject*));
        if (index != 0xFFFFFFFF)
            new (static_cast<CellObject**>(array.data) + index) CellObject*(object);
        object->flags |= 0x1000;
    }
    spinLock->Unlock();
}
}   // namespace f4m_1407c1fe0

// @f4 0x1407c2230
// BGSTerrainManager::UpdateTreeLOD   bgsterrainmanager.cpp:852
namespace f4m_1407c2240 {
struct Object_1407c2240 {
    uint8_t unk00[0x10];      
    void* unk10;              
    uint8_t unk18[0x14];      
    uint32_t unk2c;           
};

struct Object2_1407c2240 {
    float x;                  
    float y;                  
    float z;                  
};

struct Local_1407c2240 {
    uint32_t unk00;            
    Object2_1407c2240 point;     
};

struct Result_1407c2240 {
    uint8_t unk00[0x40];      
    uint32_t flags;           
};

extern float HALF_CELL_WIDTH_FLOAT;

void TESObjectCELL_GetWorldXandY(void* source, float* outX, float* outY);
void* BGSTerrainNode_GetNodeForPoint(void* manager, Object2_1407c2240* point, uint32_t flags);
void TESObjectCELL_GetDataXandY(void* source, Local_1407c2240* local, uint32_t* b);
void BGSTerrainManager_SetNeedsImmediateUpdate(void* obj, Local_1407c2240* local, uint32_t* b);

void BGSTerrainManager_UpdateTreeLOD(Object_1407c2240* obj, void* source)
{
    if (!source)
        return;

    float x;
    float y;
    uint32_t b;
    Local_1407c2240 local;

    TESObjectCELL_GetWorldXandY(source, &x, &y);

    void* manager = obj->unk10;

    x += HALF_CELL_WIDTH_FLOAT;
    y += HALF_CELL_WIDTH_FLOAT;

    local.point.x = x;
    local.point.y = y;
    local.point.z = 0.0f;

    if (!manager)
        return;

    Result_1407c2240* result = (Result_1407c2240*)BGSTerrainNode_GetNodeForPoint(manager, &local.point, obj->unk2c);
    if (!result)
        return;

    result->flags |= 0x2000;

    TESObjectCELL_GetDataXandY(source, &local, &b);
    BGSTerrainManager_SetNeedsImmediateUpdate(obj, &local, &b);
}
}   // namespace f4m_1407c2240

// @f4 0x1407c2680
// BGSTerrainManager::Show   bgsterrainmanager.cpp:835
namespace f4m_1407c2690 {
uint64_t BGSTerrainChunk_AttachWater(uint8_t);
uint64_t BSDistantObjectInstanceRenderer_QInstance();
uint64_t BGSTerrainManager_SetupActiveCullState(uint64_t);

extern uint64_t BGSTerrainManager_pActiveManager;
extern uint8_t BGSTerrainManager_bUpgradeLODTextures;

uint64_t BGSTerrainManager_Show()
{
    BGSTerrainChunk_AttachWater(1);
    const uint64_t callResult2 = BSDistantObjectInstanceRenderer_QInstance();
    *reinterpret_cast<uint8_t*>(callResult2 + 0x70) = 1;
    const uint64_t value4 = BGSTerrainManager_pActiveManager;
    if (value4 == 0) {
        BGSTerrainManager_bUpgradeLODTextures = 1;
        return callResult2;
    }
    const uint64_t callResult3 = BGSTerrainManager_SetupActiveCullState(value4);
    BGSTerrainManager_bUpgradeLODTextures = 1;
    return callResult3;
}
}   // namespace f4m_1407c2690

// @f4 0x1407c26c0
// BGSTerrainManager::Hide   bgsterrainmanager.cpp:820
namespace f4m_1407c26d0 {
class Type_145a544d8;
class Type_145a544d0;
struct Result3;

class Type_145a544d8
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45(unsigned char);
};

class Type_145a544d0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45(unsigned char);
};

struct Result3
{
	char pad00[0x70];
	unsigned char u70;
};

extern Type_145a544d8* BGSTerrainManager_spLODObjectRoot;
extern Type_145a544d0* BGSTerrainManager_spLODLandRoot;
extern unsigned char BGSTerrainManager_bDegradeLODTextures;
void BGSTerrainChunk_AttachWater(unsigned int);
Result3* BSDistantObjectInstanceRenderer_QInstance();

void BGSTerrainManager_Hide()
{
	Type_145a544d8* v0 = BGSTerrainManager_spLODObjectRoot;
	if (v0)
	{
	v0->V45(1);
	}
	Type_145a544d0* v1 = BGSTerrainManager_spLODLandRoot;
	if (v1)
	{
	v1->V45(1);
	}
	BGSTerrainChunk_AttachWater(0);
	Result3* r3 = BSDistantObjectInstanceRenderer_QInstance();
	Result3* v2 = r3;
	r3->u70 = 0;
	BGSTerrainManager_bDegradeLODTextures = 1;
}
}   // namespace f4m_1407c26d0

// @f4 0x1407c2760
// BGSTerrainManager::GetCurrentWorldHasLOD   bgsterrainmanager.cpp:659
namespace f4m_1407c2770 {
extern uint64_t tes_f;
uint64_t TES_GetWorldSpace(uint64_t);
uint64_t TESWorldSpace_GetTerrainManager(uint64_t, uint64_t);

uint8_t BGSTerrainManager_GetCurrentWorldHasLOD(void)

{
  int64_t value1;
  int64_t value2;
  
  value2 = TES_GetWorldSpace((uint64_t)(tes_f));
  if (value2 != 0) {
    value1 = TESWorldSpace_GetTerrainManager((uint64_t)(value2),(uint64_t)(0));
    if (value1 != 0) {
      value2 = TESWorldSpace_GetTerrainManager((uint64_t)(value2),(uint64_t)(0));
      if (*(char *)(value2 + 0x3d) != '\0') {
        return 1;
      }
    }
  }
  return 0;
}
}   // namespace f4m_1407c2770

// @f4 0x1407c2960
// BGSTerrainManager::SetMapMode   bgsterrainmanager.cpp:876
namespace f4m_1407c2970 {
uint64_t BGSTerrainNode_LeaveMapMode(uint64_t);
uint64_t BGSTerrainNode_SetMapMode(uint64_t);

extern uint8_t BSSubIndexTriShape_bDisableSegmentedTriShapes;

void BGSTerrainManager_SetMapMode(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x3d);
    if (!(value1 == 0)) {
        *reinterpret_cast<uint8_t*>(arg1) = static_cast<uint8_t>(arg2);
        if (!(static_cast<uint8_t>(arg2) == 0)) {
            BSSubIndexTriShape_bDisableSegmentedTriShapes = 1;
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
            BGSTerrainNode_SetMapMode(value4);
            return;
        }
        BSSubIndexTriShape_bDisableSegmentedTriShapes = 0;
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        BGSTerrainNode_LeaveMapMode(value4);
        return;
    }
    return;
}
}   // namespace f4m_1407c2970

// @f4 0x1407c29a0
// BGSTerrainManager::LoadMap   bgsterrainmanager.cpp:904
namespace f4m_1407c29b0 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void BGSTerrainNode_RefreshSettings();
unsigned __int64 BGSTerrainChunk_AllocateStaticData();
void BGSTerrainNode_LoadMapData(unsigned __int64);

void BGSTerrainManager_LoadMap(Object* apThis)
{
	BGSTerrainNode_RefreshSettings();
	unsigned __int64 r1 = BGSTerrainChunk_AllocateStaticData();
	unsigned __int64 v0 = apThis->u10;
	if (v0)
	{
	unsigned __int64 v1 = r1;
	BGSTerrainNode_LoadMapData(v0);
	return;
	}
}
}   // namespace f4m_1407c29b0

// @f4 0x1407c2a50
// BGSTerrainManager::RemoveFadeNode   bgsterrainmanager.cpp:1134
namespace f4m_1407c2a60 {
class BGSTerrainNode;

// The engine array of terrain nodes: block at 0x00, capacity at 0x08, the
// shared size bookkeeping at 0x10.
struct FadeNodeArray {
    BGSTerrainNode** data;  // 0x00
    uint32_t capacity;      // 0x08
    uint32_t data0c;        // 0x0c
    BSTArrayBase base;      // 0x10
};

// The terrain manager: only the fade-node array at 0xE8 is used here.
struct BGSTerrainManager {
    uint64_t data000;  // 0x000
    uint64_t data008;  // 0x008
    uint64_t data010;  // 0x010
    uint64_t data018;  // 0x018
    uint64_t data020;  // 0x020
    uint64_t data028;  // 0x028
    uint64_t data030;  // 0x030
    uint64_t data038;  // 0x038
    uint64_t data040;  // 0x040
    uint64_t data048;  // 0x048
    uint64_t data050;  // 0x050
    uint64_t data058;  // 0x058
    uint64_t data060;  // 0x060
    uint64_t data068;  // 0x068
    uint64_t data070;  // 0x070
    uint64_t data078;  // 0x078
    uint64_t data080;  // 0x080
    uint64_t data088;  // 0x088
    uint64_t data090;  // 0x090
    uint64_t data098;  // 0x098
    uint64_t data0a0;  // 0x0a0
    uint64_t data0a8;  // 0x0a8
    uint64_t data0b0;  // 0x0b0
    uint64_t data0b8;  // 0x0b8
    uint64_t data0c0;  // 0x0c0
    uint64_t data0c8;  // 0x0c8
    uint64_t data0d0;  // 0x0d0
    uint64_t data0d8;  // 0x0d8
    uint64_t data0e0;  // 0x0e0
    FadeNodeArray FadeNodeA;  // 0x0e8

    void RemoveFadeNode(BGSTerrainNode* apNode);
};

// Removes the given node from the fade-node array, if present.
// src: PC_PDB_2019 0x1407c2a60
void BGSTerrainManager::RemoveFadeNode(BGSTerrainNode* apNode)
{
    uint32_t size = FadeNodeA.base.size;
    int found = -1;

    for (uint32_t i = 0; i < size && found == -1; ++i) {
        if (FadeNodeA.data[i] == apNode) {
            found = (int)i;
        }
    }
    if (found == -1) {
        return;
    }

    uint32_t space = size - (uint32_t)found - 1;
    uint32_t moved = 1;
    if (space < moved) {
        moved = space;
    }
    uint32_t newSize = size - moved;
    FadeNodeA.base.MoveItems(FadeNodeA.data, (uint32_t)found, newSize, moved, sizeof(BGSTerrainNode*));
    FadeNodeA.base.size--;
}
}   // namespace f4m_1407c2a60

// @f4 0x1407c2af0
// BGSTerrainManager::RecomputeQuickCullData   bgsterrainmanager.cpp:243
namespace f4m_1407c2b00 {
extern "C" float tanf(float);
struct CameraSettings {
    char cameraState[0x15c];
    float fieldOfView;
};
extern float DEG_TO_RAD;
extern CameraSettings* Main_spWorldRoot;
struct Vector3 {
    float x, y, z;
};
struct Point {
    float x, y;
    explicit Point(const Vector3& v) : x(v.x), y(v.y) {}
    Point(float xValue, float yValue) : x(xValue), y(yValue) {}
    Point& operator+=(const Point& other) {
        x += other.x;
        y += other.y;
        return *this;
    }
    Point& operator*=(float factor) {
        x *= factor;
        y *= factor;
        return *this;
    }
    Point operator+(const Point& right) const {
        Point result = *this;
        result += right;
        return result;
    }
    Point operator*(float factor) const {
        Point result = *this;
        result *= factor;
        return result;
    }
};
struct CameraRow {
    float x, y, z, w;
    Vector3 xyz() const {
        Vector3 v = {x, y, z};
        return v;
    }
};
struct NiCamera {
    char localTransform[0x70];
    CameraRow forward, up, right, position;
    char projection[0xc0];
    float nearDistance, farDistance;
};
struct FrustumFootprint {
    char bounds[0x40];
    Point nearRight, farLeft, nearLeft, farRight;
    void BGSTerrainManager_RecomputeQuickCullData(const NiCamera* camera);
};
void FrustumFootprint::BGSTerrainManager_RecomputeQuickCullData(const NiCamera* camera) {
    float nearPlane = camera->nearDistance;
    float farPlane = camera->farDistance;
    float slope = tanf(Main_spWorldRoot->fieldOfView * DEG_TO_RAD * 0.5f);
    const Vector3 worldPosition = camera->position.xyz();
    const Vector3 worldDirection = camera->forward.xyz();
    float nearWidth = slope * nearPlane;
    float farWidth = slope * farPlane;
    Point position(worldPosition);
    Point right(camera->right.x, camera->right.y);
    Point forward(worldDirection);
    Point nearCenter = position + forward * nearPlane;
    Point farCenter = position + forward * farPlane;
    nearRight = nearCenter + right * nearWidth;
    nearLeft = nearCenter + right * -nearWidth;
    farRight = farCenter + right * farWidth;
    farLeft = farCenter + right * -farWidth;
}
}   // namespace f4m_1407c2b00

// @f4 0x1407c2d40
// BGSTerrainManager::SetCullState   bgsterrainmanager.cpp:915
namespace f4m_1407c2d50 {
uint32_t BGSTerrainManager_SetCullState(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x3a);
    if (value1 != 0) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
        *reinterpret_cast<uint32_t*>(arg1 + 0x35) = value2;
        const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg2 + 0x4);
        *reinterpret_cast<uint8_t*>(arg1 + 0x3a) = 1;
        *reinterpret_cast<uint8_t*>(arg1 + 0x39) = static_cast<uint8_t>(static_cast<uint32_t>(value4));
        return static_cast<uint32_t>(value4);
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x35);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = value2;
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg1 + 0x39);
    *reinterpret_cast<uint8_t*>(arg1 + 0x34) = static_cast<uint8_t>(static_cast<uint32_t>(value4));
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x35) = value6;
    const uint8_t value8 = *reinterpret_cast<const uint8_t*>(arg2 + 0x4);
    *reinterpret_cast<uint8_t*>(arg1 + 0x3a) = 1;
    *reinterpret_cast<uint8_t*>(arg1 + 0x39) = static_cast<uint8_t>(static_cast<uint32_t>(value8));
    return static_cast<uint32_t>(value8);
}
}   // namespace f4m_1407c2d50

// @f4 0x1407c2d70
// BGSTerrainManager::RestoreCullState   bgsterrainmanager.cpp:925
namespace f4m_1407c2d80 {
struct Object;

#pragma pack(push, 1)
struct Object
{
	char pad00[0x30];
	unsigned int u30;
	unsigned char u34;
	unsigned int u35;
	unsigned char u39;
	unsigned char u3a;
};
#pragma pack(pop)

unsigned __int64 BGSTerrainManager_SetupActiveCullState();

void BGSTerrainManager_RestoreCullState(Object* apThis)
{
	apThis->u35 = apThis->u30;
	apThis->u39 = (unsigned char)apThis->u34;
	unsigned char v0 = apThis->u34;
	unsigned __int64 r0 = BGSTerrainManager_SetupActiveCullState();
	unsigned __int64 v1 = r0;
	apThis->u3a = 0;
}
}   // namespace f4m_1407c2d80

// @f4 0x1407c2df0
// BGSTerrainManager::GetLODWorld   bgsterrainmanager.cpp:1004
namespace f4m_1407c2e00 {
extern void* tes_f;
extern void* TES_GetWorldSpace(void* context);
extern void* ExtraDataList_GetInteriorLODWorldSpace(void* context);
extern void* TESWorldSpace_GetParentWorld(void* object, unsigned int mode);
// src: reasoned name; selects an object's cached or fallback reference and follows its mode-1 reference.
void* ResolveEffectiveObjectReference(void* object)
{
    void* selected;
    if (!*reinterpret_cast<void**>(static_cast<char*>(tes_f) + 0x58)) {
        selected = TES_GetWorldSpace(tes_f);
    } else if (object) {
        char* state = static_cast<char*>(object);
        selected = 0;
        if (!(state[0x40] & 1))
            selected = *reinterpret_cast<void**>(state + 0xc8);
        if (!selected)
            selected = ExtraDataList_GetInteriorLODWorldSpace(*reinterpret_cast<void**>(state + 0x48));
    } else {
        return 0;
    }
    if (selected && TESWorldSpace_GetParentWorld(selected, 1))
        return TESWorldSpace_GetParentWorld(selected, 1);
    return selected;
}
}   // namespace f4m_1407c2e00

// @f4 0x1407c2e80
// BGSTerrainManager::SetClipVolume   bgsterrainmanager.cpp:1065
namespace f4m_1407c2e90 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3(const NiPoint3 &o) : x(o.x), y(o.y), z(o.z) {}
    NiPoint3 &operator=(const NiPoint3 &o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};
class NiPoint4 {
public:
    struct NiPoint4Struct {
        float x, y, z, w;
    };
    union {
        NiPoint4Struct v;
        float pt[4];
    };
    NiPoint4 &operator=(const NiPoint4 &o) {
        float d = o.v.w;
        float c = o.v.z;
        float b = o.v.y;
        float a = o.v.x;
        v.x = a;
        v.y = b;
        v.z = c;
        v.w = d;
        return *this;
    }
};
class __declspec(align(16)) NiMatrix3 {
public:
    NiPoint4 entry[3];
};
extern void DirectX_XMScalarSinCos(float *pSin, float *pCos, float Value);
extern const __m128 DirectX_g_XMNegateX;
extern const __m128 DirectX_g_XMIdentityR2;
struct XMMATRIX {
    __m128 r[4];
};
static inline void XMStoreFloat3x4A(NiMatrix3 *pDestination, const XMMATRIX &M) {
    _mm_store_ps(&pDestination->entry[0].v.x, M.r[0]);
    _mm_store_ps(&pDestination->entry[1].v.x, M.r[1]);
    _mm_store_ps(&pDestination->entry[2].v.x, M.r[2]);
}
static inline XMMATRIX XMMatrixRotationZ(float Angle) {
    float fSinAngle, fCosAngle;
    DirectX_XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);
    __m128 vSin = _mm_set_ss(fSinAngle);
    __m128 vCos = _mm_set_ss(fCosAngle);
    XMMATRIX M;
    __m128 vTemp = _mm_unpacklo_ps(vCos, vSin);
    M.r[0] = vTemp;
    vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(3, 2, 0, 1));
    M.r[1] = _mm_mul_ps(vTemp, DirectX_g_XMNegateX);
    M.r[2] = DirectX_g_XMIdentityR2;
    M.r[3] = DirectX_g_XMIdentityR2;
    return M;
}
class NiUpdateData {
public:
    float fTime;
    void *pCamera;
    void *pReserved;
    unsigned int uiFlags;
    NiUpdateData() : fTime(0.0f), pCamera(0), pReserved(0), uiFlags(0) {}
};
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
};
template <class T>
class NiPointer {
public:
    T *m_pObject;
    NiPointer &operator=(T *a) {
        if (m_pObject != a) {
            T *old = m_pObject;
            if (a)
                a->IncRefCount();
            m_pObject = a;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    T *operator->() const { return m_pObject; }
};
class BSGeometry : public NiRefObject {
public:
    char pad[0x20];
    NiMatrix3 localRotate;    // 0x30
    NiPoint3 localTranslate;  // 0x60
    char pad1[0x34];
    NiPoint3 worldTranslate;  // 0xa0
};
class NiAVObject;
class NiDirectionalLight;
class ShadowSceneNode;
class TESObjectCELL;
class TESWorldSpace;
class ExtraDataList;
class TES;
class BSDistantObjectInstanceRenderer;

class NiAVObject : public NiRefObject {
public:
    char pad0[0x18];
    NiAVObject *parent;       // 0x28
    NiMatrix3 localRotate;    // 0x30
    NiPoint3 localTranslate;  // 0x60
    float localScale;
    char pad1[0x30];          // 0x70 world rotate
    NiPoint3 worldTranslate;  // 0xa0
};
class BSDistantObjectInstanceRenderer {
public:
    char pad[0x34];
    NiPoint3 offset;          // 0x34
    NiMatrix3 rotate;         // 0x40
};
class TESWorldSpace {
public:
    char pad[0x1c0];
    NiPoint3 lodOffset;       // 0x1c0
};
class TESObjectCELL {
public:
    char pad[0x48];
    ExtraDataList *extraList; // 0x48
};
class TES {
public:
    char pad[0x58];
    TESObjectCELL *interiorCell; // 0x58
};
class BGSPrimitive {
public:
    char pad[0xc];
    NiPoint3 vBounds;
};
class BGSTerrainManager {
public:
    char pad[0xd8];
    NiPoint3 InteriorAdjustedOffset;
    void SetClipVolume(BGSPrimitive *apVolume, const NiPoint3 &aCenter);
    static void UpdateLODLighting();
};

extern TES *tes_f;
extern NiAVObject *BGSTerrainManager_spLODRoot;
extern ShadowSceneNode *BSShaderManager_St;
extern NiPoint3 DAT_146721d0c;
extern NiPoint3 DAT_146721d18;
extern NiPointer<BSGeometry> DAT_146721d28;
extern const NiPoint3 NiPoint3_ZERO;
extern const NiMatrix3 NiMatrix3_IDENTITY;

extern TESObjectCELL *TES_GetCurrentCell(TES *self);
extern void BSShaderUtil_ClearRenderPasses(NiAVObject *apRoot);
extern float TESObjectCELL_GetNorthRotation(TESObjectCELL *self);
extern void DirectX_XMScalarSinCos(float *pSin, float *pCos, float Value);
extern void ExtraDataList_GetInteriorLODWorldSpaceOffset(ExtraDataList const *self, NiPoint3 &arkOffset);
extern TESWorldSpace *TES_GetWorldSpace(TES const *self);
extern BSDistantObjectInstanceRenderer &BSDistantObjectInstanceRenderer_QInstance();
extern BSGeometry *BSShaderUtil_GenerateEllipsoid(NiPoint3 const &aRadius);
extern void NiAVObject_Update(NiAVObject *self, NiUpdateData &arData);
extern void ShadowSceneNode_SetLocalSunLight(ShadowSceneNode *self, NiDirectionalLight *apLight);

// src: PC_PDB_2019 0x1407c2e90
void BGSTerrainManager::SetClipVolume(BGSPrimitive *apVolume, const NiPoint3 &aCenter) {
    if (apVolume) {
        TESObjectCELL *cell = TES_GetCurrentCell(tes_f);
        BSShaderUtil_ClearRenderPasses(BGSTerrainManager_spLODRoot);
        NiMatrix3 rot;
        XMStoreFloat3x4A(&rot, XMMatrixRotationZ(TESObjectCELL_GetNorthRotation(cell)));
        NiPoint3 offset;
        TES *tes = tes_f;
        if (tes->interiorCell) {
            ExtraDataList_GetInteriorLODWorldSpaceOffset(tes->interiorCell->extraList, offset);
        } else {
            TESWorldSpace *world = TES_GetWorldSpace(tes);
            NiPoint3 w = world->lodOffset;
            offset = -w;
        }
        BGSTerrainManager_spLODRoot->parent->localRotate = rot;
        BGSTerrainManager_spLODRoot->parent->localTranslate = offset;
        BSDistantObjectInstanceRenderer &renderer = BSDistantObjectInstanceRenderer_QInstance();
        renderer.offset = offset;
        renderer.rotate = rot;
        InteriorAdjustedOffset.x = rot.entry[0].v.x * offset.x + rot.entry[0].v.y * offset.y + rot.entry[0].v.z * offset.z;
        InteriorAdjustedOffset.y = rot.entry[1].v.x * offset.x + rot.entry[1].v.y * offset.y + rot.entry[1].v.z * offset.z;
        InteriorAdjustedOffset.z = rot.entry[2].v.x * offset.x + rot.entry[2].v.y * offset.y + rot.entry[2].v.z * offset.z;
        NiPoint3 radius = apVolume->vBounds;
        DAT_146721d0c = aCenter;
        DAT_146721d18 = radius;
        BSGeometry *geom = BSShaderUtil_GenerateEllipsoid(radius);
        DAT_146721d28 = geom;
        DAT_146721d28->localTranslate = aCenter;
        DAT_146721d28->worldTranslate = aCenter;
        NiUpdateData upd;
        NiAVObject_Update(BGSTerrainManager_spLODRoot->parent, upd);
    } else {
        DAT_146721d0c = NiPoint3_ZERO;
        DAT_146721d18 = NiPoint3_ZERO;
        BGSTerrainManager_spLODRoot->parent->localRotate = NiMatrix3_IDENTITY;
        BGSTerrainManager_spLODRoot->parent->localTranslate = NiPoint3_ZERO;
        BSDistantObjectInstanceRenderer &renderer = BSDistantObjectInstanceRenderer_QInstance();
        renderer.offset = NiPoint3_ZERO;
        renderer.rotate = NiMatrix3_IDENTITY;
        ShadowSceneNode_SetLocalSunLight(BSShaderManager_St, 0);
        DAT_146721d28 = 0;
        BSShaderUtil_ClearRenderPasses(BGSTerrainManager_spLODRoot);
        NiUpdateData upd;
        NiAVObject_Update(BGSTerrainManager_spLODRoot->parent, upd);
        InteriorAdjustedOffset = NiPoint3_ZERO;
    }
    UpdateLODLighting();
}
}   // namespace f4m_1407c2e90

// @f4 0x1407c39d0
// BGSTerrainManager::KillChildNodeBuffer   bgsterrainmanager.cpp:986
namespace f4m_1407c39e0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);   // MemoryManager::Deallocate
void BGSTerrainNode_dtor(void* entry);    // destructor of the 0x50-byte pool entry

// A 0x50-byte entry of the pool; its destructor is not bound yet.
struct PoolEntry {
    ~PoolEntry() { BGSTerrainNode_dtor(this); }
    char contents[0x50];
};

// The owner of the entry pool; only the pool fields are known.
struct PoolOwner {
    void FreeEntries();

    char unknown[0xb4];
    uint32_t entryCount;     // b4
    PoolEntry* entries;      // b8
    PoolEntry* entriesUsed;  // c0
    PoolEntry* entriesEnd;   // c8
};

// src: reasoned name. Destroys every entry of the block, gives the block back to the MemoryManager and clears the pool.
void PoolOwner::FreeEntries()
{
    if (entries) {
        PoolEntry* end = entriesEnd;
        PoolEntry* entry = entries;
        do {
            entry->~PoolEntry();
            ++entry;
        } while (entry < end);
        void* block = entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
        entriesUsed = 0;
        entriesEnd = 0;
        entries = 0;
        entryCount = 0;
    }
}
}   // namespace f4m_1407c39e0

// @f4 0x1407c3a70
// BGSTerrainManager::SetupActiveCullState   bgsterrainmanager.cpp:932
namespace f4m_1407c3a80 {
struct Settings_1407c3a80 {
    uint8_t unk00[0x35];
    uint8_t flag35;
    uint8_t flag36;
    uint8_t unk37;
    uint8_t flag38;
    uint8_t flag39;
};

struct Dispatcher_1407c3a80 {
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
    virtual void unk168(uint8_t enabled);
    virtual void unk170();
};

struct State_1407c3a80 {
    uint8_t unk00[0x70];
    uint8_t flag70;
};

extern Dispatcher_1407c3a80* BGSTerrainManager_spLODRoot;
extern Dispatcher_1407c3a80* BGSTerrainManager_spLODLandRoot;
extern Dispatcher_1407c3a80* BGSTerrainManager_spLODObjectRoot;

State_1407c3a80* BSDistantObjectInstanceRenderer_QInstance();

void BGSTerrainManager_SetupActiveCullState(Settings_1407c3a80* settings)
{
    BGSTerrainManager_spLODRoot->unk168(settings->flag35);
    BGSTerrainManager_spLODLandRoot->unk168(settings->flag35 || settings->flag36);
    BGSTerrainManager_spLODObjectRoot->unk168(settings->flag35 || settings->flag38);
    bool flag = settings->flag39 == 0;
    BSDistantObjectInstanceRenderer_QInstance()->flag70 = flag;
}
}   // namespace f4m_1407c3a80

// @f4 0x1407c3af0
// BGSTerrainManager::GetActiveOffset   bgsterrainmanager.cpp:1116
namespace f4m_1407c3b00 {
// A point in space.  src: Gamebryo naming
struct NiPoint3 {
    NiPoint3() {}

    NiPoint3 operator-() const
    {
        NiPoint3 result;
        result.x = -x;
        result.y = -y;
        result.z = -z;
        return result;
    }

    float x;
    float y;
    float z;
};

// What gives the point while there is a holder.
struct PointSource {
    NiPoint3 ExtraDataList_GetInteriorLODWorldSpaceOffset() const;
};

// Holds the point source.
struct SourceHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    PointSource* source;
};

// What the fallback point is read from.
struct FallbackState {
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    NiPoint3 point;
};

// The object everything is reached through.
struct Owner {
    FallbackState* TES_GetWorldSpace();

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
    SourceHolder* holder;
};

extern Owner* tes_f;

// Something that asks for the point; nothing of it is used.
struct PointUser {
    NiPoint3 BGSTerrainManager_GetActiveOffset() const;
};

// The point from the owner's source when there is a holder, else the fallback point turned around.
NiPoint3 PointUser::BGSTerrainManager_GetActiveOffset() const
{
    Owner* owner = tes_f;
    if (owner->holder) {
        return owner->holder->source->ExtraDataList_GetInteriorLODWorldSpaceOffset();
    }
    NiPoint3 point = owner->TES_GetWorldSpace()->point;
    return -point;
}
}   // namespace f4m_1407c3b00

// @f4 0x1407c3b70
// BGSTerrainManager::RunUpdate   bgsterrainmanager.cpp:745
namespace f4m_1407c3b80 {
uint64_t BGSTerrainNode_Update(uint64_t, uint64_t, uint64_t, uint32_t);
class DispatchInterface1407c3b80_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1407c3b80_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1407c3b80_5c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BGSTerrainManager_SetupActiveCullState(uint64_t);

extern uint64_t DAT_145a40070;
extern uint64_t DAT_145a1cc18;
extern uint64_t DAT_145a077c8;

uint64_t BGSTerrainManager_RunUpdate(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    BGSTerrainNode_Update(arg2, arg3, arg4, (static_cast<uint8_t>(arg5) != 0) ? 0xa7 : 0x87);
    const uint64_t value2 = DAT_145a40070;
    reinterpret_cast<DispatchInterface1407c3b80_42*>(value2)->Invoke();
    const uint64_t value5 = DAT_145a1cc18;
    reinterpret_cast<DispatchInterface1407c3b80_4f*>(value5)->Invoke();
    const uint64_t value8 = DAT_145a077c8;
    reinterpret_cast<DispatchInterface1407c3b80_5c*>(value8)->Invoke();
    const uint64_t callResult5 = BGSTerrainManager_SetupActiveCullState(arg1);
    *reinterpret_cast<uint32_t*>(arg2 + 0x40) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x40) & 0xffffefffu);
    return callResult5;
}
}   // namespace f4m_1407c3b80

// @f4 0x1407c3c40
// <lambda_03b557a20f648fdc90a7d988c219609e>::operator()   bgsterrainmanager.cpp:1151
namespace f4m_1407c3c50 {
uint64_t BGSTerrainNode_UpdateFade(uint64_t);

uint32_t lambda_03b557a2_op_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    BGSTerrainNode_UpdateFade(arg2);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x40);
    *reinterpret_cast<uint8_t*>(arg3) = static_cast<uint8_t>((value2 & 0x38000) == 0);
    return 1;
}
}   // namespace f4m_1407c3c50

// @f4 0x1407c3c80
// <lambda_03b557a20f648fdc90a7d988c219609e>::<helper_func_cdecl>   bgsterrainmanager.cpp:1155
namespace f4m_1407c3c90 {
uint64_t BGSTerrainNode_UpdateFade();

uint32_t lambda_03b557a2(uint64_t arg1, uint64_t arg2)
{
    BGSTerrainNode_UpdateFade();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x40);
    *reinterpret_cast<uint8_t*>(arg2) = static_cast<uint8_t>((value2 & 0x38000) == 0);
    return 1;
}
}   // namespace f4m_1407c3c90

// @f4 0x1407c41d0
// BSResource::EntryBucketQueue<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs>,128>::Process<<lambda_bfd1e5af0e7e88   bsresourceentryqueue.h:275
namespace f4m_1407c41e0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry(owner->context, node, index);
    }
}
}   // namespace f4m_1407c41e0

// @f4 0x1407c42c0
// BSResource::EntryBucketQueue<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>,128>::Process<<lambda_bfe0b102c00c1721db   bsresourceentryqueue.h:275
namespace f4m_1407c42d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry_2(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_2(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry_2(owner->context, node, index);
    }
}
}   // namespace f4m_1407c42d0

// @f4 0x1407c43b0
// BSResource::EntryBucketQueue<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>,128>::Process<<lambda_ea97aef074ec   bsresourceentryqueue.h:275
namespace f4m_1407c43c0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry_3(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_3(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry_3(owner->context, node, index);
    }
}
}   // namespace f4m_1407c43c0

// @f4 0x1407c4700
// BGSTerrainNode::`scalar deleting destructor'
namespace f4m_1407c4710 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSTerrainNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSTerrainNode_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSTerrainNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_1407c4710

// @f4 0x1407c4760
// BGSTerrainUpdateManager::`scalar deleting destructor'
namespace f4m_1407c4770 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BGSTerrainUpdateManager_scalar_deleting_destructor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407c4770

// @f4 0x1407c47e0
// BSDistantObjectInstanceRenderer::`scalar deleting destructor'
namespace f4m_1407c47f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSDistantObjectInstanceRenderer_dtor(void*, int);

void* BSDistantObjectInstanceRenderer_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSDistantObjectInstanceRenderer_dtor(apArg1, apArg2);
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
}   // namespace f4m_1407c47f0

// @f4 0x1407c4a40
// BSDistantObjectInstanceRenderer::KillSDM   bsdistantobjectinstancerenderer.h:49
namespace f4m_1407c4a50 {
// Guards teardown of the global runtime against an uninitialized state.
// src: reasoned name — global guard object in the shutdown path.
extern "C" {
    extern void* BSDistantObjectInstanceRenderer_pInstance;
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];

    void BSDistantObjectInstanceRenderer_dtor(void* p);
    void MemoryManager_UpdateInitState(void* a, const int* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}

void BSDistantObjectInstanceRenderer_KillSDM(void)
{
    void* p = BSDistantObjectInstanceRenderer_pInstance;
    if (!p) return;
    BSDistantObjectInstanceRenderer_dtor(p);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
}
}   // namespace f4m_1407c4a50

// @f4 0x142a67340
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a67350 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a67350

// @f4 0x142a67370
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a67380 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a67380

// @f4 0x142a67380
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142a67390 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a67390()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a67390

// @f4 0x142a67440
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a67450 {
extern uint8_t destroy_MaxKeyValue_8;
void* atexit_f(void*);

void* init_MaxKeyValue_8(void) {
    return atexit_f(&destroy_MaxKeyValue_8);
}
}   // namespace f4m_142a67450

// @f4 0x142a67450
// `dynamic initializer for 'BGSTerrainManager::spLODLandRoot''   bgsterrainmanager.cpp:64
namespace f4m_142a67460 {
extern uint8_t destroy_spLODLandRoot;
void* atexit_f(void*);

void* init_spLODLandRoot(void) {
    return atexit_f(&destroy_spLODLandRoot);
}
}   // namespace f4m_142a67460

// @f4 0x142a67460
// `dynamic initializer for 'BGSTerrainManager::spLODLandRootPerLevel''   bgsterrainmanager.cpp:67
namespace f4m_142a67470 {
extern void* BGSTerrainManager_spLODLandRootPerLevel;
extern void* DAT_145a544e8;
extern void* DAT_145a544f0;
extern void* DAT_145a544f8;
void atexit_f(void (*)());
void destroy_spLODLandRootPerLevel();

void init_spLODLandRootPerLevel()
{
    BGSTerrainManager_spLODLandRootPerLevel = 0;
    DAT_145a544e8 = 0;
    DAT_145a544f0 = 0;
    DAT_145a544f8 = 0;
    atexit_f(destroy_spLODLandRootPerLevel);
}
}   // namespace f4m_142a67470

// @f4 0x142a67490
// `dynamic initializer for 'BGSTerrainManager::spLODObjectRoot''   bgsterrainmanager.cpp:65
namespace f4m_142a674a0 {
extern uint8_t destroy_spLODObjectRoot;
void* atexit_f(void*);

void* init_spLODObjectRoot(void) {
    return atexit_f(&destroy_spLODObjectRoot);
}
}   // namespace f4m_142a674a0

// @f4 0x142a674a0
// `dynamic initializer for 'BGSTerrainManager::spLODObjectRootPerLevel''   bgsterrainmanager.cpp:68
namespace f4m_142a674b0 {
extern void* BGSTerrainManager_spLODObjectRootPerLevel;
extern void* DAT_145a54508;
extern void* DAT_145a54510;
extern void* DAT_145a54518;
void atexit_f(void (*)());
void destroy_spLODObjectRootPerLevel();

void init_spLODObjectRootPerLevel()
{
    BGSTerrainManager_spLODObjectRootPerLevel = 0;
    DAT_145a54508 = 0;
    DAT_145a54510 = 0;
    DAT_145a54518 = 0;
    atexit_f(destroy_spLODObjectRootPerLevel);
}
}   // namespace f4m_142a674b0

// @f4 0x142a674d0
// `dynamic initializer for 'BGSTerrainManager::spLODRoot''   bgsterrainmanager.cpp:63
namespace f4m_142a674e0 {
extern uint8_t destroy_spLODRoot;
void* atexit_f(void*);

void* init_spLODRoot(void) {
    return atexit_f(&destroy_spLODRoot);
}
}   // namespace f4m_142a674e0

// @f4 0x142a674e0
// `dynamic initializer for 'BGSTerrainManager::spTreeNode''   bgsterrainmanager.cpp:61
namespace f4m_142a674f0 {
extern uint8_t destroy_spTreeNode;
void* atexit_f(void*);

void* init_spTreeNode(void) {
    return atexit_f(&destroy_spTreeNode);
}
}   // namespace f4m_142a674f0

// @f4 0x142a674f0
// `dynamic initializer for 'BGSTerrainManager::spWaterNode''   bgsterrainmanager.cpp:62
namespace f4m_142a67500 {
extern uint8_t destroy_spWaterNode;
void* atexit_f(void*);

void* init_spWaterNode(void) {
    return atexit_f(&destroy_spWaterNode);
}
}   // namespace f4m_142a67500

// @f4 0x142a67670
// `dynamic initializer for 'cameraTerrainLock''   bgsterrainmanager.cpp:302
namespace f4m_142a67680 {
extern uint32_t DAT_145a54524;

void init_cameraTerrainLock()
{
    DAT_145a54524 = 0;
}
}   // namespace f4m_142a67680

// @f4 0x142bbeb60
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbeb70 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bbeb70() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bbeb70

// @f4 0x142bbec30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbec40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142bbec40

// @f4 0x142bbec40
// `dynamic atexit destructor for 'BGSTerrainManager::spLODLandRoot''
namespace f4m_142bbec50 {
struct RefObject_142bbec50
{
    virtual ~RefObject_142bbec50();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bbec50* BGSTerrainManager_spLODLandRoot;

void destroy_spLODLandRoot_2()
{
    RefObject_142bbec50* object = BGSTerrainManager_spLODLandRoot;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bbec50

// @f4 0x142bbec60
// `dynamic atexit destructor for 'BGSTerrainManager::spLODLandRootPerLevel''
namespace f4m_142bbec70 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A static array of 4 reference-counted pointers; destroy_spLODLandRootPerLevel is its atexit destructor.
extern NiPointer<NiRefObject> BGSTerrainManager_spLODLandRootPerLevel[4];

void destroy_spLODLandRootPerLevel()
{
	NiPointer<NiRefObject>* element = BGSTerrainManager_spLODLandRootPerLevel + 4;
	for (int count = 3; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace f4m_142bbec70

// @f4 0x142bbecb0
// `dynamic atexit destructor for 'BGSTerrainManager::spLODObjectRoot''
namespace f4m_142bbecc0 {
struct RefObject_142bbecc0
{
    virtual ~RefObject_142bbecc0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bbecc0* BGSTerrainManager_spLODObjectRoot;

void destroy_spLODObjectRoot_2()
{
    RefObject_142bbecc0* object = BGSTerrainManager_spLODObjectRoot;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bbecc0

// @f4 0x142bbecd0
// `dynamic atexit destructor for 'BGSTerrainManager::spLODObjectRootPerLevel''
namespace f4m_142bbece0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A static array of 4 reference-counted pointers; destroy_spLODObjectRootPerLevel is its atexit destructor.
extern NiPointer<NiRefObject> BGSTerrainManager_spLODObjectRootPerLevel[4];

void destroy_spLODObjectRootPerLevel()
{
	NiPointer<NiRefObject>* element = BGSTerrainManager_spLODObjectRootPerLevel + 4;
	for (int count = 3; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace f4m_142bbece0

// @f4 0x142bbed20
// `dynamic atexit destructor for 'BGSTerrainManager::spLODRoot''
namespace f4m_142bbed30 {
struct RefObject_142bbed30
{
    virtual ~RefObject_142bbed30();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bbed30* BGSTerrainManager_spLODRoot;

void destroy_spLODRoot_2()
{
    RefObject_142bbed30* object = BGSTerrainManager_spLODRoot;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bbed30

// @f4 0x142bbed40
// `dynamic atexit destructor for 'BGSTerrainManager::spTreeNode''
namespace f4m_142bbed50 {
struct RefObject_142bbed50
{
    virtual ~RefObject_142bbed50();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bbed50* BGSTerrainManager_spTreeNode;

void destroy_spTreeNode_2()
{
    RefObject_142bbed50* object = BGSTerrainManager_spTreeNode;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bbed50

// @f4 0x142bbed60
// `dynamic atexit destructor for 'BGSTerrainManager::spWaterNode''
namespace f4m_142bbed70 {
struct RefObject_142bbed70
{
    virtual ~RefObject_142bbed70();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bbed70* BGSTerrainManager_spWaterNode;

void destroy_spWaterNode_2()
{
    RefObject_142bbed70* object = BGSTerrainManager_spWaterNode;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bbed70
