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

// @f4 0x1407c0e10
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407c0e20 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407c0e20

// @f4 0x1407c0e60
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407c0e70 {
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
}   // namespace f4m_1407c0e70

// @f4 0x1407c1f50
// BGSTerrainManager::GetLODLandRootForLevel   bgsterrainmanager.cpp:186
namespace f4m_1407c1f60 {
extern uint64_t BGSTerrainManager_spLODLandRootPerLevel;
extern uint64_t DAT_145a544e8;
extern uint64_t DAT_145a544f0;
extern uint64_t DAT_145a544f8;

uint64_t BGSTerrainManager_GetLODLandRootForLevel(int size)
{
    switch (size)
    {
    case 4:
        return BGSTerrainManager_spLODLandRootPerLevel;
    case 8:
        return DAT_145a544e8;
    case 0x10:
        return DAT_145a544f0;
    case 0x20:
        return DAT_145a544f8;
    default:
        return 0;
    }
}
}   // namespace f4m_1407c1f60

// @f4 0x1407c1f90
// BGSTerrainManager::GetLODObjectRootForLevel   bgsterrainmanager.cpp:198
namespace f4m_1407c1fa0 {
extern uint64_t BGSTerrainManager_spLODObjectRootPerLevel;
extern uint64_t DAT_145a54508;
extern uint64_t DAT_145a54510;
extern uint64_t DAT_145a54518;

uint64_t BGSTerrainManager_GetLODObjectRootForLevel(int size)
{
    switch (size)
    {
    case 4:
        return BGSTerrainManager_spLODObjectRootPerLevel;
    case 8:
        return DAT_145a54508;
    case 0x10:
        return DAT_145a54510;
    case 0x20:
        return DAT_145a54518;
    default:
        return 0;
    }
}
}   // namespace f4m_1407c1fa0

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

// @f4 0x1407c2130
// BGSTerrainManager::GetDiffuseTextureForPoint   bgsterrainmanager.cpp:591
namespace f4m_1407c2140 {
// Opaque node type walked by the lookup helpers in this unit.
struct SearchNode;

// Lookup helpers bound to their addresses in the shared registry.
SearchNode* BGSTerrainNode_GetChunkForPoint(SearchNode* node, void* context, bool includeSecondary);
void* BGSTerrainChunk_GetTexture(SearchNode* node, bool alternate);

// Owner object whose primary node lives at offset 0x10.
struct SearchOwner {
    void* unk00;
    void* unk08;
    SearchNode* primaryNode;
};

// Resolves the owner's primary node through the lookup helper and reads its payload.
void* BGSTerrainManager_GetDiffuseTextureForPoint(SearchOwner* owner, void* context) {
    SearchNode* node = owner->primaryNode;
    if (node) {
        SearchNode* found = BGSTerrainNode_GetChunkForPoint(node, context, false);
        if (found) {
            return BGSTerrainChunk_GetTexture(found, false);
        }
    }
    return nullptr;
}
}   // namespace f4m_1407c2140

// @f4 0x1407c2170
// BGSTerrainManager::GetNormalTextureForPoint   bgsterrainmanager.cpp:610
namespace f4m_1407c2180 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

unsigned __int64 BGSTerrainNode_GetChunkForPoint(unsigned __int64, unsigned __int64, unsigned int);
unsigned int BGSTerrainChunk_GetTexture(unsigned __int64, unsigned int);

unsigned int BGSTerrainManager_GetNormalTextureForPoint(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u10;
	if (v0)
	{
	unsigned __int64 r0 = BGSTerrainNode_GetChunkForPoint(v0, auiArg1, 0);
	unsigned __int64 v1 = r0;
	if (v1)
	{
	return BGSTerrainChunk_GetTexture(v1, 1);

	}
	}
	return 0;
}
}   // namespace f4m_1407c2180

// @f4 0x1407c21b0
// BGSTerrainManager::GetChunkForPoint   bgsterrainmanager.cpp:628
namespace f4m_1407c21c0 {
extern void* BGSTerrainNode_GetChunkForPoint(void* object);

struct Object
{
    uint8_t unknown000[0x10];
    void* unknown010;
};

void* BGSTerrainManager_GetChunkForPoint(Object* object)
{
    void* field = object->unknown010;
    if (field)
        return BGSTerrainNode_GetChunkForPoint(field);
    return nullptr;
}
}   // namespace f4m_1407c21c0

// @f4 0x1407c21d0
// BGSTerrainManager::GetNodeForPoint   bgsterrainmanager.cpp:638
namespace f4m_1407c21e0 {
struct Object;
struct Arg2;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Arg2
{
	unsigned int u0;
};

unsigned int BGSTerrainNode_GetNodeForPoint(unsigned __int64, unsigned __int64, unsigned int);

unsigned int BGSTerrainManager_GetNodeForPoint(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2)
{
	unsigned __int64 v0 = apThis->u10;
	if (v0)
	{
	return BGSTerrainNode_GetNodeForPoint(v0, auiArg1, apArg2->u0);

	}
	return 0;
}
}   // namespace f4m_1407c21e0

// @f4 0x1407c21f0
// BGSTerrainManager::GetTreeBlockForPoint   bgsterrainmanager.cpp:717
namespace f4m_1407c2200 {
extern void* BGSTerrainNode_GetTreeBlockForPoint(void* object);

struct Object
{
    uint8_t unknown000[0x10];
    void* unknown010;
};

void* BGSTerrainManager_GetTreeBlockForPoint(Object* object)
{
    void* field = object->unknown010;
    if (field)
        return BGSTerrainNode_GetTreeBlockForPoint(field);
    return nullptr;
}
}   // namespace f4m_1407c2200

// @f4 0x1407c2210
// BGSTerrainManager::UpdateTreeLOD   bgsterrainmanager.cpp:846
namespace f4m_1407c2220 {
struct Arg1;

struct Arg1
{
	char pad00[0xb8];
	unsigned __int64 ub8;
};

void BGSTerrainManager_UpdateTreeLOD(unsigned __int64, unsigned __int64);

void BGSTerrainManager_UpdateTreeLOD_2(unsigned __int64 auiArg0, Arg1* apArg1)
{
	BGSTerrainManager_UpdateTreeLOD(auiArg0, apArg1->ub8);
}
}   // namespace f4m_1407c2220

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

// @f4 0x1407c2300
// BGSTerrainManager::UpdateMultiBoundVisibility   bgsterrainmanager.cpp:647
namespace f4m_1407c2310 {
struct Object;
struct Localm1a8;
struct Arg1;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Localm1a8
{
	char pad00[0x18];
	Arg1* p18;
	char pad20[0x180];
};

struct Member160_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x160];
	Member160_Arg1 k160;
};

unsigned char BSPreCulledObjects_QEnabled();
void BSCullingProcess_ctor(void*, unsigned int);
void NiCullingProcess_SetFrustum(void*, void*);
void BGSTerrainChunk_UpdateMultiBoundVisibility(Arg1*, void*);
void BGSDistantObjectBlock_UpdateMultiBoundVisibility(Arg1*, void*);
void BSCullingProcess_dtor(void*);

void BGSTerrainManager_UpdateMultiBoundVisibility(Object* apThis, Arg1* apArg1)
{
	Localm1a8 kLocalm1a8;
	unsigned char r0 = BSPreCulledObjects_QEnabled();
	if (!(unsigned char)r0)
	{
	if (apThis->u10)
	{
	BSCullingProcess_ctor(&kLocalm1a8, 0);
	kLocalm1a8.p18 = apArg1;
	NiCullingProcess_SetFrustum(&kLocalm1a8, &apArg1->k160);
	BGSTerrainChunk_UpdateMultiBoundVisibility(apArg1, &kLocalm1a8);
	BGSDistantObjectBlock_UpdateMultiBoundVisibility(apArg1, &kLocalm1a8);
	BSCullingProcess_dtor(&kLocalm1a8);
	}
	}
}
}   // namespace f4m_1407c2310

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

// @f4 0x1407c2740
// BGSTerrainManager::QPendingLoads   bgsterrainmanager.cpp:727
namespace f4m_1407c2750 {
extern uint64_t BGSTerrainManager_pUpdateManager;

bool BGSTerrainManager_QPendingLoads()
{
    const uint64_t value1 = BGSTerrainManager_pUpdateManager;
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x10);
    return value2 > 0;
}
}   // namespace f4m_1407c2750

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

// @f4 0x1407c29e0
// BGSTerrainManager::FinishAllLoads   bgsterrainmanager.cpp:733
namespace f4m_1407c29f0 {
// The manager objects reset here.  src: reasoned name
struct Manager {
    virtual void s0();
    virtual void s1();
    virtual void Reset();   // +0x10
};

extern "C" Manager* DAT_145a40070;
extern "C" Manager* DAT_145a077c8;
extern "C" Manager* DAT_145a1cc18;

extern "C" void BSResource_IEntryDB_FlushLoads(Manager* manager, int32_t value, int32_t count);

// Resets three managers and then flushes each one.  src: reasoned name
void BGSTerrainManager_FinishAllLoads(void)
{
    BSResource_IEntryDB_FlushLoads(DAT_145a40070, 0, 7);
    BSResource_IEntryDB_FlushLoads(DAT_145a077c8, 0, 7);
    BSResource_IEntryDB_FlushLoads(DAT_145a1cc18, 0, 7);

    DAT_145a40070->Reset();
    DAT_145a1cc18->Reset();
    DAT_145a077c8->Reset();
}
}   // namespace f4m_1407c29f0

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

// @f4 0x1407c2da0
// BGSTerrainManager::AllotChildNodes   bgsterrainmanager.cpp:944
namespace f4m_1407c2db0 {
// src: reasoned name; allocator state preceding a bounded allocation cursor.
struct BlockAllocatorState {
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    uint64_t unknownA8;
    uint64_t unknownB0;
    uint64_t unknownB8;
    void* AllocateFixedBlock();

    uintptr_t cursor;
    uintptr_t limit;
};

// src: reasoned name; reserves one fixed-size block within the allocator bounds.
void* BlockAllocatorState::AllocateFixedBlock()
{
    void* result = 0;
    uintptr_t next = cursor + 320;
    if (next <= limit) {
        result = reinterpret_cast<void*>(cursor);
        cursor = next;
    }
    return result;
}
}   // namespace f4m_1407c2db0

// @f4 0x1407c2dd0
// BGSTerrainManager::QNodeIsFromBuffer   bgsterrainmanager.cpp:959
namespace f4m_1407c2de0 {
struct Object
{
    uint8_t unknown000[0xb8];
    uint64_t lower;
    uint8_t unknown0c0[0x8];
    uint64_t upper;
};

bool BGSTerrainManager_QNodeIsFromBuffer(const Object* object, uint64_t value)
{
    if (value >= object->lower && value < object->upper)
        return true;
    return false;
}
}   // namespace f4m_1407c2de0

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

// @f4 0x1407c3930
// BGSTerrainManager::InitChildNodeBuffer   bgsterrainmanager.cpp:965
namespace f4m_1407c3940 {
// src: PC_PDB_2019 0x1407c3940
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void* MemoryManager_Allocate(void*, uint64_t, uint32_t, bool);
extern uint32_t DAT_1438cce00;
extern void* DAT_1438cc980;

struct Terrain {
    uint8_t pad[0x20];
    uint32_t capacity;   // +0x20
    uint32_t size;       // +0x24
    uint8_t pad2[0x8c];
    uint32_t countB4;    // +0xb4
    uint8_t* buffer;     // +0xb8
    uint8_t* fieldC0;    // +0xc0
    uint8_t* fieldC8;    // +0xc8
};

uint8_t* BGSTerrainManager_InitChildNodeBuffer(Terrain* self)
{
    uint32_t size = self->size;
    uint32_t cap = self->capacity;
    uint32_t d = 4;
    uint32_t n = d - 3;
    if (size > cap) {
        do {
            n += d;
            size >>= 1;
            d <<= 2;
        } while (size > cap);
    }
    self->countB4 = n;
    uint32_t bytes = n * 5 * 16;
    if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    uint8_t* p = (uint8_t*)MemoryManager_Allocate(&DAT_1438cc980, bytes, 0, false);
    self->buffer = p;
    self->fieldC0 = p + 0x50;
    self->fieldC8 = p + bytes;
    return p;
}
}   // namespace f4m_1407c3940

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

// @f4 0x1407c3bf0
// BGSTerrainManager::RunUpdate_CellGridShift   bgsterrainmanager.cpp:774
namespace f4m_1407c3c00 {
uint64_t BGSTerrainNode_Update(uint64_t, uint64_t, uint64_t, uint32_t);
uint64_t TES_InitDistantTextureBlending(uint64_t);

extern uint8_t BGSTerrainManager_bLoadScreen;
extern uint64_t tes_f;

uint64_t BGSTerrainManager_RunUpdate_CellGridShift(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint8_t value1 = BGSTerrainManager_bLoadScreen;
    if (value1 != 0) {
        return arg4;
    }
    BGSTerrainNode_Update(arg2, arg3, arg4, 0xe2);
    const uint64_t value3 = tes_f;
    return TES_InitDistantTextureBlending(value3);
}
}   // namespace f4m_1407c3c00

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

// @f4 0x1407c3ce0
// <lambda_3d684896b3d24ba6dbcda7ac9d051e17>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407c3cf0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3d684896_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407c3cf0

// @f4 0x1407c3d60
// <lambda_a79d7a537670c1efe095e969aa6f13b6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407c3d70 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_a79d7a53_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407c3d70

// @f4 0x1407c3df0
// <lambda_7dd96f9e7564ac6c750a80b6551e75e2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407c3e00 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_7dd96f9e_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407c3e00

// @f4 0x1407c3e10
// <lambda_7dd96f9e7564ac6c750a80b6551e75e2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407c3e20 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_7dd96f9e(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407c3e20

// @f4 0x1407c3ea0
// <lambda_4308c4c3e41f8c1662d2e2877f82b6ba>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407c3eb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4308c4c3_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1407c3eb0

// @f4 0x1407c3ef0
// <lambda_4308c4c3e41f8c1662d2e2877f82b6ba>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407c3f00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4308c4c3(ManagedObject* const& object)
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
}   // namespace f4m_1407c3f00

// @f4 0x1407c4130
// Find<BGSTerrainNode *,ArrayEqualFunctor<BGSTerrainNode *,BGSTerrainNode *>,BSTArrayHeapAllocator,BGSTerrainNode *>   bstarrayalg.h:197
namespace f4m_1407c4140 {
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
}   // namespace f4m_1407c4140

// @f4 0x1407c4180
// Find<BGSTerrainNode *,BSTArrayHeapAllocator,BGSTerrainNode *>   bstarrayalg.h:220
namespace f4m_1407c4190 {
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
}   // namespace f4m_1407c4190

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

// @f4 0x1407c44a0
// BSTArray<BGSQueuedTerrainUpdate *,BSTArrayHeapAllocator>::BSTArray<BGSQueuedTerrainUpdate *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1407c44b0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1407c44b0

// @f4 0x1407c44c0
// BSTArray<BGSTerrainNode *,BSTArrayHeapAllocator>::BSTArray<BGSTerrainNode *,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_1407c44d0 {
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
PointerEntryArray* BSTArray_ctor_2(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_1407c44d0

// @f4 0x1407c4520
// BSTArray<BGSTerrainNode *,BSTArrayHeapAllocator>::BSTArray<BGSTerrainNode *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1407c4530 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1407c4530

// @f4 0x1407c4580
// BGSTerrainUpdateManager::BGSTerrainUpdateManager
namespace f4m_1407c4590 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BGSTerrainUpdateManager_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1407c4590

// @f4 0x1407c45b0
// BSTArray<BGSQueuedTerrainUpdate *,BSTArrayHeapAllocator>::~BSTArray<BGSQueuedTerrainUpdate *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1407c45c0 {
struct BGSQueuedTerrainUpdate;  // BGSQueuedTerrainUpdate
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSQueuedTerrainUpdate*, BSTArrayHeapAllocator>
struct BGSQueuedTerrainUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSQueuedTerrainUpdatePtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1407c45c0

// @f4 0x1407c45f0
// BSTArray<BGSTerrainNode *,BSTArrayHeapAllocator>::~BSTArray<BGSTerrainNode *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1407c4600 {
struct BGSTerrainNode;  // BGSTerrainNode
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSTerrainNode*, BSTArrayHeapAllocator>
struct BGSTerrainNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSTerrainNodePtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1407c4600

// @f4 0x1407c4650
// BGSTerrainUpdateManager::~BGSTerrainUpdateManager
namespace f4m_1407c4660 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BGSTerrainUpdateManager_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1407c4660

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

// @f4 0x1407c4840
// BSTArray<BGSTerrainNode *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1407c4850 {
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
}   // namespace f4m_1407c4850

// @f4 0x1407c48a0
// BSTArray<BGSTerrainNode *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407c48b0 {
struct BGSTerrainNode;  // BGSTerrainNode

// BSTArray<BGSTerrainNode*, BSTArrayHeapAllocator>
struct BGSTerrainNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSTerrainNodePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSTerrainNode*));
}
}   // namespace f4m_1407c48b0

// @f4 0x1407c48e0
// BSTArray<BGSQueuedTerrainUpdate *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1407c48f0 {
struct BGSQueuedTerrainUpdate;  // BGSQueuedTerrainUpdate

// BSTArray<BGSQueuedTerrainUpdate*, BSTArrayHeapAllocator>
struct BGSQueuedTerrainUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSQueuedTerrainUpdatePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1407c48f0

// @f4 0x1407c4910
// BSTArray<BGSTerrainNode *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1407c4920 {
struct BGSTerrainNode;  // BGSTerrainNode

// BSTArray<BGSTerrainNode*, BSTArrayHeapAllocator>
struct BGSTerrainNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSTerrainNodePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1407c4920

// @f4 0x1407c4a00
// BSTArray<BGSTerrainNode *,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1407c4a10 {
// BSTArray_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 8-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1407c4a10 {
    void BSTArray_InitialReserve(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array_1407c4a10::BSTArray_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 8);
}
}   // namespace f4m_1407c4a10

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

// @f4 0x1407c4aa0
// BSTArray<BGSTerrainNode *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1407c4ab0 {
struct BGSTerrainNode;  // BGSTerrainNode

// BSTArray<BGSTerrainNode*, BSTArrayHeapAllocator>
struct BGSTerrainNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSTerrainNodePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSTerrainNode*));
}
}   // namespace f4m_1407c4ab0

// @f4 0x1407c4b20
// BSTArray<BGSTerrainNode *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1407c4b30 {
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
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1407c4b30

// @f4 0x1407c4b80
// BSTArray<BGSTerrainNode *,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1407c4b90 {

struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveAt(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1407c4b90

// @f4 0x1407c4c20
// BSTArray<BGSTerrainNode *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_1407c4c30 {
struct ArrayEntry;

struct ArrayIterator
{
    ArrayEntry** position;

    ArrayIterator(ArrayEntry** entry) : position(entry) {}
    ArrayIterator(const ArrayIterator& other) : position(other.position) {}
};

void BSTArrayBase_MoveItems(uint32_t* size, ArrayEntry** entries, uint32_t destination,
                   uint32_t source, uint32_t count, uint32_t entrySize);

struct EntryArray
{
    ArrayEntry** entries;
    size_t capacity;
    uint32_t size;

    uint32_t IndexOf(ArrayIterator position) const
    {
        return static_cast<uint32_t>(position.position - entries);
    }

    ArrayIterator BSTArray_RemoveFast(const ArrayIterator& position);
};

ArrayIterator EntryArray::BSTArray_RemoveFast(const ArrayIterator& position)
{
    const uint32_t index = IndexOf(position);
    const uint32_t following = size - index - 1;
    const uint32_t replacementCount = following < 1 ? following : 1;
    BSTArrayBase_MoveItems(&size, entries, index, size - replacementCount, replacementCount, sizeof(*entries));
    if (!--size)
        return ArrayIterator(0);
    return ArrayIterator(entries + index);
}
}   // namespace f4m_1407c4c30

// @f4 0x1407c4cb0
// BSTArray<BGSTerrainNode *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1407c4cc0 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_1407c4cc0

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

// @f4 0x142a673d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a673e0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a673e0

// @f4 0x142a673e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a673f0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a673f0

// @f4 0x142a673f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits   bsresourcestreamer.h:162
namespace f4m_142a67400 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a67400

// @f4 0x142a67400
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >:   bsresourcestreamer.h:162
namespace f4m_142a67410 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a67410

// @f4 0x142a67410
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a67420 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a67420

// @f4 0x142a67420
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a67430 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a67430

// @f4 0x142a67430
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a67440 {
void destroy_MaxKeyValue_7();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_7()
{
    atexit_f(destroy_MaxKeyValue_7);
}
}   // namespace f4m_142a67440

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

// @f4 0x142a67500
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a67510 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a67510

// @f4 0x142a67520
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a67530 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a67530

// @f4 0x142a67540
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a67550 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a67550

// @f4 0x142a67550
// `dynamic initializer for 'bDisplayCloudLOD''   bgsterrainmanager.cpp:55
namespace f4m_142a67560 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting bDisplayCloudLOD_f;   // INISetting "bDisplayCloudLOD:TerrainManager"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bDisplayCloudLOD();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDisplayCloudLOD:TerrainManager": registers it with the INISettingCollection.
// src: STRING "bDisplayCloudLOD:TerrainManager" (the key of the setting at bDisplayCloudLOD_f)
void InitINISetting_bDisplayCloudLOD_TerrainManager()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&bDisplayCloudLOD_f);
    etMemContextS = uiSaved;
    atexit_f(destroy_bDisplayCloudLOD);
}
}   // namespace f4m_142a67560

// @f4 0x142a67670
// `dynamic initializer for 'cameraTerrainLock''   bgsterrainmanager.cpp:302
namespace f4m_142a67680 {
extern uint32_t DAT_145a54524;

void init_cameraTerrainLock()
{
    DAT_145a54524 = 0;
}
}   // namespace f4m_142a67680

// @f4 0x142a67680
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a67690 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a67690

// @f4 0x142a67710
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a67720 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a67720

// @f4 0x142a67730
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a67740 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a67740

// @f4 0x142a67750
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a67760 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a67760

// @f4 0x142a67770
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a67780 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a54544;
extern float DAT_145a54548;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a54544 = fBS2HkScaleSC_f;
    DAT_145a54548 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a67780

// @f4 0x142a677a0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a677b0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a54534;
extern float DAT_145a54538;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a54534 = fHk2BSScaleSC;
    DAT_145a54538 = fHk2BSScaleSC;
}
}   // namespace f4m_142a677b0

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

// @f4 0x142bbebc0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbebd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbebd0

// @f4 0x142bbebd0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::
namespace f4m_142bbebe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142bbebe0

// @f4 0x142bbebe0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DB
namespace f4m_142bbebf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbebf0

// @f4 0x142bbebf0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTrai
namespace f4m_142bbec00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbec00

// @f4 0x142bbec00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bbec10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bbec10

// @f4 0x142bbec10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbec20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bbec20

// @f4 0x142bbec20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bbec30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bbec30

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

// @f4 0x142bbed80
// `dynamic atexit destructor for 'bDisplayCloudLOD''
namespace f4m_142bbed90 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bDisplayCloudLOD:TerrainManager".
extern SettingT<INISettingCollection> bDisplayCloudLOD_f;

// Exit-time destructor of the INI setting "bDisplayCloudLOD:TerrainManager".  src: STRING "bDisplayCloudLOD:TerrainManager" (the setting's key)
void DestroyINISetting_bDisplayCloudLOD_TerrainManager()
{
    bDisplayCloudLOD_f.~SettingT();
}
}   // namespace f4m_142bbed90
