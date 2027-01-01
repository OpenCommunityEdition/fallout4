#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <string.h>
#include <new>
#include "BSScrapArray.h"
#include <atomic>
#include "MemoryManager.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1401e7e50
// VatsEffectTarget::~VatsEffectTarget   vatseffectcontrol.cpp:245
namespace f4m_1401e7e60 {
struct Element
{
    virtual void vf0();
    virtual void vf1();
    long refs;
};

struct SmallArray
{
    uint32_t capacity;
    uint32_t pad4;
    void* data;
    uint8_t pad10[0x18];
    uint32_t size;
    uint32_t pad2c;
};

struct VatsEffectTarget
{
    uint8_t pad0[0x8];
    SmallArray objects;
    uint8_t parts[0x8];
    uint8_t table[0x28];
    uint8_t fixedString[0x8];
    uint8_t savedStates[0x18];
    Element* queries[2];
    uint32_t results[2];
    uint8_t partiallyLit;
};

extern unsigned char BSGraphics_gRenderer[];
void BSFixedString_dtor(void*);
void BSTArrayBase_dtor(void*);
void BSTArray_dtor(void*);
void BSTScatterTableBase_dtor(void*);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
void BSGraphics_Renderer_DestroyOcclusionQuery(void*, void*);

void VatsEffectTarget_dtor(VatsEffectTarget* apThis)
{
    Element** query = apThis->queries;
    __int64 index = 2;
    do
    {
        Element* q = *query;
        if (q != nullptr)
        {
            BSGraphics_Renderer_DestroyOcclusionQuery(BSGraphics_gRenderer, q);
            *query = nullptr;
        }
        ++query;
    } while (--index != 0);

    BSTArray_dtor(&apThis->savedStates[0]);
    BSFixedString_dtor(&apThis->fixedString[0]);
    BSTScatterTableBase_dtor(&apThis->table[0]);

    SmallArray* arr = &apThis->objects;
    uint32_t isLocal = arr->capacity >> 31;

    void** first = &arr->data;
    if (isLocal == 0)
        first = (void**)arr->data;
    if (first != nullptr)
    {
        uint32_t count = arr->size;
        void** p = &arr->data;
        if (isLocal == 0)
            p = (void**)arr->data;
        if (count != 0)
        {
            uint64_t n = count;
            do
            {
                Element* e = (Element*)*p;
                if (e != nullptr)
                {
                    long refs = _InterlockedDecrement(&e->refs);
                    if (refs == 0)
                        e->vf1();
                }
                ++p;
            } while (--n != 0);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(&arr->capacity);
        arr->size = 0;
    }
    BSTArrayBase_dtor(&arr->size);
}
}   // namespace f4m_1401e7e60

// @f4 0x1401e8110
// VatsEffectControl::KillSDM   vatseffectcontrol.cpp:851
namespace f4m_1401e8120 {
struct EntryObject_1401e8120
{
    long refCount;
};

struct RefCounted_1401e8120
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    long refCount;
};

extern "C" {
extern BSTArrayHeapAllocator VatsEffectControl_OcclusionQueryTargets;
extern uint32_t DAT_1458df4f0;
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern RefCounted_1401e8120* DAT_1458df5b8;
extern RefCounted_1401e8120* DAT_1458df5b0;
void VatsEffectTarget_dtor(EntryObject_1401e8120* object);
void MemoryManager_UpdateInitState(uint64_t* allocator, int* lockState);
void MemoryManager_Deallocate(uint64_t* allocator, EntryObject_1401e8120* object, int flags);
void BSTArrayHeapAllocator_Deallocate(void* allocator);
}

void VatsEffectControl_KillSDM()
{
    EntryObject_1401e8120** entries = (EntryObject_1401e8120**)VatsEffectControl_OcclusionQueryTargets.data;
    if (entries != nullptr)
    {
        uint32_t count = DAT_1458df4f0;
        if (count != 0)
        {
            EntryObject_1401e8120** entry = entries;
            uint64_t remaining = count;
            do
            {
                EntryObject_1401e8120* object = *entry;
                if (object != nullptr)
                {
                    long count0 = _InterlockedDecrement(&object->refCount);
                    if (count0 == 0)
                    {
                        VatsEffectTarget_dtor(object);
                        if (DAT_1438cce00 != 2)
                        {
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        }
                        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
                    }
                }
                ++entry;
            } while (--remaining != 0);
        }
        BSTArrayHeapAllocator_Deallocate(&VatsEffectControl_OcclusionQueryTargets);
        DAT_1458df4f0 = 0;
    }

    RefCounted_1401e8120* first = DAT_1458df5b8;
    if (first != nullptr)
    {
        DAT_1458df5b8 = nullptr;
        if (_InterlockedDecrement(&first->refCount) == 0)
        {
            first->unk08();
        }
    }

    RefCounted_1401e8120* second = DAT_1458df5b0;
    if (second != nullptr)
    {
        DAT_1458df5b0 = nullptr;
        if (_InterlockedDecrement(&second->refCount) == 0)
        {
            return second->unk08();
        }
    }
}
}   // namespace f4m_1401e8120

// @f4 0x1401e8210
// VatsEffectControl::Enable   vatseffectcontrol.cpp:300
namespace f4m_1401e8220 {
extern uint8_t VatsEffectControl_bEffectEnabled;
extern uint8_t VatsEffectControl_bDebugModeEnabled;
extern uint8_t VatsEffectControl_bDepthTestMask;
extern uint32_t DAT_1458df4d8;
extern void* ImageSpaceManager_pInstance;
extern float DAT_142c48d60;

void ImageSpaceEffectVatsTarget_SetOverrideColor(float a, float b, float c);
void ImageSpaceEffectVatsTarget_ClearOverrideColor();

void VatsEffectControl_Enable(uint8_t enable, uint8_t mode)
{
    VatsEffectControl_bEffectEnabled = 1;
    VatsEffectControl_bDepthTestMask = mode;

    if (DAT_1458df4d8 > 0) {
        void* p = ImageSpaceManager_pInstance;
        void* q = *(void**)((char*)p + 0x18);
        void* r = *(void**)((char*)q + 0x60);
        *(uint8_t*)((char*)r + 8) = 1;
    }

    if (enable != VatsEffectControl_bDebugModeEnabled) {
        if (enable) {
            float one = DAT_142c48d60;
            ImageSpaceEffectVatsTarget_SetOverrideColor(one, one, one);
        } else {
            ImageSpaceEffectVatsTarget_ClearOverrideColor();
        }
        VatsEffectControl_bDebugModeEnabled = enable;
    }
}
}   // namespace f4m_1401e8220

// @f4 0x1401e8290
// VatsEffectControl::Disable   vatseffectcontrol.cpp:325
namespace f4m_1401e82a0 {
// src: PC_PDB_2019 0x1401e8650
class VatsEffectControl
{
public:
    static void ClearTargets();  // src: PC_PDB_2019 0x1401e8650
    static void Disable(bool abClearTargets);
};

struct Flag_1401e82a0
{
    uint64_t unk00;
    uint8_t enabled;
};

struct Data_1401e82a0
{
    char unk00[0x60];
    Flag_1401e82a0* pFlag;

    Flag_1401e82a0* GetFlag() const
    {
        return pFlag;
    }
};

struct Manager_1401e82a0
{
    char unk00[0x18];
    Data_1401e82a0* pData;
};

extern uint8_t VatsEffectControl_bEffectEnabled;
extern void* ImageSpaceManager_pInstance;

static Flag_1401e82a0* GetFlag_1401e82a0()
{
    Manager_1401e82a0* manager = (*reinterpret_cast<Manager_1401e82a0**>(&ImageSpaceManager_pInstance));
    return manager ? manager->pData->GetFlag() : 0;
}

// src: PC_PDB_2019 0x1401e82a0
void VatsEffectControl::Disable(bool abClearTargets)
{
    if (abClearTargets) {
        ClearTargets();
    }
    VatsEffectControl_bEffectEnabled = 0;
    Flag_1401e82a0* flag = GetFlag_1401e82a0();
    if (flag) {
        flag->enabled = 0;
    }
}
}   // namespace f4m_1401e82a0

// @f4 0x1401e83d0
// VatsEffectControl::AddTarget   vatseffectcontrol.cpp:339
namespace f4m_1401e83e0 {
struct Target {
    long refCount;
    char pad[0x2c];
    int count;
};
struct PtrArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
struct Inner { char pad[8]; char dirty; };
struct Mid { char pad[0x60]; Inner* inner; };
struct Mgr { char pad[0x18]; Mid* mid; };

extern BSSpinLock DAT_1458df5c0;
extern PtrArray VatsEffectControl_Targets;
extern char VatsEffectControl_bEffectEnabled;
extern Mgr* ImageSpaceManager_pInstance;
extern float DAT_1436db8d0;
extern float DAT_1436db8e8;
extern float DAT_1458df584;
extern float DAT_1458df588;
extern uint32_t DAT_1458df4d0;

void VatsEffectControl_AddTarget(Target** target) {
    DAT_1458df5c0.Lock();
    if (*target && (*target)->count) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&VatsEffectControl_Targets.allocator);
        uint32_t idx = VatsEffectControl_Targets.base.AddUninitialized(functor, VatsEffectControl_Targets.allocator.capacity, 8);
        if (idx != 0xFFFFFFFF) {
            Target** slot = (Target**)VatsEffectControl_Targets.allocator.data + idx;
            if (slot) {
                *slot = *target;
                if (*target)
                    _InterlockedIncrement(&(*target)->refCount);
            }
        }
        if (VatsEffectControl_bEffectEnabled)
            ImageSpaceManager_pInstance->mid->inner->dirty = 1;
        DAT_1458df584 = DAT_1436db8d0;
        DAT_1458df588 = DAT_1436db8e8;
    }
    DAT_1458df5c0.Unlock();
}
}   // namespace f4m_1401e83e0

// @f4 0x1401e8590
// VatsEffectControl::RemoveTarget   vatseffectcontrol.cpp:370
namespace f4m_1401e85a0 {
struct SmartPointer_1401e85a0 {
    void* ptr;     
};

extern BSSpinLock DAT_1458df5c0;
extern SmartPointer_1401e85a0* VatsEffectControl_Targets;
extern uint32_t DAT_1458df4d8;

void BSTArray_Remove(void* array, uint32_t index, uint32_t count);

void VatsEffectControl_RemoveTarget(SmartPointer_1401e85a0* value)
{
    DAT_1458df5c0.Lock(0);

    uint32_t size = DAT_1458df4d8;
    uint32_t found = UINT32_MAX;
    for (uint32_t i = 0; i < size && found == UINT32_MAX; ++i)
    {
        if (VatsEffectControl_Targets[i].ptr == value->ptr)
            found = i;
    }

    if (found != UINT32_MAX)
        BSTArray_Remove(&VatsEffectControl_Targets, found, 1);

    DAT_1458df5c0.Unlock();
}
}   // namespace f4m_1401e85a0

// @f4 0x1401e8640
// VatsEffectControl::ClearTargets   vatseffectcontrol.cpp:377
namespace f4m_1401e8650 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};

extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern unsigned char VatsEffectControl_Targets[];
extern unsigned char DAT_1458df4d8[];
extern unsigned char VatsEffectControl_EffectOccluders[];
extern unsigned char DAT_1458df520[];
extern unsigned char DAT_1458df5c0[];
extern unsigned char DAT_1458df5c4[];
void BSSpinLock_Lock(__int64, int);
void VatsEffectTarget_dtor(__int64);
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);
void BSTArrayHeapAllocator_Deallocate(__int64);

void VatsEffectControl_ClearTargets(void)
{
    unsigned int value;
    __int64 count;
    __int64 ptr;
    unsigned int value2;
    __int64 count2;
    __int64 ptr2;
    int value4;
    BSSpinLock_Lock((__int64)DAT_1458df5c0, 0);
    __int64 cursor = *(__int64*)VatsEffectControl_Targets;
    if (cursor != 0) {
        value = *(int*)DAT_1458df4d8;
        if (value != 0) {
            count = value;
            do {
                ptr = *(__int64*)cursor;
                if (ptr != 0) {
                    value4 = _InterlockedDecrement((long*)ptr);
                    if (value4 == 0) {
                        VatsEffectTarget_dtor(ptr);
                        if (*(int*)DAT_1438cce00 != 2) {
                            MemoryManager_UpdateInitState((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
                        }
                        MemoryManager_Deallocate((__int64)DAT_1438cc980, ptr, 0);
                    }
                }
                cursor = cursor + 8;
                count = count - 1;
            } while (count != 0);
        }
        BSTArrayHeapAllocator_Deallocate((__int64)VatsEffectControl_Targets);
        *(int*)DAT_1458df4d8 = 0;
    }
    __int64 cursor2 = *(__int64*)VatsEffectControl_EffectOccluders;
    if (cursor2 != 0) {
        value2 = *(int*)DAT_1458df520;
        if (value2 != 0) {
            count2 = value2;
            do {
                ptr2 = *(__int64*)cursor2;
                if (ptr2 != 0) {
                    if (_InterlockedDecrement((long*)((char*)ptr2 + 8)) == 0) {
                        ((VObject*)ptr2)->Unk_01();
                    }
                }
                cursor2 = cursor2 + 8;
                count2 = count2 - 1;
            } while (count2 != 0);
        }
        BSTArrayHeapAllocator_Deallocate((__int64)VatsEffectControl_EffectOccluders);
        *(int*)DAT_1458df520 = 0;
    }
    unsigned int value3 = *(int*)DAT_1458df5c4;
    if (value3 + -1 == 0) {
        *(int*)DAT_1458df5c0 = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)(__int64)DAT_1458df5c4, (long)0, (long)(int)value3);
        return;
    }
    _InterlockedDecrement((long*)(__int64)DAT_1458df5c4);
}
}   // namespace f4m_1401e8650

// @f4 0x1401e95e0
// VatsEffectControl::RenderDebugMask   vatseffectcontrol.cpp:537
namespace f4m_1401e95f0 {
extern unsigned char BSGraphics_gRenderTargetManager[];
extern unsigned char BSGeometrySegmentFlagData_SegmentBoneDisabledC[];
extern unsigned char BSGraphics_gRenderer[];
extern void* BSShaderManager_St;

struct VatsEffectTarget;
struct NiNodeLite;
struct BSGeometryLite;

struct AccumulatorData
{
    char pad[0x558];
    void* pActiveShadowSceneNode;
    int eRenderMode;
};
extern AccumulatorData* DAT_1458df5b8;
extern VatsEffectTarget** VatsEffectControl_Targets;
extern unsigned DAT_1458df4d8;

struct BSCullingProcess
{
    char pad[0x198];
};

struct BSGeometrySegmentData
{
    char pad[0x2c];
    int segmentCount;
    char pad2[0xd];
    unsigned char flag;
};

struct NiNodeLite
{
    char pad[0x128];
    void** children;
    unsigned short pad2;
    unsigned short childCount;
};

struct NiAVObjectLite
{
    virtual void dtr() {}
    virtual void DeleteThis() {}
    virtual void* GetRTTI() { return nullptr; }
    virtual void* IsNode() { return nullptr; }
    virtual NiNodeLite* IsNode_2() { return nullptr; }
    virtual void* IsSwitchNode() { return nullptr; }
    virtual void* IsFadeNode() { return nullptr; }
    virtual void* IsMultiBoundNode() { return nullptr; }
    virtual BSGeometryLite* IsGeometry() { return nullptr; }
};

struct BSGeometryLite
{
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void v14() {}
    virtual void v15() {}
    virtual void v16() {}
    virtual void v17() {}
    virtual void v18() {}
    virtual void v19() {}
    virtual void v20() {}
    virtual void v21() {}
    virtual void v22() {}
    virtual void v23() {}
    virtual void v24() {}
    virtual void v25() {}
    virtual void v26() {}
    virtual void v27() {}
    virtual void v28() {}
    virtual void v29() {}
    virtual void v30() {}
    virtual void v31() {}
    virtual void v32() {}
    virtual void v33() {}
    virtual void v34() {}
    virtual void v35() {}
    virtual void v36() {}
    virtual void v37() {}
    virtual void v38() {}
    virtual void v39() {}
    virtual void v40() {}
    virtual void v41() {}
    virtual void v42() {}
    virtual void v43() {}
    virtual void v44() {}
    virtual void v45() {}
    virtual void v46() {}
    virtual void v47() {}
    virtual void v48() {}
    virtual void v49() {}
    virtual void v50() {}
    virtual void v51() {}
    virtual void v52() {}
    virtual void v53() {}
    virtual void v54() {}
    virtual void v55() {}
    virtual void v56() {}
    virtual void v57() {}
    virtual void v58() {}
    virtual BSGeometrySegmentData* GetSegmentData() { return nullptr; }
};

struct VatsEffectTarget
{
    unsigned int refCount;
    unsigned int pad0;
    unsigned int allocFlags;
    unsigned int pad1;
    void* objectsData;
    char inlineRest[0x18];
    unsigned int segmentCount;
    unsigned int pad2;
    char parts[8];
};

struct MaxSegmentVisitor
{
    unsigned int* uimaxSegmentCount;
};

struct RenderHighlightedPart
{
    VatsEffectTarget* rtarget;
    void** apCamera;
    BSCullingProcess* culler;
};

void BSCullingProcess_ctor(__int64, int);
void BSCullingProcess_dtor(__int64);
void BSCullingProcess_SetAccumulator(__int64, __int64);
void BSGraphics_Renderer_Flush(__int64);
void BSGraphics_Renderer_SetClearColor(__int64, float, float, float, float);
void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(__int64, int, int, int);
void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(__int64, int, int, int, bool);
void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(__int64);
void BSGraphics_RenderTargetManager_AcquireDepthStencil(__int64, int);
void BSGraphics_RenderTargetManager_ReleaseDepthStencil(__int64, int);
void BSShaderManager_SetRenderMode(int);
int GetMaxSubSegmentCount_f(__int64, int);
void lambda_f4b82b16_op_call(__int64, int, int);
int BSVisit_TraverseScenegraphGeometries_2(void*, MaxSegmentVisitor*);
char op_differs(__int64, __int64);
__int64 BSGeometrySegmentFlagData_GetSegmentBoneName(__int64, int);

void VatsEffectControl_RenderDebugMask(void* apCamera)  // VatsEffectControl::RenderDebugMask  // src: PDB 1.10.155
{
    unsigned int i;
    unsigned int maxSegments;
    BSGraphics_Renderer_SetClearColor((__int64)BSGraphics_gRenderer, 0.0f, 0.0f, 0.0f, 0.0f);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget((__int64)BSGraphics_gRenderTargetManager, 0, 15, 0);
    BSGraphics_RenderTargetManager_AcquireDepthStencil((__int64)BSGraphics_gRenderTargetManager, 4);
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget((__int64)BSGraphics_gRenderTargetManager, 4, 0, 0, false);
    BSGraphics_RenderTargetManager_SetCurrentViewportDefault((__int64)BSGraphics_gRenderTargetManager);
    BSGraphics_Renderer_Flush((__int64)BSGraphics_gRenderer);

    BSCullingProcess culler;
    RenderHighlightedPart lambda;
    MaxSegmentVisitor visitor;
    BSCullingProcess_ctor((__int64)&culler, 0);
    BSCullingProcess_SetAccumulator((__int64)&culler, (__int64)DAT_1458df5b8);
    DAT_1458df5b8->pActiveShadowSceneNode = BSShaderManager_St;
    BSShaderManager_SetRenderMode(0x22);
    i = 0;
    DAT_1458df5b8->eRenderMode = 0x22;

    for (i = 0; i < DAT_1458df4d8; ++i)
    {
        maxSegments = 0;
        unsigned int segIndex = 0;
        VatsEffectTarget* target = VatsEffectControl_Targets[i];
        if (target->segmentCount > 0u)
        {
            do
            {
                void** objects = &target->objectsData;
                if ((target->allocFlags & 0x80000000u) == 0)
                    objects = *(void***)objects;
                NiAVObjectLite* segmentObj = (NiAVObjectLite*)objects[segIndex];

                unsigned int geoMax = 0;
                if (segmentObj)
                {
                    unsigned int visitControl = 0;
                    visitor.uimaxSegmentCount = &geoMax;
                    BSGeometryLite* geometry = segmentObj->IsGeometry();
                    if (geometry)
                    {
                        BSGeometrySegmentData* segData = geometry->GetSegmentData();
                        if (segData)
                        {
                            unsigned int candidate = 1;
                            if (segData->flag == 0)
                                candidate = segData->segmentCount;
                            if (*visitor.uimaxSegmentCount > candidate)
                                candidate = *visitor.uimaxSegmentCount;
                            *visitor.uimaxSegmentCount = candidate;
                        }
                    }
                    else
                    {
                        NiNodeLite* node = segmentObj->IsNode_2();
                        if (node)
                        {
                            unsigned int childCount = node->childCount;
                            unsigned int childIndex = 0;
                            if (childCount != 0)
                            {
                                unsigned __int64 byteOffset = 0;
                                do
                                {
                                    if (visitControl == 1)
                                        break;
                                    unsigned __int64 childrenAddr = (unsigned __int64)node->children;
                                    unsigned __int64 childAddr = childrenAddr + byteOffset;
                                    void* child = *(void**)childAddr;
                                    visitControl = BSVisit_TraverseScenegraphGeometries_2(child, &visitor);
                                    ++childIndex;
                                    byteOffset += 8;
                                } while (childIndex < childCount);
                            }
                        }
                    }
                }
                unsigned int tempMax = geoMax;
                if (maxSegments > tempMax)
                    tempMax = maxSegments;
                ++segIndex;
                maxSegments = tempMax;
            } while (segIndex < target->segmentCount);
        }

        for (unsigned int j = 0; j < maxSegments; ++j)
        {
            __int64 boneName = BSGeometrySegmentFlagData_GetSegmentBoneName((__int64)&target->parts, ((unsigned char)j << 16) | 0xff00);
            if (op_differs((__int64)BSGeometrySegmentFlagData_SegmentBoneDisabledC, boneName))
            {
                lambda.rtarget = target;
                lambda.apCamera = &apCamera;
                lambda.culler = &culler;
                lambda_f4b82b16_op_call((__int64)&lambda, j, 0xff);
                unsigned int maxSub = GetMaxSubSegmentCount_f((__int64)target, j);
                unsigned int k = 0;
                if (maxSub != 0)
                {
                    do
                    {
                        lambda_f4b82b16_op_call((__int64)&lambda, j, k);
                        ++k;
                    } while (k < maxSub);
                }
            }
        }
    }

    BSCullingProcess_SetAccumulator((__int64)&culler, 0);
    BSGraphics_RenderTargetManager_ReleaseDepthStencil((__int64)BSGraphics_gRenderTargetManager, 4);
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget((__int64)BSGraphics_gRenderTargetManager, 1, 3, 0, false);
    BSShaderManager_SetRenderMode(0);
    BSCullingProcess_dtor((__int64)&culler);
}
}   // namespace f4m_1401e95f0

// @f4 0x1401e9960
// VatsEffectControl::SetupVatsFlags   vatseffectcontrol.cpp:388
namespace f4m_1401e9970 {
// src: PC_PDB_2019 0x1401e9970

class NiAVObject;

namespace BSGraphics {
class OcclusionQuery;
}

// The engine's small array: the elements sit in the object itself until the array
// outgrows them, then a heap block is used and its pointer takes their place.
template <class T, uint32_t N>
class BSTSmallArray {
public:
    T* GetData() { return (uiFlags & 0x80000000u) ? aData : pData; }

    T& operator[](uint32_t auiIndex) { return GetData()[auiIndex]; }

    uint32_t GetSize() const { return uiSize; }

private:
    uint32_t uiFlags;       // +0x00  0x80000000: the elements are stored inline
    uint32_t uiCapacity;    // +0x04
    union {
        T aData[N];         // +0x08
        T* pData;
    };
    uint32_t uiSize;        // +0x28
};

// The segment flags of the parts of one effect target.
struct BSGeometrySegmentFlagData {
    uint64_t uiFlags[7];    // +0x00
};

// The segment state saved before the effect replaced it.
class VatsSegmentStateArray {
public:
    void* pData;            // +0x00
    uint32_t uiCapacity;    // +0x08
    uint32_t uiUnknown0C;   // +0x0C
    uint32_t uiSize;        // +0x10
};

// One actor or object the VATS effect is applied to.
class VatsEffectTarget {
public:
    uint32_t uiRefCount;                                  // +0x00
    uint32_t uiUnknown04;                                 // +0x04
    BSTSmallArray<NiAVObject*, 4> Objects;                // +0x08
    BSGeometrySegmentFlagData Parts;                      // +0x38
    VatsSegmentStateArray SavedSegmentStates;             // +0x70
    BSGraphics::OcclusionQuery* OcclusionQueries[2];      // +0x88
    uint32_t QueryResults[2];                             // +0x98
    bool bPartiallyLit;                                   // +0xA0
};

unsigned int VatsEffectControl_EnableVatsSegments(VatsEffectTarget& arTarget, NiAVObject& arObject);
unsigned int VatsEffectControl_RestoreOriginalSegments(VatsEffectTarget& arTarget);
bool BSShaderProperty_SetFlagRecurse(NiAVObject* apObject, uint32_t aeFlag, bool abValue, bool abRecurse, uint32_t aeMask);
void BSShaderUtil_ClearRenderPasses(NiAVObject* apObject);

class VatsEffectControl {
private:
    static unsigned int SetupVatsFlags(VatsEffectTarget& arTarget, bool bVatsEnabled);
};

// Flags the segments of every object of the target for the VATS shader and returns
// the number of segments set up.
unsigned int VatsEffectControl::SetupVatsFlags(VatsEffectTarget& arTarget, bool bVatsEnabled)
{
    unsigned int uiSegments = 0;

    for (uint32_t uiIndex = 0; uiIndex < arTarget.Objects.GetSize(); ++uiIndex) {
        NiAVObject*& spObject = arTarget.Objects[uiIndex];
        if (!spObject)
            continue;

        BSShaderProperty_SetFlagRecurse(spObject, 0x34, bVatsEnabled, false, 0x40);

        BSShaderProperty_SetFlagRecurse(spObject, 0x3B, bVatsEnabled && !arTarget.bPartiallyLit, false, 0x40);

        BSShaderUtil_ClearRenderPasses(spObject);

        if (bVatsEnabled)
            uiSegments += VatsEffectControl_EnableVatsSegments(arTarget, *spObject);
        else
            uiSegments += VatsEffectControl_RestoreOriginalSegments(arTarget);
    }

    return uiSegments;
}
}   // namespace f4m_1401e9970

// @f4 0x1401e9bf0
// VatsEffectControl::RestoreOriginalSegments   vatseffectcontrol.cpp:477
namespace f4m_1401e9c00 {
struct Item_1401e9c00
{
    char pad00[0x28];
    uint32_t count;             // 0x28
    uint32_t amount;            // 0x2c
    uint32_t pad30;
    uint32_t limit;             // 0x34
    char pad38[5];
    bool flag3d;                // 0x3d
};

struct Entry_1401e9c00
{
    Item_1401e9c00* item;       // 0x00
    char extra[0x38];           // 0x08
};

void BSGeometrySegmentFlagData_ApplyTo(void* extra, Item_1401e9c00* item);

struct Owner_1401e9c00
{
    char pad00[0x70];
    Entry_1401e9c00* entries;   // 0x70
    char pad78[8];
    uint32_t size;              // 0x80
    char pad84[0x20 - 4];
    bool update;                // 0xa0

    inline Entry_1401e9c00* begin() { return size == 0 ? 0 : entries; }
    inline Entry_1401e9c00* end() { return size == 0 ? 0 : entries + size; }
    uint32_t VatsEffectControl_RestoreOriginalSegments();
};

uint32_t Owner_1401e9c00::VatsEffectControl_RestoreOriginalSegments()
{
    uint32_t total = 0;
    Entry_1401e9c00* it = begin();
    Entry_1401e9c00* last = end();
    for (; it != last; ++it)
    {
        if (update)
            BSGeometrySegmentFlagData_ApplyTo(it->extra, it->item);
        Item_1401e9c00* item = it->item;
        uint32_t n;
        if (item->flag3d && item->limit > 0)
            n = 1;
        else
            n = item->count;
        total += n;
    }
    return total;
}
}   // namespace f4m_1401e9c00

// @f4 0x1401e9c90
// `anonymous namespace'::RegisterRecurse   vatseffectcontrol.cpp:69
namespace f4m_1401e9ca0 {
namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    unsigned int QLength() const;
    const char* QString() const;
    bool operator==(const BSFixedString& arRhs) const { return pData == arRhs.pData; }

    BSStringPool::Entry* pData;
};

struct NiRTTI;
class NiAVObject;
class NiNode;
class NiSwitchNode;
class BSGeometry;

class NiMatrix3 {
public:
    float entry[3][4];
};

class NiTransform {
public:
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

class NiBound {
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNiNode();
    virtual NiNode* IsNode();
    virtual NiSwitchNode* IsSwitchNode();
    virtual void UnkSlot06();
    virtual void UnkSlot07();
    virtual BSGeometry* IsGeometry();
};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_name;
    void* m_spControllers;
    void* m_spExtra;
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    void* m_spCollisionObject;
    unsigned long long m_uFlags;
    unsigned long long uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

template <class T>
class NiTArray {
public:
    virtual ~NiTArray();
    T* m_pBase;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usTSize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject {
public:
    NiTArray<NiAVObject*> m_kChildren;
};

class NiSwitchNode : public NiNode {
public:
    NiAVObject* GetActiveChild() const;
};

class BSShaderAccumulator {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void RegisterObject(BSGeometry* apGeom);
};

extern const char* DAT_1436db8c0;
extern const NiRTTI BGSDecalNode_ms_RTTI;
extern BSFixedString strLimbNodeName_f;
extern BSShaderAccumulator* DAT_1458df5b8;
extern bool DAT_146721f54;

namespace {
// src: PC_PDB_2019 0x1401e9ca0
void RegisterRecurse(NiAVObject* apObj, bool aAllowEffectShaderHighlight) {
    bool bAllow = aAllowEffectShaderHighlight;
    if (!bAllow && apObj->m_name.QLength() >= 4) {
        const char* pPrefix = DAT_1436db8c0;
        if (strncmp(apObj->m_name.QString(), pPrefix, 4) == 0) {
            bAllow = true;
        }
    }

    NiNode* pNode = apObj->IsNode();
    BSGeometry* pGeom = apObj->IsGeometry();
    NiSwitchNode* pSwitch = apObj->IsSwitchNode();

    if (apObj->m_uFlags & 1) {
        return;
    }

    if (pSwitch) {
        RegisterRecurse(pSwitch->GetActiveChild(), bAllow);
        return;
    }

    if (pNode && pNode->GetRTTI() != &BGSDecalNode_ms_RTTI && !(pNode->m_name == strLimbNodeName_f)) {
        for (unsigned int i = 0; i < pNode->m_kChildren.m_usESize; ++i) {
            NiAVObject* pChild = pNode->m_kChildren.m_pBase[i];
            if (pChild) {
                RegisterRecurse(pChild, bAllow);
            }
        }
        return;
    }

    if (pGeom) {
        bool bPrev = DAT_146721f54;
        DAT_146721f54 = bAllow;
        DAT_1458df5b8->RegisterObject(pGeom);
        DAT_146721f54 = bPrev;
    }
}
}
}   // namespace f4m_1401e9ca0

// @f4 0x1401e9de0
// `anonymous namespace'::AccumulateSceneWithoutSkinnedDecals   vatseffectcontrol.cpp:109
namespace f4m_1401e9df0 {
struct ObjectType;
struct SceneNode;
struct SceneOperation;
struct SceneOperationContext;

struct SceneObject {
    virtual void DeleteThis();
    virtual void Dispose();
    virtual const ObjectType* GetType() const;
    virtual void* AsObject();
    virtual SceneNode* AsNode();
};

struct SceneNode : SceneObject {
    unsigned char nodeState[0x120];
    SceneObject** children;
    uint16_t childCapacity;
    uint16_t childSlots;
};

extern const ObjectType BGSDecalNode_ms_RTTI;
void BSShaderUtil_AccumulateScene(SceneOperation* operation, SceneObject* object,
    SceneOperationContext* context, bool includeChildren);

void AccumulateSceneWithoutSkinnedDecals_f(SceneOperation* operation, SceneObject* object, SceneOperationContext* context)
{
    if (!object)
        return;

    SceneNode* node = object->AsNode();
    if (node)
    {
        const uint32_t childSlots = node->childSlots;
        if (childSlots)
        {
            size_t index = 0;
            size_t remaining = childSlots;
            do
            {
                object = *reinterpret_cast<SceneObject**>(reinterpret_cast<unsigned char*>(node->children) + index);
                if (!object || object->GetType() != &BGSDecalNode_ms_RTTI)
                    BSShaderUtil_AccumulateScene(operation, object, context, false);
                index += sizeof(SceneObject*);
            } while (--remaining);
        }
    }
    else
    {
        BSShaderUtil_AccumulateScene(operation, object, context, false);
    }
}
}   // namespace f4m_1401e9df0

// @f4 0x1401e9ec0
// `anonymous namespace'::AccumulateVatsTarget   vatseffectcontrol.cpp:134
namespace f4m_1401e9ed0 {
// src: PC_PDB_2019 0x1401e9ed0 (`anonymous namespace'::AccumulateVatsTarget, Shared/misc/VatsEffectControl.cpp)

class NiNode;
class BSCullingProcess;

class NiAVObject
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual NiNode* IsNode();

    bool GetAppCulled() const { return (uiFlags >> 14) & 1; }

    char unk008[0x108 - 0x8];
    unsigned __int64 uiFlags;  // 108
};

class NiCamera : public NiAVObject
{
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    unsigned int uiCapacity : 31;  // 00
    unsigned int bLocal : 1;
    union
    {
        void* pHeap;
        char Local[N];
    };  // 08
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>
{
public:
    T& operator[](unsigned int auiIndex) { return ((T*)this->GetBuffer())[auiIndex]; }

    unsigned int uiSize;  // 28
};

class VatsEffectTarget
{
public:
    unsigned int uiRefCount;                         // 00
    BSTSmallArray<NiPointer<NiAVObject>, 4> Objects;  // 08
};

// Reasoned names: the object behind DAT_1458df5b8 brackets a camera pass (slots 40/41).
class BSShaderAccumulatorRegistry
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
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void BeginCamera(NiCamera* apCamera);
    virtual void EndCamera();
};

extern int BSShaderManager_usRenderMode;
extern BSShaderAccumulatorRegistry* DAT_1458df5b8;
extern bool DAT_146721f54;

void RegisterRecurse_f(NiNode* apNode, bool abFlag);
void AccumulateSceneWithoutSkinnedDecals_f(NiCamera* apCamera, NiAVObject* apObject, BSCullingProcess& arCuller);

namespace
{
    void AccumulateVatsTarget(NiCamera* apCamera, VatsEffectTarget& arTarget, BSCullingProcess& arCuller)
    {
        for (unsigned int i = 0; i < arTarget.Objects.uiSize; ++i) {
            NiAVObject* pObject = arTarget.Objects[i];
            NiNode* pNode;
            if (pObject->GetAppCulled() && (pNode = pObject->IsNode()) != 0 && (BSShaderManager_usRenderMode == 0x21 || BSShaderManager_usRenderMode == 0x23)) {
                DAT_1458df5b8->BeginCamera(apCamera);
                RegisterRecurse_f(pNode, DAT_146721f54);
                DAT_1458df5b8->EndCamera();
            } else {
                AccumulateSceneWithoutSkinnedDecals_f(apCamera, arTarget.Objects[i], arCuller);
            }
        }
    }
}
}   // namespace f4m_1401e9ed0

// @f4 0x1401ea060
// `anonymous namespace'::GetMaxSubSegmentCount   vatseffectcontrol.cpp:177
namespace f4m_1401ea070 {
struct ResultHolder_1401ea070
{
    uint32_t value;
};

class Object_1401ebbe0;
int BSVisit_TraverseScenegraphGeometries_3(Object_1401ebbe0* object, void* visitor);

uint32_t GetMaxSubSegmentCount_2(void* owner, uint32_t arg)
{
    struct Request_1401ea070
    {
        void* unk00;
        uint32_t* unk08;
    };

    uint32_t result = 0;
    if (owner)
    {
        Request_1401ea070 request;
        request.unk00 = &arg;
        request.unk08 = &result;
        BSVisit_TraverseScenegraphGeometries_3((Object_1401ebbe0*)owner, &request);
        return result;
    }
    return 0;
}
}   // namespace f4m_1401ea070

// @f4 0x1401ea0d0
// <lambda_9371c7c00b2d54eb3051943608c1be72>::operator()   vatseffectcontrol.cpp:182
namespace f4m_1401ea0e0 {
struct ShapeKeyTable
{
    void* vtable;
    void* shape;
    const void* keyRemap;
    const void* entries;
    const void* materialData;
    uint32_t materialCount;
    uint32_t keyCount;
    uint32_t entryCapacity;
    uint32_t keyMask;
    uint32_t defaultKey;
    uint8_t bitsPerKey;
    bool singleKey;
};

struct Shape;
struct ShapeVtable
{
    void (*baseMethods[59])();
    const ShapeKeyTable* (*getShapeKeyTable)(const Shape* shape);
};

struct Shape
{
    const ShapeVtable* vtable;
};

struct ShapeKeyVisitor
{
    const uint32_t* keyIndex;
    uint32_t* largestEntry;
};

uint32_t BSGeometrySegmentData_GetSubSegmentCount(const ShapeKeyTable* table, uint32_t index);

uint32_t lambda_9371c7c0_op_call(const ShapeKeyVisitor* visitor, const Shape* shape)
{
    if (shape)
    {
        const ShapeKeyTable* table = shape->vtable->getShapeKeyTable(shape);
        if (table)
        {
            const uint32_t keyCount = table->singleKey ? 1 : table->keyCount;
            const uint32_t index = *visitor->keyIndex;
            if (index < keyCount)
            {
                const uint32_t entry = BSGeometrySegmentData_GetSubSegmentCount(table, index);
                uint32_t* largest = visitor->largestEntry;
                *largest = *largest > entry ? *largest : entry;
            }
        }
    }
    return 0;
}
}   // namespace f4m_1401ea0e0

// @f4 0x1401ea130
// `anonymous namespace'::GetMaxSegmentCount   vatseffectcontrol.cpp:201
namespace f4m_1401ea140 {
struct ItemCollection_1401ea140
{
    void* unk00;                      
    uint32_t flags;                   
    uint32_t unk0c;                   
    void* items;                      
    uint64_t unk18;                   
    uint64_t unk20;                   
    uint64_t unk28;                   
    uint32_t count;                   
    uint32_t unk34;                   
};

void BSVisit_TraverseScenegraphGeometries_2(void* element, uint32_t** valueSlot);

uint32_t GetMaxSegmentCount_2(ItemCollection_1401ea140* collection)
{
    uint32_t maximum = 0;
    uint32_t index = 0;

    if (collection->count > maximum)
    {
        do
        {
            void** array = (collection->flags & 0x80000000u)
                ? &collection->items
                : static_cast<void**>(collection->items);
            void* element = array[index];

            uint32_t value = 0;
            if (element != 0)
            {
                uint32_t* valueSlot = &value;
                BSVisit_TraverseScenegraphGeometries_2(element, &valueSlot);
            }

            uint32_t candidate = value;
            if (maximum > candidate)
                candidate = maximum;
            ++index;
            maximum = candidate;
        } while (index < collection->count);
    }

    return maximum;
}
}   // namespace f4m_1401ea140

// @f4 0x1401ea1c0
// `anonymous namespace'::GetMaxSubSegmentCount   vatseffectcontrol.cpp:215
namespace f4m_1401ea1d0 {
class BSGeometrySegmentData {
public:
    uint8_t unk000[0x2c];
    uint32_t uiSegmentCount;
    uint8_t unk030[0x3d - 0x30];
    bool bHasSharedSegments;
    uint32_t GetSubSegmentCount(uint32_t auiSegment) const;
};

class BSGeometry;
class NiNode;

class NiAVObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual NiNode* AsNode();
    virtual void SlotB0();
    virtual void SlotB1();
    virtual void SlotB2();
    virtual BSGeometry* AsGeometry();
    virtual ~NiAVObject();
};

class BSGeometry : public NiAVObject {
public:
    virtual void GeomSlot0();
    virtual void GeomSlot1();
    virtual void GeomSlot2();
    virtual void GeomSlot3();
    virtual void GeomSlot4();
    virtual void GeomSlot5();
    virtual void GeomSlot6();
    virtual void GeomSlot7();
    virtual void GeomSlot8();
    virtual void GeomSlot9();
    virtual void GeomSlot10();
    virtual void GeomSlot11();
    virtual void GeomSlot12();
    virtual void GeomSlot13();
    virtual void GeomSlot14();
    virtual void GeomSlot15();
    virtual void GeomSlot16();
    virtual void GeomSlot17();
    virtual void GeomSlot18();
    virtual void GeomSlot19();
    virtual void GeomSlot20();
    virtual void GeomSlot21();
    virtual void GeomSlot22();
    virtual void GeomSlot23();
    virtual void GeomSlot24();
    virtual void GeomSlot25();
    virtual void GeomSlot26();
    virtual void GeomSlot27();
    virtual void GeomSlot28();
    virtual void GeomSlot29();
    virtual void GeomSlot30();
    virtual void GeomSlot31();
    virtual void GeomSlot32();
    virtual void GeomSlot33();
    virtual void GeomSlot34();
    virtual void GeomSlot35();
    virtual void GeomSlot36();
    virtual void GeomSlot37();
    virtual void GeomSlot38();
    virtual void GeomSlot39();
    virtual void GeomSlot40();
    virtual void GeomSlot41();
    virtual void GeomSlot42();
    virtual void GeomSlot43();
    virtual void GeomSlot44();
    virtual void GeomSlot45();
    virtual void GeomSlot46();
    virtual void GeomSlot47();
    virtual void GeomSlot48();
    virtual BSGeometrySegmentData* GetSegmentData();
};

class NiNode : public NiAVObject {
public:
    uint8_t unk008[0x128 - 0x8];
    NiAVObject** ppChildren;
    uint8_t unk130[2];
    uint16_t usChildCount;
    NiAVObject* GetAt(unsigned int auiIndex) const { return ppChildren[auiIndex]; }
};

struct VatsEffectTarget {
    uint8_t unk000[8];
    uint32_t uiObjectCapacity;
    uint32_t pad;
    union { NiAVObject** ppHeap; NiAVObject* local[4]; } Objects;
    uint32_t uiObjectCount;
};

enum VisitControl { kContinue = 0, kStop = 1 };

struct SubSegmentCounter {
    const uint32_t* pSegment;
    uint32_t* pMax;
    VisitControl operator()(BSGeometry* apGeometry) const
    {
        BSGeometrySegmentData* pData = apGeometry->GetSegmentData();
        if (pData) {
            unsigned int uiCount = 1;
            if (!pData->bHasSharedSegments)
                uiCount = pData->uiSegmentCount;
            if (*pSegment < uiCount) {
                unsigned int uiSub = pData->GetSubSegmentCount(*pSegment);
                *pMax = (*pMax > uiSub) ? *pMax : uiSub;
            }
        }
        return kContinue;
    }
};
VisitControl BSVisit_TraverseScenegraphGeometries_3(NiAVObject* apObject, SubSegmentCounter& arFunc);

namespace {

// src: PC_PDB_2019 0x1401ea1d0
unsigned int GetMaxSubSegmentCount(VatsEffectTarget& arTarget, unsigned int auiSegmentIndex)
{
    unsigned int uiMax = 0;
    for (unsigned int i = 0; i < arTarget.uiObjectCount; ++i) {
        NiAVObject** ppObjects = reinterpret_cast<NiAVObject**>(&arTarget.Objects);
        if (!(arTarget.uiObjectCapacity & 0x80000000u))
            ppObjects = arTarget.Objects.ppHeap;
        NiAVObject* pObject = ppObjects[i];
        unsigned int uiSegment = auiSegmentIndex;
        unsigned int uiLocalMax = 0;
        if (pObject) {
            SubSegmentCounter counter = { &uiSegment, &uiLocalMax };
            VisitControl bDone = kContinue;
            if (BSGeometry* pGeometry = pObject->AsGeometry()) {
                bDone = counter(pGeometry);
            } else if (NiNode* pNode = pObject->AsNode()) {
                const unsigned int uiChildren = pNode->usChildCount;
                for (unsigned int j = 0; j < uiChildren && bDone != kStop; ++j)
                    bDone = BSVisit_TraverseScenegraphGeometries_3(pNode->GetAt(j), counter);
            }
        }
        uiMax = (uiMax > uiLocalMax) ? uiMax : uiLocalMax;
    }
    return uiMax;
}

}
}   // namespace f4m_1401ea1d0

// @f4 0x1401ea620
// <lambda_b31e79099d34810126f08f0c8cc67f19>::operator()   vatseffectcontrol.cpp:481
namespace f4m_1401ea630 {
extern void BSGeometrySegmentFlagData_ApplyTo(uint64_t, uint64_t);

uint64_t lambda_b31e7909_op_call(int64_t *argument1,int64_t *argument2)
{
  int64_t value1;
  int value2;

  if (*(char *)(*argument1 + 0xa0) != '\0') {
    BSGeometrySegmentFlagData_ApplyTo((uint64_t)(argument2 + 1), (uint64_t)(*argument2));
  }
  value1 = *argument2;
  if ((*(char *)(value1 + 0x3d) != '\0') && (*(uint32_t *)(value1 + 0x34) > 0)) {
    value2 = 1;
  }
  else {
    value2 = *(int *)(value1 + 0x28);
  }
  *(int *)argument1[1] = *(int *)argument1[1] + value2;
  return 1;
}
}   // namespace f4m_1401ea630

// @f4 0x1401eaa60
// <lambda_0194d087f5da2f5649dfee8077d6979d>::operator()   vatseffectcontrol.cpp:606
namespace f4m_1401eaa70 {
struct ResourceHandleManager;
struct Resource;

struct ResourcePair
{
    Resource** Resources()
    {
        return reinterpret_cast<Resource**>(reinterpret_cast<uint8_t*>(this) + 0x88);
    }

    uint32_t* Handles()
    {
        return reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + 0x98);
    }
};

extern ResourceHandleManager BSGraphics_gRenderer;

uint32_t BSGraphics_Renderer_GetOcclusionQueryResults(ResourceHandleManager* manager, Resource* resource,
    bool retain, bool deferred);
void BSGraphics_Renderer_DestroyOcclusionQuery(ResourceHandleManager* manager, Resource* resource);

uint32_t lambda_0194d087_op_call(void*, ResourcePair* const* pair)
{
    Resource** resource = (*pair)->Resources();
    uint32_t* handle = (*pair)->Handles();

    for (size_t remaining = 2; remaining != 0; ++handle, ++resource, --remaining)
    {
        if (*resource)
            *handle = BSGraphics_Renderer_GetOcclusionQueryResults(&BSGraphics_gRenderer, *resource, false, false);

        if (*handle < UINT32_MAX)
        {
            BSGraphics_Renderer_DestroyOcclusionQuery(&BSGraphics_gRenderer, *resource);
            *resource = 0;
        }
    }
    return 1;
}
}   // namespace f4m_1401eaa70

// @f4 0x1401eac10
// <lambda_ea9a6ab57ba487fd7a3d1f5e3399c5f6>::operator()   vatseffectcontrol.cpp:777
namespace f4m_1401eac20 {
class BSGeometry {
public:
    uint32_t UpdateShaderProperty();
};

void BSShaderProperty_SetFlagRecurse(BSGeometry* geometry, uint32_t property, void* a, void* b, uint32_t flags);

struct GeometryList {
    __forceinline BSGeometry** GetData() {
        return (capacityAndFlags & 0x80000000) ? reinterpret_cast<BSGeometry**>(&storage) : static_cast<BSGeometry**>(storage);
    }

    uint64_t unk00;
    uint32_t capacityAndFlags;
    uint32_t unk0c;
    void* storage;
    uint8_t unk18[0x18];
    uint32_t count;
};

struct Scene;
void VatsEffectControl_RestoreOriginalSegments(GeometryList* list);
void AccumulateSceneWithoutSkinnedDecals_f(Scene* scene, BSGeometry* geometry, void* context);

struct GeometryUpdater {
    uint32_t lambda_ea9a6ab5_op_call(GeometryList** lists);

    Scene** scene;
    void* context;
};

// Refreshes every geometry's shader flags, then re-registers them.
uint32_t GeometryUpdater::lambda_ea9a6ab5_op_call(GeometryList** lists) {
    GeometryList* list = *lists;
    for (uint32_t i = 0; i < list->count; ++i) {
        BSGeometry*& geometry = list->GetData()[i];
        if (geometry) {
            BSShaderProperty_SetFlagRecurse(geometry, 0x34, 0, 0, 0x40);
            BSShaderProperty_SetFlagRecurse(geometry, 0x3b, 0, 0, 0x40);
            geometry->UpdateShaderProperty();
            VatsEffectControl_RestoreOriginalSegments(list);
        }
    }
    for (uint32_t i = 0; i < (*lists)->count; ++i) {
        AccumulateSceneWithoutSkinnedDecals_f(*scene, (*lists)->GetData()[i], context);
    }
    return 1;
}
}   // namespace f4m_1401eac20

// @f4 0x1401ead30
// <lambda_e2eb1bd25c26479949dbdfb52d4a9bf7>::operator()   vatseffectcontrol.cpp:799
namespace f4m_1401ead40 {
// The geometry object whose shader properties are updated.
struct Geometry
{
    void* vtable;             // 0x00
};

// The container of geometry pointers.
struct Container
{
    unsigned char pad08[8];
    uint32_t flags;           // 0x08
    unsigned char pad0c[4];
    void** data;              // 0x10
    unsigned char pad18[0x18];
    uint32_t count;           // 0x30
    unsigned char pad34[0x6c];
    uint8_t fieldA0;          // 0xa0
};

// The first argument holds two pointers.
struct Args
{
    void** first;             // 0x00
    void* second;             // 0x08
};

extern "C" void BSShaderProperty_SetFlagRecurse(void* geometry, uint32_t id, bool first,
                              bool second, uint32_t value);
extern "C" uint32_t BSShaderUtil_ClearRenderPasses(void* geometry);
extern "C" void VatsEffectControl_EnableVatsSegments(Container* container, void* geometry);
extern "C" void AccumulateVatsTarget_f(void* first, void* second, void* third);

// Updates the shader properties of every geometry in the container.
extern "C" int32_t lambda_e2eb1bd2_op_call(Args* args, Container** containerPointer)
{
    Container* container = *containerPointer;
    for (uint32_t i = 0; i < container->count; ++i)
    {
        void** data = (container->flags & 0x80000000u)
            ? (void**)((char*)container + 0x10)
            : container->data;
        Geometry*& geometry = *(Geometry**)&data[i];
        if (geometry != 0)
        {
            BSShaderProperty_SetFlagRecurse(geometry, 0x34, true, false, 0x40);
            BSShaderProperty_SetFlagRecurse(geometry, 0x3b, container->fieldA0 == 0, false, 0x40);
            BSShaderUtil_ClearRenderPasses(geometry);
            VatsEffectControl_EnableVatsSegments(container, geometry);
        }
    }

    AccumulateVatsTarget_f(*args->first, *containerPointer, args->second);
    return 1;
}
}   // namespace f4m_1401ead40

// @f4 0x1401eae10
// <lambda_eeee9c5c2ed98b2b840b69cf3fa4fed1>::operator()   vatseffectcontrol.cpp:807
namespace f4m_1401eae20 {
struct SceneObject;

struct SceneObjectArray
{
    void* allocator;
    uint32_t capacityFlags;
    union
    {
        SceneObject** heapEntries;
        SceneObject* inlineEntries[4];
    };
    uint32_t count;

    SceneObject*& At(uint32_t index)
    {
        SceneObject** entries = inlineEntries;
        if (!(capacityFlags & 0x80000000u))
        {
            entries = heapEntries;
        }
        return entries[index];
    }
};

void BSShaderProperty_SetFlagRecurse(SceneObject* object, uint32_t feature, bool enabled,
                   bool recursive, uint32_t scope);
void BSShaderUtil_ClearRenderPasses(SceneObject* object);
void VatsEffectControl_RestoreOriginalSegments(SceneObjectArray* objects);

uint32_t lambda_eeee9c5c_op_call(void* visitor, SceneObjectArray* const& source)
{
    SceneObjectArray* objects = source;
    for (uint32_t index = 0; index < objects->count; ++index)
    {
        SceneObject*& object = objects->At(index);
        if (object)
        {
            BSShaderProperty_SetFlagRecurse(object, 0x34, false, false, 0x40);
            BSShaderProperty_SetFlagRecurse(object, 0x3b, false, false, 0x40);
            BSShaderUtil_ClearRenderPasses(object);
            VatsEffectControl_RestoreOriginalSegments(objects);
        }
    }
    return 1;
}
}   // namespace f4m_1401eae20

// @f4 0x1401eb4a0
// BSTArray<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_0194d087f5da2f5649dfee8077d6979d> >   bstarray.h:700
namespace f4m_1401eb4b0 {
// src: PC_PDB_2019
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (0x141d11c50, 0x141d11cd0)
namespace BSGraphics
{
    class OcclusionQuery;

    class Renderer
    {
    public:
        uint32_t GetOcclusionQueryResults(OcclusionQuery* apQuery, bool abWait, bool abFlush);
        void DestroyOcclusionQuery(OcclusionQuery* apQuery);
    };
}

// src: reasoned from BSGraphics::Renderer singleton usage
extern BSGraphics::Renderer BSGraphics_gRenderer;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// src: PC_PDB_2019 (VatsEffectTarget occlusion query fields at +0x88 / +0x98)
class VatsEffectTarget
{
public:
    uint8_t uiLeadingFields[0x88];
    BSGraphics::OcclusionQuery* pOcclusionQueries[2];
    uint32_t uiOcclusionQueryResults[2];
};

typedef BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> VatsEffectTargetPtr;

// src: PC_PDB_2019 (lambda functor in VATS occlusion query polling)
struct lambda_0194d087f5da2f5649dfee8077d6979d
{
};

// src: PC_PDB_2019 (BSTArrayIterator)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin()
    {
        T* p = 0;
        if (size != 0)
            p = static_cast<T*>(this->data);
        return iterator(p);
    }

    iterator end()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size);
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

// src: PC_PDB_2019 0x1401eb4b0
template <>
template <>
BSContainer::ForEachResult
BSTArray<VatsEffectTargetPtr, BSTArrayHeapAllocator>::ForEach<lambda_0194d087f5da2f5649dfee8077d6979d>(
    const lambda_0194d087f5da2f5649dfee8077d6979d& functor)
{
    (void)functor;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        VatsEffectTarget* pTarget = (*it).pPtr;
        for (int i = 0; i < 2; ++i)
        {
            if (pTarget->pOcclusionQueries[i])
            {
                pTarget->uiOcclusionQueryResults[i] =
                    BSGraphics_gRenderer.GetOcclusionQueryResults(pTarget->pOcclusionQueries[i], false, false);
            }
            if (pTarget->uiOcclusionQueryResults[i] < 0xFFFFFFFFu)
            {
                BSGraphics_gRenderer.DestroyOcclusionQuery(pTarget->pOcclusionQueries[i]);
                pTarget->pOcclusionQueries[i] = 0;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1401eb4b0

// @f4 0x1401eb5e0
// BSTArray<VatsEffectTarget::GeometrySegmentState,BSTArrayHeapAllocator>::ForEach<<lambda_b31e79099d34810126f08f0c8cc67f19> >   bstarray.h:700
namespace f4m_1401eb5f0 {
// src: reasoned name unknown; kept as the placeholder.

class BSGeometrySegmentData {
public:
    uint8_t unk00[0x28];
    uint32_t uiTriangles;
    uint8_t unk2c[0x34 - 0x2c];
    uint32_t uiSubSegments;
    uint8_t unk38[0x3d - 0x38];
    bool bSingle;
};

class BSGeometrySegmentFlagData {
public:
    void ApplyTo(BSGeometrySegmentData& arData) const;
    uint8_t unk00[0x38];
};

// The state of one geometry segment.
struct SegmentState1401eb5f0 {
    BSGeometrySegmentData* pData;
    BSGeometrySegmentFlagData Flags;
};

struct Target1401eb5f0 {
    uint8_t unk00[0xa0];
    bool bApplyFlags;
};

// Applies the segment flags when asked and counts the triangles (a single-segment entry counts once).
struct CountSegments1401eb5f0 {
    Target1401eb5f0* pTarget;
    uint32_t* puiCount;

    void operator()(SegmentState1401eb5f0& arState) const
    {
        if (pTarget->bApplyFlags)
            arState.Flags.ApplyTo(*arState.pData);
        BSGeometrySegmentData* pData = arState.pData;
        *puiCount += (pData->bSingle && pData->uiSubSegments > 0) ? 1 : pData->uiTriangles;
    }
};

struct SegmentArray1401eb5f0 {
    SegmentState1401eb5f0* pData;
    uint32_t uiCapacity;
    uint32_t uiPad;
    uint32_t uiSize;

    SegmentState1401eb5f0* begin() { return uiSize == 0 ? 0 : pData; }
    SegmentState1401eb5f0* end() { return uiSize == 0 ? 0 : pData + uiSize; }

    uint32_t BSTArray_ForEach_2(const CountSegments1401eb5f0& arFunctor);
};

// Calls the functor on every element; always continues.
uint32_t SegmentArray1401eb5f0::BSTArray_ForEach_2(const CountSegments1401eb5f0& arFunctor)
{
    for (SegmentState1401eb5f0& rState : *this)
        arFunctor(rState);
    return 1;
}
}   // namespace f4m_1401eb5f0

// @f4 0x1401eb670
// BSTArray<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_e2eb1bd25c26479949dbdfb52d4a9bf7> >   bstarray.h:700
namespace f4m_1401eb680 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_e2eb1bd2_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_3(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_e2eb1bd2_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1401eb680

// @f4 0x1401eb6e0
// BSTArray<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_ea9a6ab57ba487fd7a3d1f5e3399c5f6> >   bstarray.h:700
namespace f4m_1401eb6f0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_ea9a6ab5_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_4(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_ea9a6ab5_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1401eb6f0

// @f4 0x1401eb750
// BSTArray<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_eeee9c5c2ed98b2b840b69cf3fa4fed1> >   bstarray.h:700
namespace f4m_1401eb760 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_eeee9c5c_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_5(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_eeee9c5c_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1401eb760

// @f4 0x1401eba40
// BSVisit::TraverseScenegraphGeometries<<lambda_9371c7c00b2d54eb3051943608c1be72> >   bsnodevisitation.h:165
namespace f4m_1401ebb20 {
struct Node_1401ebb20;
struct Leaf_1401ebb20;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1401ebb20 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1401ebb20* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1401ebb20* AsLeaf();
};

struct Node_1401ebb20 {
    uint8_t unk00[0x128];
    Object_1401ebb20** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_ae99e279_op_call(void* visitor, Leaf_1401ebb20* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries(Object_1401ebb20* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1401ebb20* leaf = object->AsLeaf()) {
            result = lambda_ae99e279_op_call(visitor, leaf);
        } else if (Node_1401ebb20* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1401ebb20* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401ebb20

// @f4 0x1401ed2f0
// VatsEffectTarget::HighlightPart   vatseffectcontrol.h:63
namespace f4m_1401ed300 {
struct Object;

struct Member38_Object
{
	char data[0x68];
};

struct Object
{
	char pad00[0x38];
	Member38_Object k38;
	unsigned char ua0;
};

extern char BSGeometrySegmentFlagData_SegmentBoneDisabledC[];
extern char BSGeometrySegmentFlagData_SegmentBoneDefaultC[];
void BSGeometrySegmentFlagData_SetAllSegmentBoneNames(void*, void*);
unsigned __int64 BSGeometrySegmentFlagData_SetSegmentBoneName(void*, unsigned int, void*);

void VatsEffectTarget_HighlightPart(Object* apThis, unsigned int auiArg1, unsigned int auiArg2)
{
	if (!apThis->ua0)
	{
	BSGeometrySegmentFlagData_SetAllSegmentBoneNames(&apThis->k38, BSGeometrySegmentFlagData_SegmentBoneDisabledC);
	}
	unsigned __int64 r1 = BSGeometrySegmentFlagData_SetSegmentBoneName(&apThis->k38, (((unsigned char)((unsigned int)auiArg1) << 8) | (unsigned char)((unsigned int)auiArg2)) << 8, BSGeometrySegmentFlagData_SegmentBoneDefaultC);
	unsigned __int64 v0 = r1;
	apThis->ua0 = 1;
}
}   // namespace f4m_1401ed300

// @f4 0x1401ed650
// BSTArray<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1401ed660 {
class MemoryManager {
public:
    static MemoryManager* GetSingleton();
    void Deallocate(void* a_mem, bool a_alignment);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* a_mgr, uint32_t* a_state);

inline MemoryManager* MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

class VatsEffectTarget;
void VatsEffectTarget_dtor(VatsEffectTarget* a_target);

class VatsEffectTarget {
public:
    long refCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* a_ptr) {
        if (_InterlockedDecrement(&a_ptr->refCount) == 0) {
            VatsEffectTarget_dtor(a_ptr);
            MemoryManager::GetSingleton()->Deallocate(a_ptr, false);
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        if (ptr) {
            RefManager<T>::Release(ptr);
        }
    }

    T* ptr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void BSTArray_DestructItems(uint32_t a_index, uint32_t a_count);
    void RemoveRange(uint32_t a_index, uint32_t a_count);
};

// src: reasoned
template <class T, class Allocator>
void BSTArray<T, Allocator>::RemoveRange(uint32_t a_index, uint32_t a_count) {
    if (a_count == size) {
        if (data) {
            uint32_t count = size;
            T* it = static_cast<T*>(data);
            for (uint32_t i = 0; i < count; ++i) {
                it[i].~T();
            }
            size = 0;
        }
    } else {
        BSTArray_DestructItems(a_index, a_count);
        MoveItems(data, a_index, a_index + a_count, size - a_index - a_count, sizeof(T));
        size -= a_count;
    }
}

template void BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveRange(uint32_t, uint32_t);
}   // namespace f4m_1401ed660

// @f4 0x1401ed730
// BSTArray<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1401ed740 {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item_140fdee10
{
    uint64_t ptr;
};

class Iterator_140fdee10
{
public:
    Iterator_140fdee10() : pItem(0) {}
    Iterator_140fdee10(Item_140fdee10* apItem) : pItem(apItem) {}
    Iterator_140fdee10(const Iterator_140fdee10& arOther) : pItem(arOther.pItem) {}

    Item_140fdee10* pItem;
};

class Array_140fdee10
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator_140fdee10 aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator_140fdee10 At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator_140fdee10();
        return Iterator_140fdee10(pData + auiIndex);
    }

    void BSTArray_Remove(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator_140fdee10 BSTArray_RemoveAt(Iterator_140fdee10 aWhere);

    Item_140fdee10* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator_140fdee10 Array_140fdee10::BSTArray_RemoveAt(Iterator_140fdee10 aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_Remove(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace f4m_1401ed740

// @f4 0x1429b8c00
// `dynamic initializer for 'VatsEffectControl::EffectOccluders''   vatseffectcontrol.cpp:32
namespace f4m_1429b8c10 {
extern unsigned char VatsEffectControl_EffectOccluders[];
extern unsigned char DAT_1458df520[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_EffectOccluders();

void init_EffectOccluders()
{
    BSTArrayHeapAllocator_ctor(VatsEffectControl_EffectOccluders);
    BSTArrayBase_ctor(DAT_1458df520);
    atexit_f(destroy_EffectOccluders);
}
}   // namespace f4m_1429b8c10

// @f4 0x1429b8c30
// `dynamic initializer for 'VatsEffectControl::OcclusionQueryTargets''   vatseffectcontrol.cpp:30
namespace f4m_1429b8c40 {
extern unsigned char VatsEffectControl_OcclusionQueryTargets[];
extern unsigned char DAT_1458df4f0[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_OcclusionQueryTargets();

void init_OcclusionQueryTargets()
{
    BSTArrayHeapAllocator_ctor(VatsEffectControl_OcclusionQueryTargets);
    BSTArrayBase_ctor(DAT_1458df4f0);
    atexit_f(destroy_OcclusionQueryTargets);
}
}   // namespace f4m_1429b8c40

// @f4 0x1429b8c60
// `dynamic initializer for 'VatsEffectControl::RenderedOcclusionTargets''   vatseffectcontrol.cpp:31
namespace f4m_1429b8c70 {
extern unsigned char VatsEffectControl_RenderedOcclusionTargets[];
extern unsigned char DAT_1458df508[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_RenderedOcclusionTargets();

void init_RenderedOcclusionTargets()
{
    BSTArrayHeapAllocator_ctor(VatsEffectControl_RenderedOcclusionTargets);
    BSTArrayBase_ctor(DAT_1458df508);
    atexit_f(destroy_RenderedOcclusionTargets);
}
}   // namespace f4m_1429b8c70

// @f4 0x1429b8c90
// `dynamic initializer for 'VatsEffectControl::ScreenEffects''   vatseffectcontrol.cpp:39
namespace f4m_1429b8ca0 {
extern uint8_t VatsEffectControl_ScreenEffects;
void* OldScreenEffectControl_ctor(void*);

void* init_ScreenEffects(void) {
    return OldScreenEffectControl_ctor(&VatsEffectControl_ScreenEffects);
}
}   // namespace f4m_1429b8ca0

// @f4 0x1429b8ca0
// `dynamic initializer for 'VatsEffectControl::Targets''   vatseffectcontrol.cpp:29
namespace f4m_1429b8cb0 {
extern unsigned char VatsEffectControl_Targets[];
extern unsigned char DAT_1458df4d8[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_Targets();

void init_Targets()
{
    BSTArrayHeapAllocator_ctor(VatsEffectControl_Targets);
    BSTArrayBase_ctor(DAT_1458df4d8);
    atexit_f(destroy_Targets);
}
}   // namespace f4m_1429b8cb0

// @f4 0x1429b8cd0
// `anonymous namespace'::`dynamic initializer for 'TargetArrayLock''   vatseffectcontrol.cpp:62
namespace f4m_1429b8ce0 {
extern int DAT_1458df5c4;

void init_TargetArrayLock()
{
    DAT_1458df5c4 = 0;
}
}   // namespace f4m_1429b8ce0

// @f4 0x1429b9290
// `anonymous namespace'::`dynamic initializer for 'spAccumulator''   vatseffectcontrol.cpp:61
namespace f4m_1429b92a0 {
extern uint8_t destroy_spAccumulator;
void* atexit_f(void*);

void* init_spAccumulator(void) {
    return atexit_f(&destroy_spAccumulator);
}
}   // namespace f4m_1429b92a0

// @f4 0x1429b92a0
// `anonymous namespace'::`dynamic initializer for 'spCustomCamera''   vatseffectcontrol.cpp:60
namespace f4m_1429b92b0 {
extern uint8_t destroy_spCustomCamera;
void* atexit_f(void*);

void* init_spCustomCamera(void) {
    return atexit_f(&destroy_spCustomCamera);
}
}   // namespace f4m_1429b92b0

// @f4 0x1429b92b0
// `dynamic initializer for 'strLimbNodeName''   vatseffectcontrol.cpp:56
namespace f4m_1429b92c0 {
class BSFixedString;

extern BSFixedString strLimbNodeName_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void destroy_strLimbNodeName();
extern int atexit_f(void (*cleanup)());

void init_strLimbNodeName()
{
    BSFixedString_ctor_3(&strLimbNodeName_f, "Severed Limbs");
    atexit_f(destroy_strLimbNodeName);
}
}   // namespace f4m_1429b92c0

// @f4 0x142b5e2b0
// `dynamic atexit destructor for 'VatsEffectControl::EffectOccluders''
namespace f4m_142b5e2c0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1458df520;
extern void* VatsEffectControl_EffectOccluders;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void destroy_EffectOccluders()
{
    Object* value7 = (Object*)VatsEffectControl_EffectOccluders;
    if (VatsEffectControl_EffectOccluders != 0)
    {
        Object* value6 = (Object*)VatsEffectControl_EffectOccluders;
        if (DAT_1458df520 != 0)
        {
            void* value = VatsEffectControl_EffectOccluders;
            int value2 = DAT_1458df520;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object2* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&VatsEffectControl_EffectOccluders);
        DAT_1458df520 = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&DAT_1458df520);
    BSTArrayHeapAllocator_dtor(&VatsEffectControl_EffectOccluders);
}
}   // namespace f4m_142b5e2c0

// @f4 0x142b5e330
// `dynamic atexit destructor for 'VatsEffectControl::OcclusionQueryTargets''
namespace f4m_142b5e340 {
// The destructor of a static array of counted object pointers, written out as the function the compiler generates,
// because the checker binds only placeholders.
// destroy_OcclusionQueryTargets: each pointer lets go of its object (an object whose last reference goes is destroyed by VatsEffectTarget_dtor
// and its memory returned to the heap), then the array's block goes back to its allocator and the size becomes 0. The
// array uses include/ BSTArray.h; its base destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as
// placeholders; the pointer and the object are private stand-ins (the count at +0); MemoryManager::Deallocate is
// bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct CountedObject
{
    long refCount;
};

void VatsEffectTarget_dtor(CountedObject* object);   // the object's destructor

class CountedPointer
{
public:
    ~CountedPointer()
    {
        CountedObject* object = _ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
        {
            VatsEffectTarget_dtor(object);
            GetMemoryManager().Deallocate(object, false);
        }
    }

    CountedObject* _ptr;
};

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct CountedPointerArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern CountedPointerArray VatsEffectControl_OcclusionQueryTargets;

void destroy_OcclusionQueryTargets()
{
    CountedPointerArray& array = VatsEffectControl_OcclusionQueryTargets;
    if (array.allocator.data)
    {
        CountedPointer* elements = static_cast<CountedPointer*>(array.allocator.data);
        uint32_t size = array.base.size;
        for (uint32_t i = 0; i < size; ++i)
            elements[i].~CountedPointer();
        array.allocator.Deallocate();
        array.base.size = 0;
    }
    BSTArrayBase_dtor(&array.base);
    BSTArrayHeapAllocator_dtor(&array.allocator);
}
}   // namespace f4m_142b5e340

// @f4 0x142b5e3f0
// `dynamic atexit destructor for 'VatsEffectControl::RenderedOcclusionTargets''
namespace f4m_142b5e400 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern int DAT_1458df508;
extern unsigned char DAT_1438cc980[];
extern void* VatsEffectControl_RenderedOcclusionTargets;
void* VatsEffectTarget_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void destroy_RenderedOcclusionTargets()
{
    Object* value12 = (Object*)VatsEffectControl_RenderedOcclusionTargets;
    if (VatsEffectControl_RenderedOcclusionTargets != 0)
    {
        Object* value10 = (Object*)VatsEffectControl_RenderedOcclusionTargets;
        if (DAT_1458df508 != 0)
        {
            void* value = VatsEffectControl_RenderedOcclusionTargets;
            int value2 = DAT_1458df508;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            void* value9;
            do
            {
                value9 = cur->m0;
                if (cur->m0 != 0)
                {
                    void* value5 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m0) == 0)
                    {
                        VatsEffectTarget_dtor(value5);
                        if (DAT_1438cce00 != 2)
                        {
                            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                        }
                        MemoryManager_Deallocate(DAT_1438cc980, value5, 0);
                    }
                    value9 = value5;
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value10 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&VatsEffectControl_RenderedOcclusionTargets);
        DAT_1458df508 = 0;
        value12 = value10;
    }
    BSTArrayBase_dtor(&DAT_1458df508);
    BSTArrayHeapAllocator_dtor(&VatsEffectControl_RenderedOcclusionTargets);
}
}   // namespace f4m_142b5e400

// @f4 0x142b5e4b0
// `dynamic atexit destructor for 'VatsEffectControl::Targets''
namespace f4m_142b5e4c0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern int DAT_1458df4d8;
extern unsigned char DAT_1438cc980[];
extern void* VatsEffectControl_Targets;
void* VatsEffectTarget_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void destroy_Targets()
{
    Object* value12 = (Object*)VatsEffectControl_Targets;
    if (VatsEffectControl_Targets != 0)
    {
        Object* value10 = (Object*)VatsEffectControl_Targets;
        if (DAT_1458df4d8 != 0)
        {
            void* value = VatsEffectControl_Targets;
            int value2 = DAT_1458df4d8;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            void* value9;
            do
            {
                value9 = cur->m0;
                if (cur->m0 != 0)
                {
                    void* value5 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m0) == 0)
                    {
                        VatsEffectTarget_dtor(value5);
                        if (DAT_1438cce00 != 2)
                        {
                            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                        }
                        MemoryManager_Deallocate(DAT_1438cc980, value5, 0);
                    }
                    value9 = value5;
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value10 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&VatsEffectControl_Targets);
        DAT_1458df4d8 = 0;
        value12 = value10;
    }
    BSTArrayBase_dtor(&DAT_1458df4d8);
    BSTArrayHeapAllocator_dtor(&VatsEffectControl_Targets);
}
}   // namespace f4m_142b5e4c0

// @f4 0x142b5e8b0
// `anonymous namespace'::`dynamic atexit destructor for 'spAccumulator''
namespace f4m_142b5e8c0 {
struct RefObject_142b5e8c0
{
    virtual ~RefObject_142b5e8c0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142b5e8c0* DAT_1458df5b8;

void destroy_spAccumulator_2()
{
    RefObject_142b5e8c0* object = DAT_1458df5b8;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142b5e8c0

// @f4 0x142b5e8d0
// `anonymous namespace'::`dynamic atexit destructor for 'spCustomCamera''
namespace f4m_142b5e8e0 {
struct RefObject_142b5e8e0
{
    virtual ~RefObject_142b5e8e0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142b5e8e0* DAT_1458df5b0;

void destroy_spCustomCamera_2()
{
    RefObject_142b5e8e0* object = DAT_1458df5b0;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142b5e8e0

// @f4 0x142b5e8f0
// `dynamic atexit destructor for 'strLimbNodeName''
namespace f4m_142b5e900 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strLimbNodeName_f;
void BSFixedString_dtor(void *object);

void destroy_strLimbNodeName() { BSFixedString_dtor(&strLimbNodeName_f); }
}   // namespace f4m_142b5e900
