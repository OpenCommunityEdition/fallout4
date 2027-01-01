#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "BSTArray.h"

// @f4 0x140d55d50
// SceneGraph::SceneGraph   scenegraph.cpp:44
namespace f4m_140d55d60 {
uint64_t BSSceneGraph_ctor();
uint64_t BSShaderUtil_SetCameraFOV(uint64_t, float, uint8_t, uint32_t, uint8_t);

extern unsigned char DAT_142d3db88[];
extern float DAT_1438c7bd8;

uint64_t SceneGraph_ctor(uint64_t arg1)
{
    BSSceneGraph_ctor();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d3db88);
    *reinterpret_cast<uint64_t*>(arg1 + 0x160) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint16_t*>(arg1 + 0x168) = static_cast<uint16_t>(0);
    const float value5 = DAT_1438c7bd8;
    BSShaderUtil_SetCameraFOV(arg1, value5, 1, 0, static_cast<uint8_t>(0));
    return arg1;
}
}   // namespace f4m_140d55d60

// @f4 0x140d55e30
// SceneGraph::GetNearDistance   scenegraph.cpp:71
namespace f4m_140d55e40 {
// SceneGraph // src: RTTI (class, vtable slot 68); field names and offsets // src: PDB 1.10.155
struct SceneGraph {
    char pad[0x160];                // BSSceneGraph base (fallback near distance lives there)
    float fCustomNearDistance;      // src: PDB 1.10.155
    float fCustomFarDistance;       // src: PDB 1.10.155
    bool bCustomNearDistanceActive; // src: PDB 1.10.155
    bool bCustomFarDistanceActive;  // src: PDB 1.10.155
};

// BSSceneGraph::GetNearDistance // src: PDB 1.10.155
float BSSceneGraph_GetNearDistance(SceneGraph* graph);

// SceneGraph::GetNearDistance // src: RTTI (SceneGraph, vtable slot 68)
// Returns the custom near distance while it is active, otherwise the base graph's near distance.
float SceneGraph_GetNearDistance(SceneGraph* graph)
{
    if (graph->bCustomNearDistanceActive)
        return graph->fCustomNearDistance;
    return BSSceneGraph_GetNearDistance(graph);
}
}   // namespace f4m_140d55e40

// @f4 0x140d55e50
// SceneGraph::GetFarDistance   scenegraph.cpp:103
namespace f4m_140d55e60 {
class TESObjectCELL
{
public:
    float GetDataClipDist();
};

class BGSTerrainManager
{
public:
    char cPad[0x10];
    void* pLoaded;
};

class TESWorldSpace
{
public:
    BGSTerrainManager* GetTerrainManager(bool abCreate);
};

struct TESSkyState
{
    char cPad[0x36c];
    int iMode;
};

class TES
{
public:
    TESWorldSpace* GetWorldSpace() const;
    char cPad[0x58];
    TESObjectCELL* pInteriorCell;
    char cPad60[0x38];
    TESSkyState* pSky;
};

extern TES* tes_f;
// BSSceneGraph's fNoLODFarDistance INI settings (value members): Max, Min, Pct.
extern float DAT_14384e918;
extern float DAT_14384e900;
extern float DAT_14384e930;

class BSSceneGraph
{
public:
    virtual float GetFarDistance();
    char cPad[0x150];
    bool bMenuMode;
    char cPad159[7];
};

class SceneGraph : public BSSceneGraph
{
public:
    virtual float GetFarDistance();
    float fCustomNearDistance;
    float fCustomFarDistance;
    bool bCustomNearDistanceActive;
    bool bCustomFarDistanceActive;
};

// src: PC_PDB_2019 0x140d55e60
float SceneGraph::GetFarDistance()
{
    float fFar; // Q14: one return (if/else chain) keeps the original register choice
    if (bCustomFarDistanceActive)
        fFar = fCustomFarDistance;
    else if (bMenuMode)
        fFar = 20480.0f;
    else
    {
        bool bNoScale;
        if (tes_f && tes_f->GetWorldSpace() && !tes_f->GetWorldSpace()->GetTerrainManager(false)->pLoaded)
        {
            fFar = DAT_14384e918;
            bNoScale = false;
        }
        else
        {
            fFar = 353840.0f;
            bNoScale = true;
        }
        if (tes_f && tes_f->pInteriorCell && tes_f->pSky->iMode == 1)
        {
            const float fClip = tes_f->pInteriorCell->GetDataClipDist();
            if (fClip > 0.0f && !(fClip >= fFar)) // Q14: negated test keeps the original compare order
                fFar = fClip;
        }
        if (!bNoScale)
            fFar = (fFar - DAT_14384e900) * DAT_14384e930 + DAT_14384e900;
    }
    return fFar;
}
}   // namespace f4m_140d55e60

// @f4 0x140d55f60
// <lambda_5c1672223101f5f1ca8e23cbf0e836eb>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d55f70 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5c167222_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d55f70

// @f4 0x140d55fe0
// <lambda_37f96fc014fd80e6a541e17b5acc5b24>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d55ff0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_37f96fc0_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d55ff0

// @f4 0x140d56070
// <lambda_384c81f92584efd5164600195cd80209>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d56080 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140d56080 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140d56080 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140d56080* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140d56080* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_384c81f9_op_call(void* context, Entry140d56080** item)
{
    EntryManager140d56080* manager = DAT_1438ccfd0;
    Entry140d56080* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140d56080

// @f4 0x140d560c0
// <lambda_384c81f92584efd5164600195cd80209>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d560d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_384c81f9(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d560d0

// @f4 0x140d56140
// <lambda_e0ef25c5a64d77c20a70ccc7354b2c49>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d56150 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_e0ef25c5_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d56150

// @f4 0x140d56160
// <lambda_e0ef25c5a64d77c20a70ccc7354b2c49>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d56170 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_e0ef25c5(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d56170

// @f4 0x140d561d0
// SceneGraph::`scalar deleting destructor'
namespace f4m_140d561e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d3db88[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSSceneGraph_dtor(Object*, int);

void* SceneGraph_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d3db88;
    BSSceneGraph_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d561e0

// @f4 0x140d56230
// SceneGraph::GetRTTI   scenegraph.h:44
namespace f4m_140d56240 {
struct NiRTTI;
extern const NiRTTI SceneGraph_ms_RTTI;

class SceneGraph {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* SceneGraph::GetRTTI() const
{
    return &SceneGraph_ms_RTTI;
}
}   // namespace f4m_140d56240

// @f4 0x142aa38c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aa38d0 {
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
}   // namespace f4m_142aa38d0

// @f4 0x142aa38f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aa3900 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aa3900

// @f4 0x142aa3900
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aa3910 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aa3910

// @f4 0x142aa3910
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142aa3920 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142aa3920

// @f4 0x142aa3920
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aa3930 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142aa3930

// @f4 0x142aa3930
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142aa3940 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142aa3940

// @f4 0x142aa3940
// `dynamic initializer for 'SceneGraph::ms_RTTI''   scenegraph.cpp:31
namespace f4m_142aa3950 {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t SceneGraph_ms_RTTI;
extern uint8_t BSSceneGraph_ms_RTTI;
}

// src: string SceneGraph; registers this Gamebryo type.
void RegisterType_SceneGraph()
{
    NiRTTI_ctor(&SceneGraph_ms_RTTI, "SceneGraph", &BSSceneGraph_ms_RTTI);
}
}   // namespace f4m_142aa3950

// @f4 0x142aa3960
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aa3970 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aa3970

// @f4 0x142bdc450
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bdc460 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bdc460

// @f4 0x142bdc4b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bdc4c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bdc4c0

// @f4 0x142bdc4c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bdc4d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bdc4d0

// @f4 0x142bdc4d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bdc4e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bdc4e0

// @f4 0x142bdc4e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bdc4f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bdc4f0
