#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include "BSScrapArray.h"
#include "TESForm.h"

// @f4 0x1402e11c0
// BGSAddonNode::BGSAddonNode   bgsaddonnode.cpp:37
namespace f4m_1402e11d0 {
// addr: 0x1402e11d0
// src: RTTI (BGSAddonNode constructor)

extern void TESBoundObject_ctor(void* object);
extern void BGSModelMaterialSwap_ctor(void* swap);
extern void* DAT_142c6e338[];
extern void* DAT_142c6e678[];

struct AddonNodeData_1402e11d0
{
    uint16_t masterParticleSystemCap;
    uint8_t flags;
    uint32_t lock;
};

struct BGSAddonNode_1402e11d0
{
    void* vtableTESBoundObject;         // 00
    uint8_t unk08[0x1a - 0x08];         // 08
    uint8_t formType;                   // 1a
    uint8_t unk1b[0x68 - 0x1b];         // 1b
    void* vtableModelMaterialSwap;      // 68
    uint8_t unk70[0xa8 - 0x70];         // 70
    int32_t index;                      // a8
    uint32_t padAC;                     // ac
    void* sound;                        // b0
    void* lightData;                    // b8
    AddonNodeData_1402e11d0 nodeData;   // c0
};

BGSAddonNode_1402e11d0* BGSAddonNode_ctor(BGSAddonNode_1402e11d0* self)
{
    TESBoundObject_ctor(self);
    BGSModelMaterialSwap_ctor(&self->vtableModelMaterialSwap);
    self->vtableTESBoundObject = DAT_142c6e338;
    self->index = -1;
    self->vtableModelMaterialSwap = DAT_142c6e678;
    memset(&self->nodeData, 0, sizeof(self->nodeData));
    self->sound = 0;
    self->lightData = 0;
    self->formType = 0x61;
    return self;
}
}   // namespace f4m_1402e11d0

// @f4 0x1402e1290
// BGSAddonNode::InitializeData   bgsaddonnode.cpp:53
namespace f4m_1402e12a0 {
// Sets an addon node form's data to its defaults: no sound or light, no particle cap and no flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h.
class BGSSoundDescriptorForm;
class TESObjectLIGH;

struct ADDON_DATA
{
    uint16_t masterParticleCap;
    int8_t flags;
};

// src: RTTI (BGSAddonNode)
class BGSAddonNode
{
public:
    void BGSAddonNode_InitializeData();

    unsigned char unknown000[0xB0];
    BGSSoundDescriptorForm* sound;
    TESObjectLIGH* light;
    ADDON_DATA data;
};

void BGSAddonNode::BGSAddonNode_InitializeData()
{
    sound = 0;
    light = 0;
    data = ADDON_DATA();
}
}   // namespace f4m_1402e12a0

// @f4 0x1402e1630
// BGSAddonNode::InitItemImpl   bgsaddonnode.cpp:62
namespace f4m_1402e1640 {
class TESFile;
class BGSSoundDescriptorForm;
class TESObjectLIGH;

class TESForm
{
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);
    static TESForm* GetFormByNumericID(uint32_t formId);

    virtual ~TESForm();

    char pad08[0x10 - 0x08];
    uint32_t flags;                 // 0x10
    char pad14[0xb0 - 0x14];
};

class BGSSoundDescriptorForm : public TESForm
{
};

class TESObjectLIGH : public TESForm
{
};

namespace BGSAudio
{
    BGSSoundDescriptorForm* GetSoundDescriptor(uint32_t formId);
}

void SetDwordBitAt10Mask8(uint32_t* object, bool value) throw();

// src: RTTI (class name), virtual function slot 22
class BGSAddonNode : public TESForm
{
public:
    virtual void InitItemImpl();

    bool IsInitialized() const { return (flags >> 3) & 1; }

    union
    {
        uint32_t soundId;                   // 0xb0
        BGSSoundDescriptorForm* pSound;
    };
    union
    {
        uint32_t lightId;                   // 0xb8
        TESObjectLIGH* pLight;
    };
};

// src: PC_PDB_2019 0x1402e1640
void BGSAddonNode::InitItemImpl()
{
    if (IsInitialized())
        return;
    uint32_t uitemp = soundId;
    if (uitemp)
    {
        AddCompileIndex(uitemp, GetFile(-1));
        pSound = BGSAudio::GetSoundDescriptor(uitemp);
    }
    uitemp = lightId;
    if (uitemp)
    {
        AddCompileIndex(uitemp, GetFile(-1));
        pLight = dynamic_cast<TESObjectLIGH*>(GetFormByNumericID(uitemp));
    }
    SetDwordBitAt10Mask8((uint32_t*)this, true);
}
}   // namespace f4m_1402e1640

// @f4 0x1402e1750
// BGSAddonNode::AddAttachedMasterParticleSystemsToManager   bgsaddonnode.cpp:185
namespace f4m_1402e1760 {
struct Result0;

struct Result0
{
	char pad00[0x18];
	unsigned int u18;
};

Result0* BSXFlags_Find();
void AddOnNodeAddingVisitor_f();
void BSVisit_TraverseScenegraphNodes(unsigned __int64, void*);

void BGSAddonNode_AddAttachedMasterParticleSystemsToManager(unsigned __int64 auiArg0)
{
	Result0* r0 = BSXFlags_Find();
	Result0* v0 = r0;
	if (v0)
	{
	if (((unsigned char)(v0->u18 >> 4) & 1))
	{
	unsigned int v1 = v0->u18 >> 4;
	BSVisit_TraverseScenegraphNodes(auiArg0, AddOnNodeAddingVisitor_f);
	return;
	}
	}
}
}   // namespace f4m_1402e1760

// @f4 0x1402e1980
// BGSAddonNodeSoundHandleExtra::BGSAddonNodeSoundHandleExtra   bgsaddonnode.cpp:442
namespace f4m_1402e1990 {
// The object constructed here.  src: reasoned name
struct Object {
    void*    vtable;    // +0x00
    uint8_t  pad008[0x10];
    uint32_t field18;   // +0x18
    uint8_t  field1c;   // +0x1c
    uint8_t  field1d;   // +0x1d
    uint16_t pad1e;
};

// The base-class constructor and the derived initialiser.  src: reasoned name
extern "C" void NiExtraData_ctor(Object* self, void* arg);
extern "C" void InitAddonLoopingSound(Object* self, void* a2, void* a3);

// The derived vtable and the base-class argument.  src: reasoned name
extern "C" char DAT_142c6e6d8[];
extern "C" void* BGSAddonNodeSoundHandleExtra_pTag;

// Constructs the object and initialises it from the two arguments.
// src: reasoned name
Object* BGSAddonNodeSoundHandleExtra_ctor(Object* self, void* a2, void* a3)
{
    NiExtraData_ctor(self, BGSAddonNodeSoundHandleExtra_pTag);

    void*& vt = self->vtable;
    vt = DAT_142c6e6d8;
    self->field18 = 0xffffffff;
    self->field1c = 0;
    self->field1d = 0;

    InitAddonLoopingSound(self, a2, a3);
    return self;
}
}   // namespace f4m_1402e1990

// @f4 0x1402e1a20
// BGSAddonNodeSoundHandleExtra::InitSDM   bgsaddonnode.cpp:455
namespace f4m_1402e1a30 {
extern const char DAT_142c6e908[];
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* BGSAddonNodeSoundHandleExtra_pTag;

void* MemoryManager_Allocate(void*, uint32_t, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_ctor(void*, const char*);

void BGSAddonNodeSoundHandleExtra_InitSDM()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_Allocate(DAT_1438cc980, 8, 0, 0);
    if (result != 0) {
        BGSAddonNodeSoundHandleExtra_pTag = BSFixedString_ctor(result, DAT_142c6e908);
        return;
    }
    BGSAddonNodeSoundHandleExtra_pTag = 0;
}
}   // namespace f4m_1402e1a30

// @f4 0x1402e1e60
// BGSAddonNodeSoundHandleExtra::RevertLoopingSounds   bgsaddonnode.cpp:427
namespace f4m_1402e1e70 {
// addr: 0x1402e1e70
// src: reasoned from disassembly; PC_PDB_2019 0x1402e1e70

struct AddonLoopingSoundEntry_1402e1e70
{
    int refCount;
    void* unk08;
    void* unk10;
    void* unk18;
    float unk20;
    bool playing;
};

struct AddonLoopEntry_1402e1e70
{
    uint64_t key;
    AddonLoopingSoundEntry_1402e1e70* value;
    AddonLoopEntry_1402e1e70* next;
};

struct Iterator_1402e1e70
{
    AddonLoopEntry_1402e1e70* cur;
    AddonLoopEntry_1402e1e70* end;

    Iterator_1402e1e70(AddonLoopEntry_1402e1e70* c, AddonLoopEntry_1402e1e70* e) : cur(c), end(e) {}
    bool operator!=(const Iterator_1402e1e70& rhs) const { return cur != rhs.cur; }
    Iterator_1402e1e70& operator++()
    {
        do
        {
            ++cur;
        } while (cur < end && !cur->next);
        return *this;
    }
    AddonLoopEntry_1402e1e70* operator->() const { return cur; }
};

struct AddonLoopTable_1402e1e70
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    AddonLoopEntry_1402e1e70* sentinel;
    uint32_t unk18;
    uint32_t unk1C;
    AddonLoopEntry_1402e1e70* data;

    static bool IsSlotUnused(const AddonLoopEntry_1402e1e70* cur, const AddonLoopEntry_1402e1e70* end)
    {
        return cur < end && cur->next == 0;
    }

    Iterator_1402e1e70 Begin() const
    {
        AddonLoopEntry_1402e1e70* c = 0;
        AddonLoopEntry_1402e1e70* e = 0;
        if (data)
        {
            e = &data[capacity];
            c = data;
            while (IsSlotUnused(c, e))
                ++c;
        }
        return Iterator_1402e1e70(c, e);
    }

    Iterator_1402e1e70 End() const
    {
        return Iterator_1402e1e70(data ? &data[capacity] : 0, 0);
    }
};

extern AddonLoopTable_1402e1e70 DAT_1436e12f8;
extern BSSpinLock DAT_1458e2e90;

struct BGSAddonNodeSoundHandleExtra_1402e1e70
{
    static void BGSAddonNodeSoundHandleExtra_RevertLoopingSounds();
};

void BGSAddonNodeSoundHandleExtra_1402e1e70::BGSAddonNodeSoundHandleExtra_RevertLoopingSounds()
{
    DAT_1458e2e90.Lock();
    Iterator_1402e1e70 it = DAT_1436e12f8.Begin();
    Iterator_1402e1e70 last = DAT_1436e12f8.End();
    for (; it != last; ++it)
    {
        it->value->playing = false;
    }
    DAT_1458e2e90.Unlock();
}
}   // namespace f4m_1402e1e70

// @f4 0x1402e1f20
// `anonymous namespace'::AddOnNodeAddingVisitor   bgsaddonnode.cpp:163
namespace f4m_1402e1f30 {
struct RuntimeType
{
    const char* name;
    const RuntimeType* base;
};

struct SceneObject
{
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    virtual const RuntimeType* GetRuntimeType() const = 0;

    uint8_t sceneState[0x13c];
    uint32_t groupIndex;
};

struct ObjectGroup
{
    uint8_t groupState[0xc2];
    uint8_t flags;
};

struct GroupRegistry;
extern const RuntimeType BSValueNode_ms_RTTI;
extern GroupRegistry* DAT_1458cf080;
ObjectGroup* TESDataHandler_GetAddonNode(GroupRegistry* registry, uint32_t index);
void BGSAddonNode_AddMasterParticleSystemToManager(ObjectGroup* group, SceneObject* object);

const RuntimeType* AddOnNodeAddingVisitor_f(SceneObject* object)
{
    if (object)
    {
        const RuntimeType* type = object->GetRuntimeType();
        if (type)
        {
            do
            {
                if (type == &BSValueNode_ms_RTTI)
                {
                    ObjectGroup* group = TESDataHandler_GetAddonNode(DAT_1458cf080, object->groupIndex);
                    if (group && (group->flags & 1))
                    {
                        BGSAddonNode_AddMasterParticleSystemToManager(group, object);
                    }
                    return 0;
                }
                type = type->base;
            } while (type);
            return type;
        }
    }
    return 0;
}
}   // namespace f4m_1402e1f30

// @f4 0x1402e2310
// `anonymous namespace'::KillAddonLoopingSound   bgsaddonnode.cpp:336
namespace f4m_1402e2320 {
extern unsigned char DAT_1436e12f8[];
extern unsigned char DAT_1436e1318[];
extern unsigned char DAT_1458e2e90[];
extern unsigned char DAT_1458e2e94[];
void BSSpinLock_Lock(__int64, int);
void BSTScatterTableKernel_ConditionalRemoveAt(__int64, __int64, int, __int64, __int64);
void BSSoundHandle_Stop(__int64);
void BSCRC32_GenerateCRC(__int64, __int64, int);

void KillAddonLoopingSound_f(__int64 a0)
{
    __int64 v1002;
    __int64 v1003;
    __int64 v1017;
    unsigned int v1018;
    __int64 v1032;
    unsigned int v1033;
    __int64 v1034;
    unsigned int v1048;
    __declspec(align(16)) int v_lh2;
    __int64 v1049;
    __int64 v1050;
    __int64 v1051;
    __int64 v1052;
    unsigned int v1066;
    unsigned int v1067;
    __int64 v_lh1;
    __int64 t13;
    int v_w_rax;
    __int64 t17;
    int t19;
    v1002 = (__int64)((__int64)(a0));
    v1003 = (__int64)((__int64)(a0) + (__int64)24);
    BSSoundHandle_Stop((__int64)(v1003));
    v1017 = (__int64)((__int64)DAT_1458e2e90);
    v1018 = (unsigned int)((unsigned int)0);
    BSSpinLock_Lock((__int64)(v1017), (int)((int)(v1018)));
    v1032 = (__int64)((__int64)&v_lh2);
    v1033 = (unsigned int)((unsigned int)0);
    v1034 = (__int64)(v1002);
    BSCRC32_GenerateCRC((__int64)(v1032), (__int64)(v1034), (int)((int)(v1033)));
    v1048 = (unsigned int)(v_lh2);
    v1049 = (__int64)((__int64)(*(__int64*)DAT_1436e1318));
    v1050 = (__int64)((__int64)&v_lh1);
    v1051 = (__int64)((__int64)&a0);
    v1052 = (__int64)((__int64)DAT_1436e12f8);
    BSTScatterTableKernel_ConditionalRemoveAt((__int64)(v1052), (__int64)(v1049), (int)((int)(v1048)), (__int64)(v1051), (__int64)(v1050));
    v1066 = (unsigned int)((int)(*(int*)DAT_1458e2e94));
    v1067 = (unsigned int)(v1066 + (unsigned int)(-1));
    if (v1067 == (unsigned int)0) {
        *(int*)DAT_1458e2e90 = (int)(v1067);
        _mm_mfence();
        t13 = (__int64)((__int64)DAT_1458e2e94);
        v_w_rax = (int)_InterlockedCompareExchange((long*)(t13), (long)((int)(v1067)), (long)((int)(v1066)));
        (int)((int)(v1066)); return;
    }
    t17 = (__int64)((__int64)DAT_1458e2e94);
    t19 = (int)_InterlockedDecrement((long*)(t17));
    (int)((int)(v1066));
}
}   // namespace f4m_1402e2320

// @f4 0x1402e23d0
// `BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds'::`2'::ScoredEntry::SortFunctor   bgsaddonnode.cpp:360
namespace f4m_1402e23e0 {
struct ScoredEntry
{
    uint32_t unk00, unk04, unk08;
    float score;   // 0x0c
};

// src: reasoned name (sorts the array of ScoredEntry in BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds)
// Orders the entries by rising score.
int CompareScoredEntries(const ScoredEntry& left, const ScoredEntry& right)
{
    int result = 0;
    if (left.score > right.score)
        result = 1;
    else if (left.score < right.score)
        result = -1;
    return result;
}
}   // namespace f4m_1402e23e0

// @f4 0x1402e2420
// <lambda_a2bb76b9116bcde59ee56021df29dd47>::operator()   bgsaddonnode.cpp:378
namespace f4m_1402e2430 {
// addr: 0x1402e2430
// src: reasoned from disassembly; PC_PDB_2019 0x1402e2430
// BGSAddonNode lambda call operator

class BSScrapArrayAllocator;

struct NiPoint3_1402e2430 {
    float x;
    float y;
    float z;
};

struct BSAudioManager_1402e2430;

// BSAudioManager::GetSingleton
BSAudioManager_1402e2430* BSAudioManager_QInstance();

// BSAudioManager::GetListenerDistanceSq
float BSAudioManager_GetListenerDistanceSq(const BSAudioManager_1402e2430* self, const NiPoint3_1402e2430& point);

extern float DAT_142c48d60;

struct AddonRef_1402e2430;

struct AddonNode_1402e2430 {
    char pad00[0x08];
    AddonRef_1402e2430* pRef;
    char pad10[0x10];
    float fRadius;
};

struct AddonRef_1402e2430 {
    char pad00[0xa0];
    NiPoint3_1402e2430 position;
};

struct NearItem_1402e2430 {
    AddonNode_1402e2430* pNode;
    float fDistanceSq;
    float fRatio;
};

struct NearArray_1402e2430 {
    void* allocator;
    NearItem_1402e2430* data;
    uint32_t capacity;
    uint32_t pad014;
    BSTArrayBase base;
};

struct FarArray_1402e2430 {
    void* allocator;
    AddonNode_1402e2430** data;
    uint32_t capacity;
    uint32_t pad014;
    BSTArrayBase base;
};

struct Lambda_1402e2430 {
    NearArray_1402e2430* pNear;
    FarArray_1402e2430* pFar;
};

int lambda_a2bb76b9_op_call(Lambda_1402e2430* self, void* __formal, AddonNode_1402e2430* const& arEntry)
{
    AddonRef_1402e2430* ref = arEntry->pRef;
    float distSq = BSAudioManager_GetListenerDistanceSq(BSAudioManager_QInstance(), ref->position);
    AddonNode_1402e2430* node = arEntry;
    float ratio = distSq / node->fRadius;
    if (!(ratio > DAT_142c48d60)) {
        NearArray_1402e2430* arr = self->pNear;
        NearItem_1402e2430 item;
        item.pNode = node;
        item.fDistanceSq = distSq;
        item.fRatio = ratio;
        uint32_t index = arr->base.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(reinterpret_cast<BSScrapArrayAllocator*>(arr)), arr->capacity, 0x10);
        if (index != 0xffffffff) {
            NearItem_1402e2430* slot = &arr->data[index];
            if (slot != NULL) {
                *slot = item;
            }
        }
    } else {
        FarArray_1402e2430* arr = self->pFar;
        uint32_t index = arr->base.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(reinterpret_cast<BSScrapArrayAllocator*>(arr)), arr->capacity, 8);
        AddonNode_1402e2430** slot = &arr->data[index];
        if (slot != NULL) {
            *slot = node;
        }
    }
    return 1;
}
}   // namespace f4m_1402e2430

// @f4 0x1402e2510
// <lambda_d0d89476149af251b2e3512faba8e94b>::operator()   bgsaddonnode.cpp:412
namespace f4m_1402e2520 {
uint64_t BSSoundHandle_Stop(uint64_t);

uint32_t lambda_d0d89476_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x24);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    BSSoundHandle_Stop((value2 + 0x18));
    *reinterpret_cast<uint8_t*>(arg2 + 0x24) = 0;
    return 1;
}
}   // namespace f4m_1402e2520

// @f4 0x1402e2550
// <lambda_d0d89476149af251b2e3512faba8e94b>::<helper_func_cdecl>   bgsaddonnode.cpp:419
namespace f4m_1402e2560 {
uint64_t BSSoundHandle_Stop(uint64_t);

uint32_t lambda_d0d89476(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x24);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    BSSoundHandle_Stop((value2 + 0x18));
    *reinterpret_cast<uint8_t*>(arg1 + 0x24) = 0;
    return 1;
}
}   // namespace f4m_1402e2560

// @f4 0x1402e26e0
// ArrayPartitionRecursive<`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds'::`2'::ScoredEntry,int __cdecl(`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds'::`2'::ScoredEntry const &,`BGSAddonNodeSou   bstarrayalg.inl:49
namespace f4m_1402e26f0 {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    unsigned capacity;
};

struct ScoredEntry {
    unsigned char storage[16];
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
};

extern void BSTArrayInternal_SwapElements(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, F&, unsigned, unsigned);

typedef int ScoredOrder(const ScoredEntry&, const ScoredEntry&);

template <>
// src: PC_PDB_2019 0x1402e26f0
unsigned ArrayPartitionRecursive(BSTArray<ScoredEntry, BSScrapArrayAllocator>& arArray,
                                 ScoredOrder& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ScoredEntry& pivot = arArray[aiLowIndex];
    unsigned char temporary[sizeof(ScoredEntry)];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last)
            BSTArrayInternal_SwapElements(&arArray[left], &arArray[last], temporary, sizeof(temporary));
    }
    BSTArrayInternal_SwapElements(&arArray[aiLowIndex], &arArray[last], temporary, sizeof(temporary));
    return last;
}
}   // namespace f4m_1402e26f0

// @f4 0x1402e27d0
// ArrayQuickSortRecursive<`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds'::`2'::ScoredEntry,int __cdecl(`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds'::`2'::ScoredEntry const &,`BGSAddonNodeSou   bstarrayalg.inl:75
namespace f4m_1402e27e0 {
struct SortEntry
{
    const void* key;
    void* value;
};

struct ArrayStorage
{
    void* allocator;
    SortEntry* entries;
    uint32_t capacity;
};

struct SortableArray
{
    ArrayStorage storage;
    uint32_t size;
};

typedef int32_t (*EntryComparison)(const SortEntry* left, const SortEntry* right);

uint32_t ArrayPartitionRecursive_f(SortableArray* array, EntryComparison compare, uint32_t first, uint32_t last);

void ArrayQuickSortRecursive_f(SortableArray* array, EntryComparison compare, uint32_t first, uint32_t last)
{
    while (first < last)
    {
        const uint32_t pivot = ArrayPartitionRecursive_f(array, compare, first, last);
        if (pivot > 0)
        {
            ArrayQuickSortRecursive_f(array, compare, first, pivot - 1);
        }

        if (pivot >= array->size - 1)
        {
            break;
        }
        first = pivot + 1;
    }
}
}   // namespace f4m_1402e27e0

// @f4 0x1402e29e0
// BSTArray<`anonymous namespace'::AddonLoopingSoundEntry *,BSScrapArrayAllocator>::ForEach<<lambda_d0d89476149af251b2e3512faba8e94b> >   bstarray.h:700
namespace f4m_1402e29f0 {
// addr: 0x1402e29f0
// src: reasoned names from call pattern

extern "C" void BSSoundHandle_Stop(void* soundHandle);

struct SoundNode_1402e29f0 {
    unsigned char pad00[0x18];
    unsigned char soundHandle[0x10];
};

struct LoopingSoundEntry_1402e29f0 {
    unsigned char pad00[0x10];
    SoundNode_1402e29f0* node;
    unsigned char pad18[0x0C];
    bool playing;
};

struct EntryArray_1402e29f0 {
    void* heap;
    LoopingSoundEntry_1402e29f0** data;
    unsigned int capacity;
    unsigned int pad14;
    unsigned int size;
};

// Stops every looping sound that is still flagged as playing.
int BSTArray_ForEach(EntryArray_1402e29f0* arr) {
    LoopingSoundEntry_1402e29f0** it = arr->size == 0 ? 0 : arr->data;
    LoopingSoundEntry_1402e29f0** last = arr->size == 0 ? 0 : arr->data + arr->size;
    for (; it != last; ++it) {
        LoopingSoundEntry_1402e29f0* entry = *it;
        if (entry->playing) {
            BSSoundHandle_Stop(entry->node->soundHandle);
            entry->playing = false;
        }
    }
    return 1;
}
}   // namespace f4m_1402e29f0

// @f4 0x1402e2aa0
// BSTScatterTableBase<BSTScatterTableTraits<BGSAddonNodeSoundHandleExtra *,BSTSmartPointer<`anonymous namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage   bstscattertable.h:1505
namespace f4m_1402e2ab0 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(const F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

struct BSTSmartPointerIntrusiveRefCount
{
};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    T* pObject;
};

class BGSAddonNodeSoundHandleExtra;
namespace
{
    // src: reasoned names (only the flag at +0x24 is used here)
    struct AddonLoopingSoundEntry
    {
        char cEntryData[0x24];
        bool bActive;
    };

    // The lambda passed to ForEach: clear every entry's flag.
    struct ClearActiveFunctor
    {
        BSContainer::ForEachResult operator()(BGSAddonNodeSoundHandleExtra* const&, const BSTSmartPointer<AddonLoopingSoundEntry>& arspEntry) const
        {
            arspEntry->bActive = false;
            return BSContainer::kContinue;
        }
    };
}

typedef BSTScatterTableBase<BSTScatterTableTraits<BGSAddonNodeSoundHandleExtra*, BSTSmartPointer<AddonLoopingSoundEntry>, BSTScatterTableDefaultKVStorage,
                                                  BSTScatterTableDefaultHashPolicy<BGSAddonNodeSoundHandleExtra*>,
                                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSAddonNodeSoundHandleExtra*, BSTSmartPointer<AddonLoopingSoundEntry>, BSTScatterTableDefaultKVStorage> >,
                                                  8> >
    LoopingSoundTable;

// BSTScatterTableBase<...>::ForEachImpl<lambda>; a lambda type cannot be named in a matching symbol,
// so the instantiation is written out here.
// src: PC_PDB_2019 0x1402e2ab0
void BSTScatterTableBase_ForEachImpl(const LoopingSoundTable* apTable, const ClearActiveFunctor& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace f4m_1402e2ab0

// @f4 0x1402e2b20
// BSTScatterTableBase<BSTScatterTableTraits<BGSAddonNodeSoundHandleExtra *,BSTSmartPointer<`anonymous namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage   bstscattertable.h:1505
namespace f4m_1402e2b30 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
struct BSTSmartPointerIntrusiveRefCount;

// A pointer that holds a reference on its object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

    T* ptr;
};

// The extra data that holds an addon node's sound.  src: RTTI
class BGSAddonNodeSoundHandleExtra;

namespace {
// A looping addon node sound.  src: modding community (Buffout 4 PDB, name)
struct AddonLoopingSoundEntry;
}

// A hash table: addon node sounds to looping sounds.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class AddonSoundTable {
public:
    struct Entry {
        BGSAddonNodeSoundHandleExtra* key;
        BSTSmartPointer<AddonLoopingSoundEntry> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_a2bb76b9116bcde59ee56021df29dd47_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_2(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_a2bb76b9116bcde59ee56021df29dd47_: the work done on each entry (its type has no name in C++).
struct Worka2bb76b9 {
    // _lambda_a2bb76b9116bcde59ee56021df29dd47_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult lambda_a2bb76b9_op_call(BGSAddonNodeSoundHandleExtra* key, BSTSmartPointer<AddonLoopingSoundEntry>& value);

    BSContainer::ForEachResult operator()(BGSAddonNodeSoundHandleExtra*& key, BSTSmartPointer<AddonLoopingSoundEntry>& value) { return lambda_a2bb76b9_op_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void AddonSoundTable::BSTScatterTableBase_ForEachImpl_2<Worka2bb76b9>(Worka2bb76b9& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1402e2b30

// @f4 0x1402e2d40
// QuickSort<`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds'::`2'::ScoredEntry,int __cdecl(`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds'::`2'::ScoredEntry const &,`BGSAddonNodeSoundHandleExtra:   bstarrayalg.inl:99
namespace f4m_1402e2d50 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_f(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_f(list, context, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                ArrayQuickSortRecursive_f(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_1402e2d50

// @f4 0x1402e2dc0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSAddonNodeSoundHandleExtra *,BSTSmartPointer<`anonymous namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStora   bstscattertable.h:438
namespace f4m_1402e2dd0 {
struct InnerNi_1402e2dd0 {
    virtual ~InnerNi_1402e2dd0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct RefObj_1402e2dd0 {
    volatile long refCount;
    uint32_t unk04;
    InnerNi_1402e2dd0* inner;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
}

struct SmartPtr_1402e2dd0 {
    RefObj_1402e2dd0* ptr;

    __forceinline SmartPtr_1402e2dd0& operator=(const SmartPtr_1402e2dd0& other) {
        RefObj_1402e2dd0* old = ptr;
        RefObj_1402e2dd0* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                InnerNi_1402e2dd0* in = old->inner;
                if (in && _InterlockedDecrement(&in->refCount) == 0) {
                    in->DeleteThis();
                }
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_1402e2dd0(const SmartPtr_1402e2dd0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_1402e2dd0 {
    uint64_t key;
    SmartPtr_1402e2dd0 value;
    ScatterEntry_1402e2dd0* next;
    ScatterEntry_1402e2dd0(const uint64_t& newKey, const SmartPtr_1402e2dd0& newValue, ScatterEntry_1402e2dd0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1402e2dd0;
extern ScatterEntry_1402e2dd0* BSTScatterTableKernel_GetNewEntry(ScatterTable_1402e2dd0* table, ScatterEntry_1402e2dd0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1402e2dd0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1402e2dd0* sentinel;
    bool SetAt(ScatterEntry_1402e2dd0* entries, uint32_t hash, const uint64_t* key, const SmartPtr_1402e2dd0* value);
};

// src: PC_PDB_2019 0x1402e2dd0
bool ScatterTable_1402e2dd0::SetAt(ScatterEntry_1402e2dd0* entries, uint32_t hash, const uint64_t* key, const SmartPtr_1402e2dd0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1402e2dd0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1402e2dd0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1402e2dd0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1402e2dd0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1402e2dd0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1402e2dd0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1402e2dd0), entry, sizeof(ScatterEntry_1402e2dd0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1402e2dd0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402e2dd0

// @f4 0x1402e3190
// BSScrapArray<`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds'::`2'::ScoredEntry>::BSScrapArray<`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds'::`2'::ScoredEntry>   bsscraparray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1402e31a0 {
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
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_ctor_2(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 16);
    return storage;
}
}   // namespace f4m_1402e31a0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1402e3270
// BSTArray<`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds'::`2'::ScoredEntry,BSScrapArrayAllocator>::BSTArray<`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds'::`2'::ScoredEntry,BSScrapArrayAlloca   bstarray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1402e3280 {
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
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor_2(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 16);
    return storage;
}
}   // namespace f4m_1402e3280
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1402e3520
// BSScrapArray<`anonymous namespace'::AddonLoopingSoundEntry *>::~BSScrapArray<`anonymous namespace'::AddonLoopingSoundEntry *>
namespace f4m_1402e3530 {
struct Anonymous_namespace_AddonLoopingSoundEntry;  // `anonymous_namespace'::AddonLoopingSoundEntry
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<`anonymous_namespace'::AddonLoopingSoundEntry*, BSScrapArrayAllocator>
struct Anonymous_namespace_AddonLoopingSoundEntryPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void Anonymous_namespace_AddonLoopingSoundEntryPtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1402e3530

// @f4 0x1402e3550
// BSScrapArray<`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds'::`2'::ScoredEntry>::~BSScrapArray<`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds'::`2'::ScoredEntry>
namespace f4m_1402e3560 {
struct BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntry;  // `BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds(void)'::`2'::ScoredEntry
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds(void)'::`2'::ScoredEntry, BSScrapArrayAllocator>
struct BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntryArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntryArrayScrap::BSScrapArray()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1402e3560

// @f4 0x1402e35b0
// BSTArray<`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds'::`2'::ScoredEntry,BSScrapArrayAllocator>::~BSTArray<`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds'::`2'::ScoredEntry,BSScrapArrayAlloc   bstarray.inl:155
namespace f4m_1402e35c0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1402e35c0

// @f4 0x1402e3cc0
// BSTArray<`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds'::`2'::ScoredEntry,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1402e3cd0 {
// `BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds(void)'::`2'::ScoredEntry
struct BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntry {
    uint64_t value0;
    uint64_t value1;
};
class ScrapHeap;

// BSTArray<`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds(void)'::`2'::ScoredEntry, BSScrapArrayAllocator>
struct BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntryArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntry& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntryArrayScrap::Add(const BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntry& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntry));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntry*>(data)[index]) BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntry(item);
    }
    return index;
}
}   // namespace f4m_1402e3cd0

// @f4 0x1402e3d70
// BSTArray<`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds'::`2'::ScoredEntry,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1402e3d80 {
struct BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntry;  // `BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds(void)'::`2'::ScoredEntry
class ScrapHeap;

// BSTArray<`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds(void)'::`2'::ScoredEntry, BSScrapArrayAllocator>
struct BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntryArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntryArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds(void)'::`2'::ScoredEntry) */);
}
}   // namespace f4m_1402e3d80

// @f4 0x1402e3e70
// BSTArray<`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds'::`2'::ScoredEntry,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1402e3e80 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1402e3e80

// @f4 0x1402e41e0
// BSTArray<`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds'::`2'::ScoredEntry,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1402e41f0 {
struct DispatchView1402e41f0 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView1402e41f0* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve_2(void* self, uint32_t index)
{
    DispatchView1402e41f0 view = { DAT_142c49db8, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, index, 0x10);
}
}   // namespace f4m_1402e41f0

// @f4 0x1402e4870
// BSTArray<`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds'::`2'::ScoredEntry,BSScrapArrayAllocator>::Swap   bstarray.inl:1300
namespace f4m_1402e4880 {
// A sixteen-byte element in the array.
struct Item16 {
    uint64_t v0;
    uint64_t v1;
};

// Container with a spin lock word ahead of the element storage.
struct Array16 {
    BSSpinLock lock;
    Item16* data;
};

// Exchanges two elements through a caller-supplied scratch buffer.
extern "C" void BSTArrayInternal_SwapElements(void* a, void* b, void* scratch, uint32_t itemSize);

// Swaps the two elements addressed by the given indices.  src: reasoned from
// the 16-byte stride, the spin-lock container layout and the swap helper call.
void SwapElements16(Array16* self, uint32_t i, uint32_t j) {
    Item16 scratch;
    BSTArrayInternal_SwapElements(&self->data[i], &self->data[j], &scratch, sizeof(Item16));
}
}   // namespace f4m_1402e4880

// @f4 0x1402e48b0
// BSTArrayInternal::SwapItems<`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds'::`2'::ScoredEntry,16>::Swap   bstarray.inl:1231
namespace f4m_1402e48c0 {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_Swap(Arg* a, Arg* b)
{
    Scratch scratch;
    BSTArrayInternal_SwapElements(a, b, &scratch, 16);
}
}   // namespace f4m_1402e48c0

// @f4 0x1429c0e70
// `dynamic initializer for 'BGSAddonNodeSoundHandleExtra::ms_RTTI''   bgsaddonnode.cpp:436
namespace f4m_1429c0e80 {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BGSAddonNodeSoundHandleExtra_ms_RTTI;
extern uint8_t NiExtraData_ms_RTTI;
}

// src: string BGSAddonNodeSoundHandleExtra; registers this Gamebryo type.
void RegisterType_BGSAddonNodeSoundHandleExtra()
{
    NiRTTI_ctor(&BGSAddonNodeSoundHandleExtra_ms_RTTI, "BGSAddonNodeSoundHandleExtra", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_1429c0e80

// @f4 0x1429c0e90
// `anonymous namespace'::`dynamic initializer for 'AddonLoopLock''   bgsaddonnode.cpp:289
namespace f4m_1429c0ea0 {
extern int DAT_1458e2e94;

void init_AddonLoopLock()
{
    DAT_1458e2e94 = 0;
}
}   // namespace f4m_1429c0ea0

// @f4 0x1429c0ea0
// `anonymous namespace'::`dynamic initializer for 'AddonLoopingSoundMap''   bgsaddonnode.cpp:290
namespace f4m_1429c0eb0 {
void destroy_AddonLoopingSoundMap();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_AddonLoopingSoundMap()
{
    atexit_f(destroy_AddonLoopingSoundMap);
}
}   // namespace f4m_1429c0eb0

// @f4 0x1429c0eb0
// `anonymous namespace'::`dynamic initializer for 'sAddOnFactory''   bgsaddonnode.cpp:32
namespace f4m_1429c0ec0 {
extern void* sAddOnFactory_f;
extern void* DAT_142c6e898[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sAddOnFactory();
int atexit_f(void (*apFunc)());

void init_sAddOnFactory()
{
	IFormFactory_RegisterFormFactory(0x61, &sAddOnFactory_f);
	sAddOnFactory_f = DAT_142c6e898;
	atexit_f(destroy_sAddOnFactory);
}
}   // namespace f4m_1429c0ec0

// @f4 0x142b62740
// `anonymous namespace'::`dynamic atexit destructor for 'AddonLoopingSoundMap''
namespace f4m_142b62750 {
extern unsigned char DAT_1436e12f8[];
void BSTScatterTableBase_KillTable(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor(void*);
void BSTScatterTableKernel_NoOpFunctor();

void destroy_AddonLoopingSoundMap()
{
    BSTScatterTableBase_KillTable(DAT_1436e12f8, BSTScatterTableKernel_NoOpFunctor, 1);
    BSTScatterTableKernel_dtor(DAT_1436e12f8);
}
}   // namespace f4m_142b62750
