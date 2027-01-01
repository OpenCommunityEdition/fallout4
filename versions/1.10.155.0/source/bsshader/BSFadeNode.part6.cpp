#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include <float.h>
#include <math.h>
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "MemoryManager.h"

// @f4 0x1427d0370
// BSFadeNode::CreateClone   bsfadenode.cpp:375
namespace f4m_1427d0380 {
class MemoryManager;
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiCloningProcess;

// src: RTTI (.?AVBSFadeNode@@); the fields this function copies
struct BSFadeNodeCloneView {
    uint8_t unk000[0x108];
    uint64_t flags;      // 108 (NiAVObject flags)
    uint8_t unk110[0xc];
    uint8_t unk11C;      // 11C
    uint8_t unk11D[0x7b];
    uint32_t unk198;     // 198
    uint32_t unk19C;     // 19C
};

BSFadeNodeCloneView* BSFadeNode_ctor(void* memory);   // the constructor; returns the object
void NiNode_CopyMembers(BSFadeNodeCloneView* object, BSFadeNodeCloneView* clone, NiCloningProcess& process);  // copies the members

// src: Gamebryo (NiAVObject flag updates on a flags word)
inline void SetFadeNodeFlags(uint64_t& flags, uint64_t bits) throw() { flags |= bits; }
inline void ClearFadeNodeFlags(uint64_t& flags, uint64_t bits) throw() { flags &= ~bits; }

// src: RTTI (slot 26 of BSFadeNode's vtable) and Gamebryo (CreateClone): a new BSFadeNode on the engine heap (0x1c0 bytes, 16-byte aligned) with the base members, the +0x198/+0x19C/+0x11C fields copied and flag bits 15, 37 and 49 cleared, then 14 and 29 set.
BSFadeNodeCloneView* CreateClone(BSFadeNodeCloneView* object, NiCloningProcess& process)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x1c0, 0x10, true);
    BSFadeNodeCloneView* clone = memory ? BSFadeNode_ctor(memory) : 0;
    NiNode_CopyMembers(object, clone, process);
    ClearFadeNodeFlags(clone->flags, 0x0002002000008000ull);
    clone->unk198 = object->unk198;
    clone->unk19C = object->unk19C;
    clone->unk11C = object->unk11C;
    SetFadeNodeFlags(clone->flags, 0x20004000);
    return clone;
}
}   // namespace f4m_1427d0380

// @f4 0x1427d1300
// BSFadeNode::OnVisibleFadeInOnly   bsfadenode.cpp:474
namespace f4m_1427d1310 {
extern int BSFadeNode_iFadeCounter;
struct Object_1427d1310 {
    char pad00[0x108];
    uint64_t flags;  // 108
    char pad110[0x90];
    float a;         // 1A0
    float b;         // 1A4
    char pad1a8[8];
    int32_t value;   // 1B0
    float c;         // 1B4
};

// Unless flag bit 37 is set, when the value is 20 below the limit at 0x1438c4e6c: resets the three weights and sets the flag.
void BSFadeNode_OnVisibleFadeInOnly(Object_1427d1310* object)
{
    uint64_t flags = object->flags;
    if (!(static_cast<uint8_t>(flags >> 37) & 1) && object->value < BSFadeNode_iFadeCounter - 20) {
        object->c = 1.0f;
        object->b = 1.0f;
        object->a = 1.0f;
        object->flags = flags | 0x2000000000;
    }
}
}   // namespace f4m_1427d1310

// @f4 0x1427d1860
// BSFadeNode::GetMeshLODFadeDistances   bsfadenode.cpp:1123
namespace f4m_1427d1870 {
extern const float DAT_142c48d60;     // 1.0f
extern const float BSFadeNode_fMeshLODFadeBound;
extern const float BSFadeNode_fMeshLODFadePercent;
extern const float fInvLog2_f;
extern float BSFadeNode_fMeshLODLevel1Fade[];
extern float BSFadeNode_fMeshLODLevel2Fade[];
extern float BSFadeNode_fInteriorMeshLODLevel1Fade[];
extern float BSFadeNode_fInteriorMeshLODLevel2Fade[];
extern char BSTreeNode_ms_RTTI;
extern bool DAT_146721bc4;

class Object_1427d1870
{
public:
    virtual void v00();
    virtual void v01();
    virtual void* GetType();             // 0x10

    char pad08[0xb4];
    float level;                         // 0xbc
    char pad0c0[0x48];
    uint64_t flags;                      // 0x108
    char pad110[0xc];
    uint8_t kind;                        // 0x11c

    void BSFadeNode_GetMeshLODFadeDistances(float* first, float* second);
};

void Object_1427d1870::BSFadeNode_GetMeshLODFadeDistances(float* first, float* second)
{
    float scale = DAT_142c48d60;
    if ((uint8_t)(flags >> 32) & 1)
        scale = powf(BSFadeNode_fMeshLODFadePercent, logf(level / BSFadeNode_fMeshLODFadeBound) * fInvLog2_f);
    uint32_t index;
    if (kind == 4 && GetType() == &BSTreeNode_ms_RTTI)
        index = 4;
    else
        index = 1;
    *first = (DAT_146721bc4 ? BSFadeNode_fInteriorMeshLODLevel1Fade[index] : BSFadeNode_fMeshLODLevel1Fade[index]) * scale;
    *second = (DAT_146721bc4 ? BSFadeNode_fInteriorMeshLODLevel2Fade[index] : BSFadeNode_fMeshLODLevel2Fade[index]) * scale;
}
}   // namespace f4m_1427d1870

// @f4 0x1427d1a90
// BSFadeNode::UpdateDownwardPass   bsfadenode.cpp:884
namespace f4m_1427d1aa0 {
// The state shared by one pass over a collection.
struct VisitState {
    bool GetChanged() const { return (flags >> 21) & 1; }

    uint8_t unknown00[0x10];
    uint32_t flags;
    uint32_t count;
    int32_t depth;
};

// The root of a static collection.  src: RTTI (BGSStaticCollection::RootFacade)
struct RootFacade {
    bool GetLocked() const { return (flags >> 29) & 1; }

    uint8_t unknown000[0x108];
    uint64_t flags;
    uint8_t unknown110[0x68];
    uint32_t expectedCount;

    void BSFadeNode_UpdateDownwardPass(VisitState* state);
};

void NiNode_UpdateDownwardPass(RootFacade* root, VisitState* state);
void BSFadeNode_ComputeGeomArray(RootFacade* root);
void BSFadeNode_ClearGeomArray(RootFacade* root);
void BSFadeNode_MergeWorldBounds(RootFacade* root);

// Visits the collection; the outermost pass also refreshes it and records whether it changed.
void RootFacade::BSFadeNode_UpdateDownwardPass(VisitState* state)
{
    if (++state->depth == 1) {
        state->count = 0;
        NiNode_UpdateDownwardPass(this, state);
        if (state->count == expectedCount && !GetLocked()) {
            BSFadeNode_MergeWorldBounds(this);
        } else if (state->count != 0) {
            BSFadeNode_ComputeGeomArray(this);
        } else {
            BSFadeNode_ClearGeomArray(this);
            BSFadeNode_MergeWorldBounds(this);
        }
    } else {
        NiNode_UpdateDownwardPass(this, state);
    }
    if (state->depth == 1) {
        if (state->GetChanged()) {
            flags |= 0x200000000ull;
        } else {
            flags &= ~0x200000000ull;
        }
        state->flags &= ~0x200000u;
    }
    --state->depth;
}
}   // namespace f4m_1427d1aa0

// @f4 0x1427d1b50
// BSFadeNode::UpdateTransformAndBounds   bsfadenode.cpp:940
namespace f4m_1427d1b60 {
struct NiUpdateData {
    float fTime;              // 0x00
    void* pCamera;            // 0x08
    unsigned int Flags;       // 0x10
    unsigned int RenderObjects; // 0x14
    unsigned int FadeNodeDepth; // 0x18
};

struct NiFlags {
    unsigned __int64 Flags;

    bool TestFlag(unsigned int bit) const { return ((Flags >> bit) & 1) != 0; }
};

struct BSFadeNode {
    char _pad[0x108];          // NiNode base (0x00-0x107)
    NiFlags m_uFlags;          // 0x108 (8 bytes: unsigned __int64 Flags)
    char _pad2[0x68];          // 0x110-0x177
    BSTArrayBase kGeomArray;   // 0x178

    void UpdateTransformAndBounds(NiUpdateData& arUpdateData);
};

void NiNode_UpdateTransformAndBounds(BSFadeNode* thisPtr, NiUpdateData* updateData);  // NiNode::UpdateTransformAndBounds
void NiNode_UpdateTransforms(BSFadeNode* thisPtr, NiUpdateData* updateData);  // NiNode::UpdateTransforms
void BSFadeNode_ComputeGeomArray(BSFadeNode* thisPtr);  // BSFadeNode::ComputeGeomArray
void BSFadeNode_ClearGeomArray(BSFadeNode* thisPtr);  // BSFadeNode::ClearGeomArray
void BSFadeNode_MergeWorldBounds(BSFadeNode* thisPtr);  // BSFadeNode::MergeWorldBounds

void BSFadeNode::UpdateTransformAndBounds(NiUpdateData& arUpdateData) // src: PC_PDB_2019 0x1427d1b60
{
    if (++arUpdateData.FadeNodeDepth == 1) {
        arUpdateData.RenderObjects = 0;
        NiNode_UpdateTransforms(this, &arUpdateData);
        unsigned int renderObjects = arUpdateData.RenderObjects;
        if (renderObjects != this->kGeomArray.size || this->m_uFlags.TestFlag(29)) {
            if (renderObjects) {
                BSFadeNode_ComputeGeomArray(this);
                --arUpdateData.FadeNodeDepth;
                return;
            }
            BSFadeNode_ClearGeomArray(this);
        }
        BSFadeNode_MergeWorldBounds(this);
        --arUpdateData.FadeNodeDepth;
    } else {
        NiNode_UpdateTransformAndBounds(this, &arUpdateData);
        --arUpdateData.FadeNodeDepth;
    }
}
}   // namespace f4m_1427d1b60

// @f4 0x1427d2180
// BSFadeNode::KillSDM   bsfadenode.cpp:303
namespace f4m_1427d2190 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern Object* BSFadeNode_spFadeAlpha;
extern Object2* BSFadeNode_spNullFadeNode;
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* BSFadeNode_pFadeNodeAnimName;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);

void BSFadeNode_KillSDM()
{
    if (BSFadeNode_spFadeAlpha != 0)
    {
        Object* value = BSFadeNode_spFadeAlpha;
        BSFadeNode_spFadeAlpha = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    void* value7 = BSFadeNode_pFadeNodeAnimName;
    if (BSFadeNode_pFadeNodeAnimName != 0)
    {
        void* value3 = BSFadeNode_pFadeNodeAnimName;
        BSFixedString_dtor(BSFadeNode_pFadeNodeAnimName);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value3, 0);
        value7 = value3;
    }
    BSFadeNode_pFadeNodeAnimName = 0;
    if (BSFadeNode_spNullFadeNode != 0)
    {
        Object2* value8 = BSFadeNode_spNullFadeNode;
        BSFadeNode_spNullFadeNode = 0;
        if (_InterlockedDecrement((long*)&value8->m8) == 0)
        {
            value8->vf1();
        }
    }
}
}   // namespace f4m_1427d2190

// @f4 0x1427d2230
// BSFadeNode::SetupSettings   bsfadenode.cpp:314
namespace f4m_1427d2240 {
extern float DAT_1438c4eb8, DAT_1438c4ed0, DAT_1438c4ee8, DAT_1438c4f00;
extern float DAT_1438c4f18, DAT_1438c4f30, DAT_1438c4f48;
extern float DAT_1438c4f60, DAT_1438c4f78, DAT_1438c4f90;
extern float BSFadeNode_fMeshLODFadeTime, BSFadeNode_fMeshLODFadeBound, BSFadeNode_fMeshLODFadePercent;
extern float BSFadeNode_fMeshLODLevel1Fade[12], BSFadeNode_fMeshLODLevel2Fade[12], BSFadeNode_fInteriorMeshLODLevel1Fade[12], BSFadeNode_fInteriorMeshLODLevel2Fade[12];

// src: reasoned from mesh LOD display settings
void UpdateMeshLODFadeSettings()
{
    // Exterior levels use tree-specific distances for category four.
    BSFadeNode_fMeshLODLevel1Fade[0] = DAT_1438c4eb8 * DAT_1438c4f48;
    BSFadeNode_fMeshLODLevel1Fade[1] = DAT_1438c4eb8 * DAT_1438c4f48;
    BSFadeNode_fMeshLODLevel1Fade[2] = DAT_1438c4eb8 * DAT_1438c4f48;
    BSFadeNode_fMeshLODLevel1Fade[3] = DAT_1438c4eb8 * DAT_1438c4f48;
    BSFadeNode_fMeshLODLevel1Fade[4] = DAT_1438c4f18 * DAT_1438c4f48;
    BSFadeNode_fMeshLODLevel1Fade[5] = DAT_1438c4eb8 * DAT_1438c4f48;
    BSFadeNode_fMeshLODLevel1Fade[6] = DAT_1438c4eb8 * DAT_1438c4f48;
    BSFadeNode_fMeshLODLevel1Fade[7] = DAT_1438c4eb8 * DAT_1438c4f48;
    BSFadeNode_fMeshLODLevel1Fade[8] = DAT_1438c4eb8 * DAT_1438c4f48;
    BSFadeNode_fMeshLODLevel1Fade[9] = DAT_1438c4eb8 * DAT_1438c4f48;
    BSFadeNode_fMeshLODLevel1Fade[10] = DAT_1438c4eb8 * DAT_1438c4f48;
    BSFadeNode_fMeshLODLevel2Fade[0] = DAT_1438c4ed0 * DAT_1438c4f48;
    BSFadeNode_fMeshLODLevel2Fade[1] = DAT_1438c4ed0 * DAT_1438c4f48;
    BSFadeNode_fMeshLODLevel2Fade[2] = DAT_1438c4ed0 * DAT_1438c4f48;
    BSFadeNode_fMeshLODLevel2Fade[3] = DAT_1438c4ed0 * DAT_1438c4f48;
    BSFadeNode_fMeshLODLevel2Fade[4] = DAT_1438c4f30 * DAT_1438c4f48;
    BSFadeNode_fMeshLODLevel2Fade[5] = DAT_1438c4ed0 * DAT_1438c4f48;
    BSFadeNode_fMeshLODLevel2Fade[6] = DAT_1438c4ed0 * DAT_1438c4f48;
    BSFadeNode_fMeshLODLevel2Fade[7] = DAT_1438c4ed0 * DAT_1438c4f48;
    BSFadeNode_fMeshLODLevel2Fade[8] = DAT_1438c4ed0 * DAT_1438c4f48;
    BSFadeNode_fMeshLODLevel2Fade[9] = DAT_1438c4ed0 * DAT_1438c4f48;
    BSFadeNode_fMeshLODLevel2Fade[10] = DAT_1438c4ed0 * DAT_1438c4f48;

    // Interior level two inherits the exterior distance for category eight.
    BSFadeNode_fInteriorMeshLODLevel1Fade[0] = DAT_1438c4ee8 * DAT_1438c4f48;
    BSFadeNode_fInteriorMeshLODLevel1Fade[1] = DAT_1438c4ee8 * DAT_1438c4f48;
    BSFadeNode_fInteriorMeshLODLevel1Fade[2] = DAT_1438c4ee8 * DAT_1438c4f48;
    BSFadeNode_fInteriorMeshLODLevel1Fade[3] = DAT_1438c4ee8 * DAT_1438c4f48;
    BSFadeNode_fInteriorMeshLODLevel1Fade[4] = DAT_1438c4ee8 * DAT_1438c4f48;
    BSFadeNode_fInteriorMeshLODLevel1Fade[5] = DAT_1438c4ee8 * DAT_1438c4f48;
    BSFadeNode_fInteriorMeshLODLevel1Fade[6] = DAT_1438c4ee8 * DAT_1438c4f48;
    BSFadeNode_fInteriorMeshLODLevel1Fade[7] = DAT_1438c4ee8 * DAT_1438c4f48;
    BSFadeNode_fInteriorMeshLODLevel1Fade[8] = DAT_1438c4ee8 * DAT_1438c4f48;
    BSFadeNode_fInteriorMeshLODLevel1Fade[9] = DAT_1438c4ee8 * DAT_1438c4f48;
    BSFadeNode_fInteriorMeshLODLevel1Fade[10] = DAT_1438c4ee8 * DAT_1438c4f48;
    BSFadeNode_fMeshLODLevel1Fade[11] = -1.0f;
    BSFadeNode_fInteriorMeshLODLevel2Fade[0] = DAT_1438c4f00 * DAT_1438c4f48;
    BSFadeNode_fInteriorMeshLODLevel2Fade[1] = DAT_1438c4f00 * DAT_1438c4f48;
    BSFadeNode_fInteriorMeshLODLevel2Fade[2] = DAT_1438c4f00 * DAT_1438c4f48;
    BSFadeNode_fInteriorMeshLODLevel2Fade[3] = DAT_1438c4f00 * DAT_1438c4f48;
    BSFadeNode_fInteriorMeshLODLevel2Fade[4] = DAT_1438c4f00 * DAT_1438c4f48;
    BSFadeNode_fInteriorMeshLODLevel2Fade[5] = DAT_1438c4f00 * DAT_1438c4f48;
    BSFadeNode_fInteriorMeshLODLevel2Fade[6] = DAT_1438c4f00 * DAT_1438c4f48;
    BSFadeNode_fInteriorMeshLODLevel2Fade[7] = DAT_1438c4f00 * DAT_1438c4f48;
    BSFadeNode_fInteriorMeshLODLevel2Fade[8] = DAT_1438c4ed0 * DAT_1438c4f48;
    BSFadeNode_fInteriorMeshLODLevel2Fade[9] = DAT_1438c4f00 * DAT_1438c4f48;
    BSFadeNode_fInteriorMeshLODLevel2Fade[10] = DAT_1438c4f00 * DAT_1438c4f48;

    // A positive fade time is required.
    BSFadeNode_fMeshLODFadeTime = DAT_1438c4f90;
    if (!(BSFadeNode_fMeshLODFadeTime > 0.0f))
        BSFadeNode_fMeshLODFadeTime = 0.001f;
    BSFadeNode_fMeshLODFadeBound = DAT_1438c4f60;
    BSFadeNode_fMeshLODFadePercent = DAT_1438c4f78;
}
}   // namespace f4m_1427d2240

// @f4 0x1427d25e0
// BSFadeNode::AtomicUpdateGeomArray   bsfadenode.cpp:1547
namespace f4m_1427d25f0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

class BSFadeNode
{
public:
    bool AtomicUpdateGeomArray(bool abBreak);
protected:
    void ComputeGeomArray();
public:
    bool IsFlagSet() const { return (uiFlags >> 29) & 1; }

    char pad000[0x108];
    uint64_t uiFlags;                   // 0x108
    char pad110[0x138 - 0x110];
    volatile long lGeomArrayLock;       // 0x138
};

// src: PC_PDB_2019 0x1427d25f0
bool BSFadeNode::AtomicUpdateGeomArray(bool abBreak)
{
    bool bResult = false;
    if (IsFlagSet())
    {
        if (_InterlockedCompareExchange(&lGeomArrayLock, 1, 0) == 0)
        {
            ComputeGeomArray();
            _InterlockedDecrement(&lGeomArrayLock);
            bResult = true;
        }
        else
        {
            uint32_t spins = 0;
            while (_InterlockedCompareExchange(&lGeomArrayLock, 0, 0) == 1)
            {
                if (spins < 10000)
                {
                    ++spins;
                    Sleep(0);
                }
                else
                    Sleep(1);
            }
        }
    }
    return bResult;
}
}   // namespace f4m_1427d25f0

// @f4 0x1427d2830
// BSFadeNode::ComputeGeomArray   bsfadenode.cpp:1608
namespace f4m_1427d2840 {
struct Object2_1427d2840 {
    void* owner;        
    void* array;        
    uint32_t index;     
    uint8_t unk14;      
    uint8_t unk15;      
    uint8_t unk16;      
};

struct Element_1427d2840 {
    uint8_t unk00[0x18];
    uint32_t flags;     
};

struct Array_1427d2840 {
    Element_1427d2840* data;
    uint8_t unk08[8];
    uint32_t count;     
};

struct Object_1427d2840 {
    uint8_t unk00[0x108];
    uint64_t flags;     
    uint8_t unk110[0x58];
    Array_1427d2840 array;  
};

void BSFadeNode_ClearGeomArray(Object_1427d2840* object);
void DoBuildGeomArray_Recurse(Object2_1427d2840* iter, Object_1427d2840* object, uint32_t arg);
void BSFadeNode_MergeWorldBounds(Object_1427d2840* object);

void BSFadeNode_ComputeGeomArray(Object_1427d2840* object)
{
    BSFadeNode_ClearGeomArray(object);
    object->flags |= 0x4000;

    Object2_1427d2840 iter;
    iter.owner = object;
    iter.array = &object->array;
    iter.index = 0;
    iter.unk14 = 0;
    iter.unk15 = 0;
    iter.unk16 = 0;

    DoBuildGeomArray_Recurse(&iter, object, 0);

    if (iter.unk14 != 0)
    {
        Array_1427d2840* array = (Array_1427d2840*)iter.array;
        uint32_t index = array->count - 1;
        Element_1427d2840* element = (Element_1427d2840*)((uint8_t*)array->data + ((uint64_t)index << 5));
        element->flags |= 8;
    }

    object->flags &= 0xFFFFFFFFDFFFFFFF;
    BSFadeNode_MergeWorldBounds(object);
}
}   // namespace f4m_1427d2840

// @f4 0x1427d28c0
// BSFadeNode::ClearGeomArray   bsfadenode.cpp:238
namespace f4m_1427d28d0 {
// src: PC_PDB_2019 0x1427d28d0 (declaration types; members are read and written at byte offsets)

void BSFadeNode_ClearGeomArray(uint8_t* self)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    t0 = *(uint64_t*)(self + 0x168);
    if ((t0 != (uint64_t)0)) {
        if ((*(uint32_t*)(self + 0x178) != 0)) {
            v0 = (t0 + (uint64_t)0x10);
            v1 = (uint64_t)*(uint32_t*)(self + 0x178);
            do {
                t1 = *(uint64_t*)((uint8_t*)(uint8_t*)v0);
                if ((t1 != (uint64_t)0)) {
                    r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
                    if ((r2 == 0)) {
                        ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))(t1);
                    }
                }
                v0 = (v0 + (uint64_t)0x20);
                v1 = (v1 - (uint64_t)1);
            } while ((v1 != (uint64_t)0));
            v2 = v0;
        } else {
            v2 = t0;
        }
        *(uint16_t*)((uint8_t*)(self + 0x178) + 2) = (uint16_t)0x0; *(uint16_t*)(self + 0x178) = (uint16_t)0x0;
        return;
    } else {
        *(uint32_t*)(self + 0x178) = 0;
        return;
    }
}
}   // namespace f4m_1427d28d0

// @f4 0x1427d2940
// BSFadeNode::MergeWorldBounds   bsfadenode.cpp:908
namespace f4m_1427d2950 {
// src: PC_PDB_2019 (NiBound: center and radius; Merge 0x141bc67a0), Gamebryo accessors
class NiBound
{
public:
    float GetRadius() const { return m_fRadius; }
    const NiPoint3& GetCenter() const { return m_kCenter; }
    // The center is copied member by member, as NiPoint3's operator= (kept copy 0x1400079e0) does; NiPoint3.h keeps
    // the trivial copy, which gives a different address base here.
    void SetCenterAndRadius(const NiPoint3& arCenter, float afRadius)
    {
        m_kCenter.x = arCenter.x;
        m_kCenter.y = arCenter.y;
        m_kCenter.z = arCenter.z;
        m_fRadius = afRadius;
    }
    void Merge(const NiBound* apBound);

    NiPoint3 m_kCenter;   // 0x00
    float m_fRadius;      // 0x0c
};

// src: PC_PDB_2019 (NiAVObject; only the world bound is read here)
class NiAVObject
{
public:
    void* unk00[22];       // 0x00-0xaf, not read here
    const NiBound& GetWorldBound() const { return kWorldBound; }

    NiBound kWorldBound;   // 0xb0
};

class NiNode : public NiAVObject
{
public:
    void* unkC0[16];       // 0xc0-0x13f, not read here
};

class BSGeometry : public NiAVObject
{
};

// A position in an array.
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    T* operator->() const { return pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

class BSFadeNode : public NiNode
{
public:
    // src: PC_PDB_2019 (BSFadeNode::FlattenedGeometryData, 0x20)
    struct FlattenedGeometryData
    {
        NiBound kBound;            // 0x00
        BSGeometry* pGeometry;     // 0x10
        void* unk18;               // 0x18
    };

    void MergeWorldBounds();

    void* kLightData[5];                               // 0x140 BSShaderPropertyLightData, not read here
    BSTArray<FlattenedGeometryData> kGeomArray;        // 0x168
};

// src: PC_PDB_2019 0x1427d2950
void BSFadeNode::MergeWorldBounds()
{
    kWorldBound.m_fRadius = 0.0f;
    if (kGeomArray.size)
    {
        bool bMerged = false;
        for (BSTArray<FlattenedGeometryData>::iterator it = kGeomArray.begin(), itEnd = kGeomArray.end(); it != itEnd; ++it)
        {
            NiBound* pBound = &it->kBound;
            const NiBound& rWorldBound = it->pGeometry->GetWorldBound();
            const float fRadius = rWorldBound.GetRadius();
            pBound->SetCenterAndRadius(rWorldBound.GetCenter(), fRadius);
            if (fRadius > 0.0f)
            {
                if (bMerged)
                    kWorldBound.Merge(pBound);
                else
                {
                    bMerged = true;
                    kWorldBound.SetCenterAndRadius(pBound->GetCenter(), fRadius);
                }
            }
        }
    }
}
}   // namespace f4m_1427d2950

// @f4 0x1427d2cb0
// DoBuildGeomArray::DoBuildGeomArray   bsfadenode.cpp:1401
namespace f4m_1427d2cc0 {
// src: reasoned name
struct Node {
    char unknown000[0x108];
    uint64_t flags;
};

// src: reasoned name
struct Entry {
    char unknown000[0x18];
    uint32_t flags;
    char unknown01c[4];
};

// src: reasoned name
struct EntryList {
    Entry* data;
    char unknown008[8];
    uint32_t count;
};

struct Builder;
void DoBuildGeomArray_Recurse(Builder* builder, Node* node, void* a);

// Walks a node while it is marked busy, flagging the last entry when asked.  src: reasoned name
struct Builder {
    Node* node;
    EntryList* entries;
    uint32_t depth;
    bool markLast;
    bool unknown015;
    bool unknown016;

    Builder(Node* node, EntryList* entries);
};

Builder::Builder(Node* node, EntryList* entries)
    : node(node), entries(entries), depth(0), markLast(false), unknown015(false), unknown016(false)
{
    node->flags |= 0x4000;
    DoBuildGeomArray_Recurse(this, node, 0);
    if (markLast) {
        EntryList* list = this->entries;
        Entry* last = list->data + (list->count - 1);
        last->flags |= 8;
    }
    node->flags &= ~0x20000000ull;
}
}   // namespace f4m_1427d2cc0

// @f4 0x1427d3180
// BSTArray<BSFadeNode::FlattenedGeometryData,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1427d3190 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};

extern const NiPoint3 NiPoint3_ZERO;
class BSGeometry;

class BSFadeNode {
public:
    struct FlattenedGeometryData {
        NiPoint3 center;
        float radius;
        BSGeometry* geometry;
        unsigned flags;

        FlattenedGeometryData() : center(NiPoint3_ZERO), radius(0.0f), geometry(0), flags(0) {}
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x1427d3190
void BSTArray<T, Allocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T;
}

template void BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned, unsigned);
}   // namespace f4m_1427d3190

// @f4 0x1427d3300
// BSFadeNode::QMinNearDistance   bsfadenode.h:188
namespace f4m_1427d3310 {
// mov eax, dword ptr [rip -> DAT_1438c4ea0]. // src: reasoned name

extern "C" { extern int DAT_1438c4ea0; }

int BSFadeNode_QMinNearDistance(void)
{
    return DAT_1438c4ea0;
}
}   // namespace f4m_1427d3310

// @f4 0x142b4a5d0
// `dynamic initializer for 'BSFadeNode::ms_RTTI''   bsfadenode.cpp:38
namespace f4m_142b4a5e0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSFadeNode_ms_RTTI;
extern TypeInfo NiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSFadeNode type by name.  src: STRING "BSFadeNode"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSFadeNode_ms_RTTI, "BSFadeNode", &NiNode_ms_RTTI);
}
}   // namespace f4m_142b4a5e0

// @f4 0x142b4a5f0
// `dynamic initializer for 'BSFadeNode::spFadeAlpha''   bsfadenode.cpp:77
namespace f4m_142b4a600 {
void atexit_f(void (*)());
void destroy_spFadeAlpha();

void init_spFadeAlpha()
{
    atexit_f(destroy_spFadeAlpha);
}
}   // namespace f4m_142b4a600

// @f4 0x142b4a600
// `dynamic initializer for 'BSFadeNode::spNullFadeNode''   bsfadenode.cpp:113
namespace f4m_142b4a610 {
void atexit_f(void (*)());
void destroy_spNullFadeNode();

void init_spNullFadeNode()
{
    atexit_f(destroy_spNullFadeNode);
}
}   // namespace f4m_142b4a610

// @f4 0x142c085c0
// `dynamic atexit destructor for 'BSFadeNode::spFadeAlpha''
namespace f4m_142c085d0 {
struct RefObject_142c085d0
{
    virtual ~RefObject_142c085d0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c085d0* BSFadeNode_spFadeAlpha;

void destroy_spFadeAlpha()
{
    RefObject_142c085d0* object = BSFadeNode_spFadeAlpha;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c085d0

// @f4 0x142c085e0
// `dynamic atexit destructor for 'BSFadeNode::spNullFadeNode''
namespace f4m_142c085f0 {
struct RefObject_142c085f0
{
    virtual ~RefObject_142c085f0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c085f0* BSFadeNode_spNullFadeNode;

void destroy_spNullFadeNode()
{
    RefObject_142c085f0* object = BSFadeNode_spNullFadeNode;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c085f0
