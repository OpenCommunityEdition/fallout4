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

// @f4 0x1402e1230
// BGSAddonNode::~BGSAddonNode   bgsaddonnode.cpp:46
namespace f4m_1402e1240 {
extern "C" void* DAT_142c6e338;
extern "C" void* DAT_142c6e678;
extern "C" void* DAT_1458cf080;
extern "C" void TESDataHandler_RemoveAddonNode(void* a, void* b);
extern "C" void BGSModelMaterialSwap_dtor(void* self);
extern "C" void TESBoundObject_dtor(void* self);

struct BGSAddonNode_1402e1240 {
    void* vtable;
    uint64_t unk08[12];
    void* vtable68;
};

extern "C" void BGSAddonNode_dtor(BGSAddonNode_1402e1240* self)
{
    self->vtable = &DAT_142c6e338;
    self->vtable68 = &DAT_142c6e678;
    void* p = DAT_1458cf080;
    if (p != nullptr) {
        TESDataHandler_RemoveAddonNode(p, self);
    }
    BGSModelMaterialSwap_dtor(&self->vtable68);
    TESBoundObject_dtor(self);
}
}   // namespace f4m_1402e1240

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

// @f4 0x1402e19f0
// BGSAddonNodeSoundHandleExtra::~BGSAddonNodeSoundHandleExtra   bgsaddonnode.cpp:447
namespace f4m_1402e1a00 {
extern void* DAT_142c6e6d8[];
void KillAddonLoopingSound_f(void* apThis);
void NiExtraData_dtor(void* apThis);

void BGSAddonNodeSoundHandleExtra_dtor(void** apThis)
{
	*apThis = DAT_142c6e6d8;
	KillAddonLoopingSound_f(apThis);
	NiExtraData_dtor(apThis);
}
}   // namespace f4m_1402e1a00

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

// @f4 0x1402e1a90
// BGSAddonNodeSoundHandleExtra::KillSDM   bgsaddonnode.cpp:464
namespace f4m_1402e1aa0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* BGSAddonNodeSoundHandleExtra_pTag;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);

void BGSAddonNodeSoundHandleExtra_KillSDM()
{
    void* value = BGSAddonNodeSoundHandleExtra_pTag;
    if (value != 0) {
        BSFixedString_dtor(value);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value, 0);
    }
    BGSAddonNodeSoundHandleExtra_pTag = 0;
}
}   // namespace f4m_1402e1aa0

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

// @f4 0x1402e1f90
// `anonymous namespace'::PlayAddonLoopingSound   bgsaddonnode.cpp:298
namespace f4m_1402e1fa0 {
struct Object_1402e1fa0
{
    char pad00[0x20];
    char member[1];             // 0x20
};

struct Manager_1402e1fa0
{
    char unknown[1];
};

struct Context_1402e1fa0
{
    char unknown[1];
};

Manager_1402e1fa0* BSAudioManager_QInstance();
void BSAudioManager_GetSoundHandle(Manager_1402e1fa0* manager, Context_1402e1fa0* context, void* member, float value, int flags, void* extra);
void BSSoundHandle_SetObjectToFollow(Context_1402e1fa0* context, void* other);
bool BSSoundHandle_Play(Context_1402e1fa0* context);

bool PlayAddonLoopingSound_f(Context_1402e1fa0* context, Object_1402e1fa0* object, float value, void* other)
{
    BSAudioManager_GetSoundHandle(BSAudioManager_QInstance(), context, object ? object->member : 0, value, 0x10, 0);
    BSSoundHandle_SetObjectToFollow(context, other);
    return BSSoundHandle_Play(context);
}
}   // namespace f4m_1402e1fa0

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

// @f4 0x1402e2600
// <lambda_ce3402faa505dbc3c101c9212507c8f3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402e2610 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_ce3402fa_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402e2610

// @f4 0x1402e2690
// <lambda_21809acd29384e52ff2622782f59b05d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402e26a0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_21809acd_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402e26a0

// @f4 0x1402e26b0
// <lambda_21809acd29384e52ff2622782f59b05d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402e26c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_21809acd(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402e26c0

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

// @f4 0x1402e2860
// BSCRC32::CRC<BGSAddonNodeSoundHandleExtra *>   bscrc32.h:107
namespace f4m_1402e2870 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1402e2870

// @f4 0x1402e2880
// BSCRC32::CRC<BGSAddonNodeSoundHandleExtra *>   bscrc32.h:96
namespace f4m_1402e2890 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_2(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_1402e2890

// @f4 0x1402e28a0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSAddonNodeSoundHandleExtra *,BSTSmartPointer<`anonymous namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStora   bstscattertable.h:606
namespace f4m_1402e28b0 {
struct ScatterTableEntry1402e28b0
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry1402e28b0* next;
};

extern void BSTScatterTableEntry_dtor(ScatterTableEntry1402e28b0* entry);   // entry destructor

struct ScatterTable1402e28b0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1402e28b0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_1402e28b0(ScatterTable1402e28b0* table, ScatterTableEntry1402e28b0* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1402e28b0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1402e28b0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1402e28b0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        BSTScatterTableEntry_dtor(entry);
                    } else {
                        BSTScatterTableEntry_dtor(entry);
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1402e28b0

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

// @f4 0x1402e2bc0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSAddonNodeSoundHandleExtra *,BSTSmartPointer<`anonymous namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStora   bstscattertable.h:342
namespace f4m_1402e2bd0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_1402e2bd0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt(HashTableHeader_1402e2bd0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1402e2bd0

// @f4 0x1402e2c30
// BSTScatterTableBase<BSTScatterTableTraits<BGSAddonNodeSoundHandleExtra *,BSTSmartPointer<`anonymous namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage   bstscattertable.h:962
namespace f4m_1402e2c40 {
typedef uint64_t vfunc_t(...);

class MemoryManager;
void BSTScatterTableBase_KillTable(int64_t a1,vfunc_t *a2,char a3);
class MemoryManager {
    friend void BSTScatterTableBase_KillTable(int64_t a1,vfunc_t *a2,char a3);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline uint32_t decref_21(int64_t * v1, int64_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v3 + 8))(v3);
    }
    return count;
}

void BSTScatterTableBase_KillTable(int64_t a1,vfunc_t *a2,char a3)
{
    int64_t *v1;
    int *v2;
    int64_t *v3;
    uint8_t *v4;
    int v5;
    int64_t v6;

    v6 = *(int64_t *)(a1 + 0x20);
    if (v6 != 0) {
        v5 = *(int *)(a1 + 4);
        while (v5 != 0) {
            v5 = v5 + -1;
            if (*(int64_t *)(v6 + 0x10) != 0) {
                ((void (*)(int64_t, int64_t))(a2))(v6,v6 + 8);
                v2 = *(int **)(v6 + 8);
                *(uint64_t *)(v6 + 0x10) = 0;
                if (v2 != (int *)0x0) {
                    if (_InterlockedDecrement((long *)&*v2) == 0) {
                        v3 = *(int64_t **)(v2 + 2);
                        if (v3 != (int64_t *)0x0) {
                            v1 = v3 + 1;
                            decref_21(v1, v3);
                        }
                        if (DAT_1438cce00 != 2) {
                            MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
                        }
                        ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)((uint8_t *)(v2)), false);
                    }
                }
            }
            v6 = v6 + 0x18;
        }
        if (a3 != '\0') {
            v4 = *(uint8_t **)(a1 + 0x20);
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(v4), false);
            *(uint32_t *)(a1 + 4) = 0;
            *(uint64_t *)(a1 + 0x20) = 0;
        }
    }
    else {
        *(uint32_t *)(a1 + 4) = 0;
    }
    *(uint32_t *)(a1 + 8) = *(uint32_t *)(a1 + 4);
    *(uint32_t *)(a1 + 0xc) = *(uint32_t *)(a1 + 4);
    return;
}
}   // namespace f4m_1402e2c40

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

// @f4 0x1402e2fc0
// BSTScatterTableBase<BSTScatterTableTraits<BGSAddonNodeSoundHandleExtra *,BSTSmartPointer<`anonymous namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage   bstscattertable.h:1058
namespace f4m_1402e2fd0 {
struct SharedValue;

struct ValuePointer
{
    SharedValue* value;
};

struct Bucket
{
    uint64_t key;
    ValuePointer value;
    Bucket* next;
};

struct ValueMap
{
    uint32_t mutationState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    Bucket* chainEnd;
    void* allocator;
    Bucket* buckets;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(ValueMap* map, Bucket* buckets, uint32_t hash, const uint64_t& key,
                   const ValuePointer& value, bool* inserted);
void BSTScatterTableBase_Rehash(ValueMap* map);

inline uint32_t HashKey(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl(ValueMap* map, const uint64_t& key, const ValuePointer& value, bool* inserted)
{
    const uint32_t hash = HashKey(key);
    while (!BSTScatterTableKernel_SetAt(map, map->buckets, hash, key, value, inserted))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1402e2fd0

// @f4 0x1402e3050
// BSVisit::TraverseScenegraphNodes<enum BSVisit::BSVisitControl __cdecl(NiAVObject *)>   bsnodevisitation.h:92
namespace f4m_1402e3060 {
namespace BSVisit
{
    enum BSVisitControl
    {
        Continue = 0,
        Stop = 1,
        SkipChildren = 2
    };
}

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

typedef BSVisit::BSVisitControl (__cdecl *ScenegraphVisitor)(NiAVObject*);

BSVisit::BSVisitControl BSVisit_TraverseScenegraphNodes(NiAVObject* ap3D, ScenegraphVisitor visitor);

BSVisit::BSVisitControl BSVisit_TraverseScenegraphNodes(NiAVObject* ap3D, ScenegraphVisitor visitor)
{
    BSVisit::BSVisitControl result = BSVisit::Continue;
    if (ap3D)
    {
        NiNode* node = ap3D->IsNode();
        if (node)
        {
            result = visitor(node);
            if (result == BSVisit::SkipChildren)
            {
                result = BSVisit::Continue;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != BSVisit::Stop; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402e3060

// @f4 0x1402e3120
// BSScrapArray<`anonymous namespace'::AddonLoopingSoundEntry *>::BSScrapArray<`anonymous namespace'::AddonLoopingSoundEntry *>   bsscraparray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1402e3130 {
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
}   // namespace f4m_1402e3130
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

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

// @f4 0x1402e3200
// BSTArray<`anonymous namespace'::AddonLoopingSoundEntry *,BSScrapArrayAllocator>::BSTArray<`anonymous namespace'::AddonLoopingSoundEntry *,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1402e3210 {
// The scrap heap a scratch array takes its blocks from.
class ScrapHeap;

void* BSTArrayBase_ctor(uint32_t* size);
bool BSTArrayBase_InitialReserve(uint32_t* size, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t capacity, uint32_t itemSize);

// An array of pointers taken from a scrap heap.
class PointerScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

// Builds an empty array with room for the requested number of items and returns it.
PointerScrapArray* BSTArray_ctor(PointerScrapArray* array, uint32_t capacity)
{
    array->heap = nullptr;
    array->data = nullptr;
    array->capacity = 0;
    BSTArrayBase_ctor(&array->size);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    BSTArrayBase_InitialReserve(&array->size, &functor, capacity, 0x8);
    return array;
}
}   // namespace f4m_1402e3210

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

// @f4 0x1402e3450
// ConcreteFormFactory<BGSAddonNode,97>::ConcreteFormFactory<BGSAddonNode,97>   tesform.h:206
namespace f4m_1402e3460 {
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char DAT_142c6e848[];

uint64_t ConcreteFormFactory_ctor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c6e848);
    IFormFactory_RegisterFormFactory(0x61, arg1);
    return arg1;
}
}   // namespace f4m_1402e3460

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

// @f4 0x1402e3580
// BSTArray<`anonymous namespace'::AddonLoopingSoundEntry *,BSScrapArrayAllocator>::~BSTArray<`anonymous namespace'::AddonLoopingSoundEntry *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1402e3590 {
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

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1402e3590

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

// @f4 0x1402e3680
// BSTScatterTableDefaultKVStorage<BGSAddonNodeSoundHandleExtra *,BSTSmartPointer<`anonymous namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<BGSAd
namespace f4m_1402e3690 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1402e3690 {
    uint8_t unk00[8];
    void* unk08;
};

struct RefCounted_1402e3690 {
    volatile long refCount;
    uint32_t unk04;
    void* unk08;
};

struct RefCounted2_1402e3690 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor(Cls_1402e3690* self)
{
    RefCounted_1402e3690* rbx = static_cast<RefCounted_1402e3690*>(self->unk08);
    if (rbx == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&rbx->refCount) != 0) {
        return;
    }
    RefCounted2_1402e3690* rcx = static_cast<RefCounted2_1402e3690*>(rbx->unk08);
    if (rcx != nullptr) {
        if (_InterlockedDecrement(&rcx->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx);
        }
    }
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
}
}   // namespace f4m_1402e3690

// @f4 0x1402e36f0
// BSTScatterTableEntry<BGSAddonNodeSoundHandleExtra *,BSTSmartPointer<`anonymous namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEn   bstscattertable.h:73
namespace f4m_1402e3700 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1402e3700 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

struct RefCounted_1402e3700 {
    volatile long refCount;
    uint32_t unk04;
    void* unk08;
};

struct RefCounted2_1402e3700 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void BSTScatterTableEntry_dtor(Cls_1402e3700* self)
{
    RefCounted_1402e3700* rbx = static_cast<RefCounted_1402e3700*>(self->unk08);
    self->unk10 = nullptr;
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            RefCounted2_1402e3700* inner = static_cast<RefCounted2_1402e3700*>(rbx->unk08);
            if (inner != nullptr) {
                if (_InterlockedDecrement(&inner->refCount) == 0) {
                    void** vtbl = *reinterpret_cast<void***>(inner);
                    reinterpret_cast<void(*)(void*)>(vtbl[1])(inner);
                }
            }
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
        }
    }
}
}   // namespace f4m_1402e3700

// @f4 0x1402e3770
// BSTScatterTableKernel<BSTScatterTableTraits<BGSAddonNodeSoundHandleExtra *,BSTSmartPointer<`anonymous namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStora   bstscattertable.h:753
namespace f4m_1402e3780 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor()
{
}
}   // namespace f4m_1402e3780

// @f4 0x1402e3780
// BSTSmartPointer<`anonymous namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<`anonymous namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_1402e3790 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_1402e3790 {
    volatile long refCount;
    uint8_t unk04[4];
    void* unk08;
};

struct Inner_1402e3790 {
    void** vtable;
    volatile long refCount;
};

extern "C" void BSTSmartPointer_dtor(RefCounted_1402e3790** self)
{
    RefCounted_1402e3790* ptr = *self;
    if (ptr != nullptr) {
        if (_InterlockedDecrement(&ptr->refCount) == 0) {
            Inner_1402e3790* inner = static_cast<Inner_1402e3790*>(ptr->unk08);
            if (inner != nullptr) {
                if (_InterlockedDecrement(&inner->refCount) == 0) {
                    reinterpret_cast<void(*)(Inner_1402e3790*)>(inner->vtable[1])(inner);
                }
            }
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
        }
    }
}
}   // namespace f4m_1402e3790

// @f4 0x1402e37f0
// ConcreteFormFactory<BGSAddonNode,97>::~ConcreteFormFactory<BGSAddonNode,97>   tesform.h:207
namespace f4m_1402e3800 {
class TESForm;
class BGSAddonNode;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSAddonNode, 97>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(97);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1402e3800

// @f4 0x1402e3880
// BSTSmartPointer<`anonymous namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1402e3890 {
struct RefObject
{
    long refCount;
};

struct RefPtr
{
    RefObject* object;
};

void BSTSmartPointerIntrusiveRefCount_Release(RefObject* object);

RefPtr* BSTSmartPointer_op_assign(RefPtr* self, RefPtr* source)
{
    RefObject* newObject = source->object;
    RefObject* oldObject = self->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        self->object = newObject;
        BSTSmartPointerIntrusiveRefCount_Release(oldObject);
    }
    return self;
}
}   // namespace f4m_1402e3890

// @f4 0x1402e3990
// BSTScatterTableEntry<BGSAddonNodeSoundHandleExtra *,BSTSmartPointer<`anonymous namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting d
namespace f4m_1402e39a0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSTScatterTableEntry_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSTScatterTableEntry_scalar_deleting_destructor(Obj* self, int flag)
{
    BSTScatterTableEntry_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1402e39a0

// @f4 0x1402e39f0
// ConcreteFormFactory<BGSAddonNode,97>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402e3a00 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSAddonNode;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSAddonNode, 97>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSAddonNode, 97>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSAddonNode, 97>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402e3a00
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402e3a60
// ConcreteObjectFormFactory<BGSAddonNode,97,41,6>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402e3a70 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSAddonNode;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSAddonNode, 97>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSAddonNode, 97>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSAddonNode, 97>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402e3a70
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402e3ad0
// `anonymous namespace'::AddonLoopingSoundEntry::`scalar deleting destructor'
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_1402e3ae0 {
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

uint8_t* AddonLoopingSoundEntry_scalar_deleting_destructor(uint8_t* object, unsigned int flags)
{
    NiRefObject* referenced = *reinterpret_cast<NiRefObject**>(object + 0x8);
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
}   // namespace f4m_1402e3ae0
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1402e3b40
// BGSAddonNode::`scalar deleting destructor'
namespace f4m_1402e3b50 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x60];
    void* m68; // +0x68
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c6e338[];
extern unsigned char DAT_142c6e678[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_1458cf080;
void* BGSModelMaterialSwap_dtor(void*);
void* TESDataHandler_RemoveAddonNode(void*, void*);
void* TESBoundObject_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSAddonNode_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142c6e338;
    apArg1->m68 = DAT_142c6e678;
    if (DAT_1458cf080 != 0)
    {
        TESDataHandler_RemoveAddonNode(DAT_1458cf080, apArg1);
    }
    BGSModelMaterialSwap_dtor(&apArg1->m68);
    TESBoundObject_dtor(apArg1);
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
}   // namespace f4m_1402e3b50

// @f4 0x1402e3be0
// BGSAddonNodeSoundHandleExtra::`scalar deleting destructor'
namespace f4m_1402e3bf0 {
void KillAddonLoopingSound_f(void* object);
extern const void* const DAT_142c6e6d8[];
void NiExtraData_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BGSAddonNodeSoundHandleExtra; REASONED destroys the object and conditionally releases its storage.
void* DeleteBGSAddonNodeSoundHandleExtra(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c6e6d8;
    KillAddonLoopingSound_f(object);
    NiExtraData_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402e3bf0

// @f4 0x1402e3c60
// BSTArray<`anonymous namespace'::AddonLoopingSoundEntry *,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_1402e3c70 {
// src: modding community (Buffout 4 PDB; in an unnamed namespace)
namespace {
class AddonLoopingSoundEntry;
}

class ScrapHeap;

// BSTArray<AddonLoopingSoundEntry*, BSScrapArrayAllocator>
struct AddonLoopingSoundEntryPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(AddonLoopingSoundEntry*&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t AddonLoopingSoundEntryPtrArrayScrap::Add(AddonLoopingSoundEntry*&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(AddonLoopingSoundEntry*));
    new (&static_cast<AddonLoopingSoundEntry**>(data)[index]) AddonLoopingSoundEntry*(static_cast<AddonLoopingSoundEntry*&&>(item));
    return index;
}
}   // namespace f4m_1402e3c70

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

// @f4 0x1402e3d30
// BSTArray<`anonymous namespace'::AddonLoopingSoundEntry *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1402e3d40 {
struct Anonymous_namespace_AddonLoopingSoundEntry;  // `anonymous_namespace'::AddonLoopingSoundEntry
class ScrapHeap;

// BSTArray<`anonymous_namespace'::AddonLoopingSoundEntry*, BSScrapArrayAllocator>
struct Anonymous_namespace_AddonLoopingSoundEntryPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_AddonLoopingSoundEntryPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Anonymous_namespace_AddonLoopingSoundEntry*));
}
}   // namespace f4m_1402e3d40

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

// @f4 0x1402e3db0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSAddonNodeSoundHandleExtra *,BSTSmartPointer<`anonymous namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultK   bstscattertable.h:1665
namespace f4m_1402e3dc0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BGSAddonNodeSoundHandleExtra*, BSTSmartPointer<`anonymous_namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSAddonNodeSoundHandleExtra*, BSTSmartPointer<`anonymous_namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>>>
struct BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry), 0, false);
}
}   // namespace f4m_1402e3dc0

// @f4 0x1402e3e40
// BSTArray<`anonymous namespace'::AddonLoopingSoundEntry *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1402e3e50 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1402e3e50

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

// @f4 0x1402e3ed0
// ConcreteFormFactory<BGSAddonNode,97>::Create   tesform.h:210
namespace f4m_1402e3ee0 {
class MemoryManager;
class BGSAddonNode;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSAddonNode* BGSAddonNode_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSAddonNode, static_cast<ENUM_FORM_ID>(97)> {
public:
    virtual BGSAddonNode* ConcreteFormFactory_Create();
};

// src: RTTI identifies the form factory specialization.
BGSAddonNode* ConcreteFormFactory<BGSAddonNode, static_cast<ENUM_FORM_ID>(97)>::ConcreteFormFactory_Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0xc8;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return BGSAddonNode_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1402e3ee0

// @f4 0x1402e3f20
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSAddonNodeSoundHandleExtra *,BSTSmartPointer<`anonymous namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultK   bstscattertable.h:1666
namespace f4m_1402e3f30 {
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
}   // namespace f4m_1402e3f30

// @f4 0x1402e3fc0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSAddonNodeSoundHandleExtra *,BSTSmartPointer<`anonymous namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStora   bstscattertable.h:301
namespace f4m_1402e3fd0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1402e3fd0

// @f4 0x1402e4020
// ConcreteFormFactory<BGSAddonNode,97>::GetFormID   tesform.h:219
namespace f4m_1402e4030 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSAddonNode factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSAddonNodeFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x61);
}
}   // namespace f4m_1402e4030

// @f4 0x1402e4030
// ConcreteFormFactory<BGSAddonNode,97>::GetFormName   tesform.h:215
namespace f4m_1402e4040 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402e4040

// @f4 0x1402e4040
// BGSAddonNode::GetMasterParticleCap   bgsaddonnode.h:77
namespace f4m_1402e4050 {
// An object with a 16-bit field at offset 0xC0.
struct Object1402e4050 {
    uint8_t unk000[0xC0];
    uint16_t unkC0;

    uint16_t BGSAddonNode_GetMasterParticleCap();
};

// Returns the 16-bit field at 0xC0.
uint16_t Object1402e4050::BGSAddonNode_GetMasterParticleCap()
{
    return unkC0;
}
}   // namespace f4m_1402e4050

// @f4 0x1402e4050
// BSParticleSystemManager::GetMasterParticleSystemManager   bsparticlesystemmanager.h:90
namespace f4m_1402e4060 {
// A global singleton pointer.
extern void* BSParticleSystemManager_spInstance;

// Returns the singleton stored at BSParticleSystemManager_spInstance.
void* BSParticleSystemManager_GetMasterParticleSystemManager()
{
    return BSParticleSystemManager_spInstance;
}
}   // namespace f4m_1402e4060

// @f4 0x1402e4060
// BSTScatterTableKernel<BSTScatterTableTraits<BGSAddonNodeSoundHandleExtra *,BSTSmartPointer<`anonymous namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStora   bstscattertable.h:236
namespace f4m_1402e4070 {
// BSTScatterTableEntry<BGSAddonNodeSoundHandleExtra*, BSTSmartPointer<`anonymous_namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BGSAddonNodeSoundHandleExtra* and values BSTSmartPointer<`anonymous_namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* BSTScatterTableKernel_GetNewEntry(BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntryKernel::BSTScatterTableKernel_GetNewEntry(BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1402e4070

// @f4 0x1402e40c0
// ConcreteObjectFormFactory<BGSAddonNode,97,41,6>::GetObjectCategory   tesform.h:235
namespace f4m_1402e40d0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSAddonNode factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSAddonNodeFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace f4m_1402e40d0

// @f4 0x1402e40d0
// ConcreteObjectFormFactory<BGSAddonNode,97,41,6>::GetObjectName   tesform.h:233
namespace f4m_1402e40e0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402e40e0

// @f4 0x1402e40e0
// ConcreteObjectFormFactory<BGSAddonNode,97,41,6>::GetObjectType   tesform.h:234
namespace f4m_1402e40f0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSAddonNode factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSAddonNodeFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x29);
}
}   // namespace f4m_1402e40f0

// @f4 0x1402e40f0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSAddonNodeSoundHandleExtra *,BSTSmartPointer<`anonymous namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStora   bstscattertable.h:171
namespace f4m_1402e4100 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_1402e4100

// @f4 0x1402e4110
// BSTSmartPointer<`anonymous namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>::GetPtr   bstsmartpointer.h:76
namespace f4m_1402e4120 {
// Returns the first field of the object it is given.
void* BSTSmartPointer_GetPtr(void* const* object)
{
    return *object;
}
}   // namespace f4m_1402e4120

// @f4 0x1402e4120
// BGSAddonNodeSoundHandleExtra::GetRTTI   bgsaddonnode.h:123
namespace f4m_1402e4130 {
struct NiRTTI;
extern const NiRTTI BGSAddonNodeSoundHandleExtra_ms_RTTI;

class BGSAddonNodeSoundHandleExtra {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BGSAddonNodeSoundHandleExtra::GetRTTI() const
{
    return &BGSAddonNodeSoundHandleExtra_ms_RTTI;
}
}   // namespace f4m_1402e4130

// @f4 0x1402e4130
// BSTScatterTableDefaultHashPolicy<BGSAddonNodeSoundHandleExtra *>::Hash   bstscattertable.h:1634
namespace f4m_1402e4140 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_1402e4140

// @f4 0x1402e41a0
// BSTArray<`anonymous namespace'::AddonLoopingSoundEntry *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1402e41b0 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1402e41b0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1402e41b0::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1402e41b0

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

// @f4 0x1402e4240
// BSTScatterTableKernel<BSTScatterTableTraits<BGSAddonNodeSoundHandleExtra *,BSTSmartPointer<`anonymous namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStora   bstscattertable.h:148
namespace f4m_1402e4250 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1402e4250

// @f4 0x1402e4260
// BSTScatterTableKernel<BSTScatterTableTraits<BGSAddonNodeSoundHandleExtra *,BSTSmartPointer<`anonymous namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStora   bstscattertable.h:360
namespace f4m_1402e4270 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_1402e4270
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey(HashTableHeader_1402e4270* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1402e4270

// @f4 0x1402e42d0
// BSTScatterTableBase<BSTScatterTableTraits<BGSAddonNodeSoundHandleExtra *,BSTSmartPointer<`anonymous namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage   bstscattertable.h:1138
namespace f4m_1402e42e0 {
// src: PDB 1.10.155
struct BGSAddonNodeSoundHandleExtra;

// One bucket of the open-addressed scatter table; the chain link lives at 0x10.
struct ScatterTableEntry
{
    BGSAddonNodeSoundHandleExtra* Key;  // 0x00
    void* pValue;                       // 0x08
    ScatterTableEntry* pNext;           // 0x10
};

// src: PDB 1.10.155 (BSTScatterTableKernel layout)
struct ScatterTable
{
    unsigned int uiGap0;                // 0x00
    unsigned int uiSize;                // 0x04
    unsigned int uiFree;                // 0x08
    unsigned int uiLastFree;            // 0x0c
    ScatterTableEntry* pTerminator;     // 0x10
    unsigned __int64 uiGap18;           // 0x18
    ScatterTableEntry* pTable;          // 0x20
};

extern void BSCRC32_GenerateCRC(unsigned int* aResult, unsigned __int64 aData, unsigned int aSeed);

// src: PDB 1.10.155
bool BSTScatterTableBase_QContainsKeyImpl(ScatterTable* this_, BGSAddonNodeSoundHandleExtra* const& aKey)
{
    unsigned int hash;
    BSCRC32_GenerateCRC(&hash, (unsigned __int64)aKey, 0);

    ScatterTableEntry* found = nullptr;
    ScatterTableEntry* table = this_->pTable;
    if (table != nullptr)
    {
        ScatterTableEntry* entry = &table[hash & (this_->uiSize - 1)];
        if (entry != nullptr && entry->pNext != nullptr)
        {
            do
            {
                if (entry->Key == aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
                if (entry == nullptr)
                {
                    break;
                }
            } while (entry != this_->pTerminator);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1402e42e0

// @f4 0x1402e43e0
// BSTScatterTableBase<BSTScatterTableTraits<BGSAddonNodeSoundHandleExtra *,BSTSmartPointer<`anonymous namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage   bstscattertable.h:916
namespace f4m_1402e43f0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// src: reasoned
struct SecondaryFormPairMapTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, SecondaryFormPairMapTag> SecondaryFormPairScatterTable;

// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_2(
    SecondaryFormPairScatterTable* table,
    SecondaryFormPairScatterTable::Entry* entries,
    uint32_t hash,
    SecondaryFormPairScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, SecondaryFormPairMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, SecondaryFormPairMapTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1402e43f0

// @f4 0x1402e44f0
// BSTSmartPointerIntrusiveRefCount<`anonymous namespace'::AddonLoopingSoundEntry>::Release   bstsmartpointer.h:428
namespace f4m_1402e4500 {
struct Object;
class Type1_8;

struct Object
{
	volatile long u0;
	char pad04[0x4];
	Type1_8* p8;
};

class Type1_8
{

public:
	virtual void V0();
	virtual void V1();
	volatile long u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);

void BSTSmartPointerIntrusiveRefCount_Release(Object* apThis)
{
	if (apThis)
	{
	if (!_InterlockedDecrement(&apThis->u0))
	{
	Type1_8* v0 = apThis->p8;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V1();
	}
	}
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(apThis, false);
	}
	}
}
}   // namespace f4m_1402e4500

// @f4 0x1402e4550
// BSTHashMapBase<BSTHashMapTraits<BGSAddonNodeSoundHandleExtra *,BSTSmartPointer<`anonymous namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BGSAddonNodeSoundH   bsthashmap.h:238
namespace f4m_1402e4560 {
// The header of a chained hash table: the bucket mask, the live entry count, the
// end-of-chain sentinel and the bucket array itself.  src: reasoned name (the
// neighbouring find, grow and remove routines use the same layout).
struct HashContainer {
    uint32_t unk00;
    uint32_t bucketMask;
    uint32_t count;
    uint32_t unk0C;
    void* chainEnd;
    uint64_t unk18;
    void* buckets;
};

// An object whose chained hash table begins eight bytes in.
struct HashContainerOwner {
    void* unk00;
    HashContainer table;
};

// A machine word of scratch whose low half receives the 32-bit bucket hash.
union HashWord {
    uint64_t word;
    uint32_t hash;
};

// Hashes a 64-bit key with the given seed into a 32-bit bucket hash.
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

// Finds the key in the given bucket array, or inserts it, and reports whether it
// was already present.  src: reasoned name (the same table layout as the find path).
bool BSTScatterTableKernel_ConditionalRemoveAt(HashContainer* table, void* buckets, uint32_t hash, const uint64_t* key,
                   uint32_t* slot);

// Reports whether the key is already stored in the owner's hash table.
bool BSTHashMapBase_Remove(HashContainerOwner* self, uint64_t* key)
{
    HashContainer* table = &self->table;
    HashWord hashWord;
    uint32_t slot;
    BSCRC32_GenerateCRC(&hashWord.hash, *key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(table, table->buckets, hashWord.hash, key, &slot);
}
}   // namespace f4m_1402e4560

// @f4 0x1402e45a0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSAddonNodeSoundHandleExtra *,BSTSmartPointer<`anonymous namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStora   bstscattertable.h:691
namespace f4m_1402e45b0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_1402e45b0

// @f4 0x1402e45c0
// BSTScatterTableBase<BSTScatterTableTraits<BGSAddonNodeSoundHandleExtra *,BSTSmartPointer<`anonymous namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage   bstscattertable.h:1159
namespace f4m_1402e45d0 {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void BSCRC32_GenerateCRC(unsigned* hashOut, const char* name, int flags);
extern void BSTScatterTableKernel_ConditionalRemoveAt(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName_1402e45d0(HashedNameTable* table, const char** name)
{
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, *name, 0);
    bool inserted;
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->buckets, hash, name, &inserted);
}
}   // namespace f4m_1402e45d0

// @f4 0x1402e4620
// BSTScatterTableKernel<BSTScatterTableTraits<BGSAddonNodeSoundHandleExtra *,BSTSmartPointer<`anonymous namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStora   bstscattertable.h:370
namespace f4m_1402e4630 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_2(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_2(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_1402e4630

// @f4 0x1402e4770
// BSTScatterTableBase<BSTScatterTableTraits<BGSAddonNodeSoundHandleExtra *,BSTSmartPointer<`anonymous namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage   bstscattertable.h:1077
namespace f4m_1402e4780 {
struct HashMap_1402e4780
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1402e4780* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1402e4780* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1402e4780* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1402e4780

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
