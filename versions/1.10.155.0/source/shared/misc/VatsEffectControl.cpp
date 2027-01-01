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

// @f4 0x1401e7d60
// VatsEffectTarget::VatsEffectTarget   vatseffectcontrol.cpp:233
namespace f4m_1401e7d70 {
class NiAVObject;
class BSFixedString {
public:
    BSFixedString(const BSFixedString&);
    const char* data;
};
extern BSFixedString BSGeometrySegmentFlagData_SegmentBoneDefaultC, BSGeometrySegmentFlagData_SegmentBoneDisabledC;
extern char DAT_1436dba00[];
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
struct SmallObjectArray {
    unsigned int capacity;
    union { NiAVObject* heap; NiAVObject* local[4]; } storage;
    BSTArrayBase base;
    SmallObjectArray() : capacity(0x80000000) { BSTArrayBase_ctor(&base); }
};
void BSTArray_Add(SmallObjectArray*,NiAVObject*);
struct SegmentMap {
    char traits[12];
    unsigned int uiSize, uiFree, uiLastFree;
    const void* pTerminator;
    char allocator[8];
    void* pTable;
    SegmentMap() : uiSize(0),uiFree(0),uiLastFree(0),pTerminator(DAT_1436dba00),pTable(0) {}
};
class BSGeometrySegmentFlagData {
public:
    BSGeometrySegmentFlagData() : BaseBoneName(BSGeometrySegmentFlagData_SegmentBoneDisabledC) {}
    void SetAllSegmentBoneNames(const BSFixedString&);
    SegmentMap SegmentDeltas;
    BSFixedString BaseBoneName;
};
struct SegmentStateArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    SegmentStateArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
};
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : refCount(0) {}
    unsigned int refCount;
};
class VatsEffectTarget : public BSIntrusiveRefCounted {
public:
    VatsEffectTarget(NiAVObject* apObject);
    SmallObjectArray Objects;
    BSGeometrySegmentFlagData Parts;
    SegmentStateArray SavedSegmentStates;
    void* OcclusionQueries[2];
    unsigned int QueryResults[2];
    bool bPartiallyLit;
};
// src: PC_PDB_2019 0x1401e7d70
VatsEffectTarget::VatsEffectTarget(NiAVObject* apObject) : bPartiallyLit(false) {
    if (apObject) BSTArray_Add(&Objects,apObject);
    Parts.SetAllSegmentBoneNames(BSGeometrySegmentFlagData_SegmentBoneDefaultC);
    for (unsigned int i=0;i<2;++i) {
        OcclusionQueries[i]=0;
        QueryResults[i]=0xffffffff;
    }
}
}   // namespace f4m_1401e7d70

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

// @f4 0x1401e7f30
// VatsEffectTarget::AddTargetObject   vatseffectcontrol.cpp:259
namespace f4m_1401e7f40 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTArray_Add_2(void*);

void VatsEffectTarget_AddTargetObject(Object* apArg1)
{
    BSTArray_Add_2(&apArg1->m8);
}
}   // namespace f4m_1401e7f40

// @f4 0x1401e7f40
// VatsEffectTarget::CreateOcclusionQueries   vatseffectcontrol.cpp:266
namespace f4m_1401e7f50 {
struct SlotPool;
extern char BSGraphics_gRenderer;
void* BSGraphics_Renderer_CreateOcclusionQuery(void* table);

struct SlotOwner {
    char pad[0x88];
    void* handles[2];
    int indices[2];
    void VatsEffectTarget_CreateOcclusionQueries();
};

void SlotOwner::VatsEffectTarget_CreateOcclusionQueries()
{
    for (int i = 0; i < 2; i++) {
        handles[i] = BSGraphics_Renderer_CreateOcclusionQuery(&BSGraphics_gRenderer);
        indices[i] = -1;
    }
}
}   // namespace f4m_1401e7f50

// @f4 0x1401e7fa0
// VatsEffectTarget::RetrieveOcclusionResults   vatseffectcontrol.cpp:278
namespace f4m_1401e7fb0 {
extern uint8_t BSGraphics_gRenderer;

uint32_t BSGraphics_Renderer_GetOcclusionQueryResults(void* manager, void* object, int a3, int a4);
void BSGraphics_Renderer_DestroyOcclusionQuery(void* manager, void* object);

struct Entry_1401e7fb0
{
    uint8_t unk00[0x88];
    void* objects[2];
    uint32_t results[2];
};

void VatsEffectTarget_RetrieveOcclusionResults(Entry_1401e7fb0* entry)
{
    void** objectSlot = entry->objects;
    uint32_t* resultSlot = entry->results;
    uint64_t remaining = 2;
    while (remaining != 0)
    {
        void* object = *objectSlot;
        if (object != 0)
        {
            *resultSlot = BSGraphics_Renderer_GetOcclusionQueryResults(&BSGraphics_gRenderer, object, 0, 0);
        }
        if (*resultSlot < 0xFFFFFFFF)
        {
            BSGraphics_Renderer_DestroyOcclusionQuery(&BSGraphics_gRenderer, *objectSlot);
            *objectSlot = 0;
        }
        ++resultSlot;
        ++objectSlot;
        --remaining;
    }
}
}   // namespace f4m_1401e7fb0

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

// @f4 0x1401e82d0
// VatsEffectControl::Update   vatseffectcontrol.cpp:517
namespace f4m_1401e82e0 {
extern const float DAT_1436db9c0;
extern const float DAT_1436db9d8;
extern const float DAT_1436db9f0;
extern const float DAT_1436db900;
extern const float DAT_1436db918;
extern const float DAT_1436db948;
extern const float DAT_1436db930;
extern const float DAT_1436db978;
extern const float DAT_1436db960;
extern const float DAT_1436db9a8;
extern const float DAT_1436db990;

extern float VatsEffectControl_ScreenEffects;
extern float DAT_1458df548;
extern float DAT_1458df54c;
extern float DAT_1458df550;
extern float DAT_1458df554;
extern float DAT_1458df558;
extern float DAT_1458df55c;
extern float DAT_1458df560;
extern float DAT_1458df564;
extern float DAT_1458df568;
extern float DAT_1458df56c;
extern float DAT_1458df570;
extern float DAT_1458df574;
extern float DAT_1458df578;
extern float DAT_1458df57c;

extern float ImageSpaceEffectVatsTarget_fVScanState;
extern float ImageSpaceEffectVatsTarget_fBrightness;
extern float ImageSpaceEffectVatsTarget_fBurstAmount;

void OldScreenEffectControl_Update(void* self);

void VatsEffectControl_Update()
{
    DAT_1458df554 = DAT_1436db9c0;
    DAT_1458df578 = DAT_1436db9d8;
    DAT_1458df57c = DAT_1436db9f0;
    DAT_1458df558 = DAT_1436db900;
    DAT_1458df55c = DAT_1436db918;
    DAT_1458df570 = DAT_1436db930;
    DAT_1458df574 = DAT_1436db948;
    DAT_1458df560 = DAT_1436db960;
    DAT_1458df564 = DAT_1436db978;
    DAT_1458df568 = DAT_1436db990;
    DAT_1458df56c = DAT_1436db9a8;
    OldScreenEffectControl_Update(&VatsEffectControl_ScreenEffects);
    ImageSpaceEffectVatsTarget_fBrightness = DAT_1458df54c;
    ImageSpaceEffectVatsTarget_fBurstAmount = DAT_1458df548;
    ImageSpaceEffectVatsTarget_fVScanState = DAT_1458df550;
}
}   // namespace f4m_1401e82e0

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

// @f4 0x1401e8770
// VatsEffectControl::FindAvailableParts   vatseffectcontrol.cpp:493
namespace f4m_1401e8780 {
uint64_t BSVisit_TraverseScenegraphGeometries(uint64_t, uint64_t);

uint64_t VatsEffectControl_FindAvailableParts(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    outputValue1 = arg1;
    const uint64_t callResult1 = BSVisit_TraverseScenegraphGeometries(arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace f4m_1401e8780

// @f4 0x1401e87a0
// VatsEffectControl::SetCustomCamera   vatseffectcontrol.cpp:828
namespace f4m_1401e87b0 {
struct RefObject_1401e87b0
{
    virtual void Unk00();
    virtual void Release();

    long refCount;   
};

extern RefObject_1401e87b0* DAT_1458df5b0;

void VatsEffectControl_SetCustomCamera(RefObject_1401e87b0* object)
{
    RefObject_1401e87b0* previous = DAT_1458df5b0;
    if (previous == object)
        return;

    if (object != 0)
        _InterlockedIncrement(&object->refCount);

    DAT_1458df5b0 = object;

    if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
        previous->Release();
}
}   // namespace f4m_1401e87b0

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

// @f4 0x1401e9fc0
// `anonymous namespace'::GetMaxSegmentCount   vatseffectcontrol.cpp:156
namespace f4m_1401e9fd0 {
struct Local8;
struct Local10;

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

struct Local10
{
	void* p0;
};

void BSVisit_TraverseScenegraphGeometries_2(unsigned __int64, void*);

unsigned int GetMaxSegmentCount_f(unsigned __int64 auiArg0)
{
	Local8 kLocal8;
	Local10 kLocal10;
	kLocal8.u0 = 0;
	if (auiArg0)
	{
	kLocal10.p0 = &kLocal8;
	BSVisit_TraverseScenegraphGeometries_2(auiArg0, &kLocal10);
	return kLocal8.u0;
	}
	return 0;
}
}   // namespace f4m_1401e9fd0

// @f4 0x1401ea010
// <lambda_a800e53eebaa12380df7cf31fd8dd2cd>::operator()   vatseffectcontrol.cpp:161
namespace f4m_1401ea020 {
struct Info
{
    uint8_t unknown000[0x2c];
    uint32_t unknown02c;
    uint8_t unknown030[0xd];
    uint8_t unknown03d;
};

class Source
{
public:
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
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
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
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual Info* unknown1d8();
};

struct Object
{
    uint32_t* unknown000;
};

int lambda_a800e53e_op_call(Object* object, Source* source)
{
    if (source)
    {
        Info* info = source->unknown1d8();
        if (info)
        {
            uint32_t value = 1;
            if (info->unknown03d == 0)
                value = info->unknown02c;
            uint32_t* current = object->unknown000;
            if (*current > value)
                value = *current;
            *current = value;
        }
    }
    return 0;
}
}   // namespace f4m_1401ea020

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

// @f4 0x1401ea350
// <lambda_5eba1d33bcddd9fb4e093bd519b996a7>::operator()   vatseffectcontrol.cpp:417
namespace f4m_1401ea360 {
class Arg1;
struct Object;

class Arg1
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
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual unsigned __int64 V59();
};

struct Object
{
	unsigned __int64 u0;
};

void BSTArray_Add_3(unsigned __int64, unsigned __int64);

unsigned int lambda_5eba1d33_op_call(Object* apThis, Arg1* apArg1)
{
	if (apArg1)
	{
	unsigned __int64 r0 = apArg1->V59();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	BSTArray_Add_3(apThis->u0, v0);
	}
	}
	return 0;
}
}   // namespace f4m_1401ea360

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

// @f4 0x1401ea690
// <lambda_ae99e279c23994ebab58e0671a9b373f>::operator()   vatseffectcontrol.cpp:494
namespace f4m_1401ea6a0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1401ea6a0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The segments of a geometry.  src: f4decomp_symbols.json (BSGeometrySegmentData)
class BSGeometrySegmentData {
public:
    uint32_t GetNumPrimitives(uint32_t auiSegment, uint32_t auiSubSegment) const;
};

uint32_t BSGeometrySegmentData_GetNumSegments(BSGeometrySegmentData* segmentData);

class BSGeometry;

// A scene graph object.  src: RTTI (NiAVObject), vtable slots
class Unknown1401ea6a0Object {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual BSGeometry* Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void Unka0();
    virtual void Unka8();
    virtual void Unkb0();
    virtual void Unkb8();
    virtual void Unkc0();
    virtual void Unkc8();
    virtual void Unkd0();
    virtual void Unkd8();
    virtual void Unke0();
    virtual void Unke8();
    virtual void Unkf0();
    virtual void Unkf8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual BSGeometrySegmentData* GetSegmentData();
};

// A geometry.  src: RTTI (BSGeometry); GetSegmentData  src: PC_PDB_2019 0x141bb1910
class BSGeometry : public Unknown1401ea6a0Object {
};

// A BSTArray of segment indices on the heap allocator.
class Unknown1401ea6a0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(const uint32_t& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<uint32_t*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const uint32_t& item)
    {
        Unknown1401ea6a0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(uint32_t));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (static_cast<uint32_t*>(data) + index) uint32_t(item);
        }
    }
};

// A visitor that collects the segments of the geometries it visits (a lambda in the game's code).
class Unknown1401ea6a0 {
public:
    int lambda_ae99e279_op_call(Unknown1401ea6a0Object* apGeom) const;

    Unknown1401ea6a0Array* segments;
};

// Adds every segment of the geometry that has primitives and is not in the array yet; always continues.
int Unknown1401ea6a0::lambda_ae99e279_op_call(Unknown1401ea6a0Object* apGeom) const
{
    BSGeometry* geometry = apGeom->Unk50();
    if (geometry) {
        BSGeometrySegmentData* segmentData = geometry->GetSegmentData();
        if (segmentData) {
            for (uint32_t i = 0; i < BSGeometrySegmentData_GetNumSegments(segmentData); ++i) {
                if (segmentData->GetNumPrimitives(i, 0xff) && segments->GetItemIndex(i) == (uint32_t)-1) {
                    segments->Add(i);
                }
            }
        }
    }
    return 0;
}
}   // namespace f4m_1401ea6a0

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

// @f4 0x1401eaba0
// `anonymous namespace'::ClearMask   vatseffectcontrol.cpp:720
namespace f4m_1401eabb0 {
extern unsigned char BSGraphics_gRenderTargetManager[];
extern uint8_t DAT_1458df4c4;
extern unsigned char BSGraphics_gRenderer[];

void BSGraphics_Renderer_Flush(void*);
void BSGraphics_Renderer_ClearColor(void*);
void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(void*, int, uint32_t, int);

void ClearMask_f()
{
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(BSGraphics_gRenderTargetManager, 0, 15, 0);
    BSGraphics_Renderer_ClearColor(BSGraphics_gRenderer);
    BSGraphics_Renderer_Flush(BSGraphics_gRenderer);
    DAT_1458df4c4 = 0;
}
}   // namespace f4m_1401eabb0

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

// @f4 0x1401eaef0
// BSTArray<NiPointer<BSGeometrySegmentData>,BSScrapArrayAllocator>::Add<BSGeometrySegmentData *>   bstarray.inl:629
namespace f4m_1401eaf00 {
// A reference-counted object the array keeps pointers to.
struct ReferencedObject {
    void* dispatch;
    long referenceCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct ObjectPointer {
    ReferencedObject* object;

    explicit ObjectPointer(ReferencedObject* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

// Allocator that keeps its items in the scrap heap's block.
// src: RTTI (the symbol map names the vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* heap;
    ObjectPointer* entries;
    uint32_t capacity;
};

// A BSTArray of ObjectPointer on the scrap allocator.
struct ObjectPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t BSTArray_Add_3(ObjectPointerArray* array, ReferencedObject* object)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity,
                                                  sizeof(ObjectPointer));
    if (index != uint32_t(-1))
        new (array->allocator.entries + index) ObjectPointer(object);
    return index;
}
}   // namespace f4m_1401eaf00

// @f4 0x1401eaf60
// BSTArray<NiPointer<NiAVObject>,BSTSmallArrayHeapAllocator<32> >::Add<NiAVObject *>   bstarray.inl:629
namespace f4m_1401eaf70 {
extern uint8_t DAT_142c62ea8[];
int BSTArrayBase_AddUninitialized(void*, void*, int, int);

struct NiAVObject {
    uint32_t flags;
    uint8_t pad4[0x4];
    void* data;
    uint8_t pad10[0x18];
    uint8_t base;
};

struct Functor {
    void* vt;
    void* alloc;
};

struct Ref {
    void* obj;
    long refCount;
};

unsigned int BSTArray_Add(NiAVObject* self, Ref* item)
{
    Functor functor;
    functor.vt = &DAT_142c62ea8;
    functor.alloc = self;
    uint32_t index = BSTArrayBase_AddUninitialized((uint8_t*)self + 0x28, &functor, self->flags & 0x7fffffff, 8);
    if (index != 0xffffffff)
    {
        Ref** slots;
        if ((self->flags & 0x80000000) != 0)
            slots = (Ref**)((uint8_t*)self + 8);
        else
            slots = (Ref**)self->data;
        Ref** slot = slots + index;
        if (slot != nullptr)
        {
            *slot = item;
            if (item != nullptr)
                _InterlockedIncrement(&item->refCount);
        }
    }
    return index;
}
}   // namespace f4m_1401eaf70

// @f4 0x1401eb3b0
// Find<unsigned int,ArrayEqualFunctor<unsigned int,unsigned int>,BSTArrayHeapAllocator,unsigned int>   bstarrayalg.h:197
namespace f4m_1401eb3c0 {
// Linear search of a dynamic array for a 32-bit key, returning its index or -1.
// src: reasoned name (shape found on 530 template instantiations)

struct Arr1401eb3c0 : BSTArrayHeapAllocator, BSTArrayBase {};

int Find_f(const Arr1401eb3c0* self, const uint32_t* key, uint32_t start)
{
    int index = -1;
    for (uint32_t i = start; i < self->size && index == -1; ++i) {
        if (((const uint32_t*)self->data)[i] == *key)
            index = i;
    }
    return index;
}
}   // namespace f4m_1401eb3c0

// @f4 0x1401eb400
// Find<unsigned int,BSTArrayHeapAllocator,unsigned int>   bstarrayalg.h:220
namespace f4m_1401eb410 {
void Find_2(int64_t *argument1,int *argument2)



{

  uint32_t value1;

  uint32_t value2;

  int64_t value3;

  

  value1 = 0xffffffff;

  value2 = 0;

  if (*(uint32_t *)(argument1 + 2) != 0) {

    value3 = 0;

    do {

      if (value1 != 0xffffffff) {

        return;

      }

      if (*(int *)(value3 + *argument1) == *argument2) {

        value1 = value2;

      }

      value2 = value2 + 1;

      value3 = value3 + 4;

    } while (value2 < *(uint32_t *)(argument1 + 2));

  }

  return;

}
}   // namespace f4m_1401eb410

// @f4 0x1401eb450
// Find<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>,ArrayEqualFunctor<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<VatsEffectTarget,BSTSmartPo   bstarrayalg.h:197
namespace f4m_1401eb460 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1401eb460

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

// @f4 0x1401eb570
// BSTArray<NiPointer<BSGeometrySegmentData>,BSScrapArrayAllocator>::ForEach<<lambda_8cc7e57c631ded0973e9294a7414a8e4> >   bstarray.h:700
namespace f4m_1401eb580 {
int lambda_8cc7e57c_op_call(void* visitor, void** item);

// An object holding an array of pointers after its first field.
struct ItemList {
    void* unk00;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Visits every item in turn; stops at the first visit that does not return 1 and returns its result.
int BSTArray_ForEach(ItemList* list, void* visitor)
{
    void** it = 0;
    if (list->base.size)
        it = (void**)list->allocator.data;
    void** end = 0;
    if (list->base.size)
        end = (void**)list->allocator.data + list->base.size;
    int result = 1;
    for (; it != end; ++it) {
        result = lambda_8cc7e57c_op_call(visitor, it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1401eb580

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

// @f4 0x1401eb7c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:962
namespace f4m_1401eb7d0 {
struct FixedString
{
    const char* text;
};

struct TableValue
{
    void* object;
};

struct TableEntry
{
    TableValue value;
    FixedString key;
    TableEntry* next;
};

struct StringTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    TableEntry* chainEnd;
    void* allocator;
    TableEntry* entries;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSFixedString_dtor(FixedString* string);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

typedef void (*EntryCleanup)(TableValue* value, FixedString* key);

void BSTScatterTableBase_KillTable(StringTable* table, EntryCleanup cleanup, bool releaseStorage)
{
    TableEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        if (remaining)
        {
            do
            {
                --remaining;
                if (entry->next)
                {
                    cleanup(&entry->value, &entry->key);
                    entry->next = 0;
                    BSFixedString_dtor(&entry->key);
                }
                ++entry;
            } while (remaining);
        }
        if (releaseStorage)
        {
            TableEntry* entries = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, entries, false);
            table->capacity = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }
    table->freeCount = table->capacity;
    table->freeHint = table->capacity;
}
}   // namespace f4m_1401eb7d0

// @f4 0x1401eb8a0
// RemoveFirstEqual<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>,ArrayEqualFunctor<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<VatsEffectTarge   bstarrayalg.h:409
namespace f4m_1401eb8b0 {
struct SearchArray
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

void BSTArray_Remove(SearchArray* array, uint32_t index, uint32_t count);

bool RemoveFirstEqual_f(SearchArray* array, SearchValue* target)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (array->entries[i] == target->value)
            found = (int)i;
    }
    if (found != -1)
        BSTArray_Remove(array, (uint32_t)found, 1);
    return found != -1;
}
}   // namespace f4m_1401eb8b0

// @f4 0x1401eb910
// RemoveFirstEqual<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator,BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount> >   bstarrayalg.h:417
namespace f4m_1401eb920 {
template <class T>
class PointerArray
{
public:
	void BSTArray_Remove(uint32_t a_index, uint32_t a_count);  // remove range
	bool RemoveFirstEqual_2(T* const& a_item);

	T**      data;      // 00
	uint32_t capacity;  // 08
	uint32_t pad0C;     // 0C
	uint32_t size;      // 10
};

struct ArrayItem;

template <>
bool PointerArray<ArrayItem>::RemoveFirstEqual_2(ArrayItem* const& a_item)
{
	uint32_t index = static_cast<uint32_t>(-1);
	for (uint32_t i = 0; i < size && index == static_cast<uint32_t>(-1); ++i) {
		if (data[i] == a_item)
			index = i;
	}
	if (index != static_cast<uint32_t>(-1))
		BSTArray_Remove(index, 1);
	return index != static_cast<uint32_t>(-1);
}
}   // namespace f4m_1401eb920

// @f4 0x1401eb980
// BSVisit::TraverseScenegraphGeometries<<lambda_5eba1d33bcddd9fb4e093bd519b996a7> >   bsnodevisitation.h:165
namespace f4m_1401eba60 {
struct NiNode;
struct BSGeometry;
struct BSGeometrySegmentData;
struct BSScrapArray;

enum BSVisitControl : uint32_t {
    BSVisitControl_Continue = 0,
    BSVisitControl_Stop = 1,
};

struct NiAVObject {
    virtual void VFunc00();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void VFunc18();
    virtual NiNode* IsNode();
    virtual void VFunc28();
    virtual void VFunc30();
    virtual void VFunc38();
    virtual BSGeometry* IsGeometry();
};

struct BSGeometry {
    virtual void VFunc00();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void VFunc18();
    virtual void VFunc20();
    virtual void VFunc28();
    virtual void VFunc30();
    virtual void VFunc38();
    virtual void VFunc40();
    virtual void VFunc48();
    virtual void VFunc50();
    virtual void VFunc58();
    virtual void VFunc60();
    virtual void VFunc68();
    virtual void VFunc70();
    virtual void VFunc78();
    virtual void VFunc80();
    virtual void VFunc88();
    virtual void VFunc90();
    virtual void VFunc98();
    virtual void VFuncA0();
    virtual void VFuncA8();
    virtual void VFuncB0();
    virtual void VFuncB8();
    virtual void VFuncC0();
    virtual void VFuncC8();
    virtual void VFuncD0();
    virtual void VFuncD8();
    virtual void VFuncE0();
    virtual void VFuncE8();
    virtual void VFuncF0();
    virtual void VFuncF8();
    virtual void VFunc100();
    virtual void VFunc108();
    virtual void VFunc110();
    virtual void VFunc118();
    virtual void VFunc120();
    virtual void VFunc128();
    virtual void VFunc130();
    virtual void VFunc138();
    virtual void VFunc140();
    virtual void VFunc148();
    virtual void VFunc150();
    virtual void VFunc158();
    virtual void VFunc160();
    virtual void VFunc168();
    virtual void VFunc170();
    virtual void VFunc178();
    virtual void VFunc180();
    virtual void VFunc188();
    virtual void VFunc190();
    virtual void VFunc198();
    virtual void VFunc1A0();
    virtual void VFunc1A8();
    virtual void VFunc1B0();
    virtual void VFunc1B8();
    virtual void VFunc1C0();
    virtual void VFunc1C8();
    virtual void VFunc1D0();
    virtual BSGeometrySegmentData* GetSegmentData();
};

template <class T>
struct NiPointer {
    T* object;
    operator T*() const { return object; }
};

struct NiNode {
    uint8_t baseData[0x128];
    NiPointer<NiAVObject>* children;
    uint16_t arraySize;
    uint16_t childCount;

    NiAVObject* GetAt(uint32_t index) const {
        return children[index];
    }
};

extern uint32_t BSTArray_Add_3(BSScrapArray* array, BSGeometrySegmentData* segmentData);

struct SegmentCollectorVisitor {
    BSScrapArray* segments;

    BSVisitControl operator()(BSGeometry* geometry) const {
        BSGeometrySegmentData* segmentData = geometry->GetSegmentData();
        if (segmentData) {
            BSTArray_Add_3(segments, segmentData);
        }
        return BSVisitControl_Continue;
    }
};

BSVisitControl BSVisit_TraverseScenegraphGeometries_4(NiAVObject* avObject, const SegmentCollectorVisitor& visitor)
{
    BSVisitControl result = BSVisitControl_Continue;
    if (avObject) {
        BSGeometry* geometry = avObject->IsGeometry();
        if (geometry) {
            result = visitor(geometry);
        } else {
            NiNode* node = avObject->IsNode();
            if (node) {
                uint32_t count = node->childCount;
                for (uint32_t i = 0; i < count && result != BSVisitControl_Stop; ++i) {
                    NiAVObject* child = node->GetAt(i);
                    result = BSVisit_TraverseScenegraphGeometries_4(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1401eba60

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

// @f4 0x1401ebb00
// BSVisit::TraverseScenegraphGeometries<<lambda_a800e53eebaa12380df7cf31fd8dd2cd> >   bsnodevisitation.h:165
namespace f4m_1401eb990 {
class NiNode;
class NiGeometry;

class Prop
{
public:
    char unk00[0x2C];
    unsigned int uiValue;
    char unk30[0xD];
    unsigned char ucFlag;
};

class NiAVObject
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual NiNode* GetAsNiNode();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual NiGeometry* GetAsNiGeometry();
};

class NiGeometry : public NiAVObject
{
public:
    virtual void g09();
    virtual void g0a();
    virtual void g0b();
    virtual void g0c();
    virtual void g0d();
    virtual void g0e();
    virtual void g0f();
    virtual void g10();
    virtual void g11();
    virtual void g12();
    virtual void g13();
    virtual void g14();
    virtual void g15();
    virtual void g16();
    virtual void g17();
    virtual void g18();
    virtual void g19();
    virtual void g1a();
    virtual void g1b();
    virtual void g1c();
    virtual void g1d();
    virtual void g1e();
    virtual void g1f();
    virtual void g20();
    virtual void g21();
    virtual void g22();
    virtual void g23();
    virtual void g24();
    virtual void g25();
    virtual void g26();
    virtual void g27();
    virtual void g28();
    virtual void g29();
    virtual void g2a();
    virtual void g2b();
    virtual void g2c();
    virtual void g2d();
    virtual void g2e();
    virtual void g2f();
    virtual void g30();
    virtual void g31();
    virtual void g32();
    virtual void g33();
    virtual void g34();
    virtual void g35();
    virtual void g36();
    virtual void g37();
    virtual void g38();
    virtual void g39();
    virtual void g3a();
    virtual Prop* GetProp();
};

class NiNode : public NiAVObject
{
public:
    char unk08[0x120];
    NiAVObject** ppChildren;
    unsigned short usCapacity;
    unsigned short usChildCount;
};

namespace BSVisit
{
enum BSVisitControl
{
    CONTINUE = 0,
    STOP = 1
};

template <class Visitor>
BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, const Visitor& visitor);
}

struct VatsLambda
{
    unsigned int* pMax;

    BSVisit::BSVisitControl operator()(NiGeometry* apGeom) const
    {
        Prop* pProp = apGeom->GetProp();
        if (pProp)
        {
            unsigned int uiValue = 1;
            if (!pProp->ucFlag)
            {
                uiValue = pProp->uiValue;
            }
            *pMax = (*pMax > uiValue) ? *pMax : uiValue;
        }
        return BSVisit::CONTINUE;
    }
};

// src: PC_PDB_2019 0x1401eb990
template <>
BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<VatsLambda>(NiAVObject* apAVObject, const VatsLambda& visitor)
{
    BSVisit::BSVisitControl eControl = BSVisit::CONTINUE;
    if (apAVObject)
    {
        NiGeometry* pGeom = apAVObject->GetAsNiGeometry();
        if (pGeom)
        {
            eControl = visitor(pGeom);
        }
        else
        {
            NiNode* pNode = apAVObject->GetAsNiNode();
            if (pNode)
            {
                unsigned int uiCount = pNode->usChildCount;
                for (unsigned int i = 0; i < uiCount; ++i)
                {
                    if (eControl == BSVisit::STOP)
                        break;
                    NiAVObject* pChild = pNode->ppChildren[i];
                    eControl = TraverseScenegraphGeometries(pChild, visitor);
                }
            }
        }
    }
    return eControl;
}
}   // namespace f4m_1401eb990

// @f4 0x1401ebbd0
// BSVisit::TraverseScenegraphGeometries<<lambda_ae99e279c23994ebab58e0671a9b373f> >   bsnodevisitation.h:165
namespace f4m_1401ebbe0 {
struct Node_1401ebbe0;
struct Leaf_1401ebbe0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1401ebbe0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1401ebbe0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1401ebbe0* AsLeaf();
};

struct Node_1401ebbe0 {
    uint8_t unk00[0x128];
    Object_1401ebbe0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_9371c7c0_op_call(void* visitor, Leaf_1401ebbe0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_3(Object_1401ebbe0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1401ebbe0* leaf = object->AsLeaf()) {
            result = lambda_9371c7c0_op_call(visitor, leaf);
        } else if (Node_1401ebbe0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1401ebbe0* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_3(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401ebbe0

// @f4 0x1401ebc90
// BSScrapArray<NiPointer<BSGeometrySegmentData> >::BSScrapArray<NiPointer<BSGeometrySegmentData> >   bsscraparray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1401ebca0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_1401ebca0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1401ebd00
// BSTArray<VatsEffectTarget::GeometrySegmentState,BSTArrayHeapAllocator>::BSTArray<VatsEffectTarget::GeometrySegmentState,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1401ebd10 {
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
}   // namespace f4m_1401ebd10

// @f4 0x1401ebd20
// BSTArray<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1401ebd30 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1401ebd30

// @f4 0x1401ebd40
// BSTArray<NiPointer<BSGeometrySegmentData>,BSScrapArrayAllocator>::BSTArray<NiPointer<BSGeometrySegmentData>,BSScrapArrayAllocator>   bstarray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1401ebd50 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor_3(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_1401ebd50
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1401ebdb0
// BSTArray<NiPointer<NiAVObject>,BSTSmallArrayHeapAllocator<32> >::BSTArray<NiPointer<NiAVObject>,BSTSmallArrayHeapAllocator<32> >   bstarray.inl:43
namespace f4m_1401ebdc0 {
void BSTArrayBase_ctor(uint8_t* object);

struct Object
{
    uint32_t unknown000;
    uint8_t unknown004[0x24];
    uint8_t unknown028;
};

Object* BSTArray_ctor_4(Object* object)
{
    object->unknown000 = 0x80000000;
    BSTArrayBase_ctor(&object->unknown028);
    return object;
}
}   // namespace f4m_1401ebdc0

// @f4 0x1401ebf50
// BSTSmallArray<NiPointer<NiAVObject>,4>::BSTSmallArray<NiPointer<NiAVObject>,4>   bstsmallarray.inl:129
namespace f4m_1401ebf60 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace f4m_1401ebf60

// @f4 0x1401ec020
// BSGeometrySegmentFlagData::BSGeometrySegmentFlagData   bsgeometrysegmentdata.h:52
namespace f4m_1401ec030 {
// src: reasoned name (initializes a handler and copies the settings from another).

extern "C" char DAT_1436dba00[];
extern "C" void* BSFixedString_ctor(void* result);
extern "C" void BSGeometrySegmentFlagData_op_assign(void* self, const void* other);

struct HandlerSettings
{
    uint8_t m_auPad00[0x40];
};

struct Handler
{
    uint8_t m_auPad00[0x0c];
    int32_t m_i0c;                 // 0x0c
    int32_t m_i10;                 // 0x10
    int32_t m_i14;                 // 0x14
    void* m_p18;                   // 0x18
    uint8_t m_auPad20[0x08];
    void* m_p28;                   // 0x28
    HandlerSettings m_settings;    // 0x30
};

Handler* BSGeometrySegmentFlagData_ctor(Handler* self, const Handler* other)
{
    self->m_i0c = 0;
    self->m_i10 = 0;
    self->m_i14 = 0;
    self->m_p18 = DAT_1436dba00;
    self->m_p28 = 0;
    BSFixedString_ctor(&self->m_settings);
    BSGeometrySegmentFlagData_op_assign(self, other);
    return self;
}
}   // namespace f4m_1401ec030

// @f4 0x1401ec070
// BSGeometrySegmentFlagData::BSGeometrySegmentFlagData   bsgeometrysegmentdata.h:51
namespace f4m_1401ec080 {
// The end marks of the hash maps.  src: reasoned (.data)
extern uint32_t DAT_1436dba00;

// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};

// A string kept once in the engine's string table.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

// The empty string.  src: reasoned (.data)
extern BSFixedString BSGeometrySegmentFlagData_SegmentBoneDisabledC;

// The flags of a geometry's segments, by segment.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSGeometrySegmentFlagData {
public:
    BSGeometrySegmentFlagData();

    BSTHashMap<&DAT_1436dba00> flags;
    BSFixedString name;
};

// src: modding community (Buffout 4 PDB)
BSGeometrySegmentFlagData::BSGeometrySegmentFlagData() : name(BSGeometrySegmentFlagData_SegmentBoneDisabledC)
{
}
}   // namespace f4m_1401ec080

// @f4 0x1401ec0b0
// VatsEffectTarget::GeometrySegmentState::GeometrySegmentState
namespace f4m_1401ec0c0 {
// The engine's interned string; its copy constructor lives in the shared
// symbol map.  src: reasoned name (shared symbol map)
class BSFixedString
{
public:
    void* data;  // 0x00

    __declspec(nothrow) BSFixedString(const BSFixedString& aOther);
};

#pragma pack(push, 4)
// The object being constructed.  src: reasoned name
struct Self
{
    void* m_p0;             // 0x00
    char pad008[0x0c];      // 0x08
    void* m_p14;            // 0x14
    unsigned int m_u1c;     // 0x1c
    void* m_p20;            // 0x20
    char pad028[0x08];      // 0x28
    void* m_p30;            // 0x30
    BSFixedString m_str38;  // 0x38

    Self();
};
#pragma pack(pop)

// The initial vtable and string.  src: reasoned name
extern "C" char DAT_1436dba00[];
extern "C" char BSGeometrySegmentFlagData_SegmentBoneDisabledC[];

// Initialises the object.
// src: reasoned name
Self::Self()
    : m_p0(NULL),
      m_p14(NULL),
      m_u1c(0),
      m_p20(DAT_1436dba00),
      m_p30(NULL),
      m_str38(*(const BSFixedString*)BSGeometrySegmentFlagData_SegmentBoneDisabledC)
{
}
}   // namespace f4m_1401ec0c0

// @f4 0x1401ec100
// BSTArray<VatsEffectTarget::GeometrySegmentState,BSTArrayHeapAllocator>::~BSTArray<VatsEffectTarget::GeometrySegmentState,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1401ec110 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void BSTScatterTableBase_dtor(void*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(Object*);
void BSTArrayHeapAllocator_dtor(Object*);
void BSFixedString_dtor(void*);

void BSTArray_dtor(Object* apArg1)
{
    Object2* value13;
    value13 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value11 = apArg1->m0;
        if (apArg1->m10 != 0)
        {
            int value2;
            value2 = apArg1->m10;
            unsigned __int64 cur = (unsigned int)value2;
            Object2* cur2 = (Object2*)(apArg1->m0);
            void* cur3 = (&apArg1->m0->m10);
            do
            {
                BSFixedString_dtor((bool*)cur3 + 0x28);
                BSTScatterTableBase_dtor(cur3);
                if (cur2->m0 != 0)
                {
                    Object3* __restrict value9 = cur2->m0;
                    long count0;
                    count0 = _InterlockedDecrement((long*)&cur2->m0->m8);
                    if (!count0)
                    {
                        value9->vf1();
                    }
                }
                cur2 = (Object2*)((uint8_t*)cur2 + 0x40);
                cur3 = (uint8_t*)cur3 + 0x40;
                cur = cur - 1;
            } while (0 != (cur));
            value11 = cur2;
        }
        BSTArrayHeapAllocator_Deallocate(apArg1);
        apArg1->m10 = 0;
        value13 = value11;
    }
    BSTArrayBase_dtor(&apArg1->m10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace f4m_1401ec110

// @f4 0x1401ec1a0
// BSTArray<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1401ec1b0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

void BSTArray_Clear(Object* object, bool flag);
void BSTArrayBase_dtor(uint8_t* field);
void BSTArrayHeapAllocator_dtor(Object* object);

void BSTArray_dtor_2(Object* object)
{
    BSTArray_Clear(object, true);
    BSTArrayBase_dtor(&object->unknown010);
    BSTArrayHeapAllocator_dtor(object);
}
}   // namespace f4m_1401ec1b0

// @f4 0x1401ec1d0
// BSTArray<NiPointer<BSGeometrySegmentData>,BSScrapArrayAllocator>::~BSTArray<NiPointer<BSGeometrySegmentData>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1401ec1e0 {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class BSGeometrySegmentData : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};


// BSTArray<NiPointer<BSGeometrySegmentData>, BSScrapArrayAllocator>
struct NiPointerBSGeometrySegmentDataArray : BSScrapArrayAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: releases every item, frees the block, then runs the base destructor.
void NiPointerBSGeometrySegmentDataArray::BSTArray_dtor_3()
{
    if (data) {
        NiPointer<BSGeometrySegmentData>* items = (NiPointer<BSGeometrySegmentData>*)data;
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<BSGeometrySegmentData>();
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1401ec1e0

// @f4 0x1401ec240
// BSTArray<NiPointer<NiAVObject>,BSTSmallArrayHeapAllocator<32> >::~BSTArray<NiPointer<NiAVObject>,BSTSmallArrayHeapAllocator<32> >   bstarray.inl:155
namespace f4m_1401ec250 {
// src: PC_PDB_2019 0x1401ec250
// BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32> >::~BSTArray() (Shared/misc/VatsEffectControl.cpp):
// releases the elements, frees the storage and the BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;   // 08
};

class NiAVObject : public NiRefObject
{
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

    T* m_pObject;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template class BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32> >;
}   // namespace f4m_1401ec250

// @f4 0x1401ec380
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1024
namespace f4m_1401ec390 {
struct PoolEntry2;
struct PoolTable2;

void BSTScatterTableKernel_NoOpFunctor(void*, void*);
void BSFixedString_dtor(void*);
void MemoryManager_Deallocate(uint64_t*, void*, int);
void MemoryManager_UpdateInitState(uint64_t*, int*);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

struct PoolTable2
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    PoolEntry2* entries;
};

struct PoolEntry2
{
    uint64_t unk00;
    uint64_t unk08;
    int64_t unk10;
};

void BSTScatterTableBase_dtor(void* tablePtr)
{
    PoolTable2* table = (PoolTable2*)tablePtr;
    PoolEntry2* entry = table->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = table->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->unk10 != 0)
                {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->unk08);
                    entry->unk10 = 0;
                    BSFixedString_dtor(&entry->unk08);
                }
                ++entry;
            } while (remaining != 0);
        }
        PoolEntry2* released = table->entries;
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, released, 0);
        table->count = 0;
        table->unk08 = 0;
        table->entries = nullptr;
        table->unk0c = 0;
    }
    else
    {
        table->count = 0;
        table->unk08 = 0;
        table->unk0c = 0;
    }
}
}   // namespace f4m_1401ec390

// @f4 0x1401ec4c0
// BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_1401ec4d0 {
struct OwnedObject;

// Allocator instance used for the block and the lock word that guards it.
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};
void VatsEffectTarget_dtor(OwnedObject*);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,void*,int);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    VatsEffectTarget_dtor((OwnedObject*)object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState((uint64_t*)&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate((uint64_t*)&DAT_1438cc980, object, false);
}
}   // namespace f4m_1401ec4d0

// @f4 0x1401ec520
// NiPointer<BSGeometrySegmentData>::~NiPointer<BSGeometrySegmentData>   nismartpointer.h:119
namespace f4m_1401ec530 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void NiPointer_dtor(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace f4m_1401ec530

// @f4 0x1401ec540
// BSGeometrySegmentFlagData::~BSGeometrySegmentFlagData
namespace f4m_1401ec550 {
uint64_t BSFixedString_dtor(uint64_t);
uint64_t BSTScatterTableBase_dtor(uint64_t);

uint64_t BSGeometrySegmentFlagData_dtor(uint64_t arg1)
{
    BSFixedString_dtor((arg1 + 0x30));
    return BSTScatterTableBase_dtor(arg1 + 0x8);
}
}   // namespace f4m_1401ec550

// @f4 0x1401ec560
// VatsEffectTarget::GeometrySegmentState::~GeometrySegmentState
namespace f4m_1401ec570 {
uint64_t BSFixedString_dtor(uint64_t);
uint64_t BSTScatterTableBase_dtor(uint64_t);
class DispatchInterface1401ec570_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t VatsEffectTarget_GeometrySegmentState_dtor(uint64_t arg1)
{
    BSFixedString_dtor((arg1 + 0x38));
    const uint64_t callResult2 = BSTScatterTableBase_dtor(arg1 + 0x10);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value3 == 0) {
        return callResult2;
    }
    const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value3 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue4 != 0) {
        return callResult2;
    }
    return reinterpret_cast<DispatchInterface1401ec570_31*>(value3)->Invoke();
}
}   // namespace f4m_1401ec570

// @f4 0x1401ec5b0
// NiPointer<BSGeometrySegmentData>::operator=   nismartpointer.h:143
namespace f4m_1401ec5c0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1401ec5c0

// @f4 0x1401ec780
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32> >::`scalar deleting destructor'
namespace f4m_1401ec790 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayAllocatorFunctor_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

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
}   // namespace f4m_1401ec790

// @f4 0x1401ec7d0
// BSTScatterTableEntry<unsigned int,BSFixedString,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1401ec7e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_1401ec7e0

// @f4 0x1401ec840
// BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_1401ec850 {
// Releases the object held by a smart pointer and reports the release to the
// allocation tracker.  The tracker is bypassed while its state is 2.

extern "C" {
void VatsEffectTarget_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* tracker, void* state);
void MemoryManager_Deallocate(void* tracker, void* ptr, void* tag);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
}

extern "C" long _InterlockedDecrement(volatile long* value);

struct RefCounted {
    long refCount;
};

struct ManagedPointer {
    RefCounted* object;

    ManagedPointer* BSTSmartPointer_scalar_deleting_destructor(unsigned int flags);
};

ManagedPointer* ManagedPointer::BSTSmartPointer_scalar_deleting_destructor(unsigned int flags) {
    RefCounted* object = this->object;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            VatsEffectTarget_dtor(object);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1401ec850

// @f4 0x1401ec8e0
// NiPointer<BSGeometrySegmentData>::`scalar deleting destructor'
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_1401ec8f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** NiPointer_scalar_deleting_destructor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1401ec8f0
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1401ec950
// VatsEffectTarget::GeometrySegmentState::`scalar deleting destructor'
namespace f4m_1401ec960 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x27];
    unsigned char m38; // +0x38
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* BSTScatterTableBase_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*, int);

void* VatsEffectTarget_GeometrySegmentState_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSFixedString_dtor(&apArg1->m38, apArg2);
    BSTScatterTableBase_dtor(&apArg1->m10);
    if (apArg1->m0 != 0)
    {
        Object2* value3 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value3->vf1();
        }
    }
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
}   // namespace f4m_1401ec960

// @f4 0x1401ec9d0
// VatsEffectTarget::`scalar deleting destructor'
namespace f4m_1401ec9e0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void VatsEffectTarget_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* VatsEffectTarget_scalar_deleting_destructor(void* object, uint32_t flags)
{
    VatsEffectTarget_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401ec9e0

// @f4 0x1401ecae0
// BSTArray<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1401ecaf0 {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class VatsEffectTarget : public BSIntrusiveRefCounted {
};

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> VatsEffectTargetPtr;

// BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct VatsEffectTargetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const VatsEffectTargetPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t VatsEffectTargetPtrArray::Add(const VatsEffectTargetPtr& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(VatsEffectTargetPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<VatsEffectTargetPtr*>(data)[index]) VatsEffectTargetPtr(item);
    }
    return index;
}
}   // namespace f4m_1401ecaf0

// @f4 0x1401ecb50
// BSTArray<NiPointer<NiAVObject>,BSTSmallArrayHeapAllocator<32> >::Add   bstarray.inl:584
namespace f4m_1401ecb60 {
// src: PC_PDB_2019 0x1401ecb60
// BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32> >::Add: appends one reference to the array and
// returns its index, or 0xFFFFFFFF when the array could not grow.

// A reference-counted engine object: the count follows the vtable pointer.
class NiRefObject
{
public:
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }

    uint32_t m_uiRefCount;   // 0x08
};

class NiAVObject : public NiRefObject
{
};

// The engine's reference-counting pointer.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& rhs)
    {
        m_pObject = rhs.m_pObject;
        T* pObject = rhs.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
        return *this;
    }

    T* m_pObject;   // 0x00
};

// The block a BSTArray draws its elements from: the count at +0 carries a flag in its top bit that says the
// elements sit in the 32-byte inline buffer at +8 instead of in a heap block.
template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t GetCount() const { return m_uiCount & 0x7FFFFFFF; }

    void* GetData()
    {
        if (m_uiCount & 0x80000000)
            return m_inlineData;
        return m_pData;
    }

    uint32_t m_uiCount;      // 0x00
    uint32_t m_uiUnknown04;  // 0x04
    union
    {
        void* m_pData;             // 0x08
        char m_inlineData[SIZE];   // 0x08
    };
};

// The engine's dynamic array: the allocator's state comes first, the element count after it.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& aValue);
};

template <class T, class Allocator>
unsigned int BSTArray<T, Allocator>::Add(const T& aValue)
{
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    uint32_t index = BSTArrayBase::AddUninitialized(functor, GetCount(), sizeof(T));
    if (index != 0xFFFFFFFF)
    {
        T* pItem = &static_cast<T*>(GetData())[index];
        if (pItem)
            *pItem = aValue;
    }
    return index;
}

template class BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32> >;
}   // namespace f4m_1401ecb60

// @f4 0x1401ecbe0
// BSTArray<VatsEffectTarget::GeometrySegmentState,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401ecbf0 {
struct VatsEffectTarget_GeometrySegmentState;  // VatsEffectTarget::GeometrySegmentState

// BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator>
struct VatsEffectTarget_GeometrySegmentStateArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t VatsEffectTarget_GeometrySegmentStateArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(VatsEffectTarget::GeometrySegmentState) */);
}
}   // namespace f4m_1401ecbf0

// @f4 0x1401ecc20
// BSTArray<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401ecc30 {
struct BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1401ecc30

// @f4 0x1401ecc60
// BSTArray<NiPointer<BSGeometrySegmentData>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401ecc70 {
struct NiPointerBSGeometrySegmentData;  // NiPointer<BSGeometrySegmentData>
class ScrapHeap;

// BSTArray<NiPointer<BSGeometrySegmentData>, BSScrapArrayAllocator>
struct NiPointerBSGeometrySegmentDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSGeometrySegmentDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSGeometrySegmentData>) */);
}
}   // namespace f4m_1401ecc70

// @f4 0x1401ecca0
// BSTArray<NiPointer<NiAVObject>,BSTSmallArrayHeapAllocator<32> >::AddUninitialized   bstarray.inl:731
namespace f4m_1401eccb0 {
struct NiPointerNiAVObject;  // NiPointer<NiAVObject>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32>>
struct NiPointerNiAVObjectArraySmall32 : BSTSmallArrayHeapAllocator<32>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerNiAVObjectArraySmall32::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<NiAVObject>) */);
}
}   // namespace f4m_1401eccb0

// @f4 0x1401ecce0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32> >::Allocate   bstarray.h:838
namespace f4m_1401eccf0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_Allocate(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 32); }
}   // namespace f4m_1401eccf0

// @f4 0x1401eccf0
// BSTSmallArrayHeapAllocator<32>::Allocate   bstsmallarray.inl:36
namespace f4m_1401ecd00 {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_Allocate(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, apArg2, apArg3, 0x20);
}
}   // namespace f4m_1401ecd00

// @f4 0x1401ecd00
// BSTArray<VatsEffectTarget::GeometrySegmentState,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401ecd10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void BSTScatterTableBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(Object*);
void BSFixedString_dtor(void*);

void BSTArray_Clear_2(Object* apArg1, unsigned char apArg2)
{
    Object2* value13 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value11 = apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m0;
            int value2 = apArg1->m10;
            void* value3 = &apArg1->m0->m10;
            Object2* cur = (Object2*)value;
            void* cur2 = value3;
            unsigned __int64 cur3 = (unsigned int)value2;
            do
            {
                BSFixedString_dtor((uint8_t*)cur2 + 0x28);
                BSTScatterTableBase_dtor(cur2);
                Object3* hoist0 = cur->m0;
                if (hoist0 != 0)
                {
                    Object3* value9 = hoist0;
                    long fc_t1 = _InterlockedDecrement ( ( long * ) & cur -> m0 -> m8 ) ;
                    if ( fc_t1 == 0 ) {
                        value9->vf1();
                    }
                }
                cur = (Object2*)((uint8_t*)cur + 0x40);
                cur2 = (uint8_t*)cur2 + 0x40;
                cur3 = cur3 - 1;
            } while ((cur3) != 0);
            value11 = cur;
        }
        if (apArg2 != 0)
        {
            BSTArrayHeapAllocator_Deallocate(apArg1);
        }
        apArg1->m10 = 0;
        value13 = value11;
    }
}
}   // namespace f4m_1401ecd10

// @f4 0x1401ecd90
// BSTArray<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401ecda0 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// An object with an intrusive reference count at 0x00.
struct Counted_1401ecda0
{
    void VatsEffectTarget_dtor(); // destructor

    volatile long refCount; // 0x00
};

// A heap array of counted pointers.
struct Array_1401ecda0 : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_Clear(bool freeMemory);
};

// Releases every element, then empties the array (and frees its storage when asked).
void Array_1401ecda0::BSTArray_Clear(bool freeMemory)
{
    Counted_1401ecda0** items = static_cast<Counted_1401ecda0**>(data);
    if (items)
    {
        uint32_t count = size;
        if (count)
        {
            uint64_t remaining = count;
            do
            {
                Counted_1401ecda0* item = *items;
                if (item && _InterlockedDecrement(&item->refCount) == 0)
                {
                    item->VatsEffectTarget_dtor();
                    MemoryManager_Deallocate(&MemoryManager::GetSingleton(), item, false);
                }
                ++items;
            } while (--remaining);
        }
        if (freeMemory)
        {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1401ecda0

// @f4 0x1401ece40
// BSTArray<NiPointer<BSGeometrySegmentData>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401ece50 {
struct RefCountedObject {
    virtual void DeleteThis();
    virtual void DeleteThisWithFlag();
    uint32_t refCount;

    uint32_t DecRefCount()
    {
        uint32_t count = static_cast<uint32_t>(_InterlockedDecrement(reinterpret_cast<long*>(&refCount)));
        if (count == 0) {
            DeleteThisWithFlag();
        }
        return count;
    }
};

struct RefCountedArray {
    uint64_t field_00;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSScrapArrayAllocator_Deallocate(void*);

void BSTArray_Clear_3(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object) {
                    object->DecRefCount();
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            BSScrapArrayAllocator_Deallocate(array);
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_1401ece50

// @f4 0x1401ecec0
// BSTArray<NiPointer<NiAVObject>,BSTSmallArrayHeapAllocator<32> >::Clear   bstarray.inl:1188
namespace f4m_1401eced0 {
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    bool IsLocal() const { return (capacity >> 31) != 0; }

    uint32_t capacity;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    void* GetData() { return IsLocal() ? (void*)local : heap; }

    union {
        void* heap;
        char local[N];
    };
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    volatile long refCount;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiPointerNiAVObject {
public:
    ~NiPointerNiAVObject() throw()
    {
        NiAVObject* p = object;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->DeleteThis();
    }
    NiAVObject* object;
};

class SmallArray : public BSTSmallArrayHeapAllocator<32>, public BSTArrayBase {
public:
    void Clear(bool abFreeMemory);
};

// src: PC_PDB_2019 0x1401eced0
void SmallArray::Clear(bool abFreeMemory)
{
    NiPointerNiAVObject* data = (NiPointerNiAVObject*)GetData();
    if (data) {
        uint32_t count = size;
        NiPointerNiAVObject* it = (NiPointerNiAVObject*)GetData();
        if (count) {
            size_t n = count;
            do {
                it->~NiPointerNiAVObject();
                ++it;
                --n;
            } while (n);
        }
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_1401eced0

// @f4 0x1401ecf80
// BSTArray<VatsEffectTarget::GeometrySegmentState,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1401ecf90 {
class NiAVObject;
template<class T> struct NiPointer {
    T* ptr;
    NiPointer() : ptr(0) {}
};

class BSFixedString;
extern void BSFixedString_ctor_2(BSFixedString*, const BSFixedString&) throw();
class BSFixedString {
    const char* entry;
public:
    BSFixedString(const BSFixedString& other) { BSFixedString_ctor_2(this, other); }
};
extern const BSFixedString BSGeometrySegmentFlagData_SegmentBoneDisabledC;
extern const unsigned char DAT_1436dba00;
struct SegmentMap {
    unsigned allocatorState;
    unsigned capacity, freeCount, freeOffset;
    const void* sentinel;
    void* allocator;
    void* entries;
    SegmentMap() : capacity(0), freeCount(0), freeOffset(0), sentinel(&DAT_1436dba00), entries(0) {}
};

struct NamedSegment {
    unsigned char state[8];
    SegmentMap segment;
    BSFixedString name;
    NamedSegment() : name(BSGeometrySegmentFlagData_SegmentBoneDisabledC) {}
};

class VatsEffectTarget {
public:
    struct GeometrySegmentState {
        NiPointer<NiAVObject> geometry;
        NamedSegment segment;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x1401ecf90
void BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator>::ConstructDefaultItems(
    unsigned aiStartIndex, unsigned aiCount) {
    VatsEffectTarget::GeometrySegmentState* next = static_cast<VatsEffectTarget::GeometrySegmentState*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) VatsEffectTarget::GeometrySegmentState;
}
}   // namespace f4m_1401ecf90

// @f4 0x1401ed010
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32> >::Deallocate   bstarray.h:847
namespace f4m_1401ed020 {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace f4m_1401ed020

// @f4 0x1401ed020
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSFixedString,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1401ed030 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401ed030

// @f4 0x1401ed0f0
// BSTArray<VatsEffectTarget::GeometrySegmentState,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1401ed100 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();
    long refCount;

    long DecRefCount()
    {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0)
            DeleteThis();
        return remaining;
    }
};

template <class T>
struct NiPointer {
    T* ptr;
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->DecRefCount();
    }
};

class BSFixedString;
extern void BSFixedString_dtor(BSFixedString*) throw();
class BSFixedString {
    const char* entry;
public:
    ~BSFixedString() { BSFixedString_dtor(this); }
};

class SegmentMap;
extern void BSTScatterTableBase_dtor(SegmentMap*) throw();
class SegmentMap {
    unsigned char tableState[40];
public:
    ~SegmentMap() { BSTScatterTableBase_dtor(this); }
};

struct NamedSegment {
    unsigned char state[8];
    SegmentMap segment;
    BSFixedString name;
};

class VatsEffectTarget {
public:
    struct GeometrySegmentState {
        NiPointer<NiRefObject> geometry;
        NamedSegment segment;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x1401ed100
void BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount) {
    VatsEffectTarget::GeometrySegmentState* next = static_cast<VatsEffectTarget::GeometrySegmentState*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~GeometrySegmentState();
}
}   // namespace f4m_1401ed100

// @f4 0x1401ed160
// BSTArray<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1401ed170 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// A reference-counted object whose class is not identified yet; the count is its first field.
struct Unknown1401e7e60Object {
    long refCount;
};

void VatsEffectTarget_dtor(Unknown1401e7e60Object* object);

// A buffer of references to Unknown1401e7e60Object.
struct Unknown1401ed170Buffer {
    Unknown1401e7e60Object** entries;
};

void BSTArray_DestructItems(Unknown1401ed170Buffer* buffer, uint32_t index, uint32_t count)
{
    Unknown1401e7e60Object** entry = buffer->entries + index;
    for (uint32_t i = 0; i < count; ++i, ++entry) {
        Unknown1401e7e60Object* object = *entry;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            VatsEffectTarget_dtor(object);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(object, false);
        }
    }
}
}   // namespace f4m_1401ed170

// @f4 0x1401ed1e0
// BSTArray<NiPointer<BSGeometrySegmentData>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1401ed1f0 {
class RefCounted_1401ed1f0 { public: virtual ~RefCounted_1401ed1f0(); virtual void DeleteThis(); volatile long refCount; };
struct RefPtrArray_1401ed1f0 { void* owner; RefCounted_1401ed1f0** data; void ReleaseRange(uint32_t index, uint32_t count); };
void RefPtrArray_1401ed1f0::ReleaseRange(uint32_t index, uint32_t count) { RefCounted_1401ed1f0** p = data + index; for (uint32_t i = 0; i < count; i++) { RefCounted_1401ed1f0* o = p[i]; if (o && _InterlockedDecrement(&o->refCount) == 0) o->DeleteThis(); } }
}   // namespace f4m_1401ed1f0

// @f4 0x1401ed230
// BSTArray<NiPointer<NiAVObject>,BSTSmallArrayHeapAllocator<32> >::DestructItems   bstarray.inl:1452
namespace f4m_1401ed240 {
// BSTArray_DestructItems_2: releases a_count reference-counted entries of a small-buffer array, starting
// at a_index. Bit 31 of the header says the entries are stored inline instead of on the heap.

class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void DeleteThis();

    volatile long refCount;
};

struct SmallRefArray
{
    unsigned int header;
    union
    {
        RefCountedObject* inlineEntries[1];
        RefCountedObject** heapEntries;
    };
};

void BSTArray_DestructItems_2(SmallRefArray* a_array, unsigned int a_index, unsigned int a_count)
{
    RefCountedObject** entries = (a_array->header & 0x80000000) ? a_array->inlineEntries : a_array->heapEntries;
    RefCountedObject** entry = entries + a_index;
    for (unsigned int i = 0; i < a_count; ++i) {
        RefCountedObject* object = entry[i];
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_1401ed240

// @f4 0x1401ed2b0
// BSGeometrySegmentFlagData::GetEnabled   bsgeometrysegmentdata.h:67
namespace f4m_1401ed2c0 {
extern unsigned char BSGeometrySegmentFlagData_SegmentBoneDisabledC[];

void op_differs(void*, void*);
void* BSGeometrySegmentFlagData_GetSegmentBoneName();

void BSGeometrySegmentFlagData_GetEnabled()
{
    op_differs(BSGeometrySegmentFlagData_SegmentBoneDisabledC, BSGeometrySegmentFlagData_GetSegmentBoneName());
}
}   // namespace f4m_1401ed2c0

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

// @f4 0x1401ed360
// BSTArray<NiPointer<BSGeometrySegmentData>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1401ed370 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1401ed370 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1401ed370::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1401ed370

// @f4 0x1401ed3a0
// BSTArray<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1401ed3b0 {
struct BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1401ed3b0

// @f4 0x1401ed3d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:148
namespace f4m_1401ed3e0 {
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1401ed3e0

// @f4 0x1401ed3e0
// BSTArray<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_1401ed3f0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1401ed3f0 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int BSTArray_QAllocSize(Owner_1401ed3f0* p) { return p->value; }
}   // namespace f4m_1401ed3f0

// @f4 0x1401ed3f0
// BSTSmallArrayHeapAllocator<32>::QAllocSize   bstsmallarray.inl:28
namespace f4m_1401ed400 {
unsigned int BSTSmallArrayHeapAllocator_QAllocSize(const unsigned int* value)
{
    return *value & 0x7fffffff;
}
}   // namespace f4m_1401ed400

// @f4 0x1401ed400
// BSShaderAccumulator::QBatchRenderer   bsshaderaccumulator.h:238
namespace f4m_1401ed410 {
struct Obj { char m_pad[1]; };
Obj* BSShaderAccumulator_QBatchRenderer(Obj* self) { return (Obj*)((char*)self + 0xc8); }
}   // namespace f4m_1401ed410

// @f4 0x1401ed410
// OldScreenEffectControl::QBrightness   oldscreeneffectcontrol.h:27
namespace f4m_1401ed420 {
// OldScreenEffectControl_QBrightness: float getter at offset 0xc.
// src: reasoned â€” movss getter shape.
struct Self1401ed420 {
    void* f00;
    int f08;
    float value;
};
float OldScreenEffectControl_QBrightness(Self1401ed420* self) { return self->value; }
}   // namespace f4m_1401ed420

// @f4 0x1401ed420
// BSTSmallArrayHeapAllocator<32>::QBuffer   bstsmallarray.inl:68
namespace f4m_1401ed430 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1401ed430 {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_QBuffer();
};

void* Cls1401ed430::BSTSmallArrayHeapAllocator_QBuffer()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace f4m_1401ed430

// @f4 0x1401ed440
// OldScreenEffectControl::QBurstAmount   oldscreeneffectcontrol.h:26
namespace f4m_1401ed450 {
// OldScreenEffectControl_QBurstAmount: float getter at offset 8.
// src: reasoned â€” movss getter shape.
struct Self1401ed450 {
    void* f00;
    float value;
};
float OldScreenEffectControl_QBurstAmount(Self1401ed450* self) { return self->value; }
}   // namespace f4m_1401ed450

// @f4 0x1401ed450
// VatsEffectTarget::QEnabledParts   vatseffectcontrol.h:78
namespace f4m_1401ed460 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

void* VatsEffectTarget_QEnabledParts(UnkObject* self) {
    return &self->unk38;
}
}   // namespace f4m_1401ed460

// @f4 0x1401ed460
// VatsEffectTarget::QHasOcclusionQueries   vatseffectcontrol.h:88
namespace f4m_1401ed470 {
struct Object
{
    uint8_t unknown000[0x88];
    uint64_t unknown088;
    uint64_t unknown090;
};

bool VatsEffectTarget_QHasOcclusionQueries(Object* object)
{
    if (object->unknown088 == 0 && object->unknown090 == 0)
        return false;
    return true;
}
}   // namespace f4m_1401ed470

// @f4 0x1401ed480
// BSTScatterTableDefaultKVStorage<unsigned int,BSFixedString>::QKey   bstscattertable.h:1615
namespace f4m_1401ed490 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey(void* self) { return self; }
}   // namespace f4m_1401ed490

// @f4 0x1401ed490
// BSTScatterTableEntry<unsigned int,BSFixedString,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1401ed4a0 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_1401ed4a0

// @f4 0x1401ed4a0
// BSGeometrySegmentData::QNumDraws   bsgeometrysegmentdata.h:291
namespace f4m_1401ed4b0 {
uint32_t BSGeometrySegmentData_QNumDraws(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x3d);
    if (value1 == 0) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x28);
        return value2;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x34);
    if (value2 > 0) {
        return 1;
    }
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x28);
    return value3;
}
}   // namespace f4m_1401ed4b0

// @f4 0x1401ed4c0
// VatsEffectTarget::QObjects   vatseffectcontrol.h:79
namespace f4m_1401ed4d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* VatsEffectTarget_QObjects(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1401ed4d0

// @f4 0x1401ed4d0
// VatsEffectTarget::QOcclusionQuery   vatseffectcontrol.h:89
namespace f4m_1401ed4e0 {
unsigned __int64 VatsEffectTarget_QOcclusionQuery(const unsigned __int64* values, int index)
{
    return values[static_cast<__int64>(index) + 17];
}
}   // namespace f4m_1401ed4e0

// @f4 0x1401ed4e0
// VatsEffectTarget::QPartLit   vatseffectcontrol.h:74
namespace f4m_1401ed4f0 {
extern char BSGeometrySegmentFlagData_SegmentBoneDisabledC[];
unsigned __int64 BSGeometrySegmentFlagData_GetSegmentBoneName(unsigned __int64, unsigned int);
void op_differs(void*, unsigned __int64);

void VatsEffectTarget_QPartLit(unsigned __int64 auiArg0, unsigned char auiArg1)
{
	unsigned __int64 r0 = BSGeometrySegmentFlagData_GetSegmentBoneName(auiArg0 + 0x38, ((unsigned char)auiArg1 << 0x10) | 0xff00);
	op_differs(BSGeometrySegmentFlagData_SegmentBoneDisabledC, r0);
}
}   // namespace f4m_1401ed4f0

// @f4 0x1401ed5b0
// BSTSmallArrayHeapAllocator<32>::Reallocate   bstsmallarray.inl:50
namespace f4m_1401ed5c0 {
// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
};

// Moves the items into a block with room for minCount (local or on the heap).  src: modding community (Buffout 4 PDB)
template <>
bool BSTSmallArrayHeapAllocator<32>::Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
{
    return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, 32);
}
}   // namespace f4m_1401ed5c0

// @f4 0x1401ed5e0
// BSTSmartPointerIntrusiveRefCount<VatsEffectTarget>::Release   bstsmartpointer.h:428
namespace f4m_1401ed5f0 {
class MemoryManager;

struct ReferencedResourceStorage1401ed5f0 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void VatsEffectTarget_dtor(ReferencedResourceStorage1401ed5f0* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_1401ed5f0(ReferencedResourceStorage1401ed5f0* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        VatsEffectTarget_dtor(resource);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_1401ed5f0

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

// @f4 0x1401ed7a0
// BSTArray<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_1401ed7b0 {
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

    void BSTArray_RemoveFast(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator_140fdee10 BSTArray_RemoveFast_2(Iterator_140fdee10 aWhere);

    Item_140fdee10* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator_140fdee10 Array_140fdee10::BSTArray_RemoveFast_2(Iterator_140fdee10 aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_RemoveFast(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace f4m_1401ed7b0

// @f4 0x1401ed810
// BSTArray<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1401ed820 {
struct Arr {
    void* data;
    uint8_t unknown8[8];
    BSTArrayBase base;
};

void BSTArray_DestructItems(Arr* arr);

// Erases len items at start, compacting the tail with MoveItems.
void BSTArray_RemoveFast(Arr* arr, uint32_t start, uint32_t len)
{
    uint32_t remaining = arr->base.size - start - len;
    uint32_t n = len;
    if (remaining < len)
        n = remaining;
    BSTArray_DestructItems(arr);
    arr->base.MoveItems(arr->data, start, arr->base.size - n, n, 8);
    arr->base.size -= len;
}
}   // namespace f4m_1401ed820

// @f4 0x1401ed8a0
// BSGeometrySegmentFlagData::SetAllSegmentBoneNames   bsgeometrysegmentdata.h:56
namespace f4m_1401ed8b0 {
class BSFixedString
{
public:
    ~BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& other) throw();
    const char* pData;
};

struct BSTScatterTableDefaultKVStorage;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class S> struct BSTScatterTableEntry;
template <class E> struct BSTScatterTableHeapAllocator;
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits;

typedef BSTScatterTableEntry<uint32_t, BSFixedString, BSTScatterTableDefaultKVStorage> SegmentEntryT;
typedef BSTScatterTableTraits<uint32_t, BSFixedString, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<SegmentEntryT>, 8> SegmentTraits;

template <class Traits>
struct BSTScatterTableKernel
{
    static void NoOpFunctor(const uint32_t& key, const BSFixedString& value) throw();
};

struct SegmentEntry
{
    uint32_t key;
    BSFixedString value;
    SegmentEntry* next;
};

class BSGeometrySegmentFlagData
{
public:
    void SetAllSegmentBoneNames(const BSFixedString& arBoneName);

    char pad00[0xc];
    uint32_t count;             // 0x0c
    uint32_t freeIndex;         // 0x10
    uint32_t freeCount;         // 0x14
    char pad18[0x10];
    SegmentEntry* entries;      // 0x28
    BSFixedString BaseBoneName; // 0x30
};

// src: PC_PDB_2019 0x1401ed8b0
void BSGeometrySegmentFlagData::SetAllSegmentBoneNames(const BSFixedString& arBoneName)
{
    BaseBoneName = arBoneName;
    SegmentEntry* e = entries;
    if (e)
    {
        uint32_t n = count;
        if (n)
        {
            do
            {
                --n;
                if (e->next)
                {
                    BSTScatterTableKernel<SegmentTraits>::NoOpFunctor(e->key, e->value);
                    e->next = 0;
                    e->value.~BSFixedString();
                }
                ++e;
            } while (n);
        }
    }
    else
        count = 0;
    freeIndex = count;
    freeCount = count;
}
}   // namespace f4m_1401ed8b0

// @f4 0x1401ed940
// BSTArray<VatsEffectTarget::GeometrySegmentState,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1401ed950 {
struct VatsEffectTarget_GeometrySegmentState;  // VatsEffectTarget::GeometrySegmentState
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator>
struct VatsEffectTarget_GeometrySegmentStateArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void VatsEffectTarget_GeometrySegmentStateArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 64  /* sizeof(VatsEffectTarget::GeometrySegmentState) */);
}
}   // namespace f4m_1401ed950

// @f4 0x1401ed980
// BSTArray<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1401ed990 {
struct BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 8  /* sizeof(BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1401ed990

// @f4 0x1401eda70
// VatsEffectTarget::UnhighlightAll   vatseffectcontrol.h:72
namespace f4m_1401eda80 {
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
unsigned __int64 BSGeometrySegmentFlagData_SetAllSegmentBoneNames(void*, void*);

void VatsEffectTarget_UnhighlightAll(Object* apThis)
{
	unsigned __int64 r0 = BSGeometrySegmentFlagData_SetAllSegmentBoneNames(&apThis->k38, BSGeometrySegmentFlagData_SegmentBoneDisabledC);
	unsigned __int64 v0 = r0;
	apThis->ua0 = 0;
}
}   // namespace f4m_1401eda80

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
