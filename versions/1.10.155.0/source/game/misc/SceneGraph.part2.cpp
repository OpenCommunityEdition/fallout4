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

// @f4 0x142bdc4e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bdc4f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bdc4f0
